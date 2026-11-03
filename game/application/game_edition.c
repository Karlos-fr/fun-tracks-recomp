/**
 * @file game_edition.c
 * @brief Éditions du jeu : autres noms des fichiers et reconnaissance (voir game_edition.h).
 *
 * Origine : aucune ; ajout de la recomp. Relevés : docs/EDITION_FILE_INVENTORY.md (CD Fun Tracks,
 * Ignition Europe et USA, Bleifuss Fun) et docs/DIGITAL_EDITION_FILE_INVENTORY.md (GOG, Steam).
 */
#include "game/application/game_edition.h"

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#include "platform/ft_fs.h"
#include "render/ft_render_options.h"

#include <SDL3/SDL_log.h>

/** Plus grand nombre de variantes d'un fichier. */
#define MAX_VARIANTS 2

/** Un fichier et ses noms dans les autres éditions, par ordre de préférence. */
typedef struct EditionAlias {
    const char *name;                    /**< Nom demandé par la recomp. */
    const char *variants[MAX_VARIANTS];  /**< Autres noms, NULL après le dernier. */
} EditionAlias;

/** Les noms qui changent d'une édition à l'autre. */
static const EditionAlias k_aliases[] = {
    /* Réglages et meilleurs temps : IGN_WIN.EXE (Ignition) écrit ign_win.btz ; FUN_WIN.EXE (Fun Tracks)
     * et BLEI_WIN.EXE (Bleifuss Fun) écrivent fun_win.btz. Lu et réécrit sous le nom trouvé. */
    { "fun_win.btz", { "ign_win.btz" } },
    { "ign_win.btz", { "fun_win.btz" } },
    /* Les quatre parties de la troisième introduction : FUN3_* en français et en allemand, IGN3_* sur
     * les CD Ignition (Europe, USA) et dans les paquets GOG et Steam. */
    { "baltazar\\data\\fun3_0.cdp", { "baltazar\\data\\ign3_0.cdp" } },
    { "baltazar\\data\\fun3_1.cdp", { "baltazar\\data\\ign3_1.cdp" } },
    { "baltazar\\data\\fun3_2.cdp", { "baltazar\\data\\ign3_2.cdp" } },
    { "baltazar\\data\\fun3_3.cdp", { "baltazar\\data\\ign3_3.cdp" } },
    /* Fond animé des menus : la version DOS (MAINDOS.EXE, seule installée par GOG et Steam) a sa propre
     * séquence et son propre enregistrement, au même format (vérifié par le banc des éditions) ; pris
     * quand ni le dossier ni l'image du CD n'ont ceux de la version Windows. */
    { "baltazar\\data\\default.psq", { "baltazar\\data\\default2.psq" } },
    { "baltazar\\data\\test.pfm", { "baltazar\\data\\test2.pfm" } },
};

/** Édition reconnue (NULL : inconnue) et forme d'installation. */
static const FtGameEditionInfo *s_edition;
static FtGamePackaging s_packaging = FT_GAME_PACKAGING_INSTALLED;

/**
 * @brief Compare deux chemins du jeu sans la casse, « \ » et « / » confondus.
 * @param left Premier chemin.
 * @param right Second chemin.
 * @return Non nul s'ils désignent le même fichier.
 */
static int same_path(const char *left, const char *right)
{
    for (;; ++left, ++right) {
        int a = *left == '/' ? '\\' : tolower((unsigned char)*left);
        int b = *right == '/' ? '\\' : tolower((unsigned char)*right);

        if (a != b) {
            return 0;
        }
        if (a == '\0') {
            return 1;
        }
    }
}

/** @brief Autre nom d'un fichier du jeu (voir game_edition.h). */
const char *ft_game_edition_alias(const char *game_path, int index)
{
    size_t entry;

    if (index < 0 || index >= MAX_VARIANTS) {
        return NULL;
    }
    for (entry = 0; entry < sizeof(k_aliases) / sizeof(k_aliases[0]); ++entry) {
        if (same_path(game_path, k_aliases[entry].name)) {
            return k_aliases[entry].variants[index];
        }
    }
    return NULL;
}

/** @brief Donne les variantes des éditions à ft_fs (voir game_edition.h). */
void ft_game_edition_install(void)
{
    ft_fs_set_alias_handler(ft_game_edition_alias);
}

/**
 * @brief Note la présence d'un fichier de GOG (rappel de ft_fs_list_directory).
 * @param file_name Nom d'un fichier du dossier du jeu.
 * @param context Reçoit true pour un fichier goggame-*.info.
 * @return true pour continuer la liste.
 */
static bool note_gog_file(const char *file_name, void *context)
{
    size_t length = strlen(file_name);

    if (length > 13 && strncmp(file_name, "goggame-", 8) == 0 && same_path(file_name + length - 5, ".info")) {
        *(bool *)context = true;
    }
    return true;
}

/**
 * @brief Dit si un fichier est dans le dossier du jeu lui-même (pas seulement dans l'image du CD).
 * @param game_path Chemin du jeu.
 * @return true s'il y est.
 */
static bool is_in_folder(const char *game_path)
{
    char real_path[1024];

    return ft_fs_get_real_path(game_path, real_path, sizeof(real_path));
}

/** @brief Reconnaît l'édition présente (voir game_edition.h). */
void ft_game_edition_detect(void)
{
    static const char *const k_packaging_names[] = { "installation", "image du CD", "GOG", "Steam" };
    bool has_gog_file = false;
    int index;

    s_edition = NULL;
    for (index = 0; index < g_game_edition_count; ++index) {
        /* Présence d'abord : ft_fs_get_file_size signalerait un fichier absent comme manquant. */
        if (ft_fs_exists(g_game_editions[index].witness) &&
            ft_fs_get_file_size(g_game_editions[index].witness) == g_game_editions[index].witness_size) {
            s_edition = &g_game_editions[index];
            break;
        }
    }
    /* Atlas du patch 3dfx : seule l'installation de fun_3dfx.exe les apporte. */
    ft_render_options_set_3dfx_atlases(ft_fs_exists("general\\boom.tfx"),
                                       ft_fs_exists("levels\\canada\\canada.tfx"));
    ft_fs_list_directory("", note_gog_file, &has_gog_file);
    if (is_in_folder("game.gog")) {
        s_packaging = has_gog_file ? FT_GAME_PACKAGING_GOG : FT_GAME_PACKAGING_STEAM;
    } else if (ft_fs_open_cd_image()) {
        s_packaging = FT_GAME_PACKAGING_CD_IMAGE;
    } else {
        s_packaging = FT_GAME_PACKAGING_INSTALLED;
    }
    SDL_Log("édition du jeu : %s (%s)%s", s_edition != NULL ? s_edition->name : "inconnue",
                k_packaging_names[s_packaging],
                is_in_folder("maindos.exe") && !is_in_folder("baltazar\\data\\default.psq") ? ", version DOS" : "");
}

/** @brief Édition reconnue (voir game_edition.h). */
const FtGameEditionInfo *ft_game_edition(void)
{
    return s_edition;
}

/** @brief Forme d'installation reconnue (voir game_edition.h). */
FtGamePackaging ft_game_edition_packaging(void)
{
    return s_packaging;
}

/** @brief Fichier des réglages et records (voir game_edition.h). */
const char *ft_game_edition_settings_file(void)
{
    return s_edition != NULL ? s_edition->settings_file : "fun_win.btz";
}
