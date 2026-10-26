/*
 * ft_sim_emit_active_car_particle_effects (0x00443760): an original source file of its own.
 * Boundary with the previous file (emit_active_car_sound_and_particle_burst): 1024.0 at
 * 0x0047AB40 and 0x0047AB10; 30.0 at 0x0047AB58 and 0x0047AB38; 4.0 at 0x0047AB70 and
 * 0x0047AB18.
 * Boundary with the next file (spawn_active_car_dynamic_effects): 1024.0 at 0x0047AB40
 * and 0x0047ABC8; 512.0 at 0x0047AB48 and 0x0047ABD0; 572.957795130822 at 0x0047AB68 and
 * 0x0047ABE0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/emit_active_car_particle_effects.h"
#include "reconstruction/global_data_links.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* emit active car particle effects */
/* Shared dynamic-object commands for active-car particle effects.
 */

/* Origine : 0x00443760 EmitActiveCarParticleEffects. */
/* Emits commands from the active car's positions, angles and effect state.
 * Parameters: none. Returns: nothing. Command words5C/60 are left untouched.
 */
void ft_sim_emit_active_car_particle_effects(void)
{
    FtSimCar *car;
    int32_t remaining;
    int32_t burst_remaining;
    int32_t frame_offset;
    int32_t counter;

    /* Count upward: MSVC reverses this loop and restores the original registers. */
    remaining = 0;
    do {
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[0] = 1;
        g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
        g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
        g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + car->velocity_x * 512.0);
        g_sim_dynamic_effect_request[5] = 1024;
        g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_SIM_ACTIVE_CAR->velocity_z * 512.0);
        g_sim_dynamic_effect_request[7] = 1024;
        g_sim_dynamic_effect_request[8] = 0;
        g_sim_dynamic_effect_request[10] = 0;
        g_sim_dynamic_effect_request[11] = 0;
        g_sim_dynamic_effect_request[13] = 1024;
        g_sim_dynamic_effect_request[9] = 2;
        g_sim_dynamic_effect_request[12] = 153600;
        g_sim_dynamic_effect_request[14] = (int32_t)((uint8_t *)&g_sim_single_particle_frame[0]);
        g_sim_dynamic_effect_request[15] = (int32_t)((double)ft_math_draw_random_unit() * 10.0 + FT_SIM_ACTIVE_CAR->body_min_x);
        g_sim_dynamic_effect_request[16] = 0;
        g_sim_dynamic_effect_request[17] = (int32_t)((double)ft_math_draw_random_unit() * 30.0 - 15.0);
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[22] = 26;
        g_sim_dynamic_effect_request[21] = 0;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
        ++remaining;
    } while (remaining < 2);
    ++FT_SIM_ACTIVE_CAR->turbo_frames;
    car = FT_SIM_ACTIVE_CAR;
    if (car->turbo_mode == 2 && (car->turbo_frames & 10) == 10) {
        burst_remaining = 10;
        do {
            car = FT_SIM_ACTIVE_CAR;
            g_sim_dynamic_effect_request[0] = 1;
            g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
            g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
            g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
            g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_sim_dynamic_effect_request[5] = (int32_t)((double)ft_math_draw_random_unit() * 1024.0);
            g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_sim_dynamic_effect_request[8] = 0;
            g_sim_dynamic_effect_request[7] = 1024;
            g_sim_dynamic_effect_request[9] = 4;
            g_sim_dynamic_effect_request[11] = 153;
            g_sim_dynamic_effect_request[12] = 204800;
            g_sim_dynamic_effect_request[13] = 2048;
            g_sim_dynamic_effect_request[14] = (int32_t)(void *)g_app_active_car_particle_resource_grid;
            g_sim_dynamic_effect_request[10] = 0;
            g_sim_dynamic_effect_request[15] = (int32_t)((double)ft_math_draw_random_unit() * 20.0 + FT_SIM_ACTIVE_CAR->body_min_x);
            g_sim_dynamic_effect_request[16] = 0;
            g_sim_dynamic_effect_request[17] = (int32_t)((double)ft_math_draw_random_unit() * 60.0 - 30.0);
            car = FT_SIM_ACTIVE_CAR;
            g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
            g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
            g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
            g_sim_dynamic_effect_request[22] = 50;
            g_sim_dynamic_effect_request[21] = 0;
            ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
            --burst_remaining;
        } while (burst_remaining != 0);
    }
    if (FT_SIM_ACTIVE_PARTICIPANT->vehicle_model == 3) {
        car = FT_SIM_ACTIVE_CAR;
        counter = car->turbo_frames;
        frame_offset = (int32_t)(fmod((double)counter,8.0) * 0.5) * 4;
        /* Only the low byte selects the side; counter then carries style 2. */
        if ((unsigned char)counter & 8) {
            g_sim_dynamic_effect_request[0] = 1;
            g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
            g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
            g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
            /* Reuse the finished loop counter for zero through the angle conversions. */
            remaining = 0;
            g_sim_dynamic_effect_request[4] = remaining;
            g_sim_dynamic_effect_request[5] = remaining;
            g_sim_dynamic_effect_request[6] = remaining;
            g_sim_dynamic_effect_request[7] = 1024;
            g_sim_dynamic_effect_request[8] = remaining;
            counter = 2;
            g_sim_dynamic_effect_request[9] = counter;
            g_sim_dynamic_effect_request[10] = remaining;
            g_sim_dynamic_effect_request[11] = remaining;
            g_sim_dynamic_effect_request[12] = 307200;
            g_sim_dynamic_effect_request[13] = remaining;
            g_sim_dynamic_effect_request[14] = (int32_t)(void *)(((uint8_t *)&g_sim_car_particle_frames[1][0]) + frame_offset * 4);
            g_sim_dynamic_effect_request[15] = remaining;
            g_sim_dynamic_effect_request[16] = -25;
            g_sim_dynamic_effect_request[17] = 12;
        } else {
            g_sim_dynamic_effect_request[0] = 1;
            g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
            g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
            g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
            /* Reuse the finished loop counter for zero through the angle conversions. */
            remaining = 0;
            g_sim_dynamic_effect_request[4] = remaining;
            g_sim_dynamic_effect_request[5] = remaining;
            g_sim_dynamic_effect_request[6] = remaining;
            g_sim_dynamic_effect_request[7] = 1024;
            g_sim_dynamic_effect_request[8] = remaining;
            counter = 2;
            g_sim_dynamic_effect_request[9] = counter;
            g_sim_dynamic_effect_request[10] = remaining;
            g_sim_dynamic_effect_request[11] = remaining;
            g_sim_dynamic_effect_request[12] = 307200;
            g_sim_dynamic_effect_request[13] = remaining;
            g_sim_dynamic_effect_request[14] = (int32_t)(void *)(((uint8_t *)&g_sim_car_particle_frames[0][0]) + frame_offset * 4);
            g_sim_dynamic_effect_request[15] = remaining;
            g_sim_dynamic_effect_request[16] = -25;
            g_sim_dynamic_effect_request[17] = -12;
        }
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[21] = remaining;
        g_sim_dynamic_effect_request[22] = counter;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
    }
    if (FT_SIM_ACTIVE_PARTICIPANT->vehicle_model != 8)
        return;
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_SIM_ACTIVE_CAR->turbo_charge)) {
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[0] = 1;
        g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
        g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
        g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + car->velocity_x * 921.6);
        g_sim_dynamic_effect_request[5] = 1024;
        g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_SIM_ACTIVE_CAR->velocity_z * 921.6);
        g_sim_dynamic_effect_request[7] = 1024;
        g_sim_dynamic_effect_request[8] = 0;
        g_sim_dynamic_effect_request[10] = 4096;
        g_sim_dynamic_effect_request[13] = 4096;
        g_sim_dynamic_effect_request[9] = 5;
        g_sim_dynamic_effect_request[11] = 61;
        g_sim_dynamic_effect_request[12] = 102400;
        g_sim_dynamic_effect_request[14] = (int32_t)(void *)g_app_flying_parts_smoke_frames;
        g_sim_dynamic_effect_request[15] = -25;
        g_sim_dynamic_effect_request[16] = -50;
        g_sim_dynamic_effect_request[17] = 22;
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[22] = 50;
        g_sim_dynamic_effect_request[21] = 0;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_SIM_ACTIVE_CAR->turbo_charge)) {
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[0] = 1;
        g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
        g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
        g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + car->velocity_x * 921.6);
        g_sim_dynamic_effect_request[5] = 1024;
        g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_SIM_ACTIVE_CAR->velocity_z * 921.6);
        g_sim_dynamic_effect_request[7] = 1024;
        g_sim_dynamic_effect_request[8] = 0;
        g_sim_dynamic_effect_request[10] = 4096;
        g_sim_dynamic_effect_request[13] = 4096;
        g_sim_dynamic_effect_request[9] = 5;
        g_sim_dynamic_effect_request[11] = 61;
        g_sim_dynamic_effect_request[12] = 102400;
        g_sim_dynamic_effect_request[14] = (int32_t)(void *)g_app_flying_parts_smoke_frames;
        g_sim_dynamic_effect_request[15] = -25;
        g_sim_dynamic_effect_request[16] = -50;
        g_sim_dynamic_effect_request[17] = -22;
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[22] = 50;
        g_sim_dynamic_effect_request[21] = 0;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_SIM_ACTIVE_CAR->turbo_charge)) {
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[0] = 1;
        g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
        g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
        g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + car->velocity_x * 921.6);
        g_sim_dynamic_effect_request[5] = 1024;
        g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_SIM_ACTIVE_CAR->velocity_z * 921.6);
        g_sim_dynamic_effect_request[7] = 1024;
        g_sim_dynamic_effect_request[8] = 0;
        g_sim_dynamic_effect_request[10] = 4096;
        g_sim_dynamic_effect_request[13] = 4096;
        g_sim_dynamic_effect_request[9] = 5;
        g_sim_dynamic_effect_request[11] = 61;
        g_sim_dynamic_effect_request[12] = 102400;
        g_sim_dynamic_effect_request[14] = (int32_t)(void *)g_app_flying_parts_smoke_frames;
        g_sim_dynamic_effect_request[15] = -25;
        g_sim_dynamic_effect_request[16] = -50;
        g_sim_dynamic_effect_request[17] = 22;
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[22] = 50;
        g_sim_dynamic_effect_request[21] = 0;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_SIM_ACTIVE_CAR->turbo_charge)) {
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[0] = 1;
        g_sim_dynamic_effect_request[1] = (int32_t)(car->position_x * 1024.0);
        g_sim_dynamic_effect_request[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request[3] = (int32_t)(car->position_z * 1024.0);
        g_sim_dynamic_effect_request[4] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + car->velocity_x * 921.6);
        g_sim_dynamic_effect_request[5] = 1024;
        g_sim_dynamic_effect_request[6] = (int32_t)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_SIM_ACTIVE_CAR->velocity_z * 921.6);
        g_sim_dynamic_effect_request[7] = 1024;
        g_sim_dynamic_effect_request[8] = 0;
        g_sim_dynamic_effect_request[10] = 4096;
        g_sim_dynamic_effect_request[13] = 4096;
        g_sim_dynamic_effect_request[9] = 5;
        g_sim_dynamic_effect_request[11] = 61;
        g_sim_dynamic_effect_request[12] = 102400;
        g_sim_dynamic_effect_request[14] = (int32_t)(void *)g_app_flying_parts_smoke_frames;
        g_sim_dynamic_effect_request[15] = -25;
        g_sim_dynamic_effect_request[16] = -50;
        g_sim_dynamic_effect_request[17] = -22;
        car = FT_SIM_ACTIVE_CAR;
        g_sim_dynamic_effect_request[18] = (int32_t)(car->roll_rad * 572.957795130822);
        g_sim_dynamic_effect_request[19] = (int32_t)(car->heading_rad * 572.957795130822);
        g_sim_dynamic_effect_request[20] = (int32_t)(car->pitch_rad * 572.957795130822);
        g_sim_dynamic_effect_request[22] = 50;
        g_sim_dynamic_effect_request[21] = 0;
        ft_sim_insert_dynamic_world_object(g_sim_dynamic_effect_request);
    }
}
