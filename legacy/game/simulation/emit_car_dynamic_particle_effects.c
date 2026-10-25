/*
 * EmitCarDynamicParticleEffects, ft_sim_update_active_car_drive_response, ft_sim_update_car_direction_state:
 * one original source file (0x004449B0, 0x00444D40, 0x00444F40).
 * Boundary with the previous file (spawn_active_car_dynamic_effects): 1024.0 at
 * 0x0047ABE8 and 0x0047ABC8; 512.0 at 0x0047ABF0 and 0x0047ABD0; 572.957795130822 at
 * 0x0047AC10 and 0x0047ABE0.
 * Boundary with the next file (update_active_car_sound_response): 10.0 at 0x0047ABF8 and
 * 0x0047ACA8; 0.01 at 0x0047AC30 and 0x0047ACB8.
 * No duplicated constant between EmitCarDynamicParticleEffects,
 * ft_sim_update_active_car_drive_response and ft_sim_update_car_direction_state: kept together. 0.01 is
 * stored for ft_sim_update_active_car_drive_response (0x0047AC30) and ft_sim_update_active_car_sound_response
 * (0x0047ACB8), so a boundary lies between them; whether ft_sim_update_car_direction_state
 * belongs before or after it is not decided by the constants (kept here).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/emit_car_dynamic_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* car dynamic particle effects */

// FUNCTION: FUNWIN 0x004449B0
void EmitCarDynamicParticleEffects(int32_t car_index)
{
    FtCarPartial *car;
    FtCarParticleCommandPartial *command;
    int32_t car_offset;
    int32_t count;
    double value;
    int32_t converted;

    car_offset = car_index * 0x484C;
    count = 2;
    do {
        command = (FtCarParticleCommandPartial *)g_FtDynamicEffectCommand;
        command->type_00 = 1;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->position_x_04 = (int32_t)(car->position_x_000 * 1024.0);
        command->position_y_08 = (int32_t)(car->position_y_008 * 1024.0);
        command->position_z_0c = (int32_t)(car->position_z_010 * 1024.0);

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        value += car->velocity_x_018 * 512.0;
        converted = (int32_t)value;
        command->velocity_y_14 = converted ? 0x400 : 0x400;
        command->velocity_x_10 = converted;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z_028 * 512.0;
        command->velocity_z_18 = (int32_t)value;

        command->field_20 = 0;
        command->field_1c = 0x400;
        command->field_24 = 7;
        command->field_2c = 0x200;
        command->field_30 = 0x3E800;
        command->field_34 = -0x1800;
        command->resource_38 = (FtAddress32)(uintptr_t)g_app_flying_parts_flame_frames;
        command->field_28 = 0;

        value = (double)ft_math_draw_random_unit() * 10.0;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->field_3c = (int32_t)(value + car->particle_height_5b8);
        command->field_40 = 0;
        converted = (int32_t)((double)ft_math_draw_random_unit() * 30.0 - 15.0);
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->field_44 = converted;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->field_48 = (int32_t)(car->axis_108 * 572.957795130822);
        command->field_4c = (int32_t)(car->axis_f8 * 572.957795130822);
        command->field_50 = (int32_t)(car->axis_110 * 572.957795130822);
        command->field_58 = 14;
        command->field_54 = 0;
        ft_sim_insert_dynamic_world_object((const int32_t *)command);
        --count;
    } while (count != 0);

    if ((int32_t)((double)ft_math_draw_random_unit() * 2.0) == 0) {
        command = (FtCarParticleCommandPartial *)g_FtDynamicEffectCommand;
        command->type_00 = 1;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->position_x_04 = (int32_t)(car->position_x_000 * 1024.0);
        command->position_y_08 = (int32_t)(car->position_y_008 * 1024.0);
        command->position_z_0c = (int32_t)(car->position_z_010 * 1024.0);

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        value += car->velocity_x_018 * 512.0;
        converted = (int32_t)value;
        command->velocity_x_10 = converted;
        command->velocity_y_14 = 0x400;

        value = (double)ft_math_draw_random_unit() * 1024.0;
        value -= 512.0;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        value += car->velocity_z_028 * 512.0;
        command->velocity_z_18 = (int32_t)value;

        command->field_1c = 0x400;
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->field_24 = 5;
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->field_2c = 0x133;
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->field_30 = 0x25800;
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->field_34 = 0x1000;
        ((FtCarParticleCommandPartial *)g_FtDynamicEffectCommand)->resource_38 =
            (FtAddress32)(uintptr_t)g_app_flying_parts_smoke_frames;
        command->field_20 = 0;
        command->field_28 = 0;

        value = (double)ft_math_draw_random_unit() * 10.0;
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->field_3c = (int32_t)(value + car->particle_height_5b8);
        command->field_40 = 0;
        converted = (int32_t)((double)ft_math_draw_random_unit() * 50.0 - 25.0);
        car = (FtCarPartial *)((uint8_t *)g_car_state_base + car_offset);
        command->field_44 = converted;
        command->field_48 = (int32_t)(car->axis_108 * 572.957795130822);
        command->field_4c = (int32_t)(car->axis_f8 * 572.957795130822);
        command->field_50 = (int32_t)(car->axis_110 * 572.957795130822);
        command->field_58 = 25;
        command->field_54 = 0;
        ft_sim_insert_dynamic_world_object((const int32_t *)command);
    }
}

/* active car drive response */


/* Origine : 0x00444D40 UpdateActiveCarDriveResponse. */
/* Update filtered input and the active car motion response.
 * Parameter: signed control input. Returns: nothing.
 * Preserve separate index/base reads and the original floating operation order. */
void ft_sim_update_active_car_drive_response(long control_value)
{
    /* Separate input/output lifetimes allow the original three double slots. */
    double divisor;
    FtDriveResponseCarPartial *car;
    double *response_state;
    double output;
    double ratio;
    double control;
    FtDriveResponseParticipantPartial *participant;
    long parameter_index;
    int car_offset;

    car = &FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_CARS[FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX];
    control = (double)control_value;
    car->filtered_input_0b0 +=
        (((car->drive_source_0a8 * 0.01) *
            control) * 4.0 -
            car->filtered_input_0b0) * 0.1;

    /* This initialization point preserves the split immediate stores of 0.3. */
    ratio = 0.3;
    participant = &FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_PARTICIPANTS[FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX];
    parameter_index = participant->vehicle_parameter_index_00;
    divisor = (double)FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_STEP_COUNTS[parameter_index];

    /* The integer input is consumed; reuse it for the captured control mode. */
    control_value = participant->control_mode_04;
    if (control_value != 1) {
        car_offset = FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE;
        response_state = (double *)(g_car_state_base + car_offset + 280);
        if (fabs(*response_state) <
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_THRESHOLDS[parameter_index]) {
            ratio =
                (FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_THRESHOLDS[parameter_index] -
                    *response_state) /
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_DIVISORS[parameter_index] + 0.3;
        }
    } else {
        car_offset = FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_STATE_STRIDE;
        response_state = (double *)(g_car_state_base + car_offset + 280);
        if (fabs(*response_state) < FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_THRESHOLD) {
            ratio =
                (FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_THRESHOLD - *response_state) /
                FT_ACTIVE_CAR_DRIVE_RESPONSE_DRIVE_MODE_ONE_DIVISOR + 0.3;
        }
    }

    output = (5.0 /
        ((FtDriveResponseCarPartial *)(g_car_state_base + car_offset))->response_scale_148) *
        (control * 0.01) * ratio;
    if (output == 0.0) {
        /* This existing coefficient has its own original 0.5 address; the
         * header declaration order preserves the divisor-first x87 product. */
        divisor *= 0.5;
    }

    if (control_value != 1 &&
        participant->response_state_08 <= 0) {
        response_state = (double *)(g_car_motion_base + FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE + 172);
        *response_state +=
            (output - *response_state) / divisor;
    } else {
        response_state = (double *)(g_car_motion_base + FT_ACTIVE_CAR_DRIVE_RESPONSE_ACTIVE_PARTICIPANT_INDEX * FT_ACTIVE_CAR_DRIVE_RESPONSE_CAR_MOTION_STRIDE + 172);
        *response_state = output;
    }
}

/* car direction state */


/* Origine : 0x00444F40 UpdateCarDirectionState. */
void ft_sim_update_car_direction_state(int32_t car_index)
{
    FtRaceParticipantDirectionPartial *participant;
    int16_t threshold_b;
    int32_t table_index;
    int32_t next_state;
    int32_t counter;
    int32_t threshold;

    table_index = abs((int32_t)(FT_CAR_DIRECTION_STATE_DIRECTION_MOTION[car_index].direction_speed_98 *
        3.6));
    if (table_index > 199) {
        table_index = 199;
    }

    /* Keep the table B load before the comparison with table A. */
    threshold_b = ((const short *)FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_B)[table_index];
    if (FT_CAR_DIRECTION_STATE_DIRECTION_TABLE_A[table_index] <= threshold_b &&
            ((FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_angle_90 >
                    -1.5707963267949 &&
                FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_angle_90 <
                    1.5707963267949) ||
            FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_angle_90 >
                4.7123889803847)) {
        next_state = 2;
    } else {
        next_state = 1;
    }

    if (FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_state_27c != next_state) {
        ++FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index].direction_change_counter_10;
    } else {
        FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index].direction_change_counter_10 = 0;
    }

    participant = &FT_CAR_DIRECTION_STATE_DIRECTION_PARTICIPANT[car_index];
    if (participant->direction_change_counter_10 >
        participant->direction_change_threshold_14) {
        if (FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_state_27c != next_state &&
            participant->participant_type_04 != 1) {
            ft_sound_start_positional_sound(
                0, 4, 2, 0, 0xD000u, 0x55F0u, 0,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].sound_position_48,
                (float)(int32_t)FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].sound_position_50);
        }
        FT_CAR_DIRECTION_STATE_DIRECTION_STATE[car_index].direction_state_27c = next_state;
    }
}


