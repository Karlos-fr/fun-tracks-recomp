/*
 * EmitActiveCarParticleEffects (0x00443760): an original source file of its own.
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

// FUNCTION: FUNWIN 0x00443760
/* Emits commands from the active car's positions, angles and effect state.
 * Parameters: none. Returns: nothing. Command words5C/60 are left untouched.
 */
void EmitActiveCarParticleEffects(void)
{
    unsigned char *car;
    long remaining;
    long burst_remaining;
    long frame_offset;
    long counter;

    /* Count upward: MSVC reverses this loop and restores the original registers. */
    remaining = 0;
    do {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,24) * 512.0);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,40) * 512.0);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = 0;
        g_FtDynamicEffectCommand[13] = 1024;
        g_FtDynamicEffectCommand[9] = 2;
        g_FtDynamicEffectCommand[12] = 153600;
        g_FtDynamicEffectCommand[14] = (long)((uint8_t *)&g_sim_single_particle_frame[0]);
        g_FtDynamicEffectCommand[15] = (long)((double)ft_math_draw_random_unit() * 10.0 + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x5b8));
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = (long)((double)ft_math_draw_random_unit() * 30.0 - 15.0);
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[22] = 26;
        g_FtDynamicEffectCommand[21] = 0;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        ++remaining;
    } while (remaining < 2);
    ++FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x54c);
    car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
    if (FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(car,0x53c) == 2 && (FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(car,0x54c) & 10) == 10) {
        burst_remaining = 10;
        do {
            car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
            g_FtDynamicEffectCommand[0] = 1;
            g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
            g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_FtDynamicEffectCommand[5] = (long)((double)ft_math_draw_random_unit() * 1024.0);
            g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_FtDynamicEffectCommand[8] = 0;
            g_FtDynamicEffectCommand[7] = 1024;
            g_FtDynamicEffectCommand[9] = 4;
            g_FtDynamicEffectCommand[11] = 153;
            g_FtDynamicEffectCommand[12] = 204800;
            g_FtDynamicEffectCommand[13] = 2048;
            g_FtDynamicEffectCommand[14] = (long)(void *)g_app_active_car_particle_resource_grid;
            g_FtDynamicEffectCommand[10] = 0;
            g_FtDynamicEffectCommand[15] = (long)((double)ft_math_draw_random_unit() * 20.0 + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x5b8));
            g_FtDynamicEffectCommand[16] = 0;
            g_FtDynamicEffectCommand[17] = (long)((double)ft_math_draw_random_unit() * 60.0 - 30.0);
            car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
            g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
            g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
            g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
            g_FtDynamicEffectCommand[22] = 50;
            g_FtDynamicEffectCommand[21] = 0;
            ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
            --burst_remaining;
        } while (burst_remaining != 0);
    }
    if (FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_PARTICIPANT,0) == 3) {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        counter = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(car,0x54c);
        frame_offset = (long)(fmod((double)counter,8.0) * 0.5) * 4;
        /* Only the low byte selects the side; counter then carries style 2. */
        if ((unsigned char)counter & 8) {
            g_FtDynamicEffectCommand[0] = 1;
            g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
            /* Reuse the finished loop counter for zero through the angle conversions. */
            remaining = 0;
            g_FtDynamicEffectCommand[4] = remaining;
            g_FtDynamicEffectCommand[5] = remaining;
            g_FtDynamicEffectCommand[6] = remaining;
            g_FtDynamicEffectCommand[7] = 1024;
            g_FtDynamicEffectCommand[8] = remaining;
            counter = 2;
            g_FtDynamicEffectCommand[9] = counter;
            g_FtDynamicEffectCommand[10] = remaining;
            g_FtDynamicEffectCommand[11] = remaining;
            g_FtDynamicEffectCommand[12] = 307200;
            g_FtDynamicEffectCommand[13] = remaining;
            g_FtDynamicEffectCommand[14] = (long)(void *)(((uint8_t *)&g_sim_car_particle_frames[1][0]) + frame_offset * 4);
            g_FtDynamicEffectCommand[15] = remaining;
            g_FtDynamicEffectCommand[16] = -25;
            g_FtDynamicEffectCommand[17] = 12;
        } else {
            g_FtDynamicEffectCommand[0] = 1;
            g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
            /* Reuse the finished loop counter for zero through the angle conversions. */
            remaining = 0;
            g_FtDynamicEffectCommand[4] = remaining;
            g_FtDynamicEffectCommand[5] = remaining;
            g_FtDynamicEffectCommand[6] = remaining;
            g_FtDynamicEffectCommand[7] = 1024;
            g_FtDynamicEffectCommand[8] = remaining;
            counter = 2;
            g_FtDynamicEffectCommand[9] = counter;
            g_FtDynamicEffectCommand[10] = remaining;
            g_FtDynamicEffectCommand[11] = remaining;
            g_FtDynamicEffectCommand[12] = 307200;
            g_FtDynamicEffectCommand[13] = remaining;
            g_FtDynamicEffectCommand[14] = (long)(void *)(((uint8_t *)&g_sim_car_particle_frames[0][0]) + frame_offset * 4);
            g_FtDynamicEffectCommand[15] = remaining;
            g_FtDynamicEffectCommand[16] = -25;
            g_FtDynamicEffectCommand[17] = -12;
        }
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[21] = remaining;
        g_FtDynamicEffectCommand[22] = counter;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }
    if (FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_LONG(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_PARTICIPANT,0) != 8)
        return;
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x534))) {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,24) * 921.6);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,40) * 921.6);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 4096;
        g_FtDynamicEffectCommand[13] = 4096;
        g_FtDynamicEffectCommand[9] = 5;
        g_FtDynamicEffectCommand[11] = 61;
        g_FtDynamicEffectCommand[12] = 102400;
        g_FtDynamicEffectCommand[14] = (long)(void *)g_app_flying_parts_smoke_frames;
        g_FtDynamicEffectCommand[15] = -25;
        g_FtDynamicEffectCommand[16] = -50;
        g_FtDynamicEffectCommand[17] = 22;
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[22] = 50;
        g_FtDynamicEffectCommand[21] = 0;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x534))) {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,24) * 921.6);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,40) * 921.6);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 4096;
        g_FtDynamicEffectCommand[13] = 4096;
        g_FtDynamicEffectCommand[9] = 5;
        g_FtDynamicEffectCommand[11] = 61;
        g_FtDynamicEffectCommand[12] = 102400;
        g_FtDynamicEffectCommand[14] = (long)(void *)g_app_flying_parts_smoke_frames;
        g_FtDynamicEffectCommand[15] = -25;
        g_FtDynamicEffectCommand[16] = -50;
        g_FtDynamicEffectCommand[17] = -22;
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[22] = 50;
        g_FtDynamicEffectCommand[21] = 0;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x534))) {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,24) * 921.6);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,40) * 921.6);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 4096;
        g_FtDynamicEffectCommand[13] = 4096;
        g_FtDynamicEffectCommand[9] = 5;
        g_FtDynamicEffectCommand[11] = 61;
        g_FtDynamicEffectCommand[12] = 102400;
        g_FtDynamicEffectCommand[14] = (long)(void *)g_app_flying_parts_smoke_frames;
        g_FtDynamicEffectCommand[15] = -25;
        g_FtDynamicEffectCommand[16] = -50;
        g_FtDynamicEffectCommand[17] = 22;
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[22] = 50;
        g_FtDynamicEffectCommand[21] = 0;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }
    /* Four independent gates; C0 in the original also accepts unordered. */
    if (!((double)ft_math_draw_random_unit() * 100.0 >= FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,0x534))) {
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,16) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,24) * 921.6);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() * 1024.0 - 512.0) + FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR,40) * 921.6);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 4096;
        g_FtDynamicEffectCommand[13] = 4096;
        g_FtDynamicEffectCommand[9] = 5;
        g_FtDynamicEffectCommand[11] = 61;
        g_FtDynamicEffectCommand[12] = 102400;
        g_FtDynamicEffectCommand[14] = (long)(void *)g_app_flying_parts_smoke_frames;
        g_FtDynamicEffectCommand[15] = -25;
        g_FtDynamicEffectCommand[16] = -50;
        g_FtDynamicEffectCommand[17] = -22;
        car = FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_CAR;
        g_FtDynamicEffectCommand[18] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x108) * 572.957795130822);
        g_FtDynamicEffectCommand[19] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0xf8) * 572.957795130822);
        g_FtDynamicEffectCommand[20] = (long)(FT_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_PARTICLE_DOUBLE(car,0x110) * 572.957795130822);
        g_FtDynamicEffectCommand[22] = 50;
        g_FtDynamicEffectCommand[21] = 0;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }
}
