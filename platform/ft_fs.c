/**
 * @file ft_fs.c
 * @brief Accès aux fichiers du jeu sur les flux et le système de fichiers de SDL.
 *
 * Origine : FUN_WIN.EXE 0x00457550-0x004578C2 (file_utility du decomp, enveloppes de la CRT de
 * fichiers) et les accès directs des chargeurs (open, filelength, read, close de la CRT).
 *
 * Un chemin du jeu est d'abord essayé tel quel (après « \ » → « / ») : sous Windows, dont le
 * système de fichiers ignore la casse, il suffit toujours. Sinon, chaque élément est cherché dans
 * son dossier sans tenir compte de la casse.
 */
#include "platform/ft_fs.h"
#include "platform/ft_cd_image.h"

#include <stdarg.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_system.h>

/** Taille des chemins construits ici, terminateur compris. */
#define FT_FS_PATH_CAPACITY 1024
/** Taille du texte produit par ft_fs_print(), terminateur compris. */
#define FT_FS_PRINT_CAPACITY 1024

struct FtFsFile {
    SDL_IOStream *stream; /**< Flux SDL du fichier. */
    void *memory;         /**< Contenu lu dans l'image du CD, libéré à la fermeture ; NULL sinon. */
};

/** Dossier racine des données, en « / », sans « / » final ; vide : le dossier courant. */
static char s_root[FT_FS_PATH_CAPACITY];
/** Fonction des fichiers manquants (ft_fs_set_missing_file_handler) ; NULL : aucune. */
static FtFsMissingFileFn s_missing_file_handler;
/** Fonction des variantes de noms (ft_fs_set_alias_handler) ; NULL : aucune. */
static FtFsAliasFn s_alias_handler;
/** Image du CD du dossier du jeu : 0 pas encore cherchée, 1 cherchée (ouverte ou non). */
static int s_is_image_searched;

/**
 * @brief Racine des données : celle de ft_fs_mount, sinon le dossier courant ; sous Android, où un chemin
 *        relatif désignerait un fichier du paquet APK, le dossier de l'appli sur la mémoire partagée
 *        (Android/data/<paquet>/files), où le joueur copie les données du jeu.
 * @return La racine, en « / », sans « / » final ; vide pour le dossier courant.
 */
static const char *data_root(void)
{
#ifdef SDL_PLATFORM_ANDROID
    if (s_root[0] == '\0') {
        const char *external = SDL_GetAndroidExternalStoragePath();

        if (external != NULL) {
            SDL_strlcpy(s_root, external, sizeof(s_root));
        }
    }
#endif
    return s_root;
}

/** Recherche d'un nom sans la casse dans un dossier (find_entry_callback). */
typedef struct FtFsEntrySearch {
    const char *wanted_name;          /**< Nom cherché. */
    char found_name[FT_FS_PATH_CAPACITY]; /**< Vrai nom trouvé ; vide si aucun. */
} FtFsEntrySearch;

/**
 * @brief Ajoute un texte à un chemin (capacité FT_FS_PATH_CAPACITY), tronqué si besoin.
 * @param destination Chemin.
 * @param text Texte ajouté.
 */
static void append_text(char *destination, const char *text)
{
    SDL_strlcat(destination, text, FT_FS_PATH_CAPACITY);
}

/**
 * @brief Dit si un chemin est absolu : « / » ou lettre de lecteur « X: ».
 * @param path Chemin.
 * @return true pour un chemin absolu.
 */
static bool is_absolute_path(const char *path)
{
    if (path[0] == '/') {
        return true;
    }
    return ((path[0] >= 'A' && path[0] <= 'Z') || (path[0] >= 'a' && path[0] <= 'z')) &&
           path[1] == ':';
}

/**
 * @brief Recopie un chemin du jeu en « / », sans éléments vides ni « . ».
 * @param game_path Chemin du jeu.
 * @param normalized Reçoit le chemin.
 */
static void normalize_path(const char *game_path, char *normalized)
{
    size_t length = 0;
    size_t read_index = 0;

    if (game_path[0] == '\\' || game_path[0] == '/') {
        normalized[length++] = '/';
    }
    while (game_path[read_index] != '\0') {
        size_t start;
        size_t element_length;

        while (game_path[read_index] == '\\' || game_path[read_index] == '/') {
            ++read_index;
        }
        start = read_index;
        while (game_path[read_index] != '\0' && game_path[read_index] != '\\' &&
               game_path[read_index] != '/') {
            ++read_index;
        }
        element_length = read_index - start;
        if (element_length == 0 || (element_length == 1 && game_path[start] == '.')) {
            continue;
        }
        if (length + element_length + 2 >= FT_FS_PATH_CAPACITY) {
            break;
        }
        if (length > 0 && normalized[length - 1] != '/') {
            normalized[length++] = '/';
        }
        SDL_memcpy(normalized + length, game_path + start, element_length);
        length += element_length;
    }
    normalized[length] = '\0';
}

/**
 * @brief Garde le nom de l'entrée s'il égale le nom cherché sans tenir compte de la casse (rappel de
 *        SDL_EnumerateDirectory).
 * @param user_data Recherche (FtFsEntrySearch).
 * @param directory Dossier listé.
 * @param entry_name Nom de l'entrée.
 * @return SDL_ENUM_SUCCESS quand le nom est trouvé, SDL_ENUM_CONTINUE sinon.
 */
static SDL_EnumerationResult SDLCALL find_entry_callback(void *user_data, const char *directory,
                                                         const char *entry_name)
{
    FtFsEntrySearch *search = (FtFsEntrySearch *)user_data;

    (void)directory;
    if (SDL_strcasecmp(entry_name, search->wanted_name) == 0) {
        SDL_strlcpy(search->found_name, entry_name, sizeof(search->found_name));
        return SDL_ENUM_SUCCESS;
    }
    return SDL_ENUM_CONTINUE;
}

/**
 * @brief Vrai nom d'un élément dans un dossier.
 * @param directory Préfixe déjà construit, avec « / » final ou vide.
 * @param element Nom cherché.
 * @param found Reçoit le vrai nom.
 * @return true si l'élément est trouvé.
 */
static bool find_entry_ignoring_case(const char *directory, const char *element, char *found)
{
    char listed_directory[FT_FS_PATH_CAPACITY];
    FtFsEntrySearch search;
    size_t length;

    SDL_strlcpy(listed_directory, directory[0] != '\0' ? directory : ".",
                sizeof(listed_directory));
    length = SDL_strlen(listed_directory);
    /* Sans le « / » final, sauf pour la racine (« / » ou « X:/ »). */
    if (length > 1 && listed_directory[length - 1] == '/' && listed_directory[length - 2] != ':') {
        listed_directory[length - 1] = '\0';
    }
    search.wanted_name = element;
    search.found_name[0] = '\0';
    if (!SDL_EnumerateDirectory(listed_directory, find_entry_callback, &search) ||
        search.found_name[0] == '\0') {
        return false;
    }
    SDL_strlcpy(found, search.found_name, FT_FS_PATH_CAPACITY);
    return true;
}

/**
 * @brief Chemin réel d'un chemin du jeu. Un élément introuvable, même sans la casse, est gardé tel qu'écrit,
 *        ainsi que la suite : l'ouverture échoue alors, ou crée le fichier sous ce nom.
 * @param game_path Chemin du jeu.
 * @param resolved Reçoit le chemin réel.
 */
static void resolve_path(const char *game_path, char *resolved)
{
    char normalized[FT_FS_PATH_CAPACITY];
    char element[FT_FS_PATH_CAPACITY];
    char found[FT_FS_PATH_CAPACITY];
    const char *cursor;
    bool is_searching = true;

    normalize_path(game_path, normalized);
    resolved[0] = '\0';
    cursor = normalized;
    if (is_absolute_path(normalized)) {
        /* La racine du disque (« / » ou « X:/ ») est gardée telle quelle. */
        size_t root_length = normalized[0] == '/' ? 1 : 2;

        SDL_memcpy(resolved, normalized, root_length);
        resolved[root_length] = '\0';
        cursor = normalized + root_length;
        if (*cursor == '/') {
            ++cursor;
        }
        if (root_length == 2) {
            append_text(resolved, "/");
        }
    } else if (data_root()[0] != '\0') {
        append_text(resolved, data_root());
        append_text(resolved, "/");
    }

    /* Chemin direct : le cas courant, et toujours le bon sous Windows. */
    {
        char direct[FT_FS_PATH_CAPACITY];

        SDL_strlcpy(direct, resolved, sizeof(direct));
        append_text(direct, cursor);
        if (SDL_GetPathInfo(direct, NULL)) {
            SDL_strlcpy(resolved, direct, FT_FS_PATH_CAPACITY);
            return;
        }
    }

    while (*cursor != '\0') {
        const char *separator = SDL_strchr(cursor, '/');
        size_t element_length =
            separator != NULL ? (size_t)(separator - cursor) : SDL_strlen(cursor);

        SDL_memcpy(element, cursor, element_length);
        element[element_length] = '\0';
        if (SDL_strcmp(element, "..") == 0) {
            /* Dossier parent : absent des listes de dossier, gardé tel quel. */
            append_text(resolved, element);
        } else if (is_searching && find_entry_ignoring_case(resolved, element, found)) {
            append_text(resolved, found);
        } else {
            is_searching = false;
            append_text(resolved, element);
        }
        cursor += element_length;
        if (*cursor == '/') {
            append_text(resolved, "/");
            ++cursor;
        }
    }
}

/** Où se trouve un fichier du jeu. */
typedef enum FtFsPlace {
    FT_FS_PLACE_NONE,   /**< Nulle part : le chemin réel est celui du nom demandé. */
    FT_FS_PLACE_FOLDER, /**< Dans le dossier du jeu, au chemin réel donné. */
    FT_FS_PLACE_IMAGE   /**< Dans l'image du CD, sous le nom donné. */
} FtFsPlace;

/**
 * @brief Ouvre l'image du CD du dossier du jeu à la première recherche (ft_cd_image_open_in).
 * @return true si une image est ouverte.
 */
static bool image_ready(void)
{
    if (!s_is_image_searched) {
        s_is_image_searched = 1;
        ft_cd_image_open_in(data_root());
    }
    return ft_cd_image_is_open();
}

/**
 * @brief Cherche un fichier du jeu : sous son nom dans le dossier puis dans l'image du CD, puis sous
 *        chacune de ses variantes (s_alias_handler) de la même façon.
 * @param game_path Chemin du jeu.
 * @param include_image false : le dossier seul (écriture, chemin réel).
 * @param resolved Reçoit le chemin réel trouvé dans le dossier ; sinon celui du nom demandé.
 * @param image_name Reçoit le nom trouvé dans l'image (FT_FS_PLACE_IMAGE) ; peut être NULL.
 * @return L'endroit trouvé.
 */
static FtFsPlace locate(const char *game_path, bool include_image, char *resolved, const char **image_name)
{
    int index;

    for (index = -1;; ++index) {
        const char *name = index < 0 ? game_path : s_alias_handler != NULL ? s_alias_handler(game_path, index) : NULL;
        SDL_PathInfo info;

        if (name == NULL) {
            break;
        }
        resolve_path(name, resolved);
        if (SDL_GetPathInfo(resolved, &info) && info.type == SDL_PATHTYPE_FILE) {
            return FT_FS_PLACE_FOLDER;
        }
        if (include_image && image_ready() && ft_cd_image_find(name, NULL)) {
            if (image_name != NULL) {
                *image_name = name;
            }
            return FT_FS_PLACE_IMAGE;
        }
    }
    resolve_path(game_path, resolved);
    return FT_FS_PLACE_NONE;
}

/**
 * @brief Ouvre un chemin du jeu avec un mode de SDL_IOFromFile : en lecture, le fichier trouvé dans le
 *        dossier ou dans l'image du CD (lu en mémoire), sous son nom ou une variante ; en écriture, celui du
 *        dossier (locate).
 * @param game_path Chemin du jeu.
 * @param mode Mode d'ouverture (« rb », « wb »...).
 * @return Le fichier, ou NULL.
 */
static FtFsFile *open_file(const char *game_path, const char *mode)
{
    char path[FT_FS_PATH_CAPACITY];
    const char *image_name = NULL;
    void *memory = NULL;
    SDL_IOStream *stream;
    FtFsFile *file;
    bool is_reading = mode[0] == 'r';

    if (locate(game_path, is_reading, path, &image_name) == FT_FS_PLACE_IMAGE) {
        size_t size = 0;

        memory = ft_cd_image_load(image_name, &size);
        stream = memory != NULL ? SDL_IOFromConstMem(memory, size) : NULL;
    } else {
        stream = SDL_IOFromFile(path, mode);
    }
    if (stream == NULL) {
        SDL_free(memory);
        return NULL;
    }
    file = (FtFsFile *)SDL_malloc(sizeof(*file));
    if (file == NULL) {
        SDL_CloseIO(stream);
        SDL_free(memory);
        return NULL;
    }
    file->stream = stream;
    file->memory = memory;
    return file;
}

/**
 * @brief Choisit la fonction des fichiers manquants (voir ft_fs.h).
 * @param handler La fonction, ou NULL.
 */
void ft_fs_set_missing_file_handler(FtFsMissingFileFn handler)
{
    s_missing_file_handler = handler;
}

/** @brief Cherche l'image du CD du dossier du jeu (voir ft_fs.h). */
bool ft_fs_open_cd_image(void)
{
    return image_ready();
}

/** @brief Choisit la fonction des variantes de noms (voir ft_fs.h). */
void ft_fs_set_alias_handler(FtFsAliasFn handler)
{
    s_alias_handler = handler;
}

/**
 * @brief Signale un fichier lu qui n'existe pas à la fonction des fichiers manquants.
 * @param game_path Chemin du jeu du fichier.
 */
static void report_missing_file(const char *game_path)
{
    if (s_missing_file_handler != NULL && !ft_fs_exists(game_path)) {
        s_missing_file_handler(game_path);
    }
}

/**
 * @brief Informations sur un chemin du jeu.
 * @param game_path Chemin du jeu.
 * @param info Reçoit les informations.
 * @return false s'il n'existe pas.
 */
static bool get_path_info(const char *game_path, SDL_PathInfo *info)
{
    char path[FT_FS_PATH_CAPACITY];
    const char *image_name = NULL;
    uint32_t size = 0;

    switch (locate(game_path, true, path, &image_name)) {
    case FT_FS_PLACE_IMAGE:
        ft_cd_image_find(image_name, &size);
        SDL_zerop(info);
        info->type = SDL_PATHTYPE_FILE;
        info->size = size;
        return true;
    case FT_FS_PLACE_FOLDER:
    case FT_FS_PLACE_NONE:
    default:
        /* Sans fichier trouvé, le chemin peut désigner un dossier. */
        return SDL_GetPathInfo(path, info);
    }
}

/**
 * @brief Choisit la provenance des données du jeu.
 * @param kind Dossier ou paquet.
 * @param path Dossier racine, ou fichier du paquet ; NULL ou "" : le dossier courant.
 * @return true si la provenance est prise ; false pour un paquet (pas encore pris en charge) ou un
 *         dossier introuvable : la provenance précédente reste alors en place.
 * @note Sans appel, les données sont lues et écrites dans le dossier courant, comme en 1997.
 */
bool ft_fs_mount(FtFsSourceKind kind, const char *path)
{
    char normalized[FT_FS_PATH_CAPACITY];
    SDL_PathInfo info;
    size_t length;

    if (kind != FT_FS_SOURCE_DIRECTORY) {
        /* Paquet : pas encore lu ; la provenance actuelle reste. */
        return false;
    }
    /* Autre dossier : son image du CD sera cherchée à la première lecture. */
    ft_cd_image_close();
    s_is_image_searched = 0;
    if (path == NULL || path[0] == '\0') {
        s_root[0] = '\0';
        return true;
    }
    SDL_strlcpy(normalized, path, sizeof(normalized));
    for (length = 0; normalized[length] != '\0'; ++length) {
        if (normalized[length] == '\\') {
            normalized[length] = '/';
        }
    }
    while (length > 1 && normalized[length - 1] == '/' && normalized[length - 2] != ':') {
        normalized[--length] = '\0';
    }
    if (!SDL_GetPathInfo(normalized, &info) || info.type != SDL_PATHTYPE_DIRECTORY) {
        return false;
    }
    SDL_strlcpy(s_root, normalized, sizeof(s_root));
    return true;
}

/**
 * @brief Ouvre un fichier existant en lecture binaire.
 * @param game_path Chemin du jeu (« \ » ou « / », casse indifférente).
 * @return Le fichier, ou NULL s'il n'existe pas (après l'appel de la fonction des fichiers
 *         manquants) ou ne s'ouvre pas.
 */
FtFsFile *ft_fs_open_read(const char *game_path)
{
    FtFsFile *file = open_file(game_path, "rb");

    if (file == NULL) {
        report_missing_file(game_path);
    }
    return file;
}

/**
 * @brief Crée un fichier (ou le vide s'il existe) et l'ouvre en écriture binaire.
 * @param game_path Chemin du jeu ; un fichier existant de casse différente est réutilisé, sinon le
 *        nom est créé tel qu'écrit dans son dossier (dossiers du chemin retrouvés sans la casse).
 * @return Le fichier, ou NULL si le dossier n'existe pas ou n'est pas accessible en écriture.
 */
FtFsFile *ft_fs_open_write(const char *game_path)
{
    return open_file(game_path, "wb");
}

/**
 * @brief Taille d'un fichier ouvert, sans changer la position de lecture.
 * @param file Fichier ouvert, ou NULL.
 * @return Taille en octets ; -1 pour NULL ou en cas d'erreur.
 */
long ft_fs_get_size(FtFsFile *file)
{
    Sint64 size;

    if (file == NULL) {
        return -1;
    }
    size = SDL_GetIOSize(file->stream);
    return size < 0 ? -1 : (long)size;
}

/**
 * @brief Place la position de lecture ou d'écriture.
 * @param file Fichier ouvert, ou NULL.
 * @param offset Décalage en octets depuis le début du fichier.
 * @return true si la position est prise.
 */
bool ft_fs_seek(FtFsFile *file, long offset)
{
    if (file == NULL) {
        return false;
    }
    return SDL_SeekIO(file->stream, (Sint64)offset, SDL_IO_SEEK_SET) >= 0;
}

/**
 * @brief Avance (ou recule) la position de lecture ou d'écriture.
 * @param file Fichier ouvert, ou NULL.
 * @param offset Décalage en octets depuis la position courante.
 * @return true si la position est prise.
 */
bool ft_fs_skip(FtFsFile *file, long offset)
{
    if (file == NULL) {
        return false;
    }
    return SDL_SeekIO(file->stream, (Sint64)offset, SDL_IO_SEEK_CUR) >= 0;
}

/**
 * @brief Lit des octets à la position courante.
 * @param file Fichier ouvert, ou NULL.
 * @param destination Mémoire qui reçoit les octets.
 * @param byte_count Nombre d'octets voulus.
 * @return Nombre d'octets lus, plus petit à la fin du fichier ; 0 pour NULL.
 */
size_t ft_fs_read(FtFsFile *file, void *destination, size_t byte_count)
{
    if (file == NULL || byte_count == 0) {
        return 0;
    }
    return SDL_ReadIO(file->stream, destination, byte_count);
}

/**
 * @brief Écrit des octets à la position courante.
 * @param file Fichier ouvert en écriture, ou NULL.
 * @param source Octets à écrire.
 * @param byte_count Nombre d'octets.
 * @return Nombre d'octets écrits ; 0 pour NULL.
 */
size_t ft_fs_write(FtFsFile *file, const void *source, size_t byte_count)
{
    if (file == NULL || byte_count == 0) {
        return 0;
    }
    return SDL_WriteIO(file->stream, source, byte_count);
}

/**
 * @brief Écrit un texte formaté comme printf (journal, listes de mise au point).
 * @param file Fichier ouvert en écriture, ou NULL.
 * @param format Format de printf ; le texte produit est tronqué à 1 023 octets.
 * @return Nombre d'octets écrits ; 0 pour NULL.
 * @note Les fins de ligne restent « \n » : les fichiers texte de 1997 (ouverts en « w ») en
 *       avaient « \r\n » sous Windows ; seuls des fichiers de mise au point sont concernés.
 */
size_t ft_fs_print(FtFsFile *file, const char *format, ...)
{
    char text[FT_FS_PRINT_CAPACITY];
    va_list arguments;
    int length;

    if (file == NULL) {
        return 0;
    }
    va_start(arguments, format);
    length = SDL_vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    if (length <= 0) {
        return 0;
    }
    return ft_fs_write(file, text, SDL_strlen(text));
}

/**
 * @brief Envoie au disque ce qui attend dans les tampons du fichier.
 * @param file Fichier ouvert, ou NULL.
 * @return true si rien n'est resté en attente.
 */
bool ft_fs_flush(FtFsFile *file)
{
    return file != NULL && SDL_FlushIO(file->stream);
}

/**
 * @brief Ferme un fichier.
 * @param file Fichier ouvert, ou NULL (sans effet).
 * @return true si la fermeture a réussi (pour un fichier écrit : toutes les données sont parties).
 */
bool ft_fs_close(FtFsFile *file)
{
    bool is_closed;

    if (file == NULL) {
        return true;
    }
    is_closed = SDL_CloseIO(file->stream);
    SDL_free(file->memory);
    SDL_free(file);
    return is_closed;
}

/**
 * @brief Dit si un fichier existe.
 * @param game_path Chemin du jeu.
 * @return true pour un fichier existant (un dossier ne compte pas).
 */
bool ft_fs_exists(const char *game_path)
{
    SDL_PathInfo info;

    return get_path_info(game_path, &info) && info.type == SDL_PATHTYPE_FILE;
}

/**
 * @brief Taille d'un fichier désigné par son chemin.
 * @param game_path Chemin du jeu.
 * @return Taille en octets, ou -1 si le fichier n'existe pas.
 */
long ft_fs_get_file_size(const char *game_path)
{
    SDL_PathInfo info;

    if (!get_path_info(game_path, &info) || info.type != SDL_PATHTYPE_FILE) {
        report_missing_file(game_path);
        return -1;
    }
    return (long)info.size;
}

/**
 * @brief Lit une tranche d'un fichier.
 * @param game_path Chemin du jeu.
 * @param offset Début de la tranche, en octets depuis le début du fichier.
 * @param destination Mémoire qui reçoit la tranche.
 * @param byte_count Taille de la tranche.
 * @return Nombre d'octets lus (moins que byte_count si le fichier est plus court), ou -1 si le
 *         fichier ne s'ouvre pas.
 */
long ft_fs_read_slice(const char *game_path, long offset, void *destination, size_t byte_count)
{
    FtFsFile *file;
    size_t transferred = 0;

    file = ft_fs_open_read(game_path);
    if (file == NULL) {
        return -1;
    }
    if (ft_fs_seek(file, offset)) {
        transferred = ft_fs_read(file, destination, byte_count);
    }
    ft_fs_close(file);
    return (long)transferred;
}

/**
 * @brief Lit un fichier entier dans une mémoire allouée.
 * @param game_path Chemin du jeu.
 * @param size_out Reçoit la taille en octets ; peut être NULL.
 * @return Le contenu, à libérer par ft_fs_free_file_contents(), ou NULL si le fichier n'existe pas,
 *         est vide ou ne se lit pas en entier.
 */
void *ft_fs_load_file(const char *game_path, size_t *size_out)
{
    FtFsFile *file;
    void *contents;
    long size;

    if (size_out != NULL) {
        *size_out = 0;
    }
    file = ft_fs_open_read(game_path);
    size = ft_fs_get_size(file);
    if (size <= 0) {
        ft_fs_close(file);
        return NULL;
    }
    contents = SDL_malloc((size_t)size);
    if (contents == NULL || ft_fs_read(file, contents, (size_t)size) != (size_t)size) {
        SDL_free(contents);
        ft_fs_close(file);
        return NULL;
    }
    ft_fs_close(file);
    if (size_out != NULL) {
        *size_out = (size_t)size;
    }
    return contents;
}

/**
 * @brief Libère un contenu rendu par ft_fs_load_file().
 * @param contents Contenu, ou NULL (sans effet).
 */
void ft_fs_free_file_contents(void *contents)
{
    SDL_free(contents);
}

/**
 * @brief Écrit un fichier entier (créé, ou vidé puis réécrit).
 * @param game_path Chemin du jeu.
 * @param source Contenu.
 * @param byte_count Taille du contenu.
 * @return Nombre d'octets écrits, ou -1 si le fichier ne s'ouvre pas en écriture.
 */
long ft_fs_write_file(const char *game_path, const void *source, size_t byte_count)
{
    FtFsFile *file;
    size_t transferred;

    file = ft_fs_open_write(game_path);
    if (file == NULL) {
        return -1;
    }
    transferred = ft_fs_write(file, source, byte_count);
    if (!ft_fs_close(file)) {
        transferred = 0;
    }
    return (long)transferred;
}

/** @brief Remplace un fichier entier sans risquer l'ancien (voir ft_fs.h). */
bool ft_fs_replace_file(const char *game_path, const void *source, size_t byte_count)
{
    char temporary[FT_FS_PATH_CAPACITY];
    char temporary_path[FT_FS_PATH_CAPACITY];
    char path[FT_FS_PATH_CAPACITY];

    if (SDL_strlcpy(temporary, game_path, sizeof(temporary)) + 4 >= sizeof(temporary)) {
        return false;
    }
    SDL_strlcat(temporary, ".new", sizeof(temporary));
    if (ft_fs_write_file(temporary, source, byte_count) != (long)byte_count) {
        ft_fs_delete(temporary);
        return false;
    }
    /* SDL_RenamePath remplace la destination existante, d'un seul coup (Windows comme POSIX). */
    resolve_path(temporary, temporary_path);
    resolve_path(game_path, path);
    if (!SDL_RenamePath(temporary_path, path)) {
        ft_fs_delete(temporary);
        return false;
    }
    return true;
}

/**
 * @brief Supprime un fichier (fantômes de course).
 * @param game_path Chemin du jeu.
 * @return true si le fichier a été supprimé ; false s'il n'existait pas, comme remove() en 1997.
 */
bool ft_fs_delete(const char *game_path)
{
    char path[FT_FS_PATH_CAPACITY];
    SDL_PathInfo info;

    resolve_path(game_path, path);
    /* SDL_RemovePath réussit sur un chemin absent et supprime les dossiers vides : remove() de
     * 1997 échouait dans les deux cas. */
    if (!SDL_GetPathInfo(path, &info) || info.type != SDL_PATHTYPE_FILE) {
        return false;
    }
    return SDL_RemovePath(path);
}

/**
 * @brief Chemin réel d'un fichier du jeu, pour une bibliothèque qui ouvre elle-même ses fichiers
 *        (stb_vorbis).
 * @param game_path Chemin du jeu.
 * @param real_path Reçoit le chemin sur le disque (racine des données comprise, casse retrouvée).
 * @param capacity Taille de real_path.
 * @return true si le fichier existe.
 */
bool ft_fs_get_real_path(const char *game_path, char *real_path, size_t capacity)
{
    char path[FT_FS_PATH_CAPACITY];
    bool is_found = locate(game_path, false, path, NULL) == FT_FS_PLACE_FOLDER;

    SDL_strlcpy(real_path, path, capacity);
    return is_found;
}

/** Noms des fichiers d'un dossier, gardés par list_entry_callback. */
typedef struct FtFsNameList {
    const char *directory; /**< Chemin réel du dossier listé. */
    char **names;          /**< Noms alloués par SDL_strdup. */
    size_t count;          /**< Noms gardés. */
    size_t capacity;       /**< Places de names. */
    bool has_failed;       /**< Vrai si une allocation a échoué. */
    SDL_PathType kind;     /**< Entrées gardées : fichiers ou dossiers. */
} FtFsNameList;

/**
 * @brief Ajoute un nom à une liste.
 * @param list Liste.
 * @param entry_name Nom recopié.
 * @return false si la mémoire manque (has_failed est alors mis).
 */
static bool add_name(FtFsNameList *list, const char *entry_name)
{
    if (list->count == list->capacity) {
        size_t capacity = list->capacity != 0 ? list->capacity * 2 : 64;
        char **names = (char **)SDL_realloc(list->names, capacity * sizeof(*names));

        if (names == NULL) {
            list->has_failed = true;
            return false;
        }
        list->names = names;
        list->capacity = capacity;
    }
    list->names[list->count] = SDL_strdup(entry_name);
    if (list->names[list->count] == NULL) {
        list->has_failed = true;
        return false;
    }
    ++list->count;
    return true;
}

/**
 * @brief Garde le nom d'une entrée du genre voulu (fichier ou dossier) (rappel de SDL_EnumerateDirectory).
 * @param user_data Liste (FtFsNameList).
 * @param directory Dossier listé.
 * @param entry_name Nom de l'entrée.
 * @return SDL_ENUM_CONTINUE, ou SDL_ENUM_FAILURE si la mémoire manque.
 */
static SDL_EnumerationResult SDLCALL list_entry_callback(void *user_data, const char *directory,
                                                         const char *entry_name)
{
    FtFsNameList *list = (FtFsNameList *)user_data;
    char path[FT_FS_PATH_CAPACITY];
    SDL_PathInfo info;

    (void)directory;
    SDL_strlcpy(path, list->directory, sizeof(path));
    append_text(path, "/");
    append_text(path, entry_name);
    if (!SDL_GetPathInfo(path, &info) || info.type != list->kind) {
        return SDL_ENUM_CONTINUE;
    }
    return add_name(list, entry_name) ? SDL_ENUM_CONTINUE : SDL_ENUM_FAILURE;
}

/**
 * @brief Garde le nom d'une entrée de l'image du CD, sauf si le dossier a déjà une entrée de ce nom
 *        (rappel de ft_cd_image_list).
 * @param entry_name Nom de l'entrée.
 * @param context Liste (FtFsNameList).
 * @return false si la mémoire manque.
 */
static bool list_image_entry(const char *entry_name, void *context)
{
    FtFsNameList *list = (FtFsNameList *)context;
    size_t index;

    for (index = 0; index < list->count; ++index) {
        if (SDL_strcasecmp(list->names[index], entry_name) == 0) {
            return true;
        }
    }
    return add_name(list, entry_name);
}

/**
 * @brief Compare deux noms en majuscules ASCII, comme l'ordre des noms de NTFS (rappel de SDL_qsort).
 * @param left Premier nom (char **).
 * @param right Second nom (char **).
 * @return Négatif, nul ou positif selon l'ordre.
 */
static int SDLCALL compare_names_upper(const void *left, const void *right)
{
    const unsigned char *a = *(const unsigned char *const *)left;
    const unsigned char *b = *(const unsigned char *const *)right;

    while (*a != '\0' && SDL_toupper(*a) == SDL_toupper(*b)) {
        ++a;
        ++b;
    }
    return SDL_toupper(*a) - SDL_toupper(*b);
}

/**
 * @brief Liste les entrées d'un genre (fichier ou dossier), dans l'ordre des noms en majuscules.
 * @param game_directory Dossier du jeu.
 * @param kind Genre des entrées gardées.
 * @param callback Fonction appelée pour chaque nom ; false arrête la liste.
 * @param context Valeur passée à callback.
 * @return true si le dossier a été lu.
 */
static bool list_entries(const char *game_directory, SDL_PathType kind, FtFsListFn callback,
                         void *context)
{
    char path[FT_FS_PATH_CAPACITY];
    FtFsNameList list;
    size_t index;
    bool is_listed;
    bool is_continuing = true;

    resolve_path(game_directory, path);
    if (path[0] == '\0') {
        SDL_strlcpy(path, ".", sizeof(path));
    }
    SDL_zero(list);
    list.directory = path;
    list.kind = kind;
    is_listed = SDL_EnumerateDirectory(path, list_entry_callback, &list) && !list.has_failed;
    /* Le même dossier dans l'image du CD : jeu lancé depuis une image (.cue et .bin, .iso), dont les
     * dossiers de sons ne sont que là (issue 12 des releases). Ses entrées s'ajoutent à celles du
     * dossier du jeu. */
    if (!list.has_failed && image_ready() &&
        ft_cd_image_list(game_directory, kind == SDL_PATHTYPE_DIRECTORY, list_image_entry, &list)) {
        is_listed = !list.has_failed;
    }
    if (is_listed) {
        SDL_qsort(list.names, list.count, sizeof(*list.names), compare_names_upper);
        for (index = 0; index < list.count && is_continuing; ++index) {
            is_continuing = callback(list.names[index], context);
        }
    }
    for (index = 0; index < list.count; ++index) {
        SDL_free(list.names[index]);
    }
    SDL_free(list.names);
    return is_listed;
}

/**
 * @brief Liste les fichiers d'un dossier (banques de sons, rangées par fichier numéroté).
 * @param game_directory Chemin du jeu du dossier.
 * @param callback Appelée une fois par fichier ; les sous-dossiers ne sont pas listés.
 * @param context Passé tel quel à callback.
 * @return false si le dossier ne se lit pas.
 * @note Ordre des noms comparés en majuscules, celui de _findfirst sur NTFS en 1997, le même sur
 *       toutes les plateformes. Les fichiers cachés ou système ne sont plus écartés.
 */
bool ft_fs_list_directory(const char *game_directory, FtFsListFn callback, void *context)
{
    return list_entries(game_directory, SDL_PATHTYPE_FILE, callback, context);
}

/**
 * @brief Liste les sous-dossiers d'un dossier (dossiers de sons d'une banque).
 * @param game_directory Chemin du jeu du dossier.
 * @param callback Appelée une fois par sous-dossier, dans le même ordre que ft_fs_list_directory().
 * @param context Passé tel quel à callback.
 * @return false si le dossier ne se lit pas.
 */
bool ft_fs_list_subdirectories(const char *game_directory, FtFsListFn callback, void *context)
{
    return list_entries(game_directory, SDL_PATHTYPE_DIRECTORY, callback, context);
}
