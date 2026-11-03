/**
 * @file ft_render_texture_pack.c
 * @brief Pack de textures HD : empreintes des pages et lecture des images (voir ft_render_texture_pack.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 4).
 */
#include "render/ft_render_texture_pack.h"

#include "platform/ft_fs.h"
#include "render/ft_render.h"

#include <SDL3/SDL.h>
#include <stb_image.h>

/** Octets d'une page de texture du jeu. */
#define PAGE_BYTES 65536u
/** Places de la mémoire des pages absentes du pack (puissance de deux). */
#define MISS_SLOTS 4096u

/** Empreintes des pages cherchées en vain dans chaque pack (0 : place libre), pour ne pas relire le
 *  disque à chaque image ; rang 0 : pack ×2, rang 1 : pack ×4. */
static uint32_t s_misses[2][MISS_SLOTS];
/** Présence de chaque pack : -1 pas encore regardée, 0 absent, 1 présent. */
static int s_is_present[2] = { -1, -1 };
/** État de la fabrication des packs (ft_render_texture_pack_build_start) : 0 aucune, 1 en cours, 2 finie
 *  (présence à relire), 3 finie et relue. */
static SDL_AtomicInt s_build_state;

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
 * @brief Rang d'un pack dans les tables du module.
 * @param scale Agrandissement : 2 ou 4.
 * @return 0 pour ×2, 1 pour ×4, -1 pour un autre agrandissement.
 */
static int pack_index(int scale)
{
    return scale == 2 ? 0 : scale == 4 ? 1 : -1;
}

/**
 * @brief Appelée pour chaque fichier du dossier d'un pack : note qu'il a au moins une image.
 * @param name Nom du fichier.
 * @param context Indicateur de présence (int).
 * @return false pour arrêter la liste à la première image.
 */
static bool note_image(const char *name, void *context)
{
    size_t length = SDL_strlen(name);

    if (length > 4 && (SDL_strcasecmp(name + length - 4, ".png") == 0 || SDL_strcasecmp(name + length - 4, ".bmp") == 0)) {
        *(int *)context = 1;
        return false;
    }
    return true;
}

/** @brief Dit si un pack est présent (voir ft_render_texture_pack.h). */
int ft_render_texture_pack_is_present(int scale)
{
    int index = pack_index(scale);
    char directory[32];

    /* Pendant la fabrication, les packs sont tenus pour absents ; à la fin, leur présence est relue. */
    if (index < 0 || SDL_GetAtomicInt(&s_build_state) == 1) {
        return 0;
    }
    if (SDL_CompareAndSwapAtomicInt(&s_build_state, 2, 3)) {
        s_is_present[0] = s_is_present[1] = -1;
        SDL_zeroa(s_misses);
    }
    if (s_is_present[index] < 0) {
        s_is_present[index] = 0;
        SDL_snprintf(directory, sizeof(directory), "textures_hd\\x%d", scale);
        ft_fs_list_directory(directory, note_image, &s_is_present[index]);
    }
    return s_is_present[index];
}

/**
 * @brief Cherche une empreinte dans la mémoire des pages absentes d'un pack, et l'y range si demandé.
 * @param index Rang du pack.
 * @param hash Empreinte (0 est rangé comme 1 : la place libre vaut 0).
 * @param is_adding Non nul pour ranger l'empreinte.
 * @return Non nul si l'empreinte y était déjà.
 */
static int find_miss(int index, uint32_t hash, int is_adding)
{
    uint32_t key = hash != 0 ? hash : 1u;
    uint32_t slot = key & (MISS_SLOTS - 1u);
    uint32_t probe;

    for (probe = 0; probe < MISS_SLOTS; ++probe) {
        uint32_t *entry = &s_misses[index][(slot + probe) & (MISS_SLOTS - 1u)];

        if (*entry == key) {
            return 1;
        }
        if (*entry == 0) {
            if (is_adding) {
                *entry = key;
            }
            return 0;
        }
    }
    return 0;
}

/** Images décodées gardées, au plus, et leur taille totale la plus grande (32 images ×4). */
#define MAX_KEPT_IMAGES 128
#define MAX_KEPT_BYTES (128u * 1024u * 1024u)

/** Une image décodée gardée. */
typedef struct KeptImage {
    uint32_t hash;      /**< Empreinte de la page d'origine. */
    int scale;          /**< Agrandissement (0 : place libre). */
    uint8_t *pixels;    /**< Pixels RGBA (stb_image). */
    uint64_t last_use;  /**< Rang du dernier service. */
} KeptImage;

static KeptImage s_kept[MAX_KEPT_IMAGES];
static size_t s_kept_bytes;
static uint64_t s_use_clock;

/**
 * @brief Octets d'une image d'un agrandissement.
 * @param scale Agrandissement : 2 ou 4.
 * @return Taille des pixels RGBA.
 */
static size_t image_bytes(int scale)
{
    return (size_t)(256 * scale) * (size_t)(256 * scale) * 4u;
}

/**
 * @brief Garde une image décodée ; les moins récemment servies partent pour rester sous la borne.
 * @param hash Empreinte de la page d'origine.
 * @param scale Agrandissement.
 * @param pixels Pixels, confiés au pack.
 */
static void keep_image(uint32_t hash, int scale, uint8_t *pixels)
{
    size_t bytes = image_bytes(scale);
    int free_slot = -1;
    int index;

    for (;;) {
        int oldest = -1;

        free_slot = -1;
        for (index = 0; index < MAX_KEPT_IMAGES; ++index) {
            if (s_kept[index].scale == 0) {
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
            return;
        }
        s_kept_bytes -= image_bytes(s_kept[oldest].scale);
        stbi_image_free(s_kept[oldest].pixels);
        SDL_zero(s_kept[oldest]);
    }
    s_kept[free_slot].hash = hash;
    s_kept[free_slot].scale = scale;
    s_kept[free_slot].pixels = pixels;
    s_kept[free_slot].last_use = ++s_use_clock;
    s_kept_bytes += bytes;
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
const uint8_t *ft_render_texture_pack_load(uint32_t hash, int scale)
{
    static const char *const k_extensions[] = { "png", "bmp" };
    int index = pack_index(scale);
    size_t extension;
    int kept;

    if (index < 0 || !ft_render_texture_pack_is_present(scale) || find_miss(index, hash, 0)) {
        return NULL;
    }
    for (kept = 0; kept < MAX_KEPT_IMAGES; ++kept) {
        if (s_kept[kept].scale == scale && s_kept[kept].hash == hash) {
            s_kept[kept].last_use = ++s_use_clock;
            return s_kept[kept].pixels;
        }
    }
    for (extension = 0; extension < SDL_arraysize(k_extensions); ++extension) {
        uint64_t start = ft_render_count_start();
        char path[64];
        size_t size = 0;
        void *file;
        int width;
        int height;
        int channels;
        uint8_t *pixels;

        SDL_snprintf(path, sizeof(path), "textures_hd\\x%d\\%08x.%s", scale, (unsigned)hash, k_extensions[extension]);
        file = ft_fs_exists(path) ? ft_fs_load_file(path, &size) : NULL;
        if (file == NULL) {
            continue;
        }
        pixels = stbi_load_from_memory((const stbi_uc *)file, (int)size, &width, &height, &channels, 4);
        ft_fs_free_file_contents(file);
        if (pixels != NULL && width == 256 * scale && height == 256 * scale) {
            ft_render_count(FT_RENDER_COUNTER_HD_LOADS, 1.0);
            ft_render_count_since(FT_RENDER_COUNTER_HD_MS, start);
            keep_image(hash, scale, pixels);
            for (kept = 0; kept < MAX_KEPT_IMAGES; ++kept) {
                if (s_kept[kept].pixels == pixels) {
                    return pixels;
                }
            }
            /* Plus grande que la borne : elle n'est pas gardée, et le pack n'a plus rien à rendre. */
            return NULL;
        }
        SDL_Log("pack de textures : %s illisible ou pas de %d × %d pixels", path, 256 * scale, 256 * scale);
        stbi_image_free(pixels);
    }
    find_miss(index, hash, 1);
    return NULL;
}


/*
 * Fabrication des packs (port de tools/upscale_textures.py) : les pages des fichiers .TEX du jeu
 * (circuits avec leur palette, puis fichiers communs avec celle du Canada), chacune une fois, agrandies
 * par Scale2x (EPX) sur les numéros de couleur, voisins en boucle sur la page ; ×4 est Scale2x appliqué
 * deux fois. Écrites en PNG indexés (palette de la page), nommées par l'empreinte de la page d'origine.
 */

/** Côté d'une page de texture du jeu. */
#define PAGE_SIZE 256
/** Pages distinctes notées, au plus. */
#define MAX_BUILT_PAGES 1024
/** Circuits lus, au plus. */
#define MAX_LEVELS 16
/** Fichier écrit quand les deux packs sont complets. */
#define BUILD_MARK "textures_hd\\complete.txt"

/** Fichiers communs à tous les circuits (mêmes que tools/dump_textures.py). */
static const char *const k_common_files[] = {
    "CARS\\Cars.tex", "GENERAL\\BOOM.TEX", "GENERAL\\DARKSMOK.TEX", "GENERAL\\DIVSPR.TEX",
    "GENERAL\\EXSMOKE.TEX", "GENERAL\\LIGHT.TEX", "GENERAL\\SMOKE.TEX", "Baltazar\\data\\Menucar.tex"
};

/** Noms des sous-dossiers de LEVELS, triés. */
typedef struct LevelList {
    char names[MAX_LEVELS][64]; /**< Noms. */
    int count;                  /**< Noms gardés. */
} LevelList;

/** Fichiers d'un circuit : sa texture et sa palette. */
typedef struct LevelFiles {
    char texture[64]; /**< Nom du fichier .TEX, ou vide. */
    char palette[64]; /**< Nom du fichier .COL, ou vide. */
} LevelFiles;

/**
 * @brief Garde le nom d'un sous-dossier de LEVELS.
 * @param name Nom.
 * @param context La liste (LevelList).
 * @return true pour continuer.
 */
static bool note_level(const char *name, void *context)
{
    LevelList *list = (LevelList *)context;

    if (list->count < MAX_LEVELS) {
        SDL_strlcpy(list->names[list->count++], name, sizeof(list->names[0]));
    }
    return true;
}

/**
 * @brief Garde le premier fichier .TEX et le premier .COL d'un circuit.
 * @param name Nom du fichier.
 * @param context Les fichiers (LevelFiles).
 * @return true pour continuer.
 */
static bool note_level_file(const char *name, void *context)
{
    LevelFiles *files = (LevelFiles *)context;
    size_t length = SDL_strlen(name);

    if (length > 4 && SDL_strcasecmp(name + length - 4, ".tex") == 0 && files->texture[0] == '\0') {
        SDL_strlcpy(files->texture, name, sizeof(files->texture));
    } else if (length > 4 && SDL_strcasecmp(name + length - 4, ".col") == 0 && files->palette[0] == '\0') {
        SDL_strlcpy(files->palette, name, sizeof(files->palette));
    }
    return true;
}

/**
 * @brief Palette d'un fichier .COL : 256 couleurs RGB de 8 bits, à partir de l'octet 8.
 * @param path Chemin du jeu du fichier.
 * @param palette Reçoit 768 octets.
 * @return Non nul si la palette est lue.
 */
static int read_palette(const char *path, uint8_t *palette)
{
    size_t size = 0;
    uint8_t *data = ft_fs_exists(path) ? (uint8_t *)ft_fs_load_file(path, &size) : NULL;
    int is_read = data != NULL && size >= 8 + 768;

    if (is_read) {
        SDL_memcpy(palette, data + 8, 768);
    }
    ft_fs_free_file_contents(data);
    return is_read;
}

/**
 * @brief Scale2x d'une image carrée de numéros de couleur, voisins en boucle.
 * @param source Image de côté size.
 * @param size Côté de l'image.
 * @param target Reçoit l'image de côté 2 × size.
 */
static void scale2x(const uint8_t *source, int size, uint8_t *target)
{
    int x;
    int y;

    for (y = 0; y < size; ++y) {
        const uint8_t *above = source + (size_t)((y + size - 1) % size) * size;
        const uint8_t *row = source + (size_t)y * size;
        const uint8_t *below = source + (size_t)((y + 1) % size) * size;
        uint8_t *top = target + (size_t)(2 * y) * (size_t)(2 * size);
        uint8_t *bottom = top + 2 * size;

        for (x = 0; x < size; ++x) {
            uint8_t a = above[x];
            uint8_t b = row[(x + 1) % size];
            uint8_t c = row[(x + size - 1) % size];
            uint8_t d = below[x];
            uint8_t p = row[x];

            top[2 * x] = c == a && c != d && a != b ? c : p;
            top[2 * x + 1] = a == b && a != c && b != d ? b : p;
            bottom[2 * x] = d == c && d != b && c != a ? c : p;
            bottom[2 * x + 1] = b == d && b != a && d != c ? b : p;
        }
    }
}

/**
 * @brief Écrit une image de numéros de couleur en PNG indexé, sauf si le fichier existe déjà (image
 *        retouchée à la main, ou d'une fabrication interrompue).
 * @param scale Agrandissement (dossier x2 ou x4).
 * @param hash Empreinte de la page d'origine (nom du fichier).
 * @param pixels Image.
 * @param size Côté de l'image.
 * @param palette Palette de la page (768 octets).
 * @return Non nul si l'image est là.
 */
static int write_page(int scale, uint32_t hash, uint8_t *pixels, int size, const uint8_t *palette)
{
    char path[64];
    char real_path[1024];
    SDL_Surface *surface;
    SDL_Palette *colors;
    int is_written = 0;
    int index;

    SDL_snprintf(path, sizeof(path), "textures_hd\\x%d\\%08x.png", scale, (unsigned)hash);
    if (ft_fs_exists(path)) {
        return 1;
    }
    ft_fs_get_real_path(path, real_path, sizeof(real_path));
    surface = SDL_CreateSurfaceFrom(size, size, SDL_PIXELFORMAT_INDEX8, pixels, size);
    colors = SDL_CreatePalette(256);
    if (surface != NULL && colors != NULL) {
        SDL_Color entries[256];

        for (index = 0; index < 256; ++index) {
            entries[index].r = palette[3 * index];
            entries[index].g = palette[3 * index + 1];
            entries[index].b = palette[3 * index + 2];
            entries[index].a = 255;
        }
        SDL_SetPaletteColors(colors, entries, 0, 256);
        SDL_SetSurfacePalette(surface, colors);
        is_written = SDL_SavePNG(surface, real_path);
    }
    SDL_DestroyPalette(colors);
    SDL_DestroySurface(surface);
    return is_written;
}

/**
 * @brief Agrandit et écrit les pages distinctes d'un fichier .TEX.
 * @param path Chemin du jeu du fichier.
 * @param palette Palette de ses pages.
 * @param seen Empreintes des pages déjà faites.
 * @param seen_count Nombre d'empreintes, augmenté des nouvelles.
 * @return Non nul si toutes ses pages sont écrites.
 */
static int build_file(const char *path, const uint8_t *palette, uint32_t *seen, int *seen_count)
{
    size_t size = 0;
    /* Fabrication en arrière-plan : un fichier absent est sauté, sans message. */
    uint8_t *data = ft_fs_exists(path) ? (uint8_t *)ft_fs_load_file(path, &size) : NULL;
    uint8_t *page = (uint8_t *)SDL_malloc(PAGE_BYTES);
    uint8_t *doubled = (uint8_t *)SDL_malloc((size_t)PAGE_BYTES * 4u);
    uint8_t *quadrupled = (uint8_t *)SDL_malloc((size_t)PAGE_BYTES * 16u);
    int is_complete = data != NULL && page != NULL && doubled != NULL && quadrupled != NULL;
    size_t start;

    for (start = 0; is_complete && start < size; start += PAGE_BYTES) {
        size_t available = SDL_min((size_t)PAGE_BYTES, size - start);
        uint32_t hash = ft_render_texture_pack_hash(data + start, available);
        int index;

        for (index = 0; index < *seen_count && seen[index] != hash; ++index) {
        }
        if (index < *seen_count || *seen_count >= MAX_BUILT_PAGES) {
            continue;
        }
        seen[(*seen_count)++] = hash;
        SDL_memset(page, 0, PAGE_BYTES);
        SDL_memcpy(page, data + start, available);
        scale2x(page, PAGE_SIZE, doubled);
        scale2x(doubled, 2 * PAGE_SIZE, quadrupled);
        is_complete = write_page(2, hash, doubled, 2 * PAGE_SIZE, palette) &&
                      write_page(4, hash, quadrupled, 4 * PAGE_SIZE, palette);
    }
    SDL_free(quadrupled);
    SDL_free(doubled);
    SDL_free(page);
    ft_fs_free_file_contents(data);
    return is_complete;
}

/**
 * @brief Fil de la fabrication : toutes les pages, puis la marque de fin si rien n'a manqué.
 * @param data Inutilisé.
 * @return 0.
 */
static int SDLCALL build_thread(void *data)
{
    static uint32_t seen[MAX_BUILT_PAGES];
    uint8_t common_palette[768];
    uint8_t palette[768];
    LevelList levels;
    char real_path[1024];
    int seen_count = 0;
    int is_complete = 1;
    int level;
    size_t common;

    (void)data;
    SDL_zero(levels);
    ft_fs_get_real_path("textures_hd\\x2", real_path, sizeof(real_path));
    SDL_CreateDirectory(real_path);
    ft_fs_get_real_path("textures_hd\\x4", real_path, sizeof(real_path));
    SDL_CreateDirectory(real_path);
    ft_fs_list_subdirectories("LEVELS", note_level, &levels);
    SDL_qsort(levels.names, (size_t)levels.count, sizeof(levels.names[0]), (SDL_CompareCallback)SDL_strcmp);
    for (level = 0; level < levels.count; ++level) {
        LevelFiles files;
        char directory[96];
        char path[192];

        SDL_zero(files);
        SDL_snprintf(directory, sizeof(directory), "LEVELS\\%s", levels.names[level]);
        ft_fs_list_directory(directory, note_level_file, &files);
        if (files.texture[0] == '\0' || files.palette[0] == '\0') {
            continue;
        }
        SDL_snprintf(path, sizeof(path), "%s\\%s", directory, files.palette);
        if (!read_palette(path, palette)) {
            continue;
        }
        SDL_snprintf(path, sizeof(path), "%s\\%s", directory, files.texture);
        is_complete &= build_file(path, palette, seen, &seen_count);
    }
    if (read_palette("LEVELS\\Canada\\CANADA.COL", common_palette)) {
        for (common = 0; common < SDL_arraysize(k_common_files); ++common) {
            if (ft_fs_exists(k_common_files[common])) {
                is_complete &= build_file(k_common_files[common], common_palette, seen, &seen_count);
            }
        }
    }
    if (is_complete && seen_count > 0) {
        static const char k_mark[] = "Fun Tracks recomp: HD texture packs made by the game (Scale2x).\n";

        ft_fs_write_file(BUILD_MARK, k_mark, sizeof(k_mark) - 1);
    }
    SDL_Log("packs de textures : %d pages agrandies%s", seen_count, is_complete ? "" : " (incomplet)");
    SDL_SetAtomicInt(&s_build_state, 2);
    return 0;
}

/** @brief Lance la fabrication des packs (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_build_start(void)
{
    SDL_Thread *thread;

    if (SDL_GetAtomicInt(&s_build_state) != 0 || SDL_getenv("FT_HARNESS_SCRIPT") != NULL ||
        ft_fs_exists(BUILD_MARK)) {
        return;
    }
    SDL_SetAtomicInt(&s_build_state, 1);
    thread = SDL_CreateThread(build_thread, "ft_texture_pack", NULL);
    if (thread == NULL) {
        SDL_SetAtomicInt(&s_build_state, 0);
        return;
    }
    SDL_DetachThread(thread);
}
