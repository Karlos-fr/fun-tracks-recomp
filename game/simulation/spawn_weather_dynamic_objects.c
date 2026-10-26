/* ft_sim_spawn_weather_dynamic_objects (0x00432F20). Original file: pool
 * 0x0047A338-0x0047A37F; ft_sim_process_active_car_effect_set1 repeats 1 (0x0047A360
 * here, 0x0047A398 there).
 */
#include "game/simulation/spawn_weather_dynamic_objects.h"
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

/* spawn weather dynamic objects */
/* Origine : 0x00432F20 SpawnWeatherDynamicObjects. */
/* Emit weather particles at the last eligible saved contact of the active car.
 * Parameters: none. Returns: nothing. */
void ft_sim_spawn_weather_dynamic_objects(void)
{
    /* This declaration order preserves both the x87 products and the
     * EDI count / EBP fixed-X allocation under MSVC 4.2. */
    double world_z;
    FtSimCar *car;
    double world_x;
    double heading_cos;
    double shifted_x;
    int selected_slot;
    int32_t emit_count;
    int32_t command_z;
    double heading_sin;
    double velocity_x;
    int command_x;
    double velocity_z;
    double random_z;
    double random_x;
    world_x = 0.0;
    world_z = 0.0;
    car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
    if (car->probe_surface_codes[0] == 90 || car->probe_surface_codes[1] == 90 ||
        car->probe_surface_codes[2] == 90 || car->probe_surface_codes[3] == 90) {
        if (car->speed_kmh > 100.0 && car->is_airborne == 0) {
            car->weather_effect_frames = 6;
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->weather_saved_surface_codes[0] = car->probe_surface_codes[0];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->weather_saved_surface_codes[1] = car->probe_surface_codes[1];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->weather_saved_surface_codes[2] = car->probe_surface_codes[2];
            car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
            car->weather_saved_surface_codes[3] = car->probe_surface_codes[3];
        }
    }
    car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
    if (car->weather_effect_frames > 0) {
        selected_slot = (int32_t)(ft_math_draw_random_unit() * 20.0);
        car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
        if (car->weather_saved_surface_codes[0] == 90) {
            heading_cos = cos(car->heading_rad);
            shifted_x = (double)selected_slot + car->body_corner_x[0];
            heading_sin = sin(car->heading_rad);
            world_x = heading_cos * shifted_x - heading_sin * car->body_corner_z[0] + car->position_x;
            world_z = heading_sin * shifted_x + heading_cos * car->body_corner_z[0] + car->position_z;
        }
        if (car->weather_saved_surface_codes[1] == 90) {
            /* Direct intrinsics in slots 1/3 preserve the original shared
             * products and x87 copies; explicit trig captures remove them. */
            shifted_x = (double)selected_slot + car->body_corner_x[1];
            world_x = cos(car->heading_rad) * shifted_x - sin(car->heading_rad) * car->body_corner_z[1] + car->position_x;
            world_z = sin(car->heading_rad) * shifted_x + cos(car->heading_rad) * car->body_corner_z[1] + car->position_z;
        }
        if (car->weather_saved_surface_codes[2] == 90) {
            heading_cos = cos(car->heading_rad);
            shifted_x = car->body_corner_x[2] - (double)selected_slot;
            heading_sin = sin(car->heading_rad);
            world_x = heading_cos * shifted_x - heading_sin * car->body_corner_z[2] + car->position_x;
            world_z = heading_sin * shifted_x + heading_cos * car->body_corner_z[2] + car->position_z;
        }
        if (car->weather_saved_surface_codes[3] == 90) {
            shifted_x = car->body_corner_x[3] - (double)selected_slot;
            world_x = cos(car->heading_rad) * shifted_x - sin(car->heading_rad) * car->body_corner_z[3] + car->position_x;
            world_z = sin(car->heading_rad) * shifted_x + cos(car->heading_rad) * car->body_corner_z[3] + car->position_z;
        }
        /* Select the count directly so MSVC keeps CMP/ADC before the guard. */
        emit_count = ((int32_t *)(uintptr_t)g_race_participant_base)
            [g_app_active_race_participant_index * 19 + 1] == 0 ? 2 : 1;
        if (emit_count > 0) {
            command_x = (int32_t)(world_x * 1024.0);
            command_z = (int32_t)(world_z * 1024.0);
            do {
                /* These random locals reuse the dead coordinate slots in the 16-byte frame. */
                random_x = ft_math_draw_random_unit() * 2.0 - 1.0;
                random_z = ft_math_draw_random_unit() * 2.0 - 1.0;
                car = FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR;
                velocity_x = cos(car->heading_rad) * car->speed_kmh * 0.1 + random_x;
                velocity_z = sin(car->heading_rad) * car->speed_kmh * 0.1 + random_z;
                g_sim_dynamic_effect_request.words[0] = 2;
                g_sim_dynamic_effect_request.words[1] = command_x;
                g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
                g_sim_dynamic_effect_request.words[3] = command_z;
                g_sim_dynamic_effect_request.words[4] = (int32_t)(velocity_x * 1024.0);
                g_sim_dynamic_effect_request.words[5] = 1228;
                g_sim_dynamic_effect_request.words[6] = (int32_t)(velocity_z * 1024.0);
                g_sim_dynamic_effect_request.words[7] = 993;
                g_sim_dynamic_effect_request.words[8] = -153;
                g_sim_dynamic_effect_request.words[9] = (int32_t)((ft_math_draw_random_unit() * (-5.0) + 15.0) * 1024.0);
                g_sim_dynamic_effect_request.words[10] = -614;
                g_sim_dynamic_effect_request.words[11] = 1;
                g_sim_dynamic_effect_request.words[12] = 0;
                g_sim_dynamic_effect_request.words[13] = 15;
                ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                emit_count--;
            } while (emit_count != 0);
        }
    }
    if (FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR->weather_effect_frames > 0) {
        --FT_SPAWN_WEATHER_DYNAMIC_OBJECTS_ACTIVE_CAR->weather_effect_frames;
    }
}
