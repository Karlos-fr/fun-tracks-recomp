/**
 * @file spawn_active_car_dynamic_effects.c
 * @brief Effets visuels autour de la voiture active (0x00444570).
 *
 * Fichier d'origine à part. Limites : 1024,0, 512,0 et 921,6 répétés avec
 * emit_active_car_particle_effects (avant) ; 3,6, 1024,0 et 512,0 avec
 * emit_car_dynamic_particle_effects (après).
 */
#include "game/simulation/spawn_active_car_dynamic_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_surface_effect.h"



/* Origine : 0x00444570 SpawnActiveCarDynamicEffects. */
/** Crée jusqu'à deux effets visuels autour de la voiture active. */
void ft_sim_spawn_active_car_dynamic_effects(void)
{

    FtSimSpriteParticle *command;
    double current_value;
    int active_index;
    int initial_gate;
    int scale_400;
    FtSimCar *car;

    initial_gate = (int32_t)fmod(g_ghost_frame_time, 3.0);
    if (initial_gate != 0) {
        return;
    }

    if (!((double)ft_math_draw_random_unit() * 160.0 >
            FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_MOTION_BASE[g_app_active_race_participant_index].forward_speed_mps *
            3.6)) {
        goto second_effect_path;
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    if (car->is_full_throttle != 1) {
        goto second_effect_path;
    }

    command = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND;
    command->type = 1;
    command->position_x = (int32_t)(car->position_x * 1024.0);
    command->position_y = (int32_t)(car->position_y * 1024.0);
    command->position_z = (int32_t)(car->position_z * 1024.0);

    command->velocity_x = (int32_t)(((double)ft_math_draw_random_unit() *
        1024.0 - 512.0) + car->velocity_x * 921.6);
    scale_400 = 0x400;
    command->velocity_y = scale_400;

    current_value = (double)ft_math_draw_random_unit() * 1024.0;
    current_value = current_value - (((512.0)));
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    command->velocity_z = (int32_t)(current_value + car->velocity_z * 921.6);
    command->horizontal_damping = scale_400;

    command->vertical_acceleration = 0;
    command->resource_index = 5;
    command->animation_step = 0x3D;
    command->size = 0x19000;
    command->animation_frames = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_RESOURCE;
    command->animation_position = 0x1000;
    command->size_step = 0x1000;
    command->vertex_x = -25;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[g_app_active_race_participant_index];
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->vertex_y = -50;
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->vertex_z = 22;
    command->angle_x = (int32_t)(car->roll_rad * 572.957795130822);
    command->angle_y = (int32_t)(car->heading_rad * 572.957795130822);
    command->angle_z = (int32_t)(car->pitch_rad * 572.957795130822);
    command->age = 0;
    command->lifetime = 50;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

second_effect_path:
    if (initial_gate != 0) {
        return;
    }

    if (!((double)ft_math_draw_random_unit() * 160.0 >
            FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_MOTION_BASE[g_app_active_race_participant_index].forward_speed_mps *
            3.6)) {
        return;
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    if (car->is_full_throttle != 1) {
        return;
    }

    command = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND;
    command->type = 1;
    command->position_x = (int32_t)(car->position_x * 1024.0);
    command->position_y = (int32_t)(car->position_y * 1024.0);
    command->position_z = (int32_t)(car->position_z * 1024.0);

    command->velocity_x = (int32_t)(((double)ft_math_draw_random_unit() *
        1024.0 - 512.0) + car->velocity_x * 921.6);
    scale_400 = 0x400;
    command->velocity_y = scale_400;

    current_value = (double)ft_math_draw_random_unit() * 1024.0;
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    current_value -= (((512.0)));
    command->velocity_z = (int32_t)(current_value + car->velocity_z * 921.6);
    command->horizontal_damping = scale_400;

    command->vertical_acceleration = 0;
    command->resource_index = 5;
    command->animation_step = 0x3D;
    command->size = 0x19000;
    command->animation_frames = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_RESOURCE;
    command->animation_position = 0x1000;
    command->size_step = 0x1000;
    command->vertex_x = -25;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[g_app_active_race_participant_index];
    /* Same fixed-command stores as the first path. */
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->vertex_y = -50;
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->vertex_z = -22;
    command->angle_x = (int32_t)(car->roll_rad * 572.957795130822);
    command->angle_y = (int32_t)(car->heading_rad * 572.957795130822);
    command->angle_z = (int32_t)(car->pitch_rad * 572.957795130822);
    command->age = 0;
    command->lifetime = 50;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
}
