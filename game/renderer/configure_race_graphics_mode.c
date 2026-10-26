/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x0047A828-0x0047A847 (25.0, 0.02,
 * 0.5, 10.0); the next file stores its own 0.5 at 0x0047A848. */
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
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
/* Recomp (étape 3) : les quatre réglages du mode (0x004BA6D8-0x004BA6E7) sont écrits par leur nom,
 * et non plus à travers une structure posée sur g_graphics_width. */

/* Origine : 0x0043DFB0 ConfigureRaceGraphicsMode. */
/* Configure the selected graphics mode, palette and frame buffer.
 * Parameters: none. Returns: 0, including after recording a backend error. */
int32_t __cdecl ft_gfx_configure_race_graphics_mode(void)
{
    int32_t i;
    if (g_graphics_mode_selection == 0) {
        int32_t i;
        g_graphics_width = 320;
        g_graphics_height = 200;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (!ft_render_reinitialize_graphics_backend()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_game_unread_graphics_error_flag = 1;
            return 0;
        }
        g_frame_width = 320;
        (*(int32_t *)&g_frame_height) = 200;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_x = 200;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_y = 164;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].combined_scale = 25.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_race_is_two_players && g_race_player_view_count == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)&g_race_level_info)->palette_factor / 2;
            ft_render_upload_graphics_palette(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_graphics_mode_selection == 1) {
        g_graphics_width = 640;
        g_graphics_height = 480;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (!ft_render_reinitialize_graphics_backend()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_game_unread_graphics_error_flag = 1;
            return 0;
        }
        g_frame_width = 640;
        (*(int32_t *)&g_frame_height) = 480;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_x = 425;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_y = 425;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].combined_scale = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_race_is_two_players && g_race_player_view_count == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)&g_race_level_info)->palette_factor / 2;
            ft_render_upload_graphics_palette(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_graphics_mode_selection == 2) {
        g_graphics_width = 800;
        g_graphics_height = 600;
        g_graphics_color_depth = 8;
        g_graphics_back_buffer_count = 1;
        if (!ft_render_reinitialize_graphics_backend()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_game_unread_graphics_error_flag = 1;
            return 0;
        }
        g_frame_width = 800;
        (*(int32_t *)&g_frame_height) = 600;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_x = 550;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_y = 550;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].combined_scale = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_race_is_two_players && g_race_player_view_count == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)&g_race_level_info)->palette_factor / 2;
            ft_render_upload_graphics_palette(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    ft_render_configure_software_render_target(g_frame_buffer,g_frame_width,g_frame_width,(*(int32_t *)&g_frame_height),8);
    for (i = 0; (*(int32_t *)&g_frame_width) * (*(int32_t *)&g_frame_height) > i; ++i) {
        (*(uint8_t * *)&g_frame_buffer)[i] = 0;
    }
    ft_gfx_configure_race_viewports_and_rasterizer();
    ft_app_compute_frame_delta();
    return 0;
}

