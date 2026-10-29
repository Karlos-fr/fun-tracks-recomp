/**
 * @file pause_render_options.c
 * @brief Recomp : page OPTIONS du menu pause (voir pause_render_options.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/pause_render_options.h"

#include "game/application/menu_captions.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session.h"
#include "game/application/system_graphics_loading.h"
#include "game/renderer/menu_pills.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "render/ft_render_options.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"

#include <string.h>

/** Lignes visibles à la fois dans le panneau du menu pause (19 pixels chacune). */
#define VISIBLE_LINES 5
/** Abscisse des textes des entrées. */
#define LABEL_X 40
/** Écart entre l'entrée la plus longue et la colonne des valeurs. */
#define VALUE_GAP 30

/** Panneau de la page. */
static uint8_t s_panel[FT_PAUSE_RENDER_OPTIONS_PANEL_WIDTH * FT_PAUSE_RENDER_OPTIONS_PANEL_HEIGHT];
/** Surface couverte du panneau (menu_pills.h). */
static uint8_t s_surface[FT_PAUSE_RENDER_OPTIONS_PANEL_WIDTH * FT_PAUSE_RENDER_OPTIONS_PANEL_HEIGHT];
/** Textes et capsules de la page. */
static FtMenuPills s_pills;

/** Page ouverte, ligne choisie et première ligne visible. */
static int s_is_open;
static int s_selection;
static int s_first;

/** @brief Dit si la page OPTIONS est ouverte (voir pause_render_options.h). */
int ft_pause_render_options_is_open(void)
{
    return s_is_open;
}

/** @brief Ouvre la page OPTIONS (voir pause_render_options.h). */
void ft_pause_render_options_open(void)
{
    s_is_open = 1;
    s_selection = 0;
    s_first = 0;
}

/** @brief Ferme la page OPTIONS (voir pause_render_options.h). */
void ft_pause_render_options_close(void)
{
    s_is_open = 0;
}

/** @brief Touche appuyée dans la page ouverte (voir pause_render_options.h). */
void ft_pause_render_options_press(int key)
{
    int count;
    int value;

    switch (key) {
    case FT_KEY_UP:
        s_selection = s_selection > 0 ? s_selection - 1 : 0;
        break;
    case FT_KEY_DOWN:
        s_selection = s_selection < FT_RENDER_OPTION_GRAPHICS_COUNT - 1 ? s_selection + 1 : s_selection;
        break;
    case FT_KEY_LEFT:
    case FT_KEY_RIGHT:
        if (!ft_render_option_is_available(s_selection)) {
            break;
        }
        count = ft_menu_render_option_value_count(s_selection);
        value = ft_render_option_get(s_selection) + (key == FT_KEY_RIGHT ? 1 : -1);
        if (value >= 0 && value < count) {
            ft_render_option_set(s_selection, value);
            /* La ligne des options graphiques des menus suit (sinon elle remettrait l'ancienne valeur). */
            g_menu_render_option_choices[s_selection] = value;
        }
        break;
    case FT_KEY_RETURN:
    case FT_KEY_KP_ENTER:
    case FT_KEY_ESCAPE:
        s_is_open = 0;
        break;
    default:
        break;
    }
    /* La ligne choisie reste visible. */
    if (s_selection < s_first) {
        s_first = s_selection;
    } else if (s_selection >= s_first + VISIBLE_LINES) {
        s_first = s_selection - VISIBLE_LINES + 1;
    }
}

/** @brief Dessine la page et la pose sur l'image (voir pause_render_options.h). */
void ft_pause_render_options_draw(uint8_t *image, int pitch, int x, int y)
{
    int language = g_settings_race.language;
    int value_x = 0;
    int option;
    int row;

    /* Colonne des valeurs après l'entrée la plus longue, pour toutes les lignes. */
    for (option = 0; option < FT_RENDER_OPTION_GRAPHICS_COUNT; ++option) {
        int width = ft_menu_pill_text_width(ft_text(ft_menu_render_option_text(option, -1), language),
                                            FT_MENU_PILL_FONT_CHOSEN);

        value_x = width > value_x ? width : value_x;
    }
    value_x += LABEL_X + VALUE_GAP;
    ft_menu_pills_begin(&s_pills, s_panel, s_surface, FT_PAUSE_RENDER_OPTIONS_PANEL_WIDTH,
                        FT_PAUSE_RENDER_OPTIONS_PANEL_HEIGHT);
    /* La ligne choisie en clair, les lignes sans effet grisées. */
    for (row = 0; row < VISIBLE_LINES && s_first + row < FT_RENDER_OPTION_GRAPHICS_COUNT; ++row) {
        int is_available;
        int is_chosen;

        option = s_first + row;
        is_available = ft_render_option_is_available(option);
        is_chosen = option == s_selection;
        ft_menu_pills_add(&s_pills, ft_text(ft_menu_render_option_text(option, -1), language),
                          !is_available ? FT_MENU_PILL_FONT_GREY : is_chosen ? FT_MENU_PILL_FONT_CHOSEN :
                                                                               FT_MENU_PILL_FONT_NORMAL,
                          LABEL_X, row, FT_MENU_PILL_ALIGN_LEFT);
        ft_menu_pills_add(&s_pills, ft_text(ft_menu_render_option_text(option, ft_render_option_get(option)), language),
                          !is_available ? FT_MENU_PILL_FONT_VALUE_GREY : is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN :
                                                                                     FT_MENU_PILL_FONT_VALUE,
                          value_x, row, FT_MENU_PILL_ALIGN_LEFT);
    }
    ft_menu_pills_draw(&s_pills);
    ft_menu_pills_copy(&s_pills, FT_PAUSE_RENDER_OPTIONS_PANEL_HEIGHT, image + (ptrdiff_t)y * pitch + x, pitch);
}
