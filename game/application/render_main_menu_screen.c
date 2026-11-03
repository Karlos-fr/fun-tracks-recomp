/**
 * @file render_main_menu_screen.c
 * @brief Écran du menu principal, résultats, aperçus et réglages par défaut des entrées
 * (0x0040B6F0-0x0040C926).
 */
#include "game/application/menu_canvas.h"
#include "game/players/players_menu.h"
#include "game/application/network_lobby.h"
#include "game/application/settings_menu.h"
#include "game/application/render_main_menu_screen.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "game/text/ft_language.h"
#include "game/renderer/display_menu_runtime.h"
#include "game/application/menu_canada_resources.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_object_records.h"
#include "game/application/menu_scroll.h"
#include "game/application/script_player_runtime.h"
#include "tests/harness/ft_harness.h"
#include "render/world/world_scene.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "game/settings/game_settings.h"
#include "render/software/software_render_parameters.h"
#include "render/software/raster/software_rasterizer_command_list.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/application/menu_text_tables.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/race_time_format.h"
#include "game/application/system_graphics_loading.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_state_snapshot.h"
#include "game/renderer/software_render_frame_advance.h"

#include "game/base_types.h"
#include "game/application/menu_pages.h"

#include "game/base_types.h"

#include "game/base_types.h"




 /* 00403D10 */

#include <math.h>
#include <stdio.h>
#include "game/base_types.h"



#include "game/renderer/region_rendering.h"










/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <string.h>

#include "game/base_types.h"






 /* 0x00403E40 */
       /* 0x004010F0 */
 /* 0x00401140 */
   /* 0x00401190 */

            /* 0x00456600 */
     /* 0x00456790 */
 /* 0x00456DF0 */
/* The selected display record contains two consecutive signed dwords. */
/* Hauteur d'une rangée des régions de fond des textes (ft_gfx_append_region_node). */
#define FT_MENU_REGION_ROW_HEIGHT 19

/* Police système n (ft_app_load_system_fonts). */
#define FT_MENU_FONT(n) (g_app_system_font_handles[(n)])

/**
 * @brief Texte des menus dans la langue des menus.
 * @param index Rang du texte (0 à 49, FT_TEXT_MENU_FIRST + rang).
 * @return Le texte, dans le codage des polices du jeu.
 */
static const char *menu_text(int index)
{
    return ft_text(FT_TEXT_MENU_FIRST + index, g_menu_language_index);
}

/**
 * @brief Recomp (docs/MENU_PLAN.md) : début de l'image des pages vu par le dessin des pages, au bord
 *        gauche de la grande image en 3D (les lignes longues des options graphiques débordent dans les
 *        marges) ; les abscisses des pages y sont décalées de la marge (page_x).
 * @return Premier pixel de la ligne du haut de la bande, marge de gauche comprise.
 */
static uint8_t *page_origin(void)
{
    return g_menu_back_buffer - ft_menu_canvas_margin_x();
}

/**
 * @brief Abscisse d'une position de la bande du jeu dans l'image des pages (page_origin).
 * @param x Abscisse dans la bande.
 * @return Abscisse depuis page_origin.
 */
static int32_t page_x(int32_t x)
{
    return x + ft_menu_canvas_margin_x();
}

/**
 * @brief Ajoute la région de fond d'un texte de la largeur donnée, à la position (x, y) de l'écran.
 * @param x Abscisse du texte.
 * @param y Ordonnée du texte.
 * @param width Largeur du texte.
 * @param is_selected Non nul pour l'entrée choisie.
 */
static void append_text_region(int32_t x, int32_t y, int32_t width, int32_t is_selected)
{
    ft_gfx_append_region_node(x, y / FT_MENU_REGION_ROW_HEIGHT, width, y % FT_MENU_REGION_ROW_HEIGHT - 12,
                              is_selected);
}

/**
 * @brief Ajoute la région de fond d'un élément de page. Les coordonnées des pages sont relatives au centre de
 *        l'écran ; les régions sont décalées de 13 pixels vers la gauche.
 * @param x Abscisse de l'élément, depuis le centre.
 * @param y Ordonnée de l'élément, depuis le centre.
 * @param text Texte de l'élément.
 * @param font_index Police du texte.
 * @param is_selected Non nul pour l'entrée choisie.
 */
static void append_page_text_region(int32_t x, int32_t y, const char *text, int32_t font_index,
                                    int32_t is_selected)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];

    append_text_region(page_x(x + display->width / 2 - 13), y + display->height / 2,
                       ft_render_measure_lft_text_width(text, FT_MENU_FONT(font_index)), is_selected);
}

/* Régions de fond de la page affichée : libellé de chaque entrée, puis sa valeur choisie ou son champ
 * modifiable. Recomp : seulement les entrées affichées d'une page qui défile, décalées d'autant
 * (menu_scroll.h). */
static void append_page_regions(void)
{
    const FtMenuObjectRecord *page = (const FtMenuObjectRecord *)g_menu_snapshot_page;
    int32_t scroll_y = ft_menu_scroll_offset(page);
    int32_t item_index;

    for (item_index = 0; item_index < page->item_count; ++item_index) {
        const FtMenuItem *item = &page->items[item_index];
        const FtMenuTextElement *caption = item->captions;

        if (caption == 0 || !ft_menu_scroll_is_visible(page, item_index)) {
            continue;
        }
        if (caption->text != 0) {
            append_page_text_region(caption->x, caption->y + scroll_y, caption->text, caption->font_index, 0);
        }
        if (item->value != 0) {
            /* Libellés de la valeur choisie : une paire (choisie, non choisie) par valeur, après la
             * paire de l'entrée. */
            const FtMenuTextElement *value_caption = &item->captions[2 + 2 * (*item->value - item->minimum)];

            append_page_text_region(value_caption->x, value_caption->y + scroll_y, value_caption->text,
                                    value_caption->font_index, 1);
        } else if (item->value_field != 0) {
            const FtMenuValueField *field = item->value_field;
            const char *text;

            if (field->kind == 3) {
                text = (const char *)g_keyboard_scan_code_names[field->value[0]];
            } else {
                text = (const char *)field->value;
            }
            /* En mode deux joueurs, le fond est celui d'un nom de trois lettres en saisie. */
            if (g_menu_snapshot_player_mode == 1) {
                text = "WWW|";
            }
            append_page_text_region(field->x, field->y + scroll_y, text, field->selected_font_index, 1);
        }
    }
}

/**
 * @brief Texte centré sur l'écran (largeur 320), avec sa région de fond.
 * @param text Texte.
 * @param font_index Police du texte.
 * @param region_row Rangée de la région de fond.
 * @param region_offset Décalage vertical de la région dans sa rangée.
 * @param is_selected Non nul pour un texte choisi.
 * @param y Ordonnée du texte.
 */
static void draw_centered_prompt(const char *text, int32_t font_index, int32_t region_row,
                                 int32_t region_offset, int32_t is_selected, int32_t y)
{
    int32_t width = ft_render_measure_lft_text_width(text, FT_MENU_FONT(font_index));
    int32_t half_width = width / 2;

    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(page_x(147 - half_width), region_row, width, region_offset, is_selected);
    ft_gfx_render_region_node_chain_to_buffer(page_origin(), ft_menu_canvas_pitch());
    ft_render_lft_text(text, FT_MENU_FONT(font_index), page_x(160 - half_width), y);
}

/**
 * @brief Lignes centrées d'une page de calibrage, à partir de y = 70.
 * @param first_text Premier texte (FtTextId).
 * @param row_count Nombre de lignes : textes first_text à first_text + row_count - 1 de la langue.
 */
static void draw_calibration_lines(int32_t first_text, int32_t row_count)
{
    int32_t row;
    int32_t width;

    ft_gfx_reset_region_node_chain();
    for (row = 0; row < row_count; ++row) {
        width = ft_render_measure_lft_text_width(menu_text(first_text + row), FT_MENU_FONT(3));
        append_text_region(page_x(147 - width / 2), 70 + row * FT_MENU_REGION_ROW_HEIGHT, width, 1);
    }
    ft_gfx_render_region_node_chain_to_buffer(page_origin(), ft_menu_canvas_pitch());
    for (row = 0; row < row_count; ++row) {
        width = ft_render_measure_lft_text_width(menu_text(first_text + row), FT_MENU_FONT(3));
        ft_render_lft_text(menu_text(first_text + row), FT_MENU_FONT(3), page_x(160 - width / 2),
                           70 + row * FT_MENU_REGION_ROW_HEIGHT);
    }
}

/* Générique : quatre textes par phase de 168 unités de temps (titre, puis trois noms, -1 : aucun). */
#define FT_MENU_CREDITS_START 1080.0
#define FT_MENU_CREDITS_PHASE_LENGTH 168
#define FT_MENU_CREDITS_NAME_ROWS 3

/* Origine : 0x0040B6F0 RenderMainMenuScreen. */
/*
 * Dessine le menu principal dans l'image de fond des menus : régions de fond des libellés de la page
 * affichée et de ses valeurs, ou le générique, puis les messages (touche déjà affectée, confirmations,
 * calibrage des manettes et des pédales).
 */
void ft_app_render_main_menu_screen(void)
{
    const FtDisplayDimensions *display;
    const char *credits_title = 0;
    const char *credits_names[FT_MENU_CREDITS_NAME_ROWS];
    const int16_t *credits_phase = 0;
    int32_t is_credits;
    int32_t row;
    int32_t width;

    ft_gfx_process_sound_queue_if_enabled();
    ft_menu_canvas_clear(g_menu_back_buffer);
    if (g_menu_voice_timer != 0.0) {
        return;
    }

    display = &g_display_dimensions[g_gfx_display_mode_index];
    /* Recomp (docs/MENU_PLAN.md) : les pages prennent les marges de la grande image (listes en bas,
     * lignes longues sur les côtés), depuis son bord gauche (page_origin). */
    ft_render_configure_software_render_target(page_origin(), ft_menu_canvas_pitch(),
                                               display->width + 2 * ft_menu_canvas_margin_x(),
                                               display->height + ft_menu_canvas_margin(), 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;
    is_credits = g_menu_credits_time >= FT_MENU_CREDITS_START;

    ft_gfx_reset_region_node_chain();
    if (!is_credits) {
        append_page_regions();
        /* Recomp : les réglages d'un joueur ouverts remplacent la page (players_menu.h). */
        if (g_menu_is_key_conflict_shown == 0 && !ft_players_menu_is_settings_open() &&
            !ft_settings_menu_is_open() &&
            !ft_network_lobby_is_open()) {
            ft_gfx_render_region_node_chain_to_buffer(page_origin(), ft_menu_canvas_pitch());
            ft_app_submit_script_player_render_placements();
        }
    } else {
        /* Le titre en haut à gauche ; les noms à droite, de bas en haut (y = 123, 142, 161). */
        credits_phase = (const int16_t *)g_menu_credits_phases +
                        4 * ((int32_t)(g_menu_credits_time - FT_MENU_CREDITS_START) / FT_MENU_CREDITS_PHASE_LENGTH);
        if (credits_phase[0] >= 0) {
            credits_title = menu_text(credits_phase[0]);
            ft_gfx_append_region_node(page_x(11), 3, ft_render_measure_lft_text_width(credits_title, FT_MENU_FONT(1)), 5, 0);
        }
        for (row = 0; row < FT_MENU_CREDITS_NAME_ROWS; ++row) {
            int16_t name_id = credits_phase[FT_MENU_CREDITS_NAME_ROWS - row];

            if (name_id >= 0) {
                credits_names[row] = g_menu_credits_names[name_id];
                width = ft_render_measure_lft_text_width(credits_names[row], FT_MENU_FONT(3));
                append_text_region(page_x(283 - width), 123 + row * FT_MENU_REGION_ROW_HEIGHT, width, 1);
            }
        }
        ft_gfx_render_region_node_chain_to_buffer(page_origin(), ft_menu_canvas_pitch());

        if (credits_phase[0] >= 0) {
            ft_render_lft_text(credits_title, FT_MENU_FONT(1), page_x(24), 74);
        }
        for (row = 0; row < FT_MENU_CREDITS_NAME_ROWS; ++row) {
            if (credits_phase[FT_MENU_CREDITS_NAME_ROWS - row] >= 0) {
                width = ft_render_measure_lft_text_width(credits_names[row], FT_MENU_FONT(3));
                ft_render_lft_text(credits_names[row], FT_MENU_FONT(3), page_x(296 - width),
                                   123 + row * FT_MENU_REGION_ROW_HEIGHT);
            }
        }
        width = ft_render_measure_lft_text_width(menu_text(1), FT_MENU_FONT(6));
        ft_render_lft_text(menu_text(1), FT_MENU_FONT(6), page_x(160 - width / 2), 191);
    }

    if (!is_credits) {
        if (g_menu_is_key_conflict_shown != 0) {
            draw_centered_prompt(menu_text(0), 1, 4, 2, 0, 90);
        }
        if (g_menu_pages[FT_MENU_PAGE_QUIT_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(menu_text(47), 3, 3, 1, 1, 70);
        } else if (g_menu_pages[FT_MENU_PAGE_RESTORE_SETTINGS_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(menu_text(48), 3, 3, 1, 1, 70);
        } else if (g_menu_pages[FT_MENU_PAGE_RESET_GHOST_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(menu_text(49), 3, 3, 1, 1, 70);
        }
        if (g_menu_pages[FT_MENU_PAGE_PLAYER1_JOYSTICK_CALIBRATION] == g_menu_snapshot_page ||
            g_menu_pages[FT_MENU_PAGE_PLAYER2_JOYSTICK_CALIBRATION] == g_menu_snapshot_page) {
            draw_calibration_lines(30, 4);
        }
        if (g_menu_pages[FT_MENU_PAGE_PLAYER1_PEDALS_CALIBRATION] == g_menu_snapshot_page ||
            g_menu_pages[FT_MENU_PAGE_PLAYER2_PEDALS_CALIBRATION] == g_menu_snapshot_page) {
            draw_calibration_lines(40, 5);
        }
    }

    g_render_active_color_lookup_table = g_gfx_active_level_shadow_data;
    display = &g_display_dimensions[g_gfx_display_mode_index];
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, ft_menu_canvas_pitch(), display->width,
                                               display->height, 8);
}

#include "game/base_types.h"

extern void (__cdecl *g_menu_default_transition_callbacks[FT_MENU_TRANSITION_CALLBACK_COUNT])(int32_t unused, unsigned char code);


#define g_display_dimensions ((uint32_t (*)[2])&g_display_dimensions)
#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
#define g_race_color_lookup_table g_race_color_lookup_table
#define g_render_active_color_lookup_table g_render_active_color_lookup_table
#define g_gfx_active_level_shadow_data g_gfx_active_level_shadow_data
/* Origine : 0x0040C0B0 RenderRaceResults. */
/* Dessine les cinq lignes de résultats (place, nom, temps) du jeu de résultats choisi. */
void ft_app_render_race_results(void)
{
    const char *rank_labels[5] = {
        "1",
        "2",
        "3",
        "4",
        "5"
    };
    int row_index;
    int row_y;
    int row_number;
    int row_height;
    int next_row_y;
    uint32_t display_mode;

    display_mode = g_gfx_display_mode_index;
    ft_render_configure_software_render_target(g_menu_back_buffer, ft_menu_canvas_pitch(),
                                  (int)g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(int32_t)display_mode][1], 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;

    /* Sept jeux de résultats de 120 octets dans les réglages : cinq noms de quatre octets puis
     * cinq doubles. */
    if ((*(uint32_t *)&g_settings_menu.records_view_kind) == 0) {
        ft_gfx_reset_region_node_chain();
        row_y = 77;
        do {
            row_height = row_y % 19 - 12;
            next_row_y = row_y + 19;
            row_number = row_y / 19;
            ft_gfx_append_region_node(39, row_number, 15, row_height, 1);
            ft_gfx_append_region_node(81, row_number, 45, row_height, 1);
            ft_gfx_append_region_node(153, row_number, 102, row_height, 1);
            row_y = next_row_y;
        } while (row_y < 172);

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)(g_menu_back_buffer), ft_menu_canvas_pitch());
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            g_render_lft_font_slots[g_app_system_font_handles[2]].horizontal_alignment = 1;
            ft_render_lft_text(rank_labels[row_index], (*(uint32_t *)&g_app_system_font_handles[2]), 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].race.names[row_index],
                          (*(uint32_t *)&g_app_system_font_handles[2]), 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].race.times_s[row_index]),
                          (*(uint32_t *)&g_app_system_font_handles[2]), 217, row_y);
            g_render_lft_font_slots[g_app_system_font_handles[2]].horizontal_alignment = 0;
        }
    } else {
        ft_gfx_reset_region_node_chain();
        row_y = 77;
        do {
            row_height = row_y % 19 - 12;
            next_row_y = row_y + 19;
            row_number = row_y / 19;
            ft_gfx_append_region_node(39, row_number, 15, row_height, 1);
            ft_gfx_append_region_node(81, row_number, 45, row_height, 1);
            ft_gfx_append_region_node(153, row_number, 102, row_height, 1);
            row_y = next_row_y;
        } while (row_y < 172);

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)(g_menu_back_buffer), ft_menu_canvas_pitch());
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            g_render_lft_font_slots[g_app_system_font_handles[2]].horizontal_alignment = 1;
            ft_render_lft_text(rank_labels[row_index], (*(uint32_t *)&g_app_system_font_handles[2]), 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].lap.names[row_index],
                          (*(uint32_t *)&g_app_system_font_handles[2]), 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].lap.times_s[row_index]),
                          (*(uint32_t *)&g_app_system_font_handles[2]), 217, row_y);
            g_render_lft_font_slots[g_app_system_font_handles[2]].horizontal_alignment = 0;
        }
    }

    g_render_active_color_lookup_table = g_gfx_active_level_shadow_data;
    display_mode = g_gfx_display_mode_index;
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, ft_menu_canvas_pitch(),
                                  g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(int32_t)display_mode][1], 8);
}

#undef g_display_dimensions
#undef g_gfx_display_mode_index
#undef g_race_color_lookup_table
#undef g_render_active_color_lookup_table
#undef g_gfx_active_level_shadow_data


#define FT_RACE_RESULT_TIME_TEXT_BUFFER g_race_result_time_text_buffer
/* Origine : 0x0040C3F0 FormatDurationForRaceResults. */
/** @brief Écrit une durée pour les résultats (voir render_main_menu_screen.h). */
char *ft_app_format_duration_for_race_results(double elapsed_seconds)
{
    int32_t minutes;
    int32_t whole_seconds;
    int32_t seconds_in_minute;
    int32_t centiseconds;

    minutes = (int32_t)(elapsed_seconds * 0.016666666666666666);
    if (minutes > 99) {
        minutes = 99;
    }

    whole_seconds = (int32_t)elapsed_seconds;
    seconds_in_minute = whole_seconds - minutes * 60;
    centiseconds = (int32_t)(
        (elapsed_seconds - (double)whole_seconds) *
        100.0);

    sprintf(
        FT_RACE_RESULT_TIME_TEXT_BUFFER,
        "%.2d:%.2d:%.2d",
        minutes,
        seconds_in_minute,
        centiseconds);
    return FT_RACE_RESULT_TIME_TEXT_BUFFER;
}

#undef FT_RACE_RESULT_TIME_TEXT_BUFFER


/*
 * Isolated menu world-object preview renderer.
 *
 * Probable original compilation unit: 0x0040C470-0x0040C5E2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "game/base_types.h"

/* This existing declaration order preserves the preview's final SIB byte. */






#define FT_SOFTWARE_RENDER_STATE (&g_software_render_parameters)

#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
/* Origine : 0x0040C470 RenderMenuWorldObjectPreview. */
/**
 * @brief Dessine l'aperçu d'un objet du monde dans les menus (voiture qui tourne)
 *        (voir render_main_menu_screen.h).
 */
void ft_app_render_menu_world_object_preview(
    int32_t object_key,
    int32_t angle_delta,
    double preview_scale,
    int32_t x_offset,
    int32_t y_offset)
{
    /* Local order preserves the original lookup registers in MSVC 4.2. */
    int32_t slot_index;
    int display_width;
    FtAnimatedObjectTransform *object;
    int32_t converted_value;
    int selected_slot;
    const uint8_t *search_cursor;
    int32_t framebuffer_offset;
    uint8_t *framebuffer_origin;
    int32_t display_height;

    slot_index = 0;
    search_cursor = g_menu_car_placement_file + 8;
    do {
        if (*(const int32_t *)search_cursor == object_key) {
            selected_slot = slot_index;
            break;
        }
        search_cursor += 20;
        ++slot_index;
    } while (slot_index < 11);

    if (slot_index == 11) {
        selected_slot = 0;
    }

    g_software_render_parameters.command_list = g_world_record_pool_base;
    display_width =
        (int32_t)((FtDisplayDimensions *)g_display_dimensions)[g_gfx_display_mode_index].width;
    display_height =
        (int32_t)((FtDisplayDimensions *)g_display_dimensions)[g_gfx_display_mode_index].height;
    /* Recomp (docs/MENU_PLAN.md) : lignes de la longueur des images des menus. */
    framebuffer_offset = ft_menu_canvas_pitch() * y_offset;
    framebuffer_offset -= (display_height * ft_menu_canvas_pitch()) / 2;
    framebuffer_offset -= display_width / 2;
    framebuffer_origin = g_gfx_software_framebuffer + framebuffer_offset;
    --display_height;
    g_software_render_parameters.workspace_a = framebuffer_origin + x_offset;
    g_software_render_parameters.level_shadow_data = g_gfx_active_level_shadow_data;
    --display_width;
    g_software_render_parameters.workspace_b = framebuffer_origin + x_offset;

    converted_value =
        (int32_t)(240.0 / preview_scale +
               1000.0);
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_right = display_width;
    g_software_render_parameters.viewport_bottom = display_height;
    g_game_main_render_state_address->position[1] = (double)converted_value;

    converted_value =
        (int32_t)(-460.0 / preview_scale + 1000.0);
    g_game_main_render_state_address->position[2] = (double)converted_value;

    /* La voiture tourne sur elle-même ; elle est le seul objet proche de la vue. */
    object = &g_menu_world_object_records[selected_slot];
    object->angle_y += angle_delta;
    if (object->angle_y >= 3600) {
        object->angle_y -= 3600;
    }
    ft_scene_move_world_object(object);
    g_world_dword_pool1500[0] = object->spatial_object;
    g_game_main_render_state_address->near_object_count = 1;
    (*(int32_t *)&g_raster_clip_max_x_fixed) = 76800;
    /* Recomp (étape 8.2) : l'origine de l'aperçu est déplacée de (x_offset - largeur / 2,
     * y_offset - hauteur / 2) dans l'image (framebuffer_offset) ; la vue 3D l'est d'autant. En mode
     * 3D, la voiture est tracée par la carte graphique : la liste n'est pas tracée en logiciel et
     * l'image du fond est gardée pour le calque d'interface. */
    ft_render_scene_set_image_offset((int)(x_offset - (display_width + 1) / 2 + ft_menu_canvas_margin_x()),
                                     (int)ft_menu_canvas_image_y(y_offset - (display_height + 1) / 2));
    ft_scene_render_current_world_scene();
    ft_render_scene_set_image_offset(0, 0);
    if (ft_render_is_scene_3d()) {
        int32_t left = x_offset - (display_width + 1) / 2;
        int32_t top = y_offset - (display_height + 1) / 2;

        ft_raster_draw_command_list(FT_SOFTWARE_RENDER_STATE, 1);
        ft_render_mark_world_image(ft_menu_canvas_top(g_gfx_software_framebuffer), ft_menu_canvas_pitch(),
                                   (int)(left + ft_menu_canvas_margin_x()), (int)ft_menu_canvas_image_y(top),
                                   (int)(left + display_width + ft_menu_canvas_margin_x()),
                                   (int)ft_menu_canvas_image_y(top + display_height));
        return;
    }
    ft_app_submit_menu_software_render_state(FT_SOFTWARE_RENDER_STATE);
}

/* Origine : 0x0040C5F0 SubmitSoftwareRenderState40C5F0. */
/* Submit a software-render state to the rasterizer dispatcher.
 * Recomp (étape 8.2) : distributeur en C (raster/renderer/software_rasterizer_command_list.c). */
/**
 * @brief Passe une liste de commandes de rendu logiciel des menus au distributeur du rastériseur
 *        (render/software/raster/software_rasterizer_command_list.c) (voir render_main_menu_screen.h).
 */
int ft_app_submit_menu_software_render_state(const FtSoftwareRenderParameters *state)
{
    return ft_raster_draw_command_list(state, 0);
}

#undef g_menu_car_placement_file
#undef FT_SOFTWARE_RENDER_STATE
#undef g_gfx_display_mode_index

#include "game/data/absolute_symbols.h"

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/data/absolute_symbols.h"



#define FT_DISPLAY_DIMENSIONS ((FtDisplayDimensions *)g_display_dimensions)
#define FT_DISPLAY_MODE_INDEX g_gfx_display_mode_index
#define FT_SOFTWARE_RENDER_STATE (&g_software_render_parameters)
#define FT_VIEWPORT_LEFT (*(volatile int32_t *)&g_software_render_parameters.viewport_left)
#define FT_VIEWPORT_TOP (*(volatile int32_t *)&g_software_render_parameters.viewport_top)
#define FT_RASTERIZER_COORDINATE_LIMIT \
    (*(volatile int32_t *)&g_raster_clip_max_x_fixed)
#define FT_SEQUENCE_RECORD_INDEX g_render_sequence_record_index
#define FT_ACTIVE_LEVEL_SHADOW_DATA g_gfx_active_level_shadow_data
#define FT_SEQUENCE_RECORD_TABLE g_render_sequence_record_table
#define FT_SEQUENCE_FRAME_INDEX g_render_sequence_frame_index
#define FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE \
    g_render_sequence_record_table_byte_size
#define FT_RENDER_SHARED_WORKSPACE \
    g_software_render_shared_workspace
/* Origine : 0x0040C610 AdvanceAndSubmitSoftwareRenderFrame. */
/** Avance la séquence de rendu active et envoie son état au
 *  rendu logiciel. */
void ft_app_advance_and_submit_software_render_frame(void)
{
    int32_t *record_table;
    int32_t *record;
    int32_t record_index;
    int32_t record_offset;
    int32_t frame_index;
    int32_t command_index;
    uint32_t mode_index;
    uint8_t *workspace;

    (void)ft_gfx_process_sound_queue_if_enabled();

    record_index = FT_SEQUENCE_RECORD_INDEX;
    record_table = (int32_t *)FT_SEQUENCE_RECORD_TABLE;
    frame_index = FT_SEQUENCE_FRAME_INDEX;
    record_offset = record_index * 3;
    record = &record_table[record_offset];
    command_index = record[0] + frame_index;

    ++FT_SEQUENCE_FRAME_INDEX;
    if (record[1] == FT_SEQUENCE_FRAME_INDEX) {
        FT_SEQUENCE_FRAME_INDEX = 0;
        ++FT_SEQUENCE_RECORD_INDEX;
        if ((FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE / 12) ==
            FT_SEQUENCE_RECORD_INDEX) {
            FT_SEQUENCE_RECORD_INDEX = 0;
        }
    }

    FT_SOFTWARE_RENDER_STATE->command_list =
        ft_app_build_software_render_command_stream_by_index(command_index);
    workspace = FT_RENDER_SHARED_WORKSPACE;
    FT_SOFTWARE_RENDER_STATE->workspace_a = workspace;
    FT_SOFTWARE_RENDER_STATE->workspace_b = workspace;
    FT_SOFTWARE_RENDER_STATE->level_shadow_data = FT_ACTIVE_LEVEL_SHADOW_DATA;
    FT_VIEWPORT_LEFT = 0;
    FT_VIEWPORT_TOP = 0;
    mode_index = FT_DISPLAY_MODE_INDEX;
    FT_SOFTWARE_RENDER_STATE->viewport_right =
        (int32_t)FT_DISPLAY_DIMENSIONS[mode_index].width - 1;
    FT_SOFTWARE_RENDER_STATE->viewport_bottom =
        (int32_t)FT_DISPLAY_DIMENSIONS[mode_index].height - 1;
    FT_RASTERIZER_COORDINATE_LIMIT = 81664;
    ft_app_submit_menu_software_render_state(FT_SOFTWARE_RENDER_STATE);
}

#undef FT_DISPLAY_DIMENSIONS
#undef FT_DISPLAY_MODE_INDEX
#undef FT_SOFTWARE_RENDER_STATE
#undef FT_VIEWPORT_LEFT
#undef FT_VIEWPORT_TOP
#undef FT_RASTERIZER_COORDINATE_LIMIT
#undef FT_SEQUENCE_RECORD_INDEX
#undef FT_ACTIVE_LEVEL_SHADOW_DATA
#undef FT_SEQUENCE_RECORD_TABLE
#undef FT_SEQUENCE_FRAME_INDEX
#undef FT_SEQUENCE_RECORD_TABLE_BYTE_SIZE
#undef FT_RENDER_SHARED_WORKSPACE

#include "game/application/record_bank_initialization.h"
#include "game/application/record_bank_initialization_symbols.h"

#undef g_display_dimensions


/* Origine : 0x0040C6E0 InitializeInputDefaults. */
/*
 * Remet les réglages des menus (g_settings_menu) à leurs valeurs par défaut : options, voitures,
 * noms PL1 et PL2, touches des deux joueurs, langue française.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_input_defaults(void)
{
    int32_t index;
    g_settings_menu.version = 31;
    g_settings_menu.is_two_players = 0;
    g_settings_menu.game_mode = 0;
    g_settings_menu.difficulty = 0;
    g_settings_menu.is_ghost_car_enabled = 1;
    g_settings_menu.has_obstacles = 1;
    g_settings_menu.unused_after_obstacles = 1;
    g_settings_menu.participant_cars[0] = 0;
    g_settings_menu.participant_cars[1] = 2;
    g_settings_menu.participant_cars[2] = 3;
    g_settings_menu.participant_cars[3] = 4;
    g_settings_menu.participant_cars[4] = 5;
    g_settings_menu.participant_cars[5] = 7;
    g_settings_menu.participant_cars[6] = 8;
    g_settings_menu.participant_cars[7] = 8;
    g_settings_menu.unused_after_cars = 0;
    g_settings_menu.player_cars[0] = 0;
    g_settings_menu.player_cars[1] = 0;
    /* Neuf mots à 1 dans l'original : les huit boîtes de vitesses, puis celle du joueur 2. */
    for (index = 0; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_gearboxes[index] = 1;
    }
    g_settings_menu.player2_gearbox = 1;
    g_settings_menu.participant_names[0][0] = 'P';
    g_settings_menu.participant_names[0][1] = 'L';
    g_settings_menu.participant_names[0][2] = '1';
    g_settings_menu.participant_names[0][3] = 0;
    g_settings_menu.player2_name[0] = 'P';
    g_settings_menu.player2_name[1] = 'L';
    g_settings_menu.player2_name[2] = '2';
    g_settings_menu.player2_name[3] = 0;
    g_settings_menu.track_index = 0;
    g_settings_menu.cd_track = 0;
    g_settings_menu.is_cd_music_enabled = 1;
    g_settings_menu.sfx_volume = 10;
    g_settings_menu.screen_size = 3;
    g_settings_menu.view_size_index = 0;
    g_settings_menu.resolution = 0;
    g_settings_menu.is_mip_mapping_enabled = 0;
    g_settings_menu.has_perspective_polygons = 0;
    g_settings_menu.has_skid_marks = 1;
    g_settings_menu.has_smoke = 1;
    g_settings_menu.unused_after_smoke[0] = 2;
    g_settings_menu.unused_after_smoke[1] = 2;
    g_settings_menu.player_controls[0] = 0;
    g_settings_menu.player_controls[1] = 0;
    g_settings_menu.player_auto_accelerate[0] = 0;
    g_settings_menu.player_auto_accelerate[1] = 0;
    for (index = 0; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_order[index] = index;
    }
    g_settings_menu.unused_after_participant_count = 0;
    g_settings_menu.participant_controls[0] = 0;
    g_settings_menu.participant_count = 1;
    for (index = 1; index < FT_SETTINGS_PARTICIPANT_COUNT_MAX; ++index) {
        g_settings_menu.participant_controls[index] = 1;
    }
    g_settings_menu.key_bindings[0][0] = FT_KEY_LEFT; /* joueur 1, gauche : flèche gauche */
    g_settings_menu.key_bindings[0][1] = FT_KEY_RIGHT; /* joueur 1, droite : flèche droite */
    g_settings_menu.key_bindings[0][2] = FT_KEY_UP; /* joueur 1, accélérer : flèche haut */
    g_settings_menu.key_bindings[0][3] = FT_KEY_DOWN; /* joueur 1, freiner : flèche bas */
    g_settings_menu.key_bindings[0][4] = FT_KEY_SLASH; /* joueur 1, rapport + : / */
    g_settings_menu.key_bindings[0][5] = FT_KEY_PERIOD; /* joueur 1, rapport - : . */
    g_settings_menu.key_bindings[0][6] = FT_KEY_RSHIFT; /* joueur 1, turbo : Maj droite */
    g_settings_menu.key_bindings[0][7] = FT_KEY_APOSTROPHE; /* joueur 1, rétroviseur : ' */
    g_settings_menu.key_bindings[1][0] = FT_KEY_C; /* joueur 2, gauche : C */
    g_settings_menu.key_bindings[1][1] = FT_KEY_B; /* joueur 2, droite : B */
    g_settings_menu.key_bindings[1][2] = FT_KEY_F; /* joueur 2, accélérer : F */
    g_settings_menu.key_bindings[1][3] = FT_KEY_V; /* joueur 2, freiner : V */
    g_settings_menu.key_bindings[1][4] = FT_KEY_LSHIFT; /* joueur 2, rapport + : Maj gauche */
    g_settings_menu.key_bindings[1][5] = FT_KEY_LCTRL; /* joueur 2, rapport - : Ctrl gauche */
    g_settings_menu.key_bindings[1][6] = FT_KEY_Z; /* joueur 2, turbo : Z */
    g_settings_menu.key_bindings[1][7] = FT_KEY_S; /* joueur 2, rétroviseur : S */
    g_settings_menu.unused_after_key_bindings[0] = 0;
    g_settings_menu.unused_after_key_bindings[1] = 0;
    g_settings_menu.unused_texts[0][0] = 'G';
    g_settings_menu.unused_texts[0][1] = '1';
    g_settings_menu.unused_texts[0][2] = 0;
    g_settings_menu.unused_texts[1][0] = '1';
    g_settings_menu.unused_texts[1][1] = '2';
    g_settings_menu.unused_texts[1][2] = 0;
    g_settings_menu.records_view_track = 0;
    g_settings_menu.records_view_kind = 0;
    /* Harnais (commande « unlock ») : tout ouvert, comme après les victoires du championnat. */
    g_settings_menu.unlocked_bonus_car_count = ft_harness_is_unlocked() ? 3 : 0;
    g_settings_menu.is_last_bonus_car_unlocked = ft_harness_is_unlocked() ? 1 : 0;
    g_settings_menu.cleared_on_menu_reset = 0;
    /* La version française imposait la langue 5 (ft_language_current : choix, système, anglais). */
    g_settings_menu.language = ft_language_current();
}

