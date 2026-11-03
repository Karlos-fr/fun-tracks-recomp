/**
 * @file emit_car_dynamic_particle_effects.c
 * @brief Particules des voitures, direction de la voiture active et sens de marche
 * (0x004449B0, 0x00444D40, 0x00444F40), un seul fichier d'origine.
 *
 * Limites : 1024,0, 512,0 et 572,957795130822 répétés avec spawn_active_car_dynamic_effects
 * (avant) ; 10,0 et 0,01 avec update_active_car_sound_response (après).
 */
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include "game/audio/audio.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_surface_effect.h"


/* Origine : 0x004449B0 EmitCarDynamicParticleEffects. */
/** @brief Émet les particules dynamiques d'une voiture (voir emit_car_dynamic_particle_effects.h). */
void ft_sim_emit_car_dynamic_particle_effects(int32_t car_index)
{
    FtSimCar *car;
    FtSimSpriteParticle *command;
    int32_t car_offset;
    int32_t count;
    double value;
    int32_t converted;

    car_offset = car_index * (int32_t)sizeof(FtSimCar);
    count = 2;
    do {
        command = &g_sim_dynamic_effect_request.sprite;
        command->type = 1;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->position_x = (int32_t)(car->position_x * 1024.0);
        command->position_y = (int32_t)(car->position_y * 1024.0);
        command->position_z = (int32_t)(car->position_z * 1024.0);

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        value += car->velocity_x * 512.0;
        converted = (int32_t)value;
        command->velocity_y = converted ? 1024 : 1024;
        command->velocity_x = converted;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z * 512.0;
        command->velocity_z = (int32_t)value;

        command->vertical_acceleration = 0;
        command->horizontal_damping = 1024;
        command->resource_index = 7;
        command->animation_step = 512;
        command->size = 256000;
        command->size_step = -6144;
        command->animation_frames = (const FtTransparentSpriteAnimationFrame *)g_app_flying_parts_flame_frames;
        command->animation_position = 0;

        value = (double)ft_math_draw_random_unit() * 10.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->vertex_x = (int32_t)(value + car->body_min_x);
        command->vertex_y = 0;
        converted = (int32_t)((double)ft_math_draw_random_unit() * 30.0 - 15.0);
        (&g_sim_dynamic_effect_request.sprite)->vertex_z = converted;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->angle_x = (int32_t)(car->roll_rad * 572.957795130822);
        command->angle_y = (int32_t)(car->heading_rad * 572.957795130822);
        command->angle_z = (int32_t)(car->pitch_rad * 572.957795130822);
        command->lifetime = 14;
        command->age = 0;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        --count;
    } while (count != 0);

    if ((int32_t)((double)ft_math_draw_random_unit() * 2.0) == 0) {
        command = &g_sim_dynamic_effect_request.sprite;
        command->type = 1;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->position_x = (int32_t)(car->position_x * 1024.0);
        command->position_y = (int32_t)(car->position_y * 1024.0);
        command->position_z = (int32_t)(car->position_z * 1024.0);

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        value += car->velocity_x * 512.0;
        converted = (int32_t)value;
        command->velocity_x = converted;
        command->velocity_y = 1024;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z * 512.0;
        command->velocity_z = (int32_t)value;

        command->horizontal_damping = 1024;
        (&g_sim_dynamic_effect_request.sprite)->resource_index = 5;
        (&g_sim_dynamic_effect_request.sprite)->animation_step = 307;
        (&g_sim_dynamic_effect_request.sprite)->size = 153600;
        (&g_sim_dynamic_effect_request.sprite)->size_step = 4096;
        (&g_sim_dynamic_effect_request.sprite)->animation_frames =
            (const FtTransparentSpriteAnimationFrame *)g_app_flying_parts_smoke_frames;
        command->vertical_acceleration = 0;
        command->animation_position = 0;

        value = (double)ft_math_draw_random_unit() * 10.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->vertex_x = (int32_t)(value + car->body_min_x);
        command->vertex_y = 0;
        converted = (int32_t)((double)ft_math_draw_random_unit() * 50.0 - 25.0);
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        command->vertex_z = converted;
        command->angle_x = (int32_t)(car->roll_rad * 572.957795130822);
        command->angle_y = (int32_t)(car->heading_rad * 572.957795130822);
        command->angle_z = (int32_t)(car->pitch_rad * 572.957795130822);
        command->lifetime = 25;
        command->age = 0;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    }
}



/* Origine : 0x00444D40 UpdateActiveCarDriveResponse. */
/**
 * @brief Direction de la voiture active : filtre la commande et règle sa réponse selon la vitesse et le
 *        modèle de voiture (voir emit_car_dynamic_particle_effects.h).
 */
void ft_sim_update_active_car_drive_response(int32_t control_value)
{
    /* Separate input/output lifetimes allow the original three double slots. */
    double divisor;
    FtSimCar *car;
    double *response_state;
    double output;
    double ratio;
    double control;
    FtSimRaceParticipant *participant;
    int32_t parameter_index;
    int car_offset;

    car = &FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_CARS[FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX];
    control = (double)control_value;
    car->steering_angle_deg +=
        (((car->steering_rate_deg * 0.01) *
            control) * 4.0 -
            car->steering_angle_deg) * 0.1;

    ratio = 0.3;
    participant = &FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_PARTICIPANTS[FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX];
    parameter_index = participant->vehicle_model;
    divisor = (double)FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_STEP_COUNTS[parameter_index];

    /* La commande entière ne sert plus : elle garde le mode de conduite. */
    control_value = participant->driver_kind;
    if (control_value != 1) {
        car_offset = FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE;
        response_state = (double *)(((uint8_t *)g_car_state_base) + car_offset + 280);
        if (fabs(*response_state) <
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_THRESHOLDS[parameter_index]) {
            ratio =
                (FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_THRESHOLDS[parameter_index] -
                    *response_state) /
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_DIVISORS[parameter_index] + 0.3;
        }
    } else {
        car_offset = FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE;
        response_state = (double *)(((uint8_t *)g_car_state_base) + car_offset + 280);
        if (fabs(*response_state) < FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_THRESHOLD) {
            ratio =
                (FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_THRESHOLD - *response_state) /
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_DIVISOR + 0.3;
        }
    }

    output = (5.0 /
        ((FtSimCar *)(((uint8_t *)g_car_state_base) + car_offset))->grip) *
        (control * 0.01) * ratio;
    if (output == 0.0) {
        divisor *= 0.5;
    }

    if (control_value != 1 &&
        participant->control_device <= 0) {
        response_state = (double *)(((uint8_t *)g_car_motion_base) + FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE + 172);
        *response_state +=
            (output - *response_state) / divisor;
    } else {
        response_state = (double *)(((uint8_t *)g_car_motion_base) + FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE + 172);
        *response_state = output;
    }
}



/* Origine : 0x00444F40 UpdateCarDirectionState. */
/** @brief Sens de marche d'une voiture (avant ou arrière) (voir emit_car_dynamic_particle_effects.h). */
void ft_sim_update_car_direction_state(int32_t car_index)
{
    FtSimRaceParticipant *participant;
    int16_t threshold_b;
    int32_t table_index;
    int32_t next_state;

    table_index = abs((int32_t)(FT_CAR_DIRECTION_STATE_DIRECTION_MOTION[car_index].forward_speed_mps *
        3.6));
    if (table_index > 199) {
        table_index = 199;
    }

    threshold_b = ((const short *)FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_B)[table_index];
    if (FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_A[table_index] <= threshold_b &&
            ((FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_slip_angle_rad >
                    -1.5707963267949 &&
                FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_slip_angle_rad <
                    1.5707963267949) ||
            FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_slip_angle_rad >
                4.7123889803847)) {
        next_state = 2;
    } else {
        next_state = 1;
    }

    if (FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].gear != next_state) {
        ++FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index].gear_change_frames;
    } else {
        FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index].gear_change_frames = 0;
    }

    participant = &FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index];
    if (participant->gear_change_frames >
        participant->gear_change_delay) {
        if (FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].gear != next_state &&
            participant->driver_kind != 1) {
            ft_sound_start_positional_sound(
                0, 4, 2, 0, 53248u, FT_SOUND_RATE_HZ, 0,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_axle_x,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_axle_z);
        }
        FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].gear = next_state;
    }
}


