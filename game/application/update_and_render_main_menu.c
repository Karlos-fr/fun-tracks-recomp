/*
 * Main-menu frame update and software resource drawing (0x00409F90-0x0040B6E2).
 *
 * Original file proven by its constant pool, 0x004791B0-0x00479267
 * (1080.0, 0.0, 1278.0 ... 240.0, with a float 0.0f): 1080.0, 0.0 and 1278.0
 * are also kept by the preceding file, 0.0, 1080.0 and 240.0 by the next one.
 * 0040B670 and 0040B6A0 use no constant and stay with 00409F90.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/application/update_and_render_main_menu.h"
#include "game/renderer/display_menu_runtime.h"
#include "game/application/menu_object_records.h"
#include "game/application/multiplayer_sync.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/renderer/indexed_rect_composite.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/render_main_menu_screen.h"
#include "game/audio/cd_audio.h"
#include "game/application/menu_text_tables.h"
#include "game/application/game_lifecycle_graphics.h"

#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_network_session.h"

#include "game/base_types.h"

extern int sprintf(char *destination, const char *format, ...);

#include "game/data/absolute_symbols.h"

extern int32_t g_menu_needs_redraw;
extern int32_t g_menu_available_car_indices[11];
extern int32_t g_menu_is_track_picture_refresh_requested;
extern int32_t g_menu_available_car_count;

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/data/absolute_symbols.h"


extern uint32_t g_gfx_display_mode_index;
extern uint8_t *g_gfx_active_level_shadow_data;
extern uint8_t *g_software_render_shared_workspace;

/*
 * Processes runtime input for the main menu and related menu states.
 *
 * Probable original compilation unit: 0x004095F0-0x00409ED0
 * Compiler profile: MSVC 4.2 /O2
 */

extern int32_t g_menu_local_ready_state;
extern double g_menu_credits_time;
extern int32_t g_menu_frontend_result;
extern FtSoftwareRendererResourceHandle *g_menu_credits_second_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_car_picture_sprite;
extern uint8_t *g_menu_car_pictures;
extern double g_menu_voice_timer;
/* Storage owners referenced by address (no original number left in code).
 * MSVC 4.2 allocates registers from the count of names declared before a
 * routine: each new name here is balanced by a removed unused one or by a
 * parameter of FtRaceResultsCompilationContext (see the unit manifest). */
/* This declaration order restores the menu-gate loads and the secondary-list
 * owner reload under MSVC 4.2 /O2 /G5; all neighboring bodies stay unchanged. */

extern uint8_t *g_gfx_software_framebuffer;
extern int16_t g_menu_snapshot_player_mode;

extern double g_menu_frame_time_step;
extern uint8_t *g_menu_white_palette;
extern int32_t g_menu_network_ready_state;


 /* 00403D10 */

#define g_menu_needs_redraw (*(int *)&g_menu_needs_redraw)
#define g_menu_available_car_count (*(int *)&g_menu_available_car_count)
#define g_menu_is_track_picture_refresh_requested (*(int *)&g_menu_is_track_picture_refresh_requested)

#undef g_menu_needs_redraw
#undef g_menu_available_car_count
#undef g_menu_is_track_picture_refresh_requested

#include <math.h>
#include <stdio.h>
#include "game/base_types.h"

/*
 * Mise a jour et rendu de l'ecran principal de menu.
 *
 * Probable original compilation unit: 0x00409F90-0x0040B6A0
 * Known local compiler profile: MSVC 4.2 /O2 /G5
 */



extern void ft_gfx_reset_region_node_chain(void);
extern void ft_gfx_append_region_node(int x, int logical_row, int width,
    int vertical_offset, int remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(unsigned char *target_base,
    int row_stride_bytes);


extern double g_frame_delta_time;

extern int32_t g_application_clock_milliseconds;

extern int32_t g_net_active_direct_play_player_count;

#include "platform/engine/joystick_devices.h"
extern int32_t g_menu_is_page_changed;
extern int32_t g_menu_is_loaded;
extern int32_t g_menu_is_track_picture_dirty;
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
extern uint8_t *g_menu_car_select_pictures;
extern int32_t g_menu_is_key_conflict_shown;
extern FtSpriteDescriptor g_menu_resource_descriptor;

extern uint8_t *g_menu_track_sprites;
extern FtSoftwareRendererResourceHandle *g_menu_credits_first_sprite;
extern int32_t g_menu_is_settings_saved;

extern double g_menu_preview_phase;
extern int32_t g_menu_car_mesh_file_size;
extern int32_t g_menu_voice_first_handle;
extern int32_t g_menu_voice_second_handle;
extern uint8_t *g_menu_back_buffer;
extern int32_t g_menu_applied_cd_volume;
extern int32_t g_menu_frame_tick;
extern int32_t g_menu_car_spin_time;
extern uint8_t *g_menu_intro_videos[6];
extern FtSoftwareRendererResourceHandle *g_menu_car_select_sprite;
extern uint8_t *g_menu_car_mesh_file;
extern uint8_t *g_menu_script_file;
extern int32_t g_menu_car_carousel_direction;
extern int32_t g_menu_skip_frontend_update;
extern uint8_t *g_menu_car_placement_file;
extern int32_t g_menu_cd_check_timer;
extern int32_t g_menu_language_index;
extern uint8_t *g_menu_blend_palette;
extern int32_t g_menu_selector_spin_time;

extern double g_menu_intro_frame_time;
extern int32_t g_menu_page_entry_frame_count;
extern int32_t g_menu_intro_frame_index;

extern double g_menu_start_race_fade_time;
extern int32_t g_net_session_mode;
extern uint8_t *g_race_color_lookup_table;

extern uint8_t *g_render_active_color_lookup_table;

extern int32_t g_app_system_font_handles[8];
extern uint8_t g_menu_default_key_commands[256];
extern uint8_t g_menu_key_commands[256];
extern FtSoftwareRendererResourceHandle *g_app_shutdown_renderer_handles[4];

extern int32_t g_menu_renderer_offsets[8];
extern uint8_t g_menu_credits_phases[128];
extern FtSoftwareRendererResourceHandle *g_menu_car_icons[12];

/* Copie un rectangle de l'image de fond des menus dans l'image affichée, par la table d'ombrage du
 * décor (les pixels nuls de l'image de fond ne sont pas copiés). */
static void composite_menu_rect(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    int32_t width = g_display_dimensions[g_gfx_display_mode_index].width;

    ft_gfx_composite_indexed_rect_with_lookup(g_menu_back_buffer, left, top, right, bottom, g_gfx_software_framebuffer,
                                              left, top, g_gfx_active_level_shadow_data, width, width);
}

/* Page affichée parmi les pages des rangs donnés (liste terminée par -1). */
static int is_snapshot_page(const int32_t *pages)
{
    for (; *pages >= 0; ++pages) {
        if (g_menu_snapshot_page == g_menu_pages[*pages]) {
            return 1;
        }
    }
    return 0;
}

static int is_car_page(void)
{
    return g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] ||
           g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR];
}

/* Mode deux joueurs sur un poste (page principale sur « multijoueur », puis « deux joueurs »). */
static int is_split_screen_selected(void)
{
    return g_menu_pages[FT_MENU_PAGE_MAIN]->selected_item == 1 &&
           g_menu_pages[FT_MENU_PAGE_MULTIPLAYER]->selected_item == 0;
}

/* Échelle de l'image choisie pendant qu'elle tourne : 1 - rate * temps, en valeur absolue, au plus 1. */
static double spin_scale(int32_t spin_time, double rate)
{
    double scale = (double)spin_time * -rate + 1.0;

    if (scale < 0.0) {
        scale = -scale;
    }
    if (1.0 < scale) {
        scale = 1;
    }
    return scale;
}

/* Voiture du carrousel : celle du rang choisi décalé de offset, en boucle sur les voitures permises. */
static int32_t carousel_car(int32_t selected, int32_t offset)
{
    int32_t index = selected + offset;

    if (index < 0) {
        index += g_menu_available_car_count;
    }
    if (index >= g_menu_available_car_count) {
        index -= g_menu_available_car_count;
    }
    return g_menu_available_car_indices[index];
}

/* Rotation des voitures de l'aperçu pendant cette image, en dixièmes de degré. */
#define FT_PREVIEW_TURN(factor) ((int32_t)((g_frame_delta_time * 27.777777777777775) * (factor)))

/* Carrousel des voitures des pages de choix de voiture : trois voitures, ou quatre pendant qu'il tourne
 * vers la voiture suivante ou précédente. */
static void draw_car_carousel(int32_t player)
{
    int32_t selected = g_settings_menu.player_cars[player];
    int32_t cars[4];
    int32_t index;
    double phase_sine;

    if (g_menu_car_spin_time <= 0) {
        for (index = 0; index < 3; ++index) {
            cars[index] = carousel_car(selected, index - 1);
        }
        ft_app_render_menu_world_object_preview(cars[0], FT_PREVIEW_TURN(1.0588235294117647), 1.01, 78, 158);
        ft_app_render_menu_world_object_preview(cars[2], FT_PREVIEW_TURN(1.0588235294117647), 1.01, 240, 158);
        ft_app_render_menu_world_object_preview(cars[1], FT_PREVIEW_TURN(1.894736842105263), 1.61, 159, 158);
        return;
    }

    phase_sine = sin((double)g_menu_car_spin_time * 0.00392699081698725);
    if (g_menu_car_carousel_direction < 0) {
        for (index = 0; index < 4; ++index) {
            cars[index] = carousel_car(selected, index - 1);
        }
        ft_app_render_menu_world_object_preview(cars[0], FT_PREVIEW_TURN(1.0588235294117647), phase_sine + 0.01, 78, 158);
        ft_app_render_menu_world_object_preview(cars[3], FT_PREVIEW_TURN(1.0588235294117647), 1.01 - phase_sine, 240, 158);
        ft_app_render_menu_world_object_preview(cars[1], FT_PREVIEW_TURN(1.0588235294117647),
                                                phase_sine * 0.6000000000000001 + 1.01,
                                                (int32_t)(81.0 * phase_sine + 78.0), 158);
        ft_app_render_menu_world_object_preview(cars[2], FT_PREVIEW_TURN(1.894736842105263),
                                                phase_sine * -0.6000000000000001 + 1.61,
                                                (int32_t)(81.0 * phase_sine + 159.0), 158);
    } else {
        for (index = 0; index < 4; ++index) {
            cars[index] = carousel_car(selected, index - 2);
        }
        ft_app_render_menu_world_object_preview(cars[3], FT_PREVIEW_TURN(1.0588235294117647), phase_sine + 0.01, 240, 158);
        ft_app_render_menu_world_object_preview(cars[2], FT_PREVIEW_TURN(1.0588235294117647),
                                                phase_sine * 0.6000000000000001 + 1.01,
                                                (int32_t)(-81.0 * phase_sine + 240.0), 158);
        ft_app_render_menu_world_object_preview(cars[0], FT_PREVIEW_TURN(1.0588235294117647), 1.01 - phase_sine, 78, 158);
        ft_app_render_menu_world_object_preview(cars[1], FT_PREVIEW_TURN(1.894736842105263),
                                                phase_sine * -0.6000000000000001 + 1.61,
                                                (int32_t)(-81.0 * phase_sine + 159.0), 158);
    }
}

#undef FT_PREVIEW_TURN

/* Texte centré en bas de l'écran (y = 174) avec sa région de fond. */
static void draw_network_status(const char *text)
{
    int32_t width = ft_render_measure_lft_text_width(text, g_app_system_font_handles[1]);

    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(147 - width / 2, 9, width, -9, 0);
    ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, g_display_dimensions[g_gfx_display_mode_index].width);
    ft_render_lft_text(text, g_app_system_font_handles[1], 160 - width / 2, 174);
}

/* Places des joueurs sur la page de la session réseau, selon leur nombre (1 à 6) : six couples (x, y)
 * relatifs à (160, 105) ; -1 : place inutilisée. */
static const int32_t k_network_player_positions[6][12] = {
    { 0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -30, 0, 30, 0, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -60, 0, 0, 0, 60, 0, -1, -1, -1, -1, -1, -1 },
    { -30, -30, 30, -30, -30, 30, 30, 30, -1, -1, -1, -1 },
    { -60, -30, 60, -30, 0, 0, -60, 30, 60, 30, -1, -1 },
    { -60, -30, 0, -30, 60, -30, -60, 30, 0, 30, 60, 30 },
};

/* Page de la session réseau : circuit, voitures et noms des joueurs, état de l'échange avec les autres
 * postes ; l'échange avance d'une étape par image. */
static void update_network_session_page(void)
{
    const char *const *texts = g_menu_texts_by_language.texts[g_menu_language_index];
    const char *track_name = g_menu_track_display_names[g_settings_menu.track_index];
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];
    FtAppLftFontSlotView *name_font = &((FtAppLftFontSlotView *)(void *)g_render_lft_font_slots)[g_app_system_font_handles[7]];
    char formatted_name[52];
    int32_t title_width;
    int32_t label_width;
    int32_t player_count = 0;
    int32_t participant;
    int32_t position;

    g_menu_network_session.role = g_net_session_mode;
    if (++g_menu_page_entry_frame_count == 1) {
        ft_sys_reset_menu_input_and_selection_state();
    }
    memset(g_menu_back_buffer, 0, 64000);
    ft_render_configure_software_render_target(g_menu_back_buffer, display->width, display->width, display->height, 8);
    g_render_active_color_lookup_table = g_race_color_lookup_table;
    if (g_menu_network_session.role != 2 && g_settings_menu.game_mode == 2) {
        g_settings_menu.participant_count = g_net_active_direct_play_player_count + 1;
    }

    /* Titre, puis « circuit : » et le nom du circuit. */
    ft_gfx_reset_region_node_chain();
    title_width = ft_render_measure_lft_text_width(texts[7], g_app_system_font_handles[1]);
    label_width = ft_render_measure_lft_text_width(texts[8], g_app_system_font_handles[1]);
    ft_gfx_append_region_node(147 - title_width / 2, 0, title_width, -2, 0);
    ft_gfx_append_region_node(11, 1, label_width, -2, 0);
    ft_gfx_append_region_node(label_width + 38, 1, ft_render_measure_lft_text_width(track_name, g_app_system_font_handles[1]),
                              -2, 1);
    ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, display->width);
    ft_render_lft_text(texts[7], g_app_system_font_handles[1], 160 - title_width / 2, 10);
    ft_render_lft_text(texts[8], g_app_system_font_handles[0], 24, 29);
    ft_render_lft_text(track_name, g_app_system_font_handles[2], label_width + 51, 29);

    /* Voiture et nom de chaque joueur (participant piloté sur ce poste ou par un autre). */
    ft_gfx_reset_region_node_chain();
    for (participant = 0; participant < g_settings_menu.participant_count; ++participant) {
        if (g_settings_menu.participant_controls[participant] == 0 || g_settings_menu.participant_controls[participant] == 2) {
            ++player_count;
        }
    }
    name_font->horizontal_alignment = 1;
    if (g_settings_menu.participant_count > 0) {
        position = 0;
        for (participant = 0; participant < g_settings_menu.participant_count; ++participant) {
            int32_t x;
            int32_t y;

            if (g_settings_menu.participant_controls[participant] != 0 && g_settings_menu.participant_controls[participant] != 2) {
                continue;
            }
            x = k_network_player_positions[player_count - 1][position] + 160;
            y = k_network_player_positions[player_count - 1][position + 1];
            position += 2;
            ft_app_draw_software_resource_at_pixel_position(g_menu_car_icons[g_settings_menu.participant_cars[participant]],
                                                            x, y + 105);
            sprintf(formatted_name, "%s", g_settings_menu.participant_names[participant]);
            ft_render_lft_text(formatted_name, g_app_system_font_handles[7], x, y + 127);
        }
    }
    name_font->horizontal_alignment = 0;
    ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, display->width);

    /* Échange : annonce de l'hôte (en attente de joueurs, ou prêt) ou de l'invité, puis étapes 1 et 2. */
    if (g_menu_network_session.sync_stage == 0) {
        if (g_menu_network_session.role == 3) {
            draw_network_status(g_net_active_direct_play_player_count > 0 ? texts[10] : texts[12]);
        } else if (g_menu_network_session.role == 4) {
            draw_network_status(texts[11]);
        } else {
            ft_gfx_reset_region_node_chain();
            ft_gfx_render_region_node_chain_to_buffer(g_menu_back_buffer, display->width);
        }
        ft_app_exchange_direct_play_session(&g_menu_network_session, &g_settings_menu);
    }
    if (g_menu_network_session.sync_stage == 1) {
        if (g_menu_network_session.role == 4) {
            draw_network_status(texts[12]);
        } else {
            ft_gfx_reset_region_node_chain();
        }
        ft_app_process_multiplayer_sync_stage2(&g_menu_network_session, &g_settings_menu);
    }
    if (g_menu_network_session.sync_stage == 2 && g_menu_start_race_fade_time == 0.0) {
        ft_sys_set_input_counter_and_rate_b_on_code6(0, 6);
    }

    g_render_active_color_lookup_table = g_gfx_active_level_shadow_data;
    display = &g_display_dimensions[g_gfx_display_mode_index];
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, display->width, display->width,
                                               display->height, 8);
}

/* Origine : 0x00409F90 UpdateAndRenderMainMenu. */
/*
 * Image des menus : réglages liés à la page affichée, images du choix de voiture et de circuit, fond
 * animé, puis la page (image de fond des menus copiée par dessus), le carrousel des voitures, la page de
 * la session réseau et les coins de l'écran.
 */
void ft_app_update_and_render_main_menu(void)
{
    static const int32_t k_pages_without_title[] = {
        FT_MENU_PAGE_LANGUAGE, FT_MENU_PAGE_PLAYER1_KEYS, FT_MENU_PAGE_PLAYER2_KEYS, FT_MENU_PAGE_BEST_TIMES,
        FT_MENU_PAGE_NETWORK_SESSION, -1
    };
    static const int32_t k_confirmation_pages[] = {
        FT_MENU_PAGE_QUIT_CONFIRMATION, FT_MENU_PAGE_RESTORE_SETTINGS_CONFIRMATION,
        FT_MENU_PAGE_RESET_GHOST_CONFIRMATION, -1
    };
    const FtDisplayDimensions *display;
    int32_t index;
    int16_t credits_cue;

    /* Retour arrière (code 14) : commande « retour » hors saisie. */
    g_menu_key_commands[14] = 0;
    if (g_menu_snapshot_player_mode == 0) {
        g_menu_key_commands[14] = 250;
    }
    if (g_settings_menu.participant_names[0][0] == 0) {
        g_settings_menu.participant_names[0][0] = ' ';
        g_settings_menu.participant_names[0][1] = 0;
    }
    if (g_settings_menu.participant_names[1][0] == 0) {
        g_settings_menu.participant_names[1][0] = ' ';
        g_settings_menu.participant_names[1][1] = 0;
    }

    /* Sur la page de voiture du joueur 2, ses touches gauche, droite, haut et bas naviguent aussi ;
     * ailleurs elles reprennent leur commande par défaut. */
    if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]) {
        static const uint8_t k_player2_commands[4] = { 253, 3, 255, 1 };

        for (index = 0; index < 4; ++index) {
            uint8_t *command = &g_menu_key_commands[g_settings_menu.key_bindings[1][index]];

            if (*command == 0) {
                *command = k_player2_commands[index];
            }
        }
    } else {
        for (index = 0; index < 4; ++index) {
            g_menu_key_commands[g_settings_menu.key_bindings[1][index]] =
                g_menu_default_key_commands[g_settings_menu.key_bindings[1][index]];
        }
    }

    /* Hors des confirmations, elles s'ouvrent sur « non ». */
    if (!is_snapshot_page(k_confirmation_pages)) {
        g_menu_pages[FT_MENU_PAGE_QUIT_CONFIRMATION]->selected_item = 1;
        g_menu_pages[FT_MENU_PAGE_RESTORE_SETTINGS_CONFIRMATION]->selected_item = 1;
        g_menu_pages[FT_MENU_PAGE_RESET_GHOST_CONFIRMATION]->selected_item = 1;
    }

    /* Musique du CD : autant de choix que de pistes (au plus 25) ; un choix trop grand est corrigé par
     * un appui simulé sur la flèche droite (code 205). */
    if (g_audio_cd_state.track_count > 0) {
        FtMenuItem *cd_track_item = &g_menu_pages[FT_MENU_PAGE_SOUND_OPTIONS]->items[2];

        cd_track_item->maximum = g_audio_cd_state.track_count;
        if (cd_track_item->maximum > 25) {
            cd_track_item->maximum = 25;
        }
        if (cd_track_item->maximum < g_settings_menu.cd_track) {
            g_input_state_byte_table_base[205] = 1;
        }
    }

    g_joystick_devices.joysticks[0].is_enabled = g_settings_menu.player_controls[0] > 0;
    g_joystick_devices.joysticks[1].is_enabled = g_settings_menu.player_controls[1] > 0;

    /* Image de la voiture choisie (186 × 61). */
    if ((g_menu_is_page_changed != 0 || g_menu_is_track_picture_dirty != 0) && is_car_page()) {
        const FtMenuItem *item = &g_menu_snapshot_page->items[g_menu_snapshot_page->selected_item];

        g_menu_is_track_picture_dirty = 0;
        g_menu_resource_descriptor.width = 186;
        g_menu_resource_descriptor.pitch = 186;
        g_menu_resource_descriptor.height = 61;
        g_menu_resource_descriptor.origin_x = 23808;
        g_menu_resource_descriptor.origin_y = 7808;
        g_menu_resource_descriptor.pixels = g_menu_car_pictures + g_menu_available_car_indices[*item->value] * 186 * 61;
        g_menu_car_picture_sprite =
            ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, g_menu_car_picture_sprite);
    }

    /* Image du circuit choisi (115 × 99) ; les circuits bonus (rangs 5 et 6) ne s'offrent qu'avec
     * assez de niveaux de difficulté gagnés. */
    if ((g_menu_is_page_changed != 0 && g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_TRACK]) ||
        g_menu_is_track_picture_refresh_requested != 0) {
        FtMenuObjectRecord *track_page = g_menu_pages[FT_MENU_PAGE_TRACK];
        int32_t locked_count = 2 - g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]->items[0].maximum;

        track_page->items[5].is_enabled = 1;
        track_page->items[6].is_enabled = 1;
        for (index = 0; index < locked_count; ++index) {
            track_page->items[6 - index].is_enabled = 0;
        }
        g_menu_is_track_picture_refresh_requested = 0;
        g_menu_resource_descriptor.height = 99;
        g_menu_resource_descriptor.width = 115;
        g_menu_resource_descriptor.pitch = 115;
        g_menu_resource_descriptor.origin_x = 14720;
        g_menu_resource_descriptor.origin_y = 14720;
        g_menu_resource_descriptor.pixels = g_menu_track_sprites + g_menu_renderer_offsets[track_page->selected_item];
        g_menu_track_picture_sprite =
            ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, g_menu_track_picture_sprite);
    }

    if (g_menu_needs_redraw != 0) {
        g_menu_needs_redraw = 0;
        ft_app_render_main_menu_screen();
        if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_BEST_TIMES] && g_menu_credits_time < 1080.0) {
            ft_app_render_race_results();
        }
    }

    /* Fond : noir sur la page des langues, sinon l'animation de fond (une image tous les 2,12 pas). */
    if (!(g_menu_voice_timer != 0.0 && g_menu_voice_timer < 1278.0)) {
        if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_LANGUAGE]) {
            memset(g_gfx_software_framebuffer, 0, 64000);
        } else {
            g_menu_preview_phase = g_menu_preview_phase + g_frame_delta_time;
            if (g_menu_preview_phase >= 2.1176470588235294) {
                while (g_menu_preview_phase >= 2.1176470588235294) {
                    g_menu_preview_phase = g_menu_preview_phase - 2.1176470588235294;
                }
                ft_app_advance_and_submit_software_render_frame();
            }
            memcpy(g_gfx_software_framebuffer, g_software_render_shared_workspace, 64000);
        }
    }

    if (!is_snapshot_page(k_pages_without_title) && !(g_menu_voice_timer != 0.0 && g_menu_voice_timer < 1306.8)) {
        ft_app_draw_software_resource_at_pixel_position(g_menu_title_sprite, 54, 2);
    }

    /* Générique : images de certaines phases (repère -2 ou -3 à la place du titre). Bizarrerie
     * d'origine : avant le générique, le rang est négatif et 1997 lisait avant la table ; les mots lus là
     * dans l'original (-14 676 à -14 504) ne sont ni -2 ni -3 : aucun dessin, comme ici sans lecture. */
    index = (int32_t)(g_menu_credits_time - 1080.0) / 168;
    credits_cue = index >= 0 ? ((const int16_t *)g_menu_credits_phases)[index * 4] : 0;
    if (credits_cue == -2) {
        ft_app_draw_software_resource_at_pixel_position(g_menu_credits_first_sprite, 160, 125);
    } else if (credits_cue == -3) {
        ft_app_draw_software_resource_at_pixel_position(g_menu_credits_second_sprite, 160, 125);
    }
    if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_BEST_TIMES] && g_menu_is_page_changed != 0) {
        ft_app_render_race_results();
    }
    ft_gfx_process_sound_queue_if_enabled();

    /* Page : la partie de l'image de fond des menus qui la porte. */
    if (g_menu_credits_time > 1080.0) {
        /* Le message du bas du générique clignote. */
        composite_menu_rect(10, 68, 319, g_application_clock_milliseconds % 809 < 500 ? 199 : 191);
    } else if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_BEST_TIMES]) {
        composite_menu_rect(8, 0, 319, 180);
    } else if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_NETWORK_SESSION]) {
        composite_menu_rect(10, 0, 319, 199);
    } else if (is_snapshot_page(k_confirmation_pages)) {
        composite_menu_rect(0, 64, 319, 159);
    } else if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER1_JOYSTICK_CALIBRATION] ||
               g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_JOYSTICK_CALIBRATION]) {
        composite_menu_rect(0, 65, 320, 168);
    } else if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER1_PEDALS_CALIBRATION] ||
               g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_PEDALS_CALIBRATION]) {
        composite_menu_rect(0, 65, 320, 188);
    } else {
        /* Autres pages : les lignes de leurs entrées (19 pixels chacune) sous l'image de la première. */
        const FtMenuTextElement *first_caption = g_menu_snapshot_page->items[0].captions;

        if (first_caption != 0 && !(g_menu_voice_timer != 0.0 && g_menu_voice_timer < 1306.8)) {
            int32_t top = first_caption->image_y + g_display_dimensions[g_gfx_display_mode_index].height / 2 - 4;

            composite_menu_rect(0, top, 319, g_menu_snapshot_page->item_count * 19 + top + 5);
        }
    }

    if (g_menu_credits_time < 1080.0) {
        if (is_car_page()) {
            double scale = spin_scale(g_menu_car_spin_time, 0.00625);

            if (g_menu_car_spin_time == 0) {
                ft_app_draw_software_resource_at_pixel_position(g_menu_car_picture_sprite, 160, 90);
            } else {
                ft_app_draw_software_resource_at_pixel_position_with_transform(g_menu_car_picture_sprite, 160, 90,
                                                                               (float)scale, 0.0f);
            }
            ft_app_draw_software_resource_at_pixel_position(g_menu_car_select_sprite, 32, 122);
            if (is_split_screen_selected()) {
                const char *prompt = g_menu_texts_by_language.texts[g_menu_language_index][
                    g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] == g_menu_snapshot_page ? 5 : 6];

                ft_render_lft_text(prompt, g_app_system_font_handles[6],
                                   160 - ft_render_measure_lft_text_width(prompt, g_app_system_font_handles[6]) / 2, 192);
            }
        }

        if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_TRACK]) {
            double scale = spin_scale(g_menu_selector_spin_time, 0.005);

            if (g_menu_selector_spin_time == 0) {
                ft_app_draw_software_resource_at_pixel_position(g_menu_track_picture_sprite, 251, 136);
            } else {
                ft_app_draw_software_resource_at_pixel_position_with_transform(g_menu_track_picture_sprite, 251, 136,
                                                                               (float)scale, 0.0f);
            }
            if (g_menu_is_page_changed != 0) {
                if (is_split_screen_selected()) {
                    g_menu_network_ready_state = 1;
                } else {
                    g_menu_local_ready_state = 1;
                }
            }
        }

        if (is_car_page()) {
            int32_t player = g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] ? 0 : 1;

            if (player == 1 && g_menu_is_page_changed != 0) {
                g_menu_network_ready_state = 1;
            }
            draw_car_carousel(player);
        }
    }

    if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_NETWORK_SESSION]) {
        update_network_session_page();
    } else {
        g_menu_network_session.role = 2;
        g_menu_page_entry_frame_count = 0;
    }

    /* Coins de l'écran (pendant le fondu d'entrée, pas encore). */
    if (g_menu_voice_timer != 0.0 && g_menu_voice_timer < 1306.8) {
        return;
    }
    display = &g_display_dimensions[g_gfx_display_mode_index];
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[0], 0, 0);
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[1],
                                                    display->width - g_race_render_target_descriptor->width, 0);
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[2], 0,
                                                    display->height - g_race_render_target_descriptor->height);
    ft_app_draw_software_resource_at_pixel_position(g_app_shutdown_renderer_handles[3],
                                                    display->width - g_race_render_target_descriptor->width,
                                                    display->height - g_race_render_target_descriptor->height);
}

/* Origine : 0x0040B670 DrawSoftwareResourceAtPixelPosition. */
int32_t ft_app_draw_software_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y)
{
    int32_t position[2]; /* x, y en 256e de pixel */

    position[0] = x << 8;
    position[1] = y << 8;
    return ft_render_draw_software_resource(resource, position, NULL);
}

#include "game/base_types.h"

/* Origine : 0x0040B6A0 DrawSoftwareResourceAtPixelPositionWithTransform. */
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle)
{
    int32_t position[2]; /* x, y en 256e de pixel */
    FtSoftwareRendererTransform transform;

    position[0] = x << 8;
    position[1] = y << 8;
    transform.scale_00 = scale;
    transform.angle_04 = angle;
    return ft_render_draw_software_resource(resource, position, &transform);
}

/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include <string.h>

#include "game/base_types.h"

/* Ordre de déclaration hérité du decomp, où il réglait le code produit par MSVC 4.2 ;
 * sans effet sur le comportement. */


#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
#define g_race_color_lookup_table g_race_color_lookup_table
#define g_render_active_color_lookup_table g_render_active_color_lookup_table
#define g_display_dimensions ((unsigned char *)&g_display_dimensions)
#define g_menu_credits_phases ((unsigned char *)&g_menu_credits_phases)
#define g_gfx_software_framebuffer ((unsigned char *)&g_gfx_software_framebuffer)
#define g_gfx_active_level_shadow_data ((unsigned char *)&g_gfx_active_level_shadow_data)
#define g_menu_snapshot_page ((unsigned char *)&g_menu_snapshot_page)
#define g_menu_snapshot_player_mode ((unsigned char *)&g_menu_snapshot_player_mode)
#define g_app_system_font_handles ((unsigned char *)&g_app_system_font_handles)

#undef g_gfx_display_mode_index
#undef g_race_color_lookup_table
#undef g_render_active_color_lookup_table
#undef g_display_dimensions
#undef g_menu_credits_phases
#undef g_gfx_software_framebuffer
#undef g_gfx_active_level_shadow_data
#undef g_menu_snapshot_page
#undef g_menu_snapshot_player_mode
#undef g_app_system_font_handles

/*
 * Draws the five race result rows into the software framebuffer.
 *
 * Probable original compilation unit: 0x0040C0B0-0x0040C3E3
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "game/base_types.h"

extern void (__cdecl *g_menu_default_transition_callbacks[5])(int32_t unused, unsigned char code);

#define g_display_dimensions ((uint32_t (*)[2])&g_display_dimensions)
#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)
#define g_gfx_software_framebuffer (*(uint32_t *)&g_gfx_software_framebuffer)
#define g_race_color_lookup_table g_race_color_lookup_table
#define g_render_active_color_lookup_table g_render_active_color_lookup_table
#define g_gfx_active_level_shadow_data g_gfx_active_level_shadow_data

#undef g_display_dimensions
#undef g_gfx_display_mode_index
#undef g_gfx_software_framebuffer
#undef g_race_color_lookup_table
#undef g_render_active_color_lookup_table
#undef g_gfx_active_level_shadow_data

/*
 * Isolated menu world-object preview renderer.
 *
 * Probable original compilation unit: 0x0040C470-0x0040C5E2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "game/base_types.h"

#define g_gfx_display_mode_index (*(uint32_t *)&g_gfx_display_mode_index)

#undef g_gfx_software_framebuffer
#undef g_gfx_display_mode_index

#include "game/application/record_bank_initialization.h"
#include "game/application/record_bank_initialization_symbols.h"

#undef g_display_dimensions
#undef g_input_state_byte_table_base

extern uint8_t g_menu_key_commands[256];


/* Origine : 0x004BF580 g_FtObservedAbsoluteData_004BF580. */
FtSettings g_settings_menu;

/* Mutable cheat state belongs to the menu routines above. The shared
 * cheat-string table retains its existing external storage owner. */
#undef g_menu_needs_redraw

#undef g_menu_available_car_indices

#undef g_menu_is_track_picture_refresh_requested
/** Session réseau des menus (rôle, étape d'échange, nombre de joueurs). */
/* Origine : 0x004BE710 g_FtObservedAbsoluteData_004BE710 (role). */
/* Origine : 0x004BE718 g_FtObservedAbsoluteData_004BE718 (sync_stage). */
FtMenuNetworkSession g_menu_network_session;

/** Palette de travail (768 octets) où se calculent les fondus du frontend avant d'être installée. */
/* Origine : 0x004BE720 g_FtObservedAbsoluteData_004BE720+0x0. */
uint8_t *g_menu_blend_palette;
/** Avance de l'animation de rotation de l'image choisie sur la page de sélection (0 : immobile) ; l'échelle vaut 1 - 0,005 fois ce temps. */
/* Origine : 0x004BE724 g_FtObservedAbsoluteData_004BE720+0x4. */
int32_t g_menu_selector_spin_time;


#undef g_menu_available_car_count
