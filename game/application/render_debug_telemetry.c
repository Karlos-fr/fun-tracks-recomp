/* ft_app_render_debug_telemetry and ft_app_draw_car_coordinate_debug_overlay
 * (0x0043EAE0-0x0043EF05). Separate original file: other units lie on both
 * sides (positional_sound 0x0043E830, car_simulation_runtime 0x0043EF10); no
 * constant, the two stay together.
 */
#include "game/application/render_debug_telemetry.h"
#include "game/application/race_participant.h"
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
#include "game/simulation/car_physics_initialization.h"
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


/* car coordinate debug overlay. */
/* Origine : 0x0043ED90 DrawCarCoordinateDebugOverlay. */
void ft_app_draw_car_coordinate_debug_overlay(void)
{
    char buffer[32];

    if (g_car_coordinate_debug_overlay_enabled == 0) {
        return;
    }

    sprintf(buffer, "X %.0f", g_dynamic_world_reference_position2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 0, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y %.0f", g_dynamic_world_reference_position1);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 10, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Z %.0f", g_dynamic_world_reference_position0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 20, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "X VIN %.2f", g_car_physics_accumulator0);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 30, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);

    sprintf(buffer, "Y VIN %.2f", g_car_physics_accumulator2);
    ft_sim_draw_bitmap_font_text_to_8bit_surface(
        0, 40, buffer,
        (uint8_t *)g_frame_buffer,
        (*(int32_t *)&g_frame_width),
        (const void *)g_sim_ignition_bitmap_font_data,
        20);
}
