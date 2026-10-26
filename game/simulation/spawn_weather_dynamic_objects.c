/**
 * @file spawn_weather_dynamic_objects.c
 * @brief Particules de météo de la voiture active (0x00432F20).
 *
 * Fichier d'origine : réserve 0x0047A338-0x0047A37F ; ft_sim_process_active_car_effect_set1 répète 1.
 */
#include "game/simulation/spawn_weather_dynamic_objects.h"
#include "platform/ft_math.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"

/* Origine : 0x00432F20 SpawnWeatherDynamicObjects. */
/** Émet les particules de météo au dernier point de contact retenu de la
 *  voiture active. */
void ft_sim_spawn_weather_dynamic_objects(void)
{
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
            heading_cos = ft_cos(car->heading_rad);
            shifted_x = (double)selected_slot + car->body_corner_x[0];
            heading_sin = ft_sin(car->heading_rad);
            world_x = heading_cos * shifted_x - heading_sin * car->body_corner_z[0] + car->position_x;
            world_z = heading_sin * shifted_x + heading_cos * car->body_corner_z[0] + car->position_z;
        }
        if (car->weather_saved_surface_codes[1] == 90) {
            shifted_x = (double)selected_slot + car->body_corner_x[1];
            world_x = ft_cos(car->heading_rad) * shifted_x - ft_sin(car->heading_rad) * car->body_corner_z[1] + car->position_x;
            world_z = ft_sin(car->heading_rad) * shifted_x + ft_cos(car->heading_rad) * car->body_corner_z[1] + car->position_z;
        }
        if (car->weather_saved_surface_codes[2] == 90) {
            heading_cos = ft_cos(car->heading_rad);
            shifted_x = car->body_corner_x[2] - (double)selected_slot;
            heading_sin = ft_sin(car->heading_rad);
            world_x = heading_cos * shifted_x - heading_sin * car->body_corner_z[2] + car->position_x;
            world_z = heading_sin * shifted_x + heading_cos * car->body_corner_z[2] + car->position_z;
        }
        if (car->weather_saved_surface_codes[3] == 90) {
            shifted_x = car->body_corner_x[3] - (double)selected_slot;
            world_x = ft_cos(car->heading_rad) * shifted_x - ft_sin(car->heading_rad) * car->body_corner_z[3] + car->position_x;
            world_z = ft_sin(car->heading_rad) * shifted_x + ft_cos(car->heading_rad) * car->body_corner_z[3] + car->position_z;
        }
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
                velocity_x = ft_cos(car->heading_rad) * car->speed_kmh * 0.1 + random_x;
                velocity_z = ft_sin(car->heading_rad) * car->speed_kmh * 0.1 + random_z;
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
