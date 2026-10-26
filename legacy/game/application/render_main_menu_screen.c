/*
 * Main-menu screen, race results, previews and input defaults (0x0040B6F0-0x0040C926).
 *
 * Original file proven by its constant pool, 0x00479268-0x0047929F
 * (0.0, 1080.0, 1/60, 100.0, 240.0, 1000.0, -460.0): 0.0, 1080.0 and 240.0 are
 * also kept by the preceding file and 1000.0 by the next one (0x004792A8).
 * No duplicate separates its routines; 0040C0B0, 0040C610 and 0040C6E0 use no
 * constant.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "application/render_main_menu_screen.h"
#include "renderer/sprite_descriptor.h"
#include "application/menu_object_records.h"
#include "application/script_player_runtime.h"
#include "renderer/world_scene.h"
#include "renderer/lft_font.h"
#include "renderer/graphics_dispatch.h"
#include "settings/game_settings.h"
#include "renderer/software_render_parameters.h"
#include "renderer/software_rasterizer_command_list.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"
#include "application/process_main_menu_input_and_state.h"
#include "application/update_and_render_main_menu.h"
#include "application/menu_text_tables.h"

#include "base_types.h"
#include "application/menu_pages.h"

#include "base_types.h"

#include "base_types.h"

void *memset(void *, int, unsigned int);

extern FtSoftwareRendererResourceHandle *g_menu_credits_second_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;

extern unsigned char * g_gfx_software_framebuffer;
extern int16_t g_menu_snapshot_player_mode;

 /* 00403D10 */

#include <math.h>
#include <stdio.h>
#include "base_types.h"



extern void ft_gfx_reset_region_node_chain(void);
extern void ft_gfx_append_region_node(int x, int logical_row, int width,
    int vertical_offset, int remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(unsigned char *target_base,
    int row_stride_bytes);



extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern int32_t g_menu_car_carousel_direction;
extern int32_t g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern int32_t g_menu_cd_check_timer;
extern int32_t g_menu_language_index;


extern FtAddress32 g_race_color_lookup_table;

extern FtAddress32 g_render_active_color_lookup_table;

extern int32_t g_app_system_font_handles[8];

extern uint8_t g_menu_credits_phases[128];


/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <string.h>

#include "base_types.h"

extern int32_t g_menu_voice_first_handle;
extern int32_t g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern int32_t g_menu_applied_cd_volume;

/* Ordre de déclaration hérité du decomp, où il réglait le code produit par MSVC 4.2 ;
 * sans effet sur le comportement. */
extern int32_t g_menu_local_ready_state;
extern double g_menu_credits_time;
extern int32_t g_menu_frontend_result;



extern int32_t g_menu_is_loaded;
extern int32_t g_menu_is_track_picture_dirty;
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern int32_t g_menu_is_key_conflict_shown;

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

/* Ajoute la région de fond d'un texte de la largeur donnée, à la position (x, y) de l'écran. */
static void append_text_region(int32_t x, int32_t y, int32_t width, int32_t is_selected)
{
    ft_gfx_append_region_node(x, y / FT_MENU_REGION_ROW_HEIGHT, width, y % FT_MENU_REGION_ROW_HEIGHT - 12,
                              is_selected);
}

/* Ajoute la région de fond d'un élément de page. Les coordonnées des pages sont relatives au centre
 * de l'écran ; les régions sont décalées de 13 pixels vers la gauche. */
static void append_page_text_region(int32_t x, int32_t y, const char *text, int32_t font_index,
                                    int32_t is_selected)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];

    append_text_region(x + display->width / 2 - 13, y + display->height / 2,
                       ft_render_measure_lft_text_width(text, FT_MENU_FONT(font_index)), is_selected);
}

/* Régions de fond de la page affichée : libellé de chaque entrée, puis sa valeur choisie ou son champ
 * modifiable. */
static void append_page_regions(void)
{
    const FtMenuObjectRecord *page = (const FtMenuObjectRecord *)g_menu_snapshot_page;
    int32_t item_index;

    for (item_index = 0; item_index < page->item_count; ++item_index) {
        const FtMenuItem *item = &page->items[item_index];
        const FtMenuTextElement *caption = item->captions;

        if (caption == 0) {
            continue;
        }
        if (caption->text != 0) {
            append_page_text_region(caption->x, caption->y, caption->text, caption->font_index, 0);
        }
        if (item->value != 0) {
            /* Libellés de la valeur choisie : une paire (choisie, non choisie) par valeur, après la
             * paire de l'entrée. */
            const FtMenuTextElement *value_caption = &item->captions[2 + 2 * (*item->value - item->minimum)];

            append_page_text_region(value_caption->x, value_caption->y, value_caption->text,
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
            append_page_text_region(field->x, field->y, text, field->selected_font_index, 1);
        }
    }
}

/* Texte centré sur l'écran (largeur 320), avec sa région de fond. */
static void draw_centered_prompt(const char *text, int32_t font_index, int32_t region_row,
                                 int32_t region_offset, int32_t is_selected, int32_t y)
{
    int32_t width = ft_render_measure_lft_text_width(text, FT_MENU_FONT(font_index));
    int32_t half_width = width / 2;

    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(147 - half_width, region_row, width, region_offset, is_selected);
    ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, g_display_dimensions[g_gfx_display_mode_index].width);
    ft_render_lft_text(text, FT_MENU_FONT(font_index), 160 - half_width, y);
}

/* Lignes centrées d'une page de calibrage : textes first_text à first_text + row_count - 1 de la
 * langue, à partir de y = 70. */
static void draw_calibration_lines(int32_t first_text, int32_t row_count)
{
    const char *const *texts = g_menu_texts_by_language.texts[g_menu_language_index];
    int32_t row;
    int32_t width;

    ft_gfx_reset_region_node_chain();
    for (row = 0; row < row_count; ++row) {
        width = ft_render_measure_lft_text_width(texts[first_text + row], FT_MENU_FONT(3));
        append_text_region(147 - width / 2, 70 + row * FT_MENU_REGION_ROW_HEIGHT, width, 1);
    }
    ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, g_display_dimensions[g_gfx_display_mode_index].width);
    for (row = 0; row < row_count; ++row) {
        width = ft_render_measure_lft_text_width(texts[first_text + row], FT_MENU_FONT(3));
        ft_render_lft_text(texts[first_text + row], FT_MENU_FONT(3), 160 - width / 2,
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
    const char *const *texts;
    const char *credits_title = 0;
    const char *credits_names[FT_MENU_CREDITS_NAME_ROWS];
    const int16_t *credits_phase = 0;
    int32_t is_credits;
    int32_t row;
    int32_t width;

    ft_gfx_process_sound_queue_if_enabled();
    memset(g_menu_back_buffer, 0, 64000);
    if (g_menu_voice_timer != 0.0) {
        return;
    }

    display = &g_display_dimensions[g_gfx_display_mode_index];
    ft_render_configure_software_render_target(g_menu_back_buffer, display->width, display->width, display->height, 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;
    texts = g_menu_texts_by_language.texts[g_menu_language_index];
    is_credits = g_menu_credits_time >= FT_MENU_CREDITS_START;

    ft_gfx_reset_region_node_chain();
    if (!is_credits) {
        append_page_regions();
        if (g_menu_is_key_conflict_shown == 0) {
            ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, display->width);
            ft_app_submit_script_player_render_placements();
        }
    } else {
        /* Le titre en haut à gauche ; les noms à droite, de bas en haut (y = 123, 142, 161). */
        credits_phase = (const int16_t *)g_menu_credits_phases +
                        4 * ((int32_t)(g_menu_credits_time - FT_MENU_CREDITS_START) / FT_MENU_CREDITS_PHASE_LENGTH);
        if (credits_phase[0] >= 0) {
            credits_title = texts[credits_phase[0]];
            ft_gfx_append_region_node(11, 3, ft_render_measure_lft_text_width(credits_title, FT_MENU_FONT(1)), 5, 0);
        }
        for (row = 0; row < FT_MENU_CREDITS_NAME_ROWS; ++row) {
            int16_t name_id = credits_phase[FT_MENU_CREDITS_NAME_ROWS - row];

            if (name_id >= 0) {
                credits_names[row] = g_menu_texts_by_language.credits_names[name_id];
                width = ft_render_measure_lft_text_width(credits_names[row], FT_MENU_FONT(3));
                append_text_region(283 - width, 123 + row * FT_MENU_REGION_ROW_HEIGHT, width, 1);
            }
        }
        ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, display->width);

        if (credits_phase[0] >= 0) {
            ft_render_lft_text(credits_title, FT_MENU_FONT(1), 24, 74);
        }
        for (row = 0; row < FT_MENU_CREDITS_NAME_ROWS; ++row) {
            if (credits_phase[FT_MENU_CREDITS_NAME_ROWS - row] >= 0) {
                width = ft_render_measure_lft_text_width(credits_names[row], FT_MENU_FONT(3));
                ft_render_lft_text(credits_names[row], FT_MENU_FONT(3), 296 - width,
                                   123 + row * FT_MENU_REGION_ROW_HEIGHT);
            }
        }
        width = ft_render_measure_lft_text_width(texts[1], FT_MENU_FONT(6));
        ft_render_lft_text(texts[1], FT_MENU_FONT(6), 160 - width / 2, 191);
    }

    if (!is_credits) {
        if (g_menu_is_key_conflict_shown != 0) {
            draw_centered_prompt(texts[0], 1, 4, 2, 0, 90);
        }
        if (g_menu_pages[FT_MENU_PAGE_QUIT_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(texts[47], 3, 3, 1, 1, 70);
        } else if (g_menu_pages[FT_MENU_PAGE_RESTORE_SETTINGS_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(texts[48], 3, 3, 1, 1, 70);
        } else if (g_menu_pages[FT_MENU_PAGE_RESET_GHOST_CONFIRMATION] == g_menu_snapshot_page) {
            draw_centered_prompt(texts[49], 3, 3, 1, 1, 70);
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
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, display->width, display->width,
                                               display->height, 8);
}

/*
 * Draws the five race result rows into the software framebuffer.
 *
 * Probable original compilation unit: 0x0040C0B0-0x0040C3E3
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

extern int32_t g_render_lft_font_slots[13093];
extern void (__cdecl *g_menu_default_transition_callbacks[5])(int32_t unused, unsigned char code);


#define g_display_dimensions ((uint32_t (*)[2])&g_display_dimensions)
#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
#define g_gfx_software_framebuffer (*(uint32_t *)&g_gfx_software_framebuffer)
#define g_race_color_lookup_table g_race_color_lookup_table
#define g_render_active_color_lookup_table g_render_active_color_lookup_table
#define g_gfx_active_level_shadow_data g_gfx_active_level_shadow_data
/* Origine : 0x0040C0B0 RenderRaceResults. */
/*
 * Draws the five race result ranks, names and elapsed times using the
 * selected result record set.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_render_race_results(void)
{
    const char *rank_labels[5] = {
        "1",
        "2",
        "3",
        "4",
        "5"
    };
    /* Rank before ordinate preserves the original EBX/ESI allocation. */
    int row_index;
    int row_y;
    int row_number;
    int row_height;
    int next_row_y;
    uint32_t display_mode;

    /* Capture the mode once, as in the original. Keeping the dimension
     * reads in the arguments preserves MSVC 4.2's buffer load and the
     * second text-loop preheader; separate width/height locals reorder it. */
    display_mode = g_gfx_display_mode_index;
    ft_render_configure_software_render_target(g_menu_back_buffer,
                                  (int)g_display_dimensions[display_mode][0],
                                  (int)g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(int32_t)display_mode][1], 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;

    /* Seven 120-byte result sets live in the serialized configuration.
     * Each variant has five four-byte names followed by five doubles.
     * Keep a fresh selector and font read for each text call. */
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

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)(g_menu_back_buffer),
                                      g_display_dimensions[g_gfx_display_mode_index][0]);
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            ((int32_t *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)))[(*(uint32_t *)&g_app_system_font_handles[2]) * 400] = 1;
            ft_render_lft_text(rank_labels[row_index], (*(uint32_t *)&g_app_system_font_handles[2]), 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].race.names[row_index],
                          (*(uint32_t *)&g_app_system_font_handles[2]), 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].race.times_s[row_index]),
                          (*(uint32_t *)&g_app_system_font_handles[2]), 217, row_y);
            ((int32_t *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)))[(*(uint32_t *)&g_app_system_font_handles[2]) * 400] = 0;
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

        ft_gfx_render_region_node_chain_to_buffer((unsigned char *)(g_menu_back_buffer),
                                      g_display_dimensions[g_gfx_display_mode_index][0]);
        for (row_index = 0; row_index < 5; ++row_index) {
            row_y = 77 + row_index * 19;
            ((int32_t *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)))[(*(uint32_t *)&g_app_system_font_handles[2]) * 400] = 1;
            ft_render_lft_text(rank_labels[row_index], (*(uint32_t *)&g_app_system_font_handles[2]), 59, row_y);
            ft_render_lft_text(g_settings_menu.track_records[g_settings_menu.records_view_track].lap.names[row_index],
                          (*(uint32_t *)&g_app_system_font_handles[2]), 116, row_y);
            ft_render_lft_text(ft_app_format_duration_for_race_results(
                              g_settings_menu.track_records[g_settings_menu.records_view_track].lap.times_s[row_index]),
                          (*(uint32_t *)&g_app_system_font_handles[2]), 217, row_y);
            ((int32_t *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)))[(*(uint32_t *)&g_app_system_font_handles[2]) * 400] = 0;
        }
    }

    g_render_active_color_lookup_table = g_gfx_active_level_shadow_data;
    display_mode = g_gfx_display_mode_index;
    ft_render_configure_software_render_target(g_gfx_software_framebuffer,
                                  g_display_dimensions[display_mode][0],
                                  g_display_dimensions[display_mode][0],
                                  g_display_dimensions[(int32_t)display_mode][1], 8);
}

#undef g_display_dimensions
#undef g_gfx_display_mode_index
#undef g_gfx_software_framebuffer
#undef g_race_color_lookup_table
#undef g_render_active_color_lookup_table
#undef g_gfx_active_level_shadow_data

extern int sprintf(char *destination, const char *format, ...);

extern char g_race_result_time_text_buffer[32];
#define FT_RACE_RESULT_TIME_TEXT_BUFFER g_race_result_time_text_buffer
/* Origine : 0x0040C3F0 FormatDurationForRaceResults. */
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
#include "base_types.h"

/* This existing declaration order preserves the preview's final SIB byte. */
extern FtAddress32 g_menu_world_object_records;

extern FtAddress32 g_world_record_pool_base;



extern FtAddress32 g_game_main_render_state_address;

extern FtAddress32 g_world_dword_pool1500;

#define FT_SOFTWARE_RENDER_STATE \
    ((FtMenuPreviewRenderState *)&g_software_render_parameters.world_record_pool_base)

#define g_gfx_software_framebuffer (*(FtAddress32 *)&g_gfx_software_framebuffer)
#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
/* Origine : 0x0040C470 RenderMenuWorldObjectPreview. */
/*
 * Selects a menu world-object slot, prepares a centered software-render
 * viewport, updates the preview object transform and submits one render pass.
 *
 * Parameters:
 *   object_key: key searched in the menu preview table.
 *   angle_delta: value added to the selected object field at offset 20.
 *   preview_scale: divisor used for the two render-state double fields.
 *   x_offset: framebuffer byte offset added after centering.
 *   y_offset: framebuffer row multiplier before centering.
 * Returns: nothing.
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
    FtAddress32 object_records;
    int32_t converted_value;
    int selected_slot;
    FtAddress32 search_cursor;
    int32_t framebuffer_offset;
    FtAddress32 framebuffer_origin;
    int32_t object_offset;
    int32_t display_height;

    slot_index = 0;
    search_cursor = g_menu_car_placement_file + 8;
    do {
        if (*(int32_t *)(uintptr_t)search_cursor == object_key) {
            selected_slot = slot_index;
            break;
        }
        search_cursor += 20;
        ++slot_index;
    } while (slot_index < 11);

    if (slot_index == 11) {
        selected_slot = 0;
    }

    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
    display_width =
        (int32_t)((FtDisplayDimensions *)g_display_dimensions)[g_gfx_display_mode_index].width;
    display_height =
        (int32_t)((FtDisplayDimensions *)g_display_dimensions)[g_gfx_display_mode_index].height;
    framebuffer_offset = display_width * y_offset;
    framebuffer_offset -= (display_height * display_width) / 2;
    framebuffer_offset -= display_width / 2;
    framebuffer_origin = g_gfx_software_framebuffer + framebuffer_offset;
    /* Keep the final X addition in the publications, and the viewport fields
     * in address order: MSVC 4.2 then retains the original store schedule. */
    --display_height;
    g_software_render_parameters.workspace_a = framebuffer_origin + x_offset;
    g_software_render_parameters.level_shadow_data = g_gfx_active_level_shadow_data;
    --display_width;
    g_software_render_parameters.workspace_b = framebuffer_origin + x_offset;

    /* The literals at 00479290/00479298 let MSVC overlap the second division
     * with the first conversion; byte-block views inhibit that schedule. */
    converted_value =
        (int32_t)(240.0 / preview_scale +
               1000.0);
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_right = display_width;
    g_software_render_parameters.viewport_bottom = display_height;
    *(double *)(uintptr_t)(g_game_main_render_state_address + 8) =
        (double)converted_value;

    converted_value =
        (int32_t)(-460.0 / preview_scale + 1000.0);
    *(double *)(uintptr_t)(g_game_main_render_state_address + 16) =
        (double)converted_value;

    object_offset = selected_slot << 5;
    object_records = g_menu_world_object_records;
    *(int32_t *)(uintptr_t)(object_records + object_offset + 20) += angle_delta;
    object_records = g_menu_world_object_records;
    if (*(int32_t *)(uintptr_t)(object_records + object_offset + 20) >= 3600) {
        *(int32_t *)(uintptr_t)(object_records + object_offset + 20) -= 3600;
    }

    ft_scene_move_world_object((void *)(uintptr_t)(g_menu_world_object_records + object_offset));
    *(FtAddress32 *)(uintptr_t)g_world_dword_pool1500 =
        *(FtAddress32 *)(uintptr_t)(g_menu_world_object_records + object_offset);
    *(int32_t *)(uintptr_t)(g_game_main_render_state_address + 96) = 1;
    (*(int32_t *)&g_raster_clip_max_x_fixed) = 76800;
    /* Recomp (étape 8.2) : l'origine de l'aperçu est déplacée de (x_offset - largeur / 2,
     * y_offset - hauteur / 2) dans l'image (framebuffer_offset) ; la vue 3D l'est d'autant. En mode
     * 3D, la voiture est tracée par la carte graphique : la liste n'est pas tracée en logiciel et
     * l'image du fond est gardée pour le calque d'interface. */
    ft_render_scene_set_image_offset((int)(x_offset - (display_width + 1) / 2),
                                     (int)(y_offset - (display_height + 1) / 2));
    ft_scene_render_current_world_scene();
    ft_render_scene_set_image_offset(0, 0);
    if (ft_render_is_scene_3d()) {
        int32_t left = x_offset - (display_width + 1) / 2;
        int32_t top = y_offset - (display_height + 1) / 2;

        ft_raster_draw_command_list(FT_SOFTWARE_RENDER_STATE, 1);
        ft_render_mark_world_image((const unsigned char *)(uintptr_t)g_gfx_software_framebuffer, display_width + 1,
                                   (int)left, (int)top, (int)(left + display_width), (int)(top + display_height));
        return;
    }
    ft_app_submit_menu_software_render_state((FtAddress32 *)FT_SOFTWARE_RENDER_STATE);
}

/* Origine : 0x0040C5F0 SubmitSoftwareRenderState40C5F0. */
/* Submit a software-render state to the rasterizer dispatcher.
 * Recomp (étape 8.2) : distributeur en C (raster/renderer/software_rasterizer_command_list.c). */
int ft_app_submit_menu_software_render_state(FtAddress32 *state)
{
    return ft_raster_draw_command_list(state, 0);
}

#undef g_menu_car_placement_file
#undef FT_SOFTWARE_RENDER_STATE
#undef g_gfx_software_framebuffer
#undef g_gfx_display_mode_index

#include "reconstruction/absolute_symbols.h"

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "reconstruction/absolute_symbols.h"


extern uint32_t g_gfx_display_mode_index;
extern int32_t g_raster_clip_max_x_fixed;
extern int32_t g_render_sequence_record_index;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern FtAddress32 g_render_sequence_record_table;
extern int32_t g_render_sequence_frame_index;
extern int32_t g_render_sequence_record_table_byte_size;
extern FtAddress32 g_software_render_shared_workspace;

#define FT_DISPLAY_DIMENSIONS ((FtDisplayDimensions *)g_display_dimensions)
#define FT_DISPLAY_MODE_INDEX g_gfx_display_mode_index
#define FT_SOFTWARE_RENDER_STATE \
    ((FtSoftwareRenderState *)&g_software_render_parameters.world_record_pool_base)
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
/* Advance one frame, wrap the sequence, then submit the viewport and buffers.
 * Parameters: none. Returns: nothing.
 */
void ft_app_advance_and_submit_software_render_frame(void)
{
    int32_t *record_table;
    int32_t *record;
    int32_t record_index;
    int32_t record_offset;
    int32_t frame_index;
    int32_t command_index;
    uint32_t mode_index;
    FtAddress32 workspace;

    (void)ft_gfx_process_sound_queue_if_enabled();

    record_index = FT_SEQUENCE_RECORD_INDEX;
    record_table = (int32_t *)(uintptr_t)FT_SEQUENCE_RECORD_TABLE;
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

    FT_SOFTWARE_RENDER_STATE->command_stream =
        ft_app_build_software_render_command_stream_by_index(command_index);
    /* Preserve the workspace read after the command/shadow stores. */
    workspace = *(FtAddress32 *)&FT_RENDER_SHARED_WORKSPACE;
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
    /* This source position preserves MSVC 4.2 scheduling of the final push. */
    FT_RASTERIZER_COORDINATE_LIMIT = 81664;
    ft_app_submit_menu_software_render_state((FtAddress32 *)FT_SOFTWARE_RENDER_STATE);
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

#include "application/record_bank_initialization.h"
#include "application/record_bank_initialization_symbols.h"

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
    g_settings_menu.key_bindings[0][0] = 0xcb; /* joueur 1, gauche : flèche gauche */
    g_settings_menu.key_bindings[0][1] = 0xcd; /* joueur 1, droite : flèche droite */
    g_settings_menu.key_bindings[0][2] = 0xc8; /* joueur 1, accélérer : flèche haut */
    g_settings_menu.key_bindings[0][3] = 0xd0; /* joueur 1, freiner : flèche bas */
    g_settings_menu.key_bindings[0][4] = 0x35; /* joueur 1, rapport + : / */
    g_settings_menu.key_bindings[0][5] = 0x34; /* joueur 1, rapport - : . */
    g_settings_menu.key_bindings[0][6] = 0x36; /* joueur 1, turbo : Maj droite */
    g_settings_menu.key_bindings[0][7] = 0x28; /* joueur 1, rétroviseur : ' */
    g_settings_menu.key_bindings[1][0] = 0x2e; /* joueur 2, gauche : C */
    g_settings_menu.key_bindings[1][1] = 0x30; /* joueur 2, droite : B */
    g_settings_menu.key_bindings[1][2] = 0x21; /* joueur 2, accélérer : F */
    g_settings_menu.key_bindings[1][3] = 0x2f; /* joueur 2, freiner : V */
    g_settings_menu.key_bindings[1][4] = 0x2a; /* joueur 2, rapport + : Maj gauche */
    g_settings_menu.key_bindings[1][5] = 0x1d; /* joueur 2, rapport - : Ctrl gauche */
    g_settings_menu.key_bindings[1][6] = 0x2c; /* joueur 2, turbo : Z */
    g_settings_menu.key_bindings[1][7] = 0x1f; /* joueur 2, rétroviseur : S */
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
    g_settings_menu.unlocked_bonus_car_count = 0;
    g_settings_menu.is_last_bonus_car_unlocked = 0;
    g_settings_menu.cleared_on_menu_reset = 0;
    g_settings_menu.language = 5;
}

