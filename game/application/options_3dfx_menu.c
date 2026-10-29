/**
 * @file options_3dfx_menu.c
 * @brief Recomp : sous-menu 3DFX (voir options_3dfx_menu.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/3DFX_PLAN.md, étape 8).
 */
#include "game/application/options_3dfx_menu.h"

#include <stddef.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_text_tables.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/render_main_menu_screen.h"
#include "game/application/script_player_runtime.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/renderer/menu_pills.h"
#include "game/settings/game_settings.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "render/ft_render.h"
#include "render/ft_render_options.h"

/** Panneau : largeur, hauteur (titre, aide, une ligne vide, six lignes). */
#define PANEL_WIDTH 600
#define PANEL_HEIGHT FT_MENU_PILL_ROWS_HEIGHT(9)
/** Ligne du panneau de la première entrée. */
#define FIRST_ROW 3

/** Lignes de la page : le préréglage, puis un réglage 3DFX chacune. */
typedef enum Line3dfx {
    LINE_PRESET,
    LINE_EFFECTS,
    LINE_SCENERY,
    LINE_RAIN,
    LINE_SHADOWS,
    LINE_COLORS,
    LINE_COUNT
} Line3dfx;

/** Préréglage : toutes les lignes du jeu, toutes celles du 3dfx, ou un mélange. */
typedef enum Preset3dfx {
    PRESET_ORIGINAL,
    PRESET_3DFX,
    PRESET_CUSTOM
} Preset3dfx;

/** Une ligne : son réglage (aucun pour le préréglage) et le texte de son entrée. */
typedef struct Line3dfxInfo {
    int option; /**< FtRenderOption, ou -1. */
    int label;  /**< FtTextId de l'entrée. */
} Line3dfxInfo;

/** Lignes de la page, dans l'ordre de Line3dfx. */
static const Line3dfxInfo k_lines[LINE_COUNT] = {
    { -1, FT_TEXT_3DFX_PRESET },
    { FT_RENDER_OPTION_3DFX_EFFECTS, FT_TEXT_3DFX_EFFECTS },
    { FT_RENDER_OPTION_3DFX_SCENERY, FT_TEXT_3DFX_SCENERY },
    { FT_RENDER_OPTION_3DFX_RAIN, FT_TEXT_3DFX_RAIN },
    { FT_RENDER_OPTION_3DFX_SHADOWS, FT_TEXT_3DFX_SHADOWS },
    { FT_RENDER_OPTION_3DFX_COLORS, FT_TEXT_3DFX_COLORS },
};

static uint8_t s_panel[PANEL_WIDTH * PANEL_HEIGHT];
static uint8_t s_surface[PANEL_WIDTH * PANEL_HEIGHT];
static FtMenuPills s_pills;
/** Page ouverte, ligne choisie, et touche de fermeture à attendre relâchée. */
static int s_is_open;
static int s_line;
static int s_is_waiting_release;
/** Touches des menus tenues à l'image précédente : un appui ne compte qu'une fois. */
static uint8_t s_held[256];

/**
 * @brief Texte d'un identifiant dans la langue des menus.
 * @param id Identifiant (FT_TEXT_*).
 * @return Le texte.
 */
static const char *text(int id)
{
    return ft_text(id, g_settings_race.language);
}

/**
 * @brief Préréglage qui correspond aux lignes en service.
 * @return Un Preset3dfx.
 */
static int current_preset(void)
{
    int on = 0;
    int line;

    for (line = LINE_EFFECTS; line < LINE_COUNT; ++line) {
        on += ft_render_option_get(k_lines[line].option) != 0;
    }
    return on == 0 ? PRESET_ORIGINAL : on == LINE_COUNT - 1 ? PRESET_3DFX : PRESET_CUSTOM;
}

/**
 * @brief Pose un préréglage : toutes les lignes ; le 3dfx ajoute le filtrage de la carte Voodoo
 *        (lissé, sans mipmaps, docs/analysis/3dfx).
 * @param preset PRESET_ORIGINAL ou PRESET_3DFX.
 */
static void apply_preset(int preset)
{
    int line;

    for (line = LINE_EFFECTS; line < LINE_COUNT; ++line) {
        ft_render_option_set(k_lines[line].option, preset == PRESET_3DFX);
    }
    if (preset == PRESET_3DFX) {
        ft_render_option_set(FT_RENDER_OPTION_FILTERING, 1);
        ft_render_option_set(FT_RENDER_OPTION_MIPMAPS, 0);
        /* Les lignes des options graphiques suivent (sinon elles remettraient leurs valeurs). */
        g_menu_render_option_choices[FT_RENDER_OPTION_FILTERING] = 1;
        g_menu_render_option_choices[FT_RENDER_OPTION_MIPMAPS] = 0;
    }
}

/**
 * @brief Texte de la valeur d'une ligne.
 * @param line Un Line3dfx.
 * @return Identifiant du texte.
 */
static int value_text(int line)
{
    if (line == LINE_PRESET) {
        int preset = current_preset();

        return preset == PRESET_ORIGINAL ? FT_TEXT_3DFX_ORIGINAL : preset == PRESET_3DFX ? FT_TEXT_3DFX_3DFX :
                                                                                           FT_TEXT_3DFX_CUSTOM;
    }
    if (line == LINE_COLORS) {
        return ft_render_option_get(FT_RENDER_OPTION_3DFX_COLORS) ? FT_TEXT_3DFX_16_BIT : FT_TEXT_3DFX_24_BIT;
    }
    return ft_render_option_get(k_lines[line].option) ? FT_TEXT_3DFX_3DFX : FT_TEXT_3DFX_ORIGINAL;
}

/**
 * @brief Dit si une touche des menus vient d'être enfoncée (touches du jeu, manettes comprises).
 * @param key Code de la touche (FtKeyCode).
 * @return 1 si oui, 0 sinon.
 */
static int pressed(int key)
{
    int is_held = g_input_state_byte_table_base[key] != 0;
    int is_new = is_held && !s_held[key];

    s_held[key] = (uint8_t)is_held;
    return is_new;
}

/** @brief Dit si la page 3DFX est ouverte (voir options_3dfx_menu.h). */
int ft_options_3dfx_menu_is_open(void)
{
    return s_is_open;
}

/** @brief Ouvre la page 3DFX (voir options_3dfx_menu.h). */
void ft_options_3dfx_menu_open(void)
{
    int key;

    s_is_open = 1;
    s_line = LINE_PRESET;
    /* La touche qui a ouvert la page est tenue : elle ne compte pas dans la page. */
    for (key = 0; key < 256; ++key) {
        s_held[key] = g_input_state_byte_table_base[key] != 0;
    }
}

/** @brief Rappel de l'entrée 3DFX de la page OPTIONS (voir options_3dfx_menu.h). */
void __cdecl ft_options_3dfx_menu_callback(int32_t argument, unsigned char code)
{
    (void)argument;
    /* Code 6 : entrée validée. */
    if (code == 6) {
        ft_options_3dfx_menu_open();
    }
}

/**
 * @brief Touches de la page : lignes, valeurs, fermeture.
 * @return 1 si la page vient d'être fermée, 0 sinon.
 */
static int handle_keys(void)
{
    int up = pressed(FT_KEY_UP);
    int down = pressed(FT_KEY_DOWN);
    int left = pressed(FT_KEY_LEFT);
    int right = pressed(FT_KEY_RIGHT);
    int confirm = pressed(FT_KEY_RETURN);
    int back = pressed(FT_KEY_ESCAPE);

    if (back) {
        s_is_open = 0;
        return 1;
    }
    if (up && s_line > 0) {
        --s_line;
    }
    if (down && s_line < LINE_COUNT - 1) {
        ++s_line;
    }
    if (left || right || confirm) {
        if (s_line == LINE_PRESET) {
            apply_preset(current_preset() == PRESET_3DFX ? PRESET_ORIGINAL : PRESET_3DFX);
        } else {
            int option = k_lines[s_line].option;

            ft_render_option_set(option, !ft_render_option_get(option));
        }
    }
    return 0;
}

/** @brief Avance et dessine la page ouverte (voir options_3dfx_menu.h). */
void ft_options_3dfx_menu_update(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];
    int label_column = 0;
    int value_column = 0;
    int label_x;
    int value_x;
    int line;

    if (!s_is_open) {
        if (s_is_waiting_release) {
            /* Fermée par Échap encore tenue : la page des options l'attend relâchée. */
            if (g_input_state_byte_table_base[FT_KEY_ESCAPE] != 0) {
                ft_app_set_menu_input_lock_time(54);
                return;
            }
            s_is_waiting_release = 0;
        }
        return;
    }
    /* La page prend les touches des menus et remplace la page des options à l'écran. */
    ft_app_set_menu_input_lock_time(54);
    if (handle_keys()) {
        g_menu_needs_redraw = 1;
        s_is_waiting_release = 1;
        return;
    }
    for (line = 0; line < LINE_COUNT; ++line) {
        int label_width = ft_menu_pill_text_width(text(k_lines[line].label), FT_MENU_PILL_FONT_NORMAL);
        int value_width = ft_menu_pill_text_width(text(FT_TEXT_3DFX_CUSTOM), FT_MENU_PILL_FONT_VALUE);

        label_column = label_width > label_column ? label_width : label_column;
        value_column = value_width > value_column ? value_width : value_column;
    }
    label_x = (PANEL_WIDTH - (label_column + FT_MENU_PILL_GAP + value_column)) / 2;
    value_x = label_x + label_column + FT_MENU_PILL_GAP;
    ft_menu_pills_begin(&s_pills, s_panel, s_surface, PANEL_WIDTH, PANEL_HEIGHT);
    ft_menu_pills_add(&s_pills, text(FT_TEXT_3DFX_TITLE), FT_MENU_PILL_FONT_CHOSEN, PANEL_WIDTH / 2, 0,
                      FT_MENU_PILL_ALIGN_CENTER);
    ft_menu_pills_add(&s_pills, text(FT_TEXT_3DFX_HELP), FT_MENU_PILL_FONT_NORMAL, PANEL_WIDTH / 2, 1,
                      FT_MENU_PILL_ALIGN_CENTER);
    for (line = 0; line < LINE_COUNT; ++line) {
        int is_chosen = line == s_line;

        ft_menu_pills_add(&s_pills, text(k_lines[line].label), is_chosen ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL,
                          label_x, FIRST_ROW + line, FT_MENU_PILL_ALIGN_LEFT);
        ft_menu_pills_add(&s_pills, text(value_text(line)),
                          is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_VALUE, value_x, FIRST_ROW + line,
                          FT_MENU_PILL_ALIGN_LEFT);
    }
    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(),
                                               display->width, display->height + ft_menu_canvas_margin(), 8);
    /* Sous le titre des menus, centré sur la page de 320 pixels. */
    ft_menu_pills_copy(&s_pills, PANEL_HEIGHT,
                       g_gfx_software_framebuffer + (ptrdiff_t)44 * ft_menu_canvas_pitch() + (160 - PANEL_WIDTH / 2),
                       ft_menu_canvas_pitch());
}
