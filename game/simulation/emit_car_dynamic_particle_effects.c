/*
 * ft_sim_emit_car_dynamic_particle_effects, ft_sim_update_active_car_drive_response, ft_sim_update_car_direction_state:
 * one original source file (0x004449B0, 0x00444D40, 0x00444F40).
 * Boundary with the previous file (spawn_active_car_dynamic_effects): 1024.0 at
 * 0x0047ABE8 and 0x0047ABC8; 512.0 at 0x0047ABF0 and 0x0047ABD0; 572.957795130822 at
 * 0x0047AC10 and 0x0047ABE0.
 * Boundary with the next file (update_active_car_sound_response): 10.0 at 0x0047ABF8 and
 * 0x0047ACA8; 0.01 at 0x0047AC30 and 0x0047ACB8.
 * No duplicated constant between ft_sim_emit_car_dynamic_particle_effects,
 * ft_sim_update_active_car_drive_response and ft_sim_update_car_direction_state: kept together. 0.01 is
 * stored for ft_sim_update_active_car_drive_response (0x0047AC30) and ft_sim_update_active_car_sound_response
 * (0x0047ACB8), so a boundary lies between them; whether ft_sim_update_car_direction_state
 * belongs before or after it is not decided by the constants (kept here).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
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

/* car dynamic particle effects */

/* Origine : 0x004449B0 EmitCarDynamicParticleEffects. */
void ft_sim_emit_car_dynamic_particle_effects(int32_t car_index)
{
    FtSimCar *car;
    FtSimSpriteParticle *command;
    int32_t car_offset;
    int32_t count;
    double value;
    int32_t converted;

    car_offset = car_index * 0x484C;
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
        command->velocity_y = converted ? 0x400 : 0x400;
        command->velocity_x = converted;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z * 512.0;
        command->velocity_z = (int32_t)value;

        command->vertical_acceleration = 0;
        command->horizontal_damping = 0x400;
        command->resource_index = 7;
        command->animation_step = 0x200;
        command->size = 0x3E800;
        command->size_step = -0x1800;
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
        command->velocity_y = 0x400;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtSimCar *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z * 512.0;
        command->velocity_z = (int32_t)value;

        command->horizontal_damping = 0x400;
        (&g_sim_dynamic_effect_request.sprite)->resource_index = 5;
        (&g_sim_dynamic_effect_request.sprite)->animation_step = 0x133;
        (&g_sim_dynamic_effect_request.sprite)->size = 0x25800;
        (&g_sim_dynamic_effect_request.sprite)->size_step = 0x1000;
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

/* active car drive response */


/* Origine : 0x00444D40 UpdateActiveCarDriveResponse. */
/* Update filtered input and the active car motion response.
 * Parameter: signed control input. Returns: nothing.
 * Preserve separate index/base reads and the original floating operation order. */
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

    /* This initialization point preserves the split immediate stores of 0.3. */
    ratio = 0.3;
    participant = &FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_PARTICIPANTS[FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX];
    parameter_index = participant->vehicle_model;
    divisor = (double)FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_STEP_COUNTS[parameter_index];

    /* The integer input is consumed; reuse it for the captured control mode. */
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
        /* This existing coefficient has its own original 0.5 address; the
         * header declaration order preserves the divisor-first x87 product. */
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

/* car direction state */


/* Origine : 0x00444F40 UpdateCarDirectionState. */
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

    /* Keep the table B load before the comparison with table A. */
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
                0, 4, 2, 0, 0xD000u, 0x55F0u, 0,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_axle_x,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].rear_axle_z);
        }
        FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].gear = next_state;
    }
}


