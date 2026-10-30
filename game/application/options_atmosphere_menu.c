/**
 * @file options_atmosphere_menu.c
 * @brief Recomp : sous-menu ATMOSPHÈRE (voir options_atmosphere_menu.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/SKY_PLAN.md, étape 4).
 */
#include "game/application/options_atmosphere_menu.h"

#include <stddef.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_captions.h"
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

/** Lignes de la page : un réglage chacune, de FT_RENDER_OPTION_FIRST_ATMOSPHERE à FIRST_3DFX. */
#define LINE_COUNT (FT_RENDER_OPTION_FIRST_3DFX - FT_RENDER_OPTION_FIRST_ATMOSPHERE)
/** Panneau : largeur, hauteur (titre, aide, une ligne vide, les lignes). */
#define PANEL_WIDTH 600
#define PANEL_HEIGHT FT_MENU_PILL_ROWS_HEIGHT(3 + LINE_COUNT)
/** Ligne du panneau de la première entrée. */
#define FIRST_ROW 3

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
    return ft_text(id, g_menu_language_index);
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

/** @brief Dit si la page ATMOSPHÈRE est ouverte (voir options_atmosphere_menu.h). */
int ft_options_atmosphere_menu_is_open(void)
{
    return s_is_open;
}

/** @brief Rappel de l'entrée ATMOSPHÈRE de la page OPTIONS (voir options_atmosphere_menu.h). */
void __cdecl ft_options_atmosphere_menu_callback(int32_t argument, unsigned char code)
{
    int key;

    (void)argument;
    /* Code 6 : entrée validée. La touche qui a ouvert la page est tenue : elle n'y compte pas. */
    if (code == 6) {
        s_is_open = 1;
        s_line = 0;
        for (key = 0; key < 256; ++key) {
            s_held[key] = g_input_state_byte_table_base[key] != 0;
        }
    }
}

/**
 * @brief Touches de la page : lignes, valeurs (gauche recule, droite et Entrée avancent, en boucle),
 *        fermeture.
 * @return 1 si la page vient d'être fermée, 0 sinon.
 */
static int handle_keys(void)
{
    int up = pressed(FT_KEY_UP);
    int down = pressed(FT_KEY_DOWN);
    int left = pressed(FT_KEY_LEFT);
    int right = pressed(FT_KEY_RIGHT) || pressed(FT_KEY_RETURN);
    int option = FT_RENDER_OPTION_FIRST_ATMOSPHERE + s_line;

    if (pressed(FT_KEY_ESCAPE)) {
        s_is_open = 0;
        return 1;
    }
    if (up && s_line > 0) {
        --s_line;
    }
    if (down && s_line < LINE_COUNT - 1) {
        ++s_line;
    }
    option = FT_RENDER_OPTION_FIRST_ATMOSPHERE + s_line;
    if ((left || right) && ft_render_option_is_available(option)) {
        int count = ft_render_option_value_count(option);

        ft_render_option_set(option, (ft_render_option_get(option) + (left ? count - 1 : 1)) % count);
    }
    return 0;
}

/** @brief Avance et dessine la page ouverte (voir options_atmosphere_menu.h). */
void ft_options_atmosphere_menu_update(void)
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
    /* Colonnes : le libellé le plus long, puis la valeur la plus longue. */
    for (line = 0; line < LINE_COUNT; ++line) {
        int option = FT_RENDER_OPTION_FIRST_ATMOSPHERE + line;
        int value;
        int width = ft_menu_pill_text_width(text(ft_menu_render_option_text(option, -1)), FT_MENU_PILL_FONT_NORMAL);

        label_column = width > label_column ? width : label_column;
        for (value = 0; value < ft_render_option_value_count(option); ++value) {
            width = ft_menu_pill_text_width(text(ft_menu_render_option_text(option, value)), FT_MENU_PILL_FONT_VALUE);
            value_column = width > value_column ? width : value_column;
        }
    }
    label_x = (PANEL_WIDTH - (label_column + FT_MENU_PILL_GAP + value_column)) / 2;
    value_x = label_x + label_column + FT_MENU_PILL_GAP;
    ft_menu_pills_begin(&s_pills, s_panel, s_surface, PANEL_WIDTH, PANEL_HEIGHT);
    ft_menu_pills_add(&s_pills, text(FT_TEXT_ATMOSPHERE_TITLE), FT_MENU_PILL_FONT_CHOSEN, PANEL_WIDTH / 2, 0,
                      FT_MENU_PILL_ALIGN_CENTER);
    ft_menu_pills_add(&s_pills, text(FT_TEXT_3DFX_HELP), FT_MENU_PILL_FONT_NORMAL, PANEL_WIDTH / 2, 1,
                      FT_MENU_PILL_ALIGN_CENTER);
    for (line = 0; line < LINE_COUNT; ++line) {
        int option = FT_RENDER_OPTION_FIRST_ATMOSPHERE + line;
        int is_chosen = line == s_line;
        int is_available = ft_render_option_is_available(option);
        int value_font = !is_available ? FT_MENU_PILL_FONT_VALUE_GREY :
                         is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_VALUE;

        ft_menu_pills_add(&s_pills, text(ft_menu_render_option_text(option, -1)),
                          is_chosen ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL, label_x, FIRST_ROW + line,
                          FT_MENU_PILL_ALIGN_LEFT);
        ft_menu_pills_add(&s_pills, text(ft_menu_render_option_text(option, ft_render_option_get(option))), value_font,
                          value_x, FIRST_ROW + line, FT_MENU_PILL_ALIGN_LEFT);
    }
    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(),
                                               display->width, display->height + ft_menu_canvas_margin(), 8);
    /* Sous le titre des menus, centré sur la page de 320 pixels. */
    ft_menu_pills_copy(&s_pills, PANEL_HEIGHT,
                       g_gfx_software_framebuffer + (ptrdiff_t)44 * ft_menu_canvas_pitch() + (160 - PANEL_WIDTH / 2),
                       ft_menu_canvas_pitch());
}
