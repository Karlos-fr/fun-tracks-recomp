/**
 * @file ft_fs.h
 * @brief Accès aux fichiers du jeu : chemins de 1997, recherche insensible à la casse, dossier ou paquet.
 *
 * Tout fichier lu ou écrit par le jeu passe par cette interface. Les chemins sont ceux du code de
 * 1997 (« LEVELS\JAPAN\JAPAN.COL », « baltazar\data\menu.col », « fun_win.btz ») : relatifs à la
 * racine des données, séparés par « \ » ou « / », sans tenir compte de la casse. Sur un système de
 * fichiers sensible à la casse, le vrai nom de chaque élément du chemin est retrouvé dans son dossier.
 *
 * Remplace la CRT de fichiers de 1997 (fopen, fread, fwrite, fsetpos, open, read, filelength,
 * close, remove, rename) appelée par file_utility (0x00457550-0x004578C2) et par les chargeurs du
 * jeu. Les données viennent aujourd'hui d'un dossier (le dossier courant par défaut) ; un paquet
 * (archive unique, pour Android ou le Web) pourra le remplacer en lecture, voir ft_fs_mount().
 */
#ifndef FT_FS_H
#define FT_FS_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Provenance des données du jeu, choisie par ft_fs_mount(). */
typedef enum FtFsSourceKind {
    /** Dossier du jeu tel qu'installé (fichiers du CD copiés) : lecture et écriture. */
    FT_FS_SOURCE_DIRECTORY = 0,
    /**
     * Paquet : une archive qui contient les données du jeu, lue seule ; les écritures (réglages,
     * fantômes, journal) iront alors dans un dossier d'écriture à part. Pas encore pris en charge.
     */
    FT_FS_SOURCE_PACKAGE = 1
} FtFsSourceKind;

/** Fichier ouvert par ft_fs_open_read() ou ft_fs_open_write(). */
typedef struct FtFsFile FtFsFile;

/**
 * @brief Choisit la provenance des données du jeu.
 * @param kind Dossier ou paquet.
 * @param path Dossier racine, ou fichier du paquet ; NULL ou "" : le dossier courant.
 * @return true si la provenance est prise ; false pour un paquet (pas encore pris en charge) ou un
 *         dossier introuvable : la provenance précédente reste alors en place.
 * @note Sans appel, les données sont lues et écrites dans le dossier courant, comme en 1997.
 */
bool ft_fs_mount(FtFsSourceKind kind, const char *path);

/**
 * @brief Fonction appelée quand le jeu lit un fichier qui n'existe pas (voir
 *        ft_fs_set_missing_file_handler()).
 * @param game_path Chemin du jeu du fichier.
 */
typedef void (*FtFsMissingFileFn)(const char *game_path);

/**
 * @brief Choisit la fonction appelée quand ft_fs_open_read(), ft_fs_get_file_size(),
 *        ft_fs_read_slice() ou ft_fs_load_file() visent un fichier qui n'existe pas. Un fichier
 *        facultatif (réglages, fantômes, packs HD) se teste d'abord avec ft_fs_exists().
 * @param handler La fonction (le jeu nomme le fichier et s'arrête), ou NULL : ces appels rendent
 *        alors seulement leur valeur d'échec.
 */
void ft_fs_set_missing_file_handler(FtFsMissingFileFn handler);

/**
 * @brief Fonction qui donne les autres noms possibles d'un fichier du jeu, selon les éditions (voir
 *        ft_fs_set_alias_handler).
 * @param game_path Chemin du jeu demandé.
 * @param index Rang de la variante, à partir de 0.
 * @return Le chemin de la variante, ou NULL après la dernière.
 */
typedef const char *(*FtFsAliasFn)(const char *game_path, int index);

/**
 * @brief Choisit la fonction des variantes de noms. Un fichier se cherche sous son nom dans le dossier
 *        du jeu, puis dans l'image du CD trouvée dans ce dossier (ft_cd_image), puis sous chacune de ses
 *        variantes, de la même façon. Une écriture va au fichier du dossier qui existe sous le nom ou
 *        sous une variante, sinon au nom demandé.
 * @param handler La fonction, ou NULL : les noms seuls.
 */
void ft_fs_set_alias_handler(FtFsAliasFn handler);

/**
 * @brief Cherche l'image du CD du dossier du jeu, si ce n'est déjà fait (ft_cd_image_open_in) : pour les
 *        modules qui lisent l'image eux-mêmes (pistes audio, ft_music).
 * @return true si une image est ouverte.
 */
bool ft_fs_open_cd_image(void);

/**
 * @brief Ouvre un fichier existant en lecture binaire.
 * @param game_path Chemin du jeu (« \ » ou « / », casse indifférente).
 * @return Le fichier, ou NULL s'il n'existe pas (après l'appel de la fonction des fichiers
 *         manquants) ou ne s'ouvre pas.
 */
FtFsFile *ft_fs_open_read(const char *game_path);

/**
 * @brief Crée un fichier (ou le vide s'il existe) et l'ouvre en écriture binaire.
 * @param game_path Chemin du jeu ; un fichier existant de casse différente est réutilisé, sinon le
 *        nom est créé tel qu'écrit dans son dossier (dossiers du chemin retrouvés sans la casse).
 * @return Le fichier, ou NULL si le dossier n'existe pas ou n'est pas accessible en écriture.
 */
FtFsFile *ft_fs_open_write(const char *game_path);

/**
 * @brief Taille d'un fichier ouvert, sans changer la position de lecture.
 * @param file Fichier ouvert, ou NULL.
 * @return Taille en octets ; -1 pour NULL ou en cas d'erreur.
 */
long ft_fs_get_size(FtFsFile *file);

/**
 * @brief Place la position de lecture ou d'écriture.
 * @param file Fichier ouvert, ou NULL.
 * @param offset Décalage en octets depuis le début du fichier.
 * @return true si la position est prise.
 */
bool ft_fs_seek(FtFsFile *file, long offset);

/**
 * @brief Avance (ou recule) la position de lecture ou d'écriture.
 * @param file Fichier ouvert, ou NULL.
 * @param offset Décalage en octets depuis la position courante.
 * @return true si la position est prise.
 */
bool ft_fs_skip(FtFsFile *file, long offset);

/**
 * @brief Lit des octets à la position courante.
 * @param file Fichier ouvert, ou NULL.
 * @param destination Mémoire qui reçoit les octets.
 * @param byte_count Nombre d'octets voulus.
 * @return Nombre d'octets lus, plus petit à la fin du fichier ; 0 pour NULL.
 */
size_t ft_fs_read(FtFsFile *file, void *destination, size_t byte_count);

/**
 * @brief Écrit des octets à la position courante.
 * @param file Fichier ouvert en écriture, ou NULL.
 * @param source Octets à écrire.
 * @param byte_count Nombre d'octets.
 * @return Nombre d'octets écrits ; 0 pour NULL.
 */
size_t ft_fs_write(FtFsFile *file, const void *source, size_t byte_count);

/**
 * @brief Écrit un texte formaté comme printf (journal, listes de mise au point).
 * @param file Fichier ouvert en écriture, ou NULL.
 * @param format Format de printf ; le texte produit est tronqué à 1 023 octets.
 * @return Nombre d'octets écrits ; 0 pour NULL.
 * @note Les fins de ligne restent « \n » : les fichiers texte de 1997 (ouverts en « w ») en
 *       avaient « \r\n » sous Windows ; seuls des fichiers de mise au point sont concernés.
 */
size_t ft_fs_print(FtFsFile *file, const char *format, ...);

/**
 * @brief Envoie au disque ce qui attend dans les tampons du fichier.
 * @param file Fichier ouvert, ou NULL.
 * @return true si rien n'est resté en attente.
 */
bool ft_fs_flush(FtFsFile *file);

/**
 * @brief Ferme un fichier.
 * @param file Fichier ouvert, ou NULL (sans effet).
 * @return true si la fermeture a réussi (pour un fichier écrit : toutes les données sont parties).
 */
bool ft_fs_close(FtFsFile *file);

/**
 * @brief Dit si un fichier existe.
 * @param game_path Chemin du jeu.
 * @return true pour un fichier existant (un dossier ne compte pas).
 */
bool ft_fs_exists(const char *game_path);

/**
 * @brief Chemin réel d'un fichier du jeu, pour une bibliothèque qui ouvre elle-même ses fichiers
 *        (stb_vorbis).
 * @param game_path Chemin du jeu.
 * @param real_path Reçoit le chemin sur le disque (racine des données comprise, casse retrouvée).
 * @param capacity Taille de real_path.
 * @return true si le fichier existe.
 */
bool ft_fs_get_real_path(const char *game_path, char *real_path, size_t capacity);

/**
 * @brief Taille d'un fichier désigné par son chemin.
 * @param game_path Chemin du jeu.
 * @return Taille en octets, ou -1 si le fichier n'existe pas.
 */
long ft_fs_get_file_size(const char *game_path);

/**
 * @brief Lit une tranche d'un fichier.
 * @param game_path Chemin du jeu.
 * @param offset Début de la tranche, en octets depuis le début du fichier.
 * @param destination Mémoire qui reçoit la tranche.
 * @param byte_count Taille de la tranche.
 * @return Nombre d'octets lus (moins que byte_count si le fichier est plus court), ou -1 si le
 *         fichier ne s'ouvre pas.
 */
long ft_fs_read_slice(const char *game_path, long offset, void *destination, size_t byte_count);

/**
 * @brief Lit un fichier entier dans une mémoire allouée.
 * @param game_path Chemin du jeu.
 * @param size_out Reçoit la taille en octets ; peut être NULL.
 * @return Le contenu, à libérer par ft_fs_free_file_contents(), ou NULL si le fichier n'existe pas,
 *         est vide ou ne se lit pas en entier.
 */
void *ft_fs_load_file(const char *game_path, size_t *size_out);

/**
 * @brief Libère un contenu rendu par ft_fs_load_file().
 * @param contents Contenu, ou NULL (sans effet).
 */
void ft_fs_free_file_contents(void *contents);

/**
 * @brief Écrit un fichier entier (créé, ou vidé puis réécrit).
 * @param game_path Chemin du jeu.
 * @param source Contenu.
 * @param byte_count Taille du contenu.
 * @return Nombre d'octets écrits, ou -1 si le fichier ne s'ouvre pas en écriture.
 */
long ft_fs_write_file(const char *game_path, const void *source, size_t byte_count);

/**
 * @brief Remplace un fichier entier sans risquer l'ancien : le contenu est d'abord écrit en entier dans
 *        un fichier voisin (nom suivi de « .new »), qui prend ensuite la place de l'ancien d'un seul coup.
 *        Si l'écriture échoue, l'ancien fichier reste intact.
 * @param game_path Chemin du jeu.
 * @param source Contenu.
 * @param byte_count Taille du contenu.
 * @return true si le fichier a été remplacé.
 */
bool ft_fs_replace_file(const char *game_path, const void *source, size_t byte_count);

/**
 * @brief Supprime un fichier (fantômes de course).
 * @param game_path Chemin du jeu.
 * @return true si le fichier a été supprimé ; false s'il n'existait pas, comme remove() en 1997.
 */
bool ft_fs_delete(const char *game_path);

/**
 * Reçoit un fichier pendant ft_fs_list_directory().
 * @param file_name Nom du fichier dans son dossier, tel qu'écrit sur le disque.
 * @param context Contexte passé à ft_fs_list_directory().
 * @return true pour continuer la liste.
 */
typedef bool (*FtFsListFn)(const char *file_name, void *context);

/**
 * @brief Liste les fichiers d'un dossier (banques de sons, rangées par fichier numéroté).
 * @param game_directory Chemin du jeu du dossier.
 * @param callback Appelée une fois par fichier ; les sous-dossiers ne sont pas listés.
 * @param context Passé tel quel à callback.
 * @return false si le dossier ne se lit pas.
 * @note Ordre des noms comparés en majuscules, celui de _findfirst sur NTFS en 1997, le même sur
 *       toutes les plateformes. Les fichiers cachés ou système ne sont plus écartés.
 */
bool ft_fs_list_directory(const char *game_directory, FtFsListFn callback, void *context);

/**
 * @brief Liste les sous-dossiers d'un dossier (dossiers de sons d'une banque).
 * @param game_directory Chemin du jeu du dossier.
 * @param callback Appelée une fois par sous-dossier, dans le même ordre que ft_fs_list_directory().
 * @param context Passé tel quel à callback.
 * @return false si le dossier ne se lit pas.
 */
bool ft_fs_list_subdirectories(const char *game_directory, FtFsListFn callback, void *context);

#ifdef __cplusplus
}
#endif

#endif /* FT_FS_H */
