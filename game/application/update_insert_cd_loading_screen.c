/* Insert-CD and loading screens, graphics mode selection
 * (0x00418270-0x004185D3). Original file of ft_app_update_insert_cd_loading_screen: its
 * constant pool 0x00479800-0x00479817 (0.45, 0.5, 0.55) repeats 0.45 and 0.5
 * of ft_app_run_game_frame (0x004797F0, 0x004797F8), so the two routines were compiled
 * in different files. The routines without constants after it stay with it (no
 * evidence either way).
 */
#include "game/application/update_insert_cd_loading_screen.h"
#include "render/software/graphics_dispatch.h"
#include "game/audio/cd_audio.h"
#include "game/application/application_main_window.h"
#include "game/application/finalize_game_initialization.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Defined by game_lifecycle_graphics.c (0x00495970); row 5 is French. */

/* Origine : 0x00418270 UpdateInsertCdLoadingScreen. */
void ft_app_update_insert_cd_loading_screen(void)
{
    char text[52];
    int32_t i;

    g_render_active_color_lookup_table = g_race_color_lookup_table;
    ((FtAppLftFontSlotView *)(void *)g_render_lft_font_slots)[g_app_system_font_handles[6]].horizontal_alignment = 1;

    sprintf(text, g_app_insert_cd_prompt_text_by_language[5][0]);
    ft_render_lft_text(text, g_app_system_font_handles[6],
        (int32_t)((double)((int32_t)g_frame_width) * 0.5),
        (int32_t)((double)((int32_t)g_frame_height) * 0.45));

    sprintf(text, g_app_insert_cd_prompt_text_by_language[5][1]);
    ft_render_lft_text(text, g_app_system_font_handles[6],
        (int32_t)((double)((int32_t)g_frame_width) * 0.5),
        (int32_t)((double)((int32_t)g_frame_height) * 0.55));

    ((FtAppLftFontSlotView *)(void *)g_render_lft_font_slots)[g_app_system_font_handles[6]].horizontal_alignment = 0;
    ft_gfx_present_frame_impl();
    ft_platform_poll_direct_input_events();

    if (ft_platform_get_keyboard_key_state(0x1c) == 1) {
        ft_app_finalize_game_initialization();
    }
    if (ft_platform_get_keyboard_key_state(1) == 1) {
        g_application_lifecycle_phase = 2;
        g_game_initialization_ready = 0;
        g_game_lifecycle_state = 0;
    }

    if (g_game_initialization_ready == 1) {
        i = 0;
        while (i < ((int32_t)g_frame_width) * ((int32_t)g_frame_height)) {
            (*(uint8_t **)(void *)&g_frame_buffer)[i] = 0;
            ++i;
        }

        ((FtAppLftFontSlotView *)(void *)g_render_lft_font_slots)[g_app_system_font_handles[6]].horizontal_alignment = 1;
        sprintf(text, "LOADING");
        ft_render_lft_text(text, g_app_system_font_handles[6],
            (int32_t)((double)((int32_t)g_frame_width) * 0.5),
            (int32_t)((double)((int32_t)g_frame_height) * 0.5));
        ((FtAppLftFontSlotView *)(void *)g_render_lft_font_slots)[g_app_system_font_handles[6]].horizontal_alignment = 0;
        ft_gfx_present_frame_impl();
    }
}

/* Storage remains in finalize_game_initialization.c. */

/* Storage remains in finalize_game_initialization.c. */
/* Origine : 0x00418450 FinalizeGameInitialization. */
int32_t ft_app_finalize_game_initialization(void)
{
    int32_t byte_offset;

    ft_audio_update_cd_audio_status();
    if (g_audio_cd_state.is_media_present == 1) {
        ft_audio_read_cd_audio_disc_track_information();
    }

    byte_offset = 8;
    do {
        g_game_unread_cd_audio_word =
            *(int32_t *)((char *)g_audio_cd_state.track_lengths_frames + byte_offset);
        byte_offset += 4;
    } while (byte_offset < 16);

    g_game_initialization_ready = 1;
    g_game_lifecycle_state = 1;
    return 1;
}

/* Origine : 0x00418490 ApplySelectedGraphicsMode. */
int32_t ft_app_apply_selected_graphics_mode(void)
{
    int32_t mode;

    mode = g_graphics_mode_selection;
    if (mode == 0) {
        g_graphics_width = 320;
        g_graphics_height = 200;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }

    if (mode == 1) {
        g_graphics_width = 640;
        g_graphics_height = 480;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }

    if (mode == 2) {
        g_graphics_width = 800;
        g_graphics_height = 600;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (ft_render_reinitialize_graphics_backend() != 0) {
            goto done;
        }
        sprintf((g_graphics_error_buffer_anchor), "Cannot use this graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        return 0;
    }
done:
    return 0;
}

/* Origine : 0x004185A0 ConfigureDefault320x200RenderTarget. */
int32_t ft_app_configure_default_320x200_render_target(void)
{
    g_frame_width = 320u;
    g_frame_height = 200u;
    return ft_render_configure_software_render_target(g_frame_buffer, 320u, 320u, 200u, 8u);
}
