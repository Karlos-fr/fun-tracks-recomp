/**
 * @file settings_menu.c
 * @brief Recomp : pages de réglages dans les menus (voir settings_menu.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/settings_menu.h"

#include <stddef.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_text_tables.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/render_main_menu_screen.h"
#include "game/application/script_player_runtime.h"
#include "game/application/settings_pages.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/renderer/menu_pills.h"
#include "game/renderer/renderer_state_snapshot.h"
#include "platform/ft_input.h"
#include "render/ft_render.h"

/** Verrou des touches des menus tant qu'une page est ouverte, en millisecondes : plus long qu'une image
 *  lente (rechargement des textures), où les menus font plusieurs pas de 27 ms d'un coup ; sinon le menu
 *  d'origine lisait la touche tenue sur sa ligne choisie (MOTEUR). */
#define INPUT_LOCK_MS 1000
/** Panneau : largeur, rangées au plus, et ligne de son coin sous le titre des menus. */
#define PANEL_WIDTH 600
#define PANEL_MAX_ROWS 24
#define PANEL_Y 44

static uint8_t s_panel[PANEL_WIDTH * FT_MENU_PILL_ROWS_HEIGHT(PANEL_MAX_ROWS)];
static uint8_t s_surface[PANEL_WIDTH * FT_MENU_PILL_ROWS_HEIGHT(PANEL_MAX_ROWS)];
static FtSettingsView s_view;
/** Non nul quand la page ouverte remplace la page OPTIONS D'AFFICHAGE d'origine. */
static int s_is_display_page;
/** Non nul après Échap sur la page OPTIONS D'AFFICHAGE, jusqu'à ce que le menu l'ait quittée. */
static int s_has_left_display_page;
/** Fermée par Échap encore tenue (sous-page de la page OPTIONS) : le menu l'attend relâchée. */
static int s_is_waiting_release;
/** Touches des menus tenues à l'image précédente : un appui ne compte qu'une fois. */
static uint8_t s_held[256];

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

/**
 * @brief Ouvre une page ; la touche qui l'a ouverte est tenue : elle n'y compte pas.
 * @param page Un FtSettingsPage.
 * @param is_display_page Non nul pour la page qui remplace OPTIONS D'AFFICHAGE.
 */
static void open_page(int page, int is_display_page)
{
    int key;

    ft_settings_view_open(&s_view, page, FT_SETTINGS_PLACE_MENUS);
    s_is_display_page = is_display_page;
    /* L'image des menus est refaite sans les lignes de la page qu'elle montrait. */
    g_menu_needs_redraw = 1;
    for (key = 0; key < 256; ++key) {
        s_held[key] = g_input_state_byte_table_base[key] != 0;
    }
}

/** @brief Dit si une page de réglages est ouverte (voir settings_menu.h). */
int ft_settings_menu_is_open(void)
{
    return s_view.depth > 0;
}

/** @brief Rappel de l'entrée ATMOSPHÈRE (voir settings_menu.h). */
void __cdecl ft_settings_menu_atmosphere_callback(int32_t argument, unsigned char code)
{
    (void)argument;
    /* Code 6 : entrée validée. */
    if (code == 6) {
        open_page(FT_SETTINGS_PAGE_ATMOSPHERE, 0);
    }
}

/** @brief Rappel de l'entrée 3DFX (voir settings_menu.h). */
void __cdecl ft_settings_menu_3dfx_callback(int32_t argument, unsigned char code)
{
    (void)argument;
    if (code == 6) {
        open_page(FT_SETTINGS_PAGE_3DFX, 0);
    }
}

/**
 * @brief Touches de la page ouverte, une fois par appui.
 * @return 1 si Échap a fermé la page, 0 sinon.
 */
static int handle_keys(void)
{
    static const int k_keys[] = { FT_KEY_UP, FT_KEY_DOWN, FT_KEY_LEFT, FT_KEY_RIGHT, FT_KEY_RETURN, FT_KEY_ESCAPE };
    size_t index;

    for (index = 0; index < sizeof(k_keys) / sizeof(k_keys[0]); ++index) {
        if (pressed(k_keys[index]) && ft_settings_view_press(&s_view, k_keys[index])) {
            return 1;
        }
    }
    return 0;
}

/** @brief Avance et dessine la page ouverte (voir settings_menu.h). */
void ft_settings_menu_update(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];
    FtMenuObjectRecord *display_page = g_menu_pages[FT_MENU_PAGE_DISPLAY_OPTIONS];
    int is_3d = ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE;
    int rows;

    if (g_menu_snapshot_page != display_page) {
        s_has_left_display_page = 0;
        if (s_is_display_page) {
            s_view.depth = 0;
            s_is_display_page = 0;
        }
    }
    if (!is_3d) {
        s_view.depth = 0;
    }
    if (s_view.depth == 0) {
        if (s_is_waiting_release) {
            if (g_input_state_byte_table_base[FT_KEY_ESCAPE] != 0) {
                ft_app_set_menu_input_lock_time(54);
                return;
            }
            s_is_waiting_release = 0;
        }
        /* En 3D, la page commune remplace la page OPTIONS D'AFFICHAGE d'origine. */
        if (!is_3d || g_menu_snapshot_page != display_page || s_has_left_display_page) {
            return;
        }
        open_page(FT_SETTINGS_PAGE_DISPLAY, 1);
    }
    /* La page prend les touches des menus et remplace la page à l'écran. */
    ft_app_set_menu_input_lock_time(INPUT_LOCK_MS);
    if (handle_keys()) {
        g_menu_needs_redraw = 1;
        if (s_is_display_page) {
            /* Échap encore tenue revient à la page OPTIONS par le moteur des menus. */
            s_has_left_display_page = 1;
            s_is_display_page = 0;
            ft_app_set_menu_input_lock_time(0);
        } else {
            s_is_waiting_release = 1;
            ft_app_set_menu_input_lock_time(54);
        }
        return;
    }
    /* Rangées qui tiennent sous le titre des menus, jusqu'au bas de l'image. */
    rows = (display->height + ft_menu_canvas_margin() - PANEL_Y - 16) / FT_MENU_PILL_ROW_HEIGHT;
    rows = rows > PANEL_MAX_ROWS ? PANEL_MAX_ROWS : rows;
    ft_settings_view_draw(&s_view, s_panel, s_surface, PANEL_WIDTH, rows, g_menu_language_index,
                          g_gfx_software_framebuffer + (ptrdiff_t)PANEL_Y * ft_menu_canvas_pitch() + (160 - PANEL_WIDTH / 2),
                          ft_menu_canvas_pitch());
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(),
                                               display->width, display->height + ft_menu_canvas_margin(), 8);
}
