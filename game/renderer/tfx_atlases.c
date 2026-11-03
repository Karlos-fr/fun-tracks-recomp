/**
 * @file tfx_atlases.c
 * @brief Recomp : images de l'édition 3dfx chargées dans les pages d'une course (voir tfx_atlases.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/3DFX_PLAN.md, docs/analysis/3dfx/LINKS.md).
 */
#include "game/renderer/tfx_atlases.h"

#include "platform/ft_fs.h"
#include "render/ft_render.h"
#include "render/ft_render_options.h"
#include "render/ft_render_scene.h"

#include <stdio.h>
#include <string.h>

/** Côté d'une case d'atlas, et largeur d'une ligne d'atlas, en pixels. */
#define CELL_SIZE 64
#define ATLAS_WIDTH 256
/** Cases redessinées d'un circuit au plus. */
#define MAX_TRACK_CELLS 24
/** Atlas d'effets : leurs rangs dans les pages de la course. */
#define FIRST_EFFECT_ATLAS 2
#define EFFECT_ATLAS_COUNT 6

/** Cases d'un circuit remplacées par son `.TFX` : la case k du TFX va dans cells[k] de l'atlas. */
typedef struct TrackSupplement {
    const char *region;           /**< Nom du fichier du circuit (`CANADA` pour `CANADA.TEX`). */
    int cell_count;               /**< Cases copiées. */
    uint8_t cells[MAX_TRACK_CELLS]; /**< Case de l'atlas qui reçoit chaque case du TFX. */
} TrackSupplement;

/** Tables de `0x00413ED0` (fun_3dfx.exe), dans l'ordre des appels à `0x00415460`. */
static const TrackSupplement k_supplements[] = {
    { "CANADA", 4, { 0x55, 0x56, 0x57, 0x58 } },
    { "USA", 14, { 0xAC, 0xAD, 0xAE, 0xAF, 0xB4, 0xB5, 0xB6, 0xB7, 0x4A, 0x52, 0x5B, 0x61, 0x88, 0xAB } },
    { "CARIB", 20, { 0x00, 0x28, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22,
                     0x23, 0x2F, 0x25, 0x26, 0x27 } },
    { "BRAZIL", 22, { 0xA6, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62,
                      0x63, 0x64, 0x65, 0x66, 0x67, 0x9B, 0x9C } },
    { "AUSTRIA", 7, { 0x1D, 0x1E, 0x1F, 0x23, 0x20, 0x21, 0x22 } },
    { "ICELAND", 8, { 0x4B, 0x98, 0x7F, 0x80, 0x47, 0x48, 0x49, 0x4A } },
    { "JAPAN", 3, { 0x20, 0x21, 0x22 } },
};

/** Atlas d'effets dans l'ordre des pages 2 à 7 : fichier TFX (la fumée sombre lit `SMOKE.TFX`,
 *  case 5 de la table `0x004704B0`) et mélange de ses sprites (codes de faces du 3dfx). */
typedef struct EffectAtlas {
    const char *name; /**< Nom du fichier, sans extension. */
    int blend;        /**< Mélange de ses sprites (FtRenderSpriteBlend). */
} EffectAtlas;

static const EffectAtlas k_effect_atlases[EFFECT_ATLAS_COUNT] = {
    { "DIVSPR", FT_RENDER_SPRITE_BLEND_ADD },
    { "LIGHT", FT_RENDER_SPRITE_BLEND_ADD },
    { "SMOKE", FT_RENDER_SPRITE_BLEND_ADD },
    { "SMOKE", FT_RENDER_SPRITE_BLEND_DARKEN },
    { "BOOM", FT_RENDER_SPRITE_BLEND_GAME },
    { "EXSMOKE", FT_RENDER_SPRITE_BLEND_GAME },
};

/**
 * @brief Dit si un réglage du sous-menu 3DFX est en service : il faut le moteur 3D.
 * @param option Un réglage 3DFX (FtRenderOption).
 * @return 1 si oui, 0 sinon.
 */
static int is_3dfx_option_on(int option)
{
    return ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE && ft_render_option_effective(option) != 0;
}

/**
 * @brief Lit un fichier du jeu entier dans une zone, s'il a exactement la taille attendue.
 * @param path Chemin du fichier.
 * @param destination Zone de destination.
 * @param bytes Taille attendue.
 * @return 1 si le fichier est lu, 0 sinon (zone inchangée).
 */
static int read_exact(const char *path, void *destination, size_t bytes)
{
    /* Fichier de la version 3dfx, facultatif. */
    FtFsFile *file = ft_fs_exists(path) ? ft_fs_open_read(path) : NULL;
    int is_read = 0;

    if (file == NULL) {
        return 0;
    }
    if (ft_fs_get_size(file) == (long)bytes) {
        is_read = ft_fs_read(file, destination, bytes) == bytes;
    }
    ft_fs_close(file);
    return is_read;
}

/**
 * @brief Recopie une case de 64 × 64 d'un atlas dans un autre (`0x00415460`) : une case n est en
 *        ligne (n / 4) × 64 et colonne (n % 4) × 64 d'un atlas de 256 pixels de large.
 * @param destination Atlas qui reçoit la case.
 * @param destination_cell Case reçue.
 * @param source Atlas d'où vient la case.
 * @param source_cell Case copiée.
 */
static void copy_cell(uint8_t *destination, int destination_cell, const uint8_t *source, int source_cell)
{
    uint8_t *to = destination + (size_t)(destination_cell / 4) * CELL_SIZE * ATLAS_WIDTH + (destination_cell % 4) * CELL_SIZE;
    const uint8_t *from = source + (size_t)(source_cell / 4) * CELL_SIZE * ATLAS_WIDTH + (source_cell % 4) * CELL_SIZE;
    int row;

    for (row = 0; row < CELL_SIZE; ++row) {
        memcpy(to + (size_t)row * ATLAS_WIDTH, from + (size_t)row * ATLAS_WIDTH, CELL_SIZE);
    }
}

/** @brief Remplace les cases redessinées de l'atlas du circuit (voir tfx_atlases.h). */
void ft_tfx_apply_track_supplement(const char *texture_path, uint8_t *atlas, size_t atlas_bytes)
{
    static uint8_t s_supplement[(MAX_TRACK_CELLS / 4) * CELL_SIZE * ATLAS_WIDTH];
    char path[260];
    const char *name;
    size_t length;
    size_t index;
    int cell;

    if (!is_3dfx_option_on(FT_RENDER_OPTION_3DFX_SCENERY)) {
        return;
    }
    /* Même dossier et même nom que l'atlas du circuit, extension TFX. */
    length = strlen(texture_path);
    if (length < 4 || length >= sizeof(path)) {
        return;
    }
    memcpy(path, texture_path, length - 3);
    memcpy(path + length - 3, "TFX", 4);
    name = strrchr(texture_path, '\\') != NULL ? strrchr(texture_path, '\\') + 1 : texture_path;
    for (index = 0; index < sizeof(k_supplements) / sizeof(k_supplements[0]); ++index) {
        const TrackSupplement *supplement = &k_supplements[index];
        size_t region_length = strlen(supplement->region);
        size_t bytes = (size_t)((supplement->cell_count + 3) / 4) * CELL_SIZE * ATLAS_WIDTH;

        if (strncmp(name, supplement->region, region_length) != 0 || name[region_length] != '.') {
            continue;
        }
        if (!read_exact(path, s_supplement, bytes)) {
            return;
        }
        for (cell = 0; cell < supplement->cell_count; ++cell) {
            if ((size_t)(supplement->cells[cell] / 4 + 1) * CELL_SIZE * ATLAS_WIDTH <= atlas_bytes) {
                copy_cell(atlas, supplement->cells[cell], s_supplement, cell);
            }
        }
        return;
    }
}

/** Flèches du joueur dans DIVSPR (la grande au départ, la petite) : colonnes et lignes. Le 3dfx ne les
 *  lit pas là ; son DIVSPR.TFX y met un carré gris, que le jeu tracerait à la place de la flèche. */
#define ARROW_LEFT 31
#define ARROW_RIGHT 96
#define ARROW_TOP 112
#define ARROW_BOTTOM 160

/** @brief Remplace les atlas d'effets par leurs TFX et déclare leurs mélanges (voir tfx_atlases.h). */
void ft_tfx_apply_effect_atlases(const char *general_directory, uint8_t *const *atlases)
{
    static uint8_t s_arrows[ARROW_BOTTOM - ARROW_TOP][ARROW_RIGHT - ARROW_LEFT];
    int is_on = is_3dfx_option_on(FT_RENDER_OPTION_3DFX_EFFECTS);
    int index;
    int row;

    for (index = 0; index < EFFECT_ATLAS_COUNT; ++index) {
        uint8_t *atlas = atlases[FIRST_EFFECT_ATLAS + index];
        /* L'atlas va jusqu'à l'atlas suivant en mémoire ; le dernier rangé (DIVSPR) jusqu'à la fin. */
        size_t bytes = 0;
        char path[260];
        int other;

        for (other = 0; other <= EFFECT_ATLAS_COUNT; ++other) {
            uint8_t *next = atlases[FIRST_EFFECT_ATLAS + other];

            if (next > atlas && (bytes == 0 || (size_t)(next - atlas) < bytes)) {
                bytes = (size_t)(next - atlas);
            }
        }
        snprintf(path, sizeof(path), "%s%s.TFX", general_directory, k_effect_atlases[index].name);
        /* Les flèches du joueur restent celles de l'atlas d'origine. */
        if (index == 0 && is_on && bytes >= (size_t)ATLAS_WIDTH * ATLAS_WIDTH) {
            for (row = 0; row < ARROW_BOTTOM - ARROW_TOP; ++row) {
                memcpy(s_arrows[row], atlas + (size_t)(ARROW_TOP + row) * ATLAS_WIDTH + ARROW_LEFT, sizeof(s_arrows[row]));
            }
        }
        if (is_on && bytes >= (size_t)ATLAS_WIDTH * ATLAS_WIDTH && read_exact(path, atlas, (size_t)ATLAS_WIDTH * ATLAS_WIDTH)) {
            if (index == 0) {
                for (row = 0; row < ARROW_BOTTOM - ARROW_TOP; ++row) {
                    memcpy(atlas + (size_t)(ARROW_TOP + row) * ATLAS_WIDTH + ARROW_LEFT, s_arrows[row], sizeof(s_arrows[row]));
                }
            }
            ft_render_scene_set_sprite_atlas(index, atlas, (size_t)ATLAS_WIDTH * ATLAS_WIDTH, k_effect_atlases[index].blend);
        } else {
            ft_render_scene_set_sprite_atlas(index, NULL, 0, FT_RENDER_SPRITE_BLEND_GAME);
        }
    }
}
