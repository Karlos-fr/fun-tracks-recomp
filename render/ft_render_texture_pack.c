/**
 * @file ft_render_texture_pack.c
 * @brief Packs de textures : liste des packs, images de chaque pack, lien des pages avec leur fichier et
 *        lecture des images (voir ft_render_texture_pack.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/TEXTURE_PACKS_PLAN.md).
 */
#include "render/ft_render_texture_pack.h"

#include "platform/ft_fs.h"
#include "platform/ft_settings.h"
#include "render/ft_render.h"

#include <SDL3/SDL.h>
#include <stb_image.h>

/** Octets d'une page de texture du jeu. */
#define PAGE_BYTES 65536u
/** Dossier des packs, dans les données du jeu. */
#define PACKS_DIRECTORY "packs"
/** Réglage de fun_tracks_recomp.ini qui garde le pack choisi. */
#define SETTING_NAME "texture_pack"
/** Valeur du réglage sans pack. */
#define NO_PACK "none"
/** Packs listés, au plus, et longueur de leur nom. */
#define MAX_PACKS 64
#define MAX_NAME 64
/** Longueur d'un chemin (clé ou chemin du jeu d'une image). */
#define MAX_PATH 256
/** Sous-dossiers parcourus, au plus, dans un dossier d'un pack. */
#define MAX_SUBDIRECTORIES 64
/** Fichiers lus notés, au plus (ft_render_texture_pack_note_file). */
#define MAX_FILES 64
/** Images de l'interface annoncées, au plus, et copies notées dans les pages du registre. */
#define MAX_NOTED_IMAGES 512
#define MAX_COPIES 4096
/** Octets de l'en-tête d'un fichier .pic, avant ses pixels. */
#define PICTURE_HEADER_BYTES 846

/** Une image d'un pack. */
typedef struct PackImage {
    char key[MAX_PATH];  /**< Chemin dans le pack, en minuscules, séparé par « / », sans .png ni .bmp. */
    char path[MAX_PATH]; /**< Chemin du jeu du fichier de l'image. */
    int size;            /**< Côté de l'image en pixels (pages : image carrée). */
    int kind;            /**< Un FtTexturePackKind. */
} PackImage;

/** Un fichier lu par le jeu : sa zone en mémoire et l'empreinte de chaque page à la lecture. */
typedef struct LoadedFile {
    char key[MAX_PATH];  /**< Chemin du fichier, en minuscules, séparé par « / ». */
    const uint8_t *data; /**< Premier octet lu (NULL : place libre). */
    size_t size;         /**< Octets lus. */
    uint32_t *hashes;    /**< Empreinte de chaque page à la lecture (SDL_malloc). */
} LoadedFile;

static char s_names[MAX_PACKS][MAX_NAME];
static int s_pack_count = -1;
/** Pack en service : -2 pas encore lu dans les réglages, -1 aucun. */
static int s_selected = -2;
static unsigned s_serial;
/** Images du pack en service, triées par clé. */
static PackImage *s_images;
static int s_image_count;
static int s_image_capacity;
static int s_page_sizes[FT_TEXTURE_PACK_KIND_COUNT];
static LoadedFile s_files[MAX_FILES];

/** Une image de l'interface annoncée par le chargeur. */
typedef struct NotedImage {
    char key[MAX_PATH];    /**< Chemin dans un pack, en minuscules, sans .png. */
    const uint8_t *pixels; /**< Premier pixel (NULL : place libre). */
    int pitch;             /**< Octets d'une ligne. */
    int width;             /**< Taille. */
    int height;
    uint32_t hash;         /**< Empreinte de ses pixels à l'annonce. */
} NotedImage;

/** Une copie d'un rectangle d'une image annoncée dans une page du registre. */
typedef struct NotedCopy {
    const uint8_t *destination; /**< Place dans la page (NULL : place libre). */
    int width;                  /**< Taille du rectangle. */
    int height;
    int image_x;                /**< Place du rectangle dans l'image d'origine. */
    int image_y;
    int image_width;            /**< Taille de l'image d'origine. */
    int image_height;
    char key[MAX_PATH];         /**< Chemin de l'image d'origine dans un pack. */
} NotedCopy;

static NotedImage s_noted_images[MAX_NOTED_IMAGES];
static NotedCopy *s_copies;

/** @brief Empreinte d'une page de texture (voir ft_render_texture_pack.h). */
uint32_t ft_render_texture_pack_hash(const uint8_t *page, size_t available)
{
    uint32_t hash = 2166136261u;
    size_t index;

    if (available > PAGE_BYTES) {
        available = PAGE_BYTES;
    }
    for (index = 0; index < PAGE_BYTES; index += 4) {
        uint32_t word = 0;

        if (index + 4 <= available) {
            SDL_memcpy(&word, page + index, sizeof(word));
        } else if (index < available) {
            SDL_memcpy(&word, page + index, available - index);
        }
        hash = (hash ^ word) * 16777619u;
    }
    return hash;
}

/**
 * @brief Clé d'un chemin : en minuscules, « / » pour séparer les dossiers.
 * @param path Chemin (« \ » ou « / »).
 * @param key Reçoit la clé (MAX_PATH octets).
 */
static void make_key(const char *path, char *key)
{
    size_t index;

    for (index = 0; path[index] != '\0' && index + 1 < MAX_PATH; ++index) {
        char character = path[index] == '\\' ? '/' : path[index];

        key[index] = (char)SDL_tolower((unsigned char)character);
    }
    key[index] = '\0';
}

/**
 * @brief Garde le nom d'un sous-dossier de packs\.
 * @param name Nom du dossier.
 * @param context Inutilisé.
 * @return true pour continuer.
 */
static bool note_pack(const char *name, void *context)
{
    (void)context;
    if (s_pack_count < MAX_PACKS && name[0] != '.' && SDL_strlen(name) < MAX_NAME) {
        SDL_strlcpy(s_names[s_pack_count++], name, MAX_NAME);
    }
    return true;
}

/**
 * @brief Compare deux noms de pack sans tenir compte des majuscules (tri de la liste).
 * @param left Premier nom.
 * @param right Second nom.
 * @return Négatif, nul ou positif comme SDL_strcasecmp.
 */
static int SDLCALL compare_names(const void *left, const void *right)
{
    return SDL_strcasecmp((const char *)left, (const char *)right);
}

/** @brief Nombre de packs (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_count(void)
{
    if (s_pack_count < 0) {
        s_pack_count = 0;
        ft_fs_list_subdirectories(PACKS_DIRECTORY, note_pack, NULL);
        SDL_qsort(s_names, (size_t)s_pack_count, sizeof(s_names[0]), compare_names);
    }
    return s_pack_count;
}

/** @brief Nom d'un pack (voir ft_render_texture_pack.h). */
const char *ft_render_texture_pack_name(int index)
{
    return index >= 0 && index < ft_render_texture_pack_count() ? s_names[index] : "";
}

/**
 * @brief Taille d'une image PNG ou BMP d'après son en-tête : à une place fixe dans les deux formats
 *        (stb_image lit un PNG jusqu'à ses pixels pour la donner, après des métadonnées parfois longues).
 * @param header Premiers octets du fichier.
 * @param length Octets lus.
 * @param width Reçoit la largeur.
 * @param height Reçoit la hauteur (positive).
 * @return Non nul si l'en-tête est celui d'un PNG ou d'un BMP.
 */
static int read_image_size(const unsigned char *header, long length, int *width, int *height)
{
    static const unsigned char k_png_signature[8] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n' };
    Uint32 words[2];

    if (length >= 24 && SDL_memcmp(header, k_png_signature, sizeof(k_png_signature)) == 0 &&
        SDL_memcmp(header + 12, "IHDR", 4) == 0) {
        SDL_memcpy(words, header + 16, sizeof(words));
        *width = (int)SDL_Swap32BE(words[0]);
        *height = (int)SDL_Swap32BE(words[1]);
        return 1;
    }
    if (length >= 26 && header[0] == 'B' && header[1] == 'M') {
        Sint32 bmp_height;

        SDL_memcpy(words, header + 18, sizeof(words));
        bmp_height = (Sint32)SDL_Swap32LE(words[1]);
        *width = (int)SDL_Swap32LE(words[0]);
        *height = bmp_height < 0 ? -(int)bmp_height : (int)bmp_height;
        return 1;
    }
    return 0;
}

/** Dossier d'un pack en cours de lecture. */
typedef struct Listing {
    char directory[MAX_PATH]; /**< Chemin du jeu du dossier. */
    char relative[MAX_PATH];  /**< Chemin du dossier dans le pack (vide à sa racine). */
    char subdirectories[MAX_SUBDIRECTORIES][MAX_NAME]; /**< Ses sous-dossiers. */
    int subdirectory_count;   /**< Leur nombre. */
} Listing;

/**
 * @brief Note une image d'un dossier de pack (seul son en-tête est lu) ; une page de textures doit être
 *        carrée.
 * @param name Nom du fichier.
 * @param context Le dossier (Listing).
 * @return true pour continuer.
 */
static bool note_image(const char *name, void *context)
{
    const Listing *listing = (const Listing *)context;
    size_t length = SDL_strlen(name);
    unsigned char header[32];
    char relative[MAX_PATH];
    PackImage *image;
    int width = 0;
    int height = 0;

    if (length <= 4 || (SDL_strcasecmp(name + length - 4, ".png") != 0 && SDL_strcasecmp(name + length - 4, ".bmp") != 0)) {
        return true;
    }
    if (s_image_count == s_image_capacity) {
        int capacity = s_image_capacity > 0 ? 2 * s_image_capacity : 64;
        PackImage *grown = (PackImage *)SDL_realloc(s_images, (size_t)capacity * sizeof(PackImage));

        if (grown == NULL) {
            return false;
        }
        s_images = grown;
        s_image_capacity = capacity;
    }
    image = &s_images[s_image_count];
    SDL_snprintf(image->path, sizeof(image->path), "%s\\%s", listing->directory, name);
    if (!read_image_size(header, ft_fs_read_slice(image->path, 0, header, sizeof(header)), &width, &height)) {
        SDL_Log("pack de textures : %s illisible", image->path);
        return true;
    }
    SDL_snprintf(relative, sizeof(relative), "%s%.*s", listing->relative, (int)(length - 4), name);
    make_key(relative, image->key);
    image->kind = SDL_strstr(image->key, ".tex/") != NULL ? FT_TEXTURE_PACK_TEXTURES : FT_TEXTURE_PACK_INTERFACE;
    if (image->kind == FT_TEXTURE_PACK_TEXTURES && (width != height || width <= 0)) {
        SDL_Log("pack de textures : %s ignorée (%d × %d, une page est carrée)", image->path, width, height);
        return true;
    }
    image->size = width;
    s_page_sizes[image->kind] = SDL_max(s_page_sizes[image->kind], SDL_min(width, FT_TEXTURE_PACK_MAX_SIZE));
    ++s_image_count;
    return true;
}

/**
 * @brief Garde le nom d'un sous-dossier d'un dossier de pack, à parcourir ensuite.
 * @param name Nom du sous-dossier.
 * @param context Le dossier (Listing).
 * @return true pour continuer.
 */
static bool note_subdirectory(const char *name, void *context)
{
    Listing *listing = (Listing *)context;

    if (listing->subdirectory_count < MAX_SUBDIRECTORIES && name[0] != '.' && SDL_strlen(name) < MAX_NAME) {
        SDL_strlcpy(listing->subdirectories[listing->subdirectory_count++], name, MAX_NAME);
    }
    return true;
}

/**
 * @brief Note les images d'un dossier de pack et de ses sous-dossiers.
 * @param directory Chemin du jeu du dossier.
 * @param relative Chemin du dossier dans le pack, terminé par « / » (vide à sa racine).
 */
static void list_tree(const char *directory, const char *relative)
{
    Listing *listing = (Listing *)SDL_calloc(1, sizeof(Listing));
    int index;

    if (listing == NULL) {
        return;
    }
    SDL_strlcpy(listing->directory, directory, sizeof(listing->directory));
    SDL_strlcpy(listing->relative, relative, sizeof(listing->relative));
    ft_fs_list_directory(directory, note_image, listing);
    ft_fs_list_subdirectories(directory, note_subdirectory, listing);
    for (index = 0; index < listing->subdirectory_count; ++index) {
        char child_directory[MAX_PATH];
        char child_relative[MAX_PATH];

        SDL_snprintf(child_directory, sizeof(child_directory), "%s\\%s", directory, listing->subdirectories[index]);
        SDL_snprintf(child_relative, sizeof(child_relative), "%s%s/", relative, listing->subdirectories[index]);
        list_tree(child_directory, child_relative);
    }
    SDL_free(listing);
}

/**
 * @brief Compare deux images par clé (tri, puis recherche par dichotomie).
 * @param left Première image.
 * @param right Seconde image.
 * @return Négatif, nul ou positif.
 */
static int SDLCALL compare_images(const void *left, const void *right)
{
    return SDL_strcmp(((const PackImage *)left)->key, ((const PackImage *)right)->key);
}

/** @brief Relit les images du pack en service (aucune sans pack). */
static void list_images(void)
{
    s_image_count = 0;
    SDL_zeroa(s_page_sizes);
    if (s_selected < 0) {
        return;
    }
    {
        char directory[MAX_PATH];

        SDL_snprintf(directory, sizeof(directory), "%s\\%s", PACKS_DIRECTORY, s_names[s_selected]);
        list_tree(directory, "");
    }
    SDL_qsort(s_images, (size_t)s_image_count, sizeof(PackImage), compare_images);
    SDL_Log("pack de textures : %s, %d images (pages de textures jusqu'à %d pixels)", s_names[s_selected],
            s_image_count, s_page_sizes[FT_TEXTURE_PACK_TEXTURES]);
}

/** @brief Rang d'un pack d'après son nom (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_find(const char *name)
{
    int index;

    for (index = 0; index < ft_render_texture_pack_count(); ++index) {
        if (SDL_strcasecmp(s_names[index], name) == 0) {
            return index;
        }
    }
    return -1;
}

/** @brief Pack en service (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_selected(void)
{
    if (s_selected == -2) {
        /* Sous le harnais, les réglages sont détachés du fichier : aucun pack, sauf commande « option ». */
        s_selected = ft_render_texture_pack_find(ft_settings_get(SETTING_NAME, NO_PACK));
        list_images();
    }
    return s_selected;
}

/** @brief Change de pack (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_select(int index)
{
    if (index < -1 || index >= ft_render_texture_pack_count() || index == ft_render_texture_pack_selected()) {
        return;
    }
    s_selected = index;
    ft_settings_set(SETTING_NAME, index >= 0 ? s_names[index] : NO_PACK);
    ft_render_texture_pack_release_images();
    list_images();
    ++s_serial;
}

/** @brief Numéro du choix (voir ft_render_texture_pack.h). */
unsigned ft_render_texture_pack_serial(void)
{
    ft_render_texture_pack_selected();
    return s_serial;
}

/** @brief Côté des pages d'une sorte (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_page_size(int kind)
{
    ft_render_texture_pack_selected();
    return kind >= 0 && kind < FT_TEXTURE_PACK_KIND_COUNT ? s_page_sizes[kind] : 0;
}

/** @brief Note qu'une zone de mémoire vient d'un fichier du jeu (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_note_file(const char *game_path, const void *data, size_t size)
{
    const uint8_t *bytes = (const uint8_t *)data;
    size_t page_count = (size + PAGE_BYTES - 1u) / PAGE_BYTES;
    LoadedFile *slot = NULL;
    size_t page;
    int index;

    if (bytes == NULL || size == 0) {
        return;
    }
    /* La mémoire d'un fichier oublié peut servir à un autre : les zones recouvertes sont oubliées. */
    for (index = 0; index < MAX_FILES; ++index) {
        LoadedFile *file = &s_files[index];

        if (file->data != NULL && file->data < bytes + size && bytes < file->data + file->size) {
            SDL_free(file->hashes);
            SDL_zerop(file);
        }
        if (file->data == NULL && slot == NULL) {
            slot = file;
        }
    }
    if (slot == NULL) {
        slot = &s_files[0];
        SDL_free(slot->hashes);
    }
    slot->hashes = (uint32_t *)SDL_malloc(page_count * sizeof(uint32_t));
    if (slot->hashes == NULL) {
        SDL_zerop(slot);
        return;
    }
    make_key(game_path, slot->key);
    slot->data = bytes;
    slot->size = size;
    for (page = 0; page < page_count; ++page) {
        slot->hashes[page] = ft_render_texture_pack_hash(bytes + page * PAGE_BYTES, size - page * PAGE_BYTES);
    }
}

/**
 * @brief Empreinte des pixels d'un rectangle (FNV-1a sur ses octets, ligne après ligne).
 * @param pixels Premier pixel.
 * @param pitch Octets d'une ligne.
 * @param width Largeur.
 * @param height Hauteur.
 * @return L'empreinte.
 */
static uint32_t hash_rect(const uint8_t *pixels, int pitch, int width, int height)
{
    uint32_t hash = 2166136261u;
    int row;
    int column;

    for (row = 0; row < height; ++row) {
        const uint8_t *line = pixels + (size_t)row * (size_t)pitch;

        for (column = 0; column < width; ++column) {
            hash = (hash ^ line[column]) * 16777619u;
        }
    }
    return hash;
}

/** @brief Annonce une image lue en mémoire (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_note_image(const char *pack_path, const void *pixels, int pitch, int width, int height)
{
    NotedImage *slot = NULL;
    int index;

    if (pixels == NULL || width <= 0 || height <= 0 || pitch < width) {
        return;
    }
    for (index = 0; index < MAX_NOTED_IMAGES; ++index) {
        if (s_noted_images[index].pixels == pixels || (slot == NULL && s_noted_images[index].pixels == NULL)) {
            slot = &s_noted_images[index];
            if (s_noted_images[index].pixels == pixels) {
                break;
            }
        }
    }
    if (slot == NULL) {
        return;
    }
    make_key(pack_path, slot->key);
    slot->pixels = (const uint8_t *)pixels;
    slot->pitch = pitch;
    slot->width = width;
    slot->height = height;
    slot->hash = hash_rect(slot->pixels, pitch, width, height);
}

/** @brief Annonce une planche d'un fichier .pic (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_note_picture(const char *game_path, const void *pixels)
{
    uint8_t header[10];

    if (ft_fs_read_slice(game_path, 0, header, sizeof(header)) == (long)sizeof(header)) {
        int width = header[6] | (header[7] << 8);
        int height = header[8] | (header[9] << 8);

        ft_render_texture_pack_note_image(game_path, pixels, width, width, height);
    }
}

/** @brief Oublie une image annoncée (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_forget_image(const void *pixels)
{
    int index;

    for (index = 0; index < MAX_NOTED_IMAGES; ++index) {
        if (s_noted_images[index].pixels == pixels) {
            SDL_zero(s_noted_images[index]);
        }
    }
}

/** @brief Note une copie dans une page du registre (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_note_copy(const uint8_t *source, int source_pitch, int width, int height,
                                      const uint8_t *destination)
{
    int index;

    ft_render_texture_pack_forget_copy(destination);
    for (index = 0; index < MAX_NOTED_IMAGES; ++index) {
        const NotedImage *image = &s_noted_images[index];
        NotedCopy *copy;
        size_t offset;
        int slot;

        if (image->pixels == NULL || source < image->pixels || source_pitch != image->pitch) {
            continue;
        }
        offset = (size_t)(source - image->pixels);
        if ((int)(offset % (size_t)image->pitch) + width > image->width ||
            (int)(offset / (size_t)image->pitch) + height > image->height) {
            continue;
        }
        /* La mémoire d'une image annoncée peut servir ensuite à autre chose : son contenu fait foi. */
        if (hash_rect(image->pixels, image->pitch, image->width, image->height) != image->hash) {
            continue;
        }
        if (s_copies == NULL) {
            s_copies = (NotedCopy *)SDL_calloc(MAX_COPIES, sizeof(NotedCopy));
            if (s_copies == NULL) {
                return;
            }
        }
        for (slot = 0; slot < MAX_COPIES && s_copies[slot].destination != NULL; ++slot) {
        }
        if (slot == MAX_COPIES) {
            return;
        }
        copy = &s_copies[slot];
        copy->destination = destination;
        copy->width = width;
        copy->height = height;
        copy->image_x = (int)(offset % (size_t)image->pitch);
        copy->image_y = (int)(offset / (size_t)image->pitch);
        copy->image_width = image->width;
        copy->image_height = image->height;
        SDL_strlcpy(copy->key, image->key, sizeof(copy->key));
        return;
    }
}

/** @brief Oublie la copie notée à une place d'une page (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_forget_copy(const uint8_t *destination)
{
    int index;

    for (index = 0; s_copies != NULL && index < MAX_COPIES; ++index) {
        if (s_copies[index].destination == destination) {
            SDL_zero(s_copies[index]);
        }
    }
}

/**
 * @brief Rang de l'image du pack en service qui a une clé.
 * @param key Clé (chemin dans un pack, en minuscules, sans .png).
 * @return Son rang, ou -1.
 */
static int find_image(const char *key)
{
    PackImage wanted;
    const PackImage *image;

    if (ft_render_texture_pack_selected() < 0 || s_image_count == 0) {
        return -1;
    }
    SDL_strlcpy(wanted.key, key, sizeof(wanted.key));
    image = (const PackImage *)SDL_bsearch(&wanted, s_images, (size_t)s_image_count, sizeof(PackImage),
                                           compare_images);
    return image != NULL ? (int)(image - s_images) : -1;
}

/** @brief Rang de l'image du pack qui a un chemin (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_image(const char *pack_path)
{
    char key[MAX_PATH];

    make_key(pack_path, key);
    return find_image(key);
}

/** @brief Image du pack d'un pixel d'une page du registre (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_region(const uint8_t *page, int column, int row, FtTexturePackRegion *region)
{
    int index;

    if (s_copies == NULL || ft_render_texture_pack_selected() < 0 || s_image_count == 0) {
        return 0;
    }
    for (index = 0; index < MAX_COPIES; ++index) {
        const NotedCopy *copy = &s_copies[index];
        int copy_column;
        int copy_row;

        if (copy->destination == NULL || copy->destination < page || copy->destination >= page + PAGE_BYTES) {
            continue;
        }
        copy_column = (int)((copy->destination - page) % 256);
        copy_row = (int)((copy->destination - page) / 256);
        if (column < copy_column || column >= copy_column + copy->width || row < copy_row ||
            row >= copy_row + copy->height) {
            continue;
        }
        region->column = copy_column;
        region->row = copy_row;
        region->width = copy->width;
        region->height = copy->height;
        /* L'image du bloc d'abord (les blocs d'une planche se chevauchent), sinon celle de la planche. */
        {
            char block_key[MAX_PATH];

            SDL_snprintf(block_key, sizeof(block_key), "%s/%d_%d_%d_%d", copy->key, copy->image_x, copy->image_y,
                         copy->width, copy->height);
            region->image = find_image(block_key);
        }
        if (region->image >= 0) {
            region->image_x = 0;
            region->image_y = 0;
            region->image_width = copy->width;
            region->image_height = copy->height;
            return 1;
        }
        region->image = find_image(copy->key);
        region->image_x = copy->image_x;
        region->image_y = copy->image_y;
        region->image_width = copy->image_width;
        region->image_height = copy->image_height;
        return region->image >= 0;
    }
    return 0;
}

/** @brief Image du pack pour une page en mémoire (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_page_image(const uint8_t *page)
{
    int index;

    if (ft_render_texture_pack_selected() < 0 || s_image_count == 0) {
        return -1;
    }
    for (index = 0; index < MAX_FILES; ++index) {
        const LoadedFile *file = &s_files[index];
        size_t offset;
        size_t number;
        PackImage key;
        const PackImage *image;

        if (file->data == NULL || page < file->data || page >= file->data + file->size) {
            continue;
        }
        offset = (size_t)(page - file->data);
        number = offset / PAGE_BYTES;
        if (offset % PAGE_BYTES != 0) {
            return -1;
        }
        SDL_snprintf(key.key, sizeof(key.key), "%s/%02u", file->key, (unsigned)number);
        image = (const PackImage *)SDL_bsearch(&key, s_images, (size_t)s_image_count, sizeof(PackImage),
                                               compare_images);
        /* Une page réécrite depuis la lecture (eau animée, décor 3dfx) garde son image d'origine. */
        if (image == NULL || ft_render_texture_pack_hash(page, file->size - offset) != file->hashes[number]) {
            return -1;
        }
        return (int)(image - s_images);
    }
    return -1;
}

/** Images décodées gardées, au plus, et leur taille totale la plus grande. */
#define MAX_KEPT_IMAGES 128
#define MAX_KEPT_BYTES (128u * 1024u * 1024u)

/** Une image décodée gardée. */
typedef struct KeptImage {
    int image;          /**< Rang de l'image dans le pack. */
    int size;           /**< Octets de ses pixels (0 : place libre). */
    int width;          /**< Taille de l'image. */
    int height;
    int has_alpha;      /**< Non nul si un pixel n'est pas opaque. */
    uint8_t *pixels;    /**< Pixels RGBA (stb_image). */
    uint64_t last_use;  /**< Rang du dernier service. */
} KeptImage;

static KeptImage s_kept[MAX_KEPT_IMAGES];
static size_t s_kept_bytes;
static uint64_t s_use_clock;

/**
 * @brief Garde une image décodée ; les moins récemment servies partent pour rester sous la borne.
 * @param image Rang de l'image dans le pack.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @param has_alpha Non nul si un pixel n'est pas opaque.
 * @param pixels Pixels, confiés au pack.
 * @return Non nul si l'image est gardée ; sinon elle est libérée (plus grande que la borne).
 */
static int keep_image(int image, int width, int height, int has_alpha, uint8_t *pixels)
{
    size_t bytes = (size_t)width * (size_t)height * 4u;
    int free_slot;
    int index;

    for (;;) {
        int oldest = -1;

        free_slot = -1;
        for (index = 0; index < MAX_KEPT_IMAGES; ++index) {
            if (s_kept[index].size == 0) {
                free_slot = free_slot < 0 ? index : free_slot;
            } else if (oldest < 0 || s_kept[index].last_use < s_kept[oldest].last_use) {
                oldest = index;
            }
        }
        if (free_slot >= 0 && s_kept_bytes + bytes <= MAX_KEPT_BYTES) {
            break;
        }
        if (oldest < 0) {
            stbi_image_free(pixels);
            return 0;
        }
        s_kept_bytes -= (size_t)s_kept[oldest].size;
        stbi_image_free(s_kept[oldest].pixels);
        SDL_zero(s_kept[oldest]);
    }
    s_kept[free_slot].image = image;
    s_kept[free_slot].size = (int)bytes;
    s_kept[free_slot].width = width;
    s_kept[free_slot].height = height;
    s_kept[free_slot].has_alpha = has_alpha;
    s_kept[free_slot].pixels = pixels;
    s_kept[free_slot].last_use = ++s_use_clock;
    s_kept_bytes += bytes;
    return 1;
}

/** @brief Oublie les images décodées gardées (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_release_images(void)
{
    int index;

    for (index = 0; index < MAX_KEPT_IMAGES; ++index) {
        stbi_image_free(s_kept[index].pixels);
        SDL_zero(s_kept[index]);
    }
    s_kept_bytes = 0;
}

/** @brief Lit une image du pack (voir ft_render_texture_pack.h). */
const uint8_t *ft_render_texture_pack_load(int image, int *width, int *height, int *has_alpha)
{
    uint64_t start = ft_render_count_start();
    size_t file_size = 0;
    void *file;
    int image_width = 0;
    int image_height = 0;
    int channels;
    uint8_t *pixels;
    size_t index;
    int is_transparent = 0;
    int kept;

    if (image < 0 || image >= s_image_count) {
        return NULL;
    }
    for (kept = 0; kept < MAX_KEPT_IMAGES; ++kept) {
        if (s_kept[kept].size != 0 && s_kept[kept].image == image) {
            s_kept[kept].last_use = ++s_use_clock;
            *width = s_kept[kept].width;
            *height = s_kept[kept].height;
            *has_alpha = s_kept[kept].has_alpha;
            return s_kept[kept].pixels;
        }
    }
    file = ft_fs_load_file(s_images[image].path, &file_size);
    pixels = file != NULL ? stbi_load_from_memory((const stbi_uc *)file, (int)file_size, &image_width, &image_height,
                                                  &channels, 4)
                          : NULL;
    ft_fs_free_file_contents(file);
    if (pixels == NULL || (s_images[image].kind == FT_TEXTURE_PACK_TEXTURES && image_width != image_height)) {
        SDL_Log("pack de textures : %s illisible", s_images[image].path);
        stbi_image_free(pixels);
        return NULL;
    }
    for (index = 3; index < (size_t)image_width * (size_t)image_height * 4u && !is_transparent; index += 4) {
        is_transparent = pixels[index] != 255;
    }
    ft_render_count(FT_RENDER_COUNTER_HD_LOADS, 1.0);
    ft_render_count_since(FT_RENDER_COUNTER_HD_MS, start);
    if (!keep_image(image, image_width, image_height, is_transparent, pixels)) {
        return NULL;
    }
    *width = image_width;
    *height = image_height;
    *has_alpha = is_transparent;
    return pixels;
}
