/**
 * @file pause_render_options.c
 * @brief Recomp : page OPTIONS du menu pause (voir pause_render_options.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/pause_render_options.h"

#include <stddef.h>

#include "game/application/race_session.h"
#include "game/application/settings_pages.h"
#include "game/renderer/menu_pills.h"

/** Panneau : largeur au plus (moins sur une image étroite), rangées au plus. */
#define PANEL_MAX_WIDTH 480
#define PANEL_MAX_ROWS 14

static uint8_t s_panel[PANEL_MAX_WIDTH * FT_MENU_PILL_ROWS_HEIGHT(PANEL_MAX_ROWS)];
static uint8_t s_surface[PANEL_MAX_WIDTH * FT_MENU_PILL_ROWS_HEIGHT(PANEL_MAX_ROWS)];
static FtSettingsView s_view;

/** @brief Dit si la page OPTIONS est ouverte (voir pause_render_options.h). */
int ft_pause_render_options_is_open(void)
{
    return s_view.depth > 0;
}

/** @brief Ouvre la page OPTIONS (voir pause_render_options.h). */
void ft_pause_render_options_open(void)
{
    ft_settings_view_open(&s_view, FT_SETTINGS_PAGE_DISPLAY, FT_SETTINGS_PLACE_PAUSE);
}

/** @brief Ferme la page OPTIONS (voir pause_render_options.h). */
void ft_pause_render_options_close(void)
{
    s_view.depth = 0;
}

/** @brief Touche appuyée dans la page ouverte (voir pause_render_options.h). */
void ft_pause_render_options_press(int key)
{
    (void)ft_settings_view_press(&s_view, key);
}

/** @brief Dessine la page au milieu de l'image (voir pause_render_options.h). */
void ft_pause_render_options_draw(uint8_t *image, int width, int height)
{
    int panel_width = width < PANEL_MAX_WIDTH ? width : PANEL_MAX_WIDTH;
    int rows = (height - 16) / FT_MENU_PILL_ROW_HEIGHT;
    int panel_height;

    rows = rows > PANEL_MAX_ROWS ? PANEL_MAX_ROWS : rows;
    panel_height = FT_MENU_PILL_ROWS_HEIGHT(rows);
    ft_settings_view_draw(&s_view, s_panel, s_surface, panel_width, rows, g_settings_race.language,
                          image + (ptrdiff_t)((height - panel_height) / 2) * width + (width - panel_width) / 2, width);
}
