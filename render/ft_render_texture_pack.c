/**
 * @file ft_render_texture_pack.c
 * @brief Packs de textures : liste des packs, images de chaque pack et leur lecture (voir
 *        ft_render_texture_pack.h).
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

/** Une image d'un pack : la page qu'elle remplace et sa taille. */
typedef struct PackImage {
    uint32_t hash;   /**< Empreinte de la page d'origine (nom du fichier). */
    int size;        /**< Côté de l'image en pixels. */
    int is_bmp;      /**< Non nul pour un fichier .bmp, sinon .png. */
} PackImage;

/** Images du pack en service, d'une sorte, triées par empreinte. */
typedef struct PackImages {
    PackImage *images; /**< Les images (SDL_malloc). */
    int count;         /**< Leur nombre. */
    int page_size;     /**< Côté des pages de cette sorte (ft_render_texture_pack_page_size). */
} PackImages;

/** Dossier de chaque sorte de page, dans un pack. */
static const char *const k_kind_directories[FT_TEXTURE_PACK_KIND_COUNT] = { "textures", "interface" };

static char s_names[MAX_PACKS][MAX_NAME];
static int s_pack_count = -1;
/** Pack en service : -2 pas encore lu dans les réglages, -1 aucun. */
static int s_selected = -2;
static unsigned s_serial;
static PackImages s_images[FT_TEXTURE_PACK_KIND_COUNT];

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

/** Contexte de la liste des images d'un dossier de pack. */
typedef struct ImageListing {
    const char *directory; /**< Chemin du jeu du dossier. */
    PackImages *images;    /**< Images notées. */
    int capacity;          /**< Places de images->images. */
} ImageListing;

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

/**
 * @brief Note une image d'un dossier de pack : nom en empreinte, image carrée (seul son en-tête est lu).
 * @param name Nom du fichier.
 * @param context Le contexte (ImageListing).
 * @return true pour continuer.
 */
static bool note_image(const char *name, void *context)
{
    ImageListing *listing = (ImageListing *)context;
    PackImages *images = listing->images;
    unsigned char header[32];
    char path[256];
    char *end = NULL;
    uint32_t hash;
    int width = 0;
    int height = 0;
    long read;

    if (SDL_strlen(name) != 12 || (SDL_strcasecmp(name + 8, ".png") != 0 && SDL_strcasecmp(name + 8, ".bmp") != 0)) {
        return true;
    }
    hash = (uint32_t)SDL_strtoul(name, &end, 16);
    if (end != name + 8) {
        return true;
    }
    SDL_snprintf(path, sizeof(path), "%s\\%s", listing->directory, name);
    read = ft_fs_read_slice(path, 0, header, sizeof(header));
    if (!read_image_size(header, read, &width, &height)) {
        SDL_Log("pack de textures : %s illisible", path);
        return true;
    }
    if (width != height || width <= 0) {
        SDL_Log("pack de textures : %s ignorée (%d × %d, une page est carrée)", path, width, height);
        return true;
    }
    if (images->count == listing->capacity) {
        int capacity = listing->capacity > 0 ? 2 * listing->capacity : 64;
        PackImage *grown = (PackImage *)SDL_realloc(images->images, (size_t)capacity * sizeof(PackImage));

        if (grown == NULL) {
            return false;
        }
        images->images = grown;
        listing->capacity = capacity;
    }
    images->images[images->count].hash = hash;
    images->images[images->count].size = width;
    images->images[images->count].is_bmp = SDL_strcasecmp(name + 8, ".bmp") == 0;
    images->count++;
    images->page_size = SDL_max(images->page_size, SDL_min(width, FT_TEXTURE_PACK_MAX_SIZE));
    return true;
}

/**
 * @brief Compare deux images par empreinte (tri, puis recherche par dichotomie).
 * @param left Première image.
 * @param right Seconde image.
 * @return Négatif, nul ou positif.
 */
static int SDLCALL compare_images(const void *left, const void *right)
{
    uint32_t a = ((const PackImage *)left)->hash;
    uint32_t b = ((const PackImage *)right)->hash;

    return a < b ? -1 : a > b ? 1 : 0;
}

/**
 * @brief Relit les images du pack en service (aucune sans pack).
 */
static void list_images(void)
{
    int kind;

    for (kind = 0; kind < FT_TEXTURE_PACK_KIND_COUNT; ++kind) {
        PackImages *images = &s_images[kind];

        SDL_free(images->images);
        SDL_zerop(images);
        if (s_selected >= 0) {
            ImageListing listing;
            char directory[160];

            SDL_snprintf(directory, sizeof(directory), "%s\\%s\\%s", PACKS_DIRECTORY, s_names[s_selected],
                         k_kind_directories[kind]);
            listing.directory = directory;
            listing.images = images;
            listing.capacity = 0;
            ft_fs_list_directory(directory, note_image, &listing);
            SDL_qsort(images->images, (size_t)images->count, sizeof(PackImage), compare_images);
        }
    }
    if (s_selected >= 0) {
        SDL_Log("pack de textures : %s, %d pages de texture (%d pixels), %d pages d'interface (%d pixels)",
                s_names[s_selected], s_images[0].count, s_images[0].page_size, s_images[1].count,
                s_images[1].page_size);
    }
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
    return kind >= 0 && kind < FT_TEXTURE_PACK_KIND_COUNT ? s_images[kind].page_size : 0;
}

/**
 * @brief Image du pack en service pour une page.
 * @param kind Un FtTexturePackKind.
 * @param hash Empreinte de la page d'origine.
 * @return L'image, ou NULL.
 */
static const PackImage *find_image(int kind, uint32_t hash)
{
    PackImage key;

    if (kind < 0 || kind >= FT_TEXTURE_PACK_KIND_COUNT || ft_render_texture_pack_selected() < 0 ||
        s_images[kind].count == 0) {
        return NULL;
    }
    key.hash = hash;
    return (const PackImage *)SDL_bsearch(&key, s_images[kind].images, (size_t)s_images[kind].count,
                                          sizeof(PackImage), compare_images);
}

/** @brief Dit si le pack a une image pour une page (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_has(int kind, uint32_t hash)
{
    return find_image(kind, hash) != NULL;
}

/** Images décodées gardées, au plus, et leur taille totale la plus grande. */
#define MAX_KEPT_IMAGES 128
#define MAX_KEPT_BYTES (128u * 1024u * 1024u)

/** Une image décodée gardée. */
typedef struct KeptImage {
    uint32_t hash;      /**< Empreinte de la page d'origine. */
    int kind;           /**< Sorte de la page. */
    int size;           /**< Côté de l'image (0 : place libre). */
    int has_alpha;      /**< Non nul si un pixel n'est pas opaque. */
    uint8_t *pixels;    /**< Pixels RGBA (stb_image). */
    uint64_t last_use;  /**< Rang du dernier service. */
} KeptImage;

static KeptImage s_kept[MAX_KEPT_IMAGES];
static size_t s_kept_bytes;
static uint64_t s_use_clock;

/**
 * @brief Octets d'une image.
 * @param size Côté de l'image.
 * @return Taille des pixels RGBA.
 */
static size_t image_bytes(int size)
{
    return (size_t)size * (size_t)size * 4u;
}

/**
 * @brief Garde une image décodée ; les moins récemment servies partent pour rester sous la borne.
 * @param kind Sorte de la page.
 * @param hash Empreinte de la page d'origine.
 * @param size Côté de l'image.
 * @param has_alpha Non nul si un pixel n'est pas opaque.
 * @param pixels Pixels, confiés au pack.
 * @return Non nul si l'image est gardée ; sinon elle est libérée (plus grande que la borne).
 */
static int keep_image(int kind, uint32_t hash, int size, int has_alpha, uint8_t *pixels)
{
    size_t bytes = image_bytes(size);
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
        s_kept_bytes -= image_bytes(s_kept[oldest].size);
        stbi_image_free(s_kept[oldest].pixels);
        SDL_zero(s_kept[oldest]);
    }
    s_kept[free_slot].hash = hash;
    s_kept[free_slot].kind = kind;
    s_kept[free_slot].size = size;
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

/** @brief Image du pack qui remplace une page (voir ft_render_texture_pack.h). */
const uint8_t *ft_render_texture_pack_load(int kind, uint32_t hash, int *size, int *has_alpha)
{
    const PackImage *image = find_image(kind, hash);
    uint64_t start = ft_render_count_start();
    char path[256];
    size_t file_size = 0;
    void *file;
    int width = 0;
    int height = 0;
    int channels;
    uint8_t *pixels;
    size_t index;
    int is_transparent = 0;
    int kept;

    if (image == NULL) {
        return NULL;
    }
    for (kept = 0; kept < MAX_KEPT_IMAGES; ++kept) {
        if (s_kept[kept].size != 0 && s_kept[kept].kind == kind && s_kept[kept].hash == hash) {
            s_kept[kept].last_use = ++s_use_clock;
            *size = s_kept[kept].size;
            *has_alpha = s_kept[kept].has_alpha;
            return s_kept[kept].pixels;
        }
    }
    SDL_snprintf(path, sizeof(path), "%s\\%s\\%s\\%08x.%s", PACKS_DIRECTORY, s_names[s_selected],
                 k_kind_directories[kind], (unsigned)hash, image->is_bmp ? "bmp" : "png");
    file = ft_fs_load_file(path, &file_size);
    pixels = file != NULL ? stbi_load_from_memory((const stbi_uc *)file, (int)file_size, &width, &height, &channels, 4)
                          : NULL;
    ft_fs_free_file_contents(file);
    if (pixels == NULL || width != height) {
        SDL_Log("pack de textures : %s illisible", path);
        stbi_image_free(pixels);
        return NULL;
    }
    for (index = 3; index < (size_t)width * (size_t)height * 4u && !is_transparent; index += 4) {
        is_transparent = pixels[index] != 255;
    }
    ft_render_count(FT_RENDER_COUNTER_HD_LOADS, 1.0);
    ft_render_count_since(FT_RENDER_COUNTER_HD_MS, start);
    if (!keep_image(kind, hash, width, is_transparent, pixels)) {
        return NULL;
    }
    *size = width;
    *has_alpha = is_transparent;
    return pixels;
}
