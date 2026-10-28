/**
 * @file ft_render_texture_pack.c
 * @brief Pack de textures HD : empreintes des pages et lecture des images (voir ft_render_texture_pack.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 4).
 */
#include "render/ft_render_texture_pack.h"

#include "platform/ft_fs.h"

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

    if (index < 0) {
        return 0;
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

/** @brief Image du pack qui remplace une page (voir ft_render_texture_pack.h). */
uint8_t *ft_render_texture_pack_load(uint32_t hash, int scale)
{
    static const char *const k_extensions[] = { "png", "bmp" };
    int index = pack_index(scale);
    size_t extension;

    if (index < 0 || !ft_render_texture_pack_is_present(scale) || find_miss(index, hash, 0)) {
        return NULL;
    }
    for (extension = 0; extension < SDL_arraysize(k_extensions); ++extension) {
        char path[64];
        size_t size = 0;
        void *file;
        int width;
        int height;
        int channels;
        uint8_t *pixels;

        SDL_snprintf(path, sizeof(path), "textures_hd\\x%d\\%08x.%s", scale, (unsigned)hash, k_extensions[extension]);
        file = ft_fs_load_file(path, &size);
        if (file == NULL) {
            continue;
        }
        pixels = stbi_load_from_memory((const stbi_uc *)file, (int)size, &width, &height, &channels, 4);
        ft_fs_free_file_contents(file);
        if (pixels != NULL && width == 256 * scale && height == 256 * scale) {
            return pixels;
        }
        SDL_Log("pack de textures : %s illisible ou pas de %d × %d pixels", path, 256 * scale, 256 * scale);
        stbi_image_free(pixels);
    }
    find_miss(index, hash, 1);
    return NULL;
}

/** @brief Libère une image du pack (voir ft_render_texture_pack.h). */
void ft_render_texture_pack_free(uint8_t *pixels)
{
    stbi_image_free(pixels);
}
