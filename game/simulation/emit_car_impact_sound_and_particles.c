/**
 * @file emit_car_impact_sound_and_particles.c
 * @brief Son et particules du choc entre deux voitures (0x004242B0).
 *
 * Fichier d'origine à part. Limites : 0,5 et 3,0 répétés avec update_car_planar_response
 * (avant) ; 0,5, 30,0 et 1024,0 avec update_car_race_state (après).
 */
#include "game/simulation/emit_car_impact_sound_and_particles.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"

/* Origine : 0x004242B0 EmitCarImpactSoundAndParticles. */
/** Son du choc entre les voitures car_a et car_b et six particules. */
void ft_sim_emit_car_impact_sound_and_particles(int32_t car_a, int32_t car_b)
{
    int32_t volume;
    int32_t count;
    unsigned char *motion_a;
    unsigned char *car_a_ptr;
    unsigned char *car_b_ptr;
    FtSimCar *sound_car;
    double spread;

    volume = (int32_t)((fabs(
        FT_CAR_STATE_MOTION_D64(((uint8_t *)g_car_motion_base) + car_b * 464, 0x1b8) +
        FT_CAR_STATE_MOTION_D64(((uint8_t *)g_car_motion_base) + car_a * 464, 0x1b8)) * 0.5) * 30.0);
    if (volume > 65536)
        volume = 65536;

    sound_car = (FtSimCar *)((unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_a * (int32_t)sizeof(FtSimCar));
    ft_sound_start_positional_sound(0, 2, 0, 0, volume, 22000, 0, (float)sound_car->position_x, (float)sound_car->position_z);

    count = 6;
    do {
        motion_a = ((uint8_t *)g_car_motion_base) + car_a * 464;
        car_a_ptr = (unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_a * (int32_t)sizeof(FtSimCar);
        car_b_ptr = (unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_b * (int32_t)sizeof(FtSimCar);
        g_sim_dynamic_effect_request.words[0] = 5;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(FT_CAR_STATE_MOTION_D64(motion_a, 0x1c0) * 22282.24);
        /* Parenthesized: MSVC 4.2 would fold * 0.5 * 1024.0 into one constant. */
        g_sim_dynamic_effect_request.words[2] = (int32_t)(((((FtSimCar *)(car_b_ptr))->position_y +
            ((FtSimCar *)(car_a_ptr))->position_y) * 0.5) * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(FT_CAR_STATE_MOTION_D64(motion_a, 0x1c8) * 22282.24);
        g_sim_dynamic_effect_request.words[4] = (int32_t)((ft_math_draw_random_unit() * 6.0 +
            (((FtSimCar *)(car_b_ptr))->mean_axle_velocity_x + ((FtSimCar *)(car_a_ptr))->mean_axle_velocity_x) * 0.5 -
            3.0) * 1024.0);
        spread = ft_math_draw_random_unit() * 3.0;
        g_sim_dynamic_effect_request.words[5] = (int32_t)((spread + 3.0) * 1024.0);
        g_sim_dynamic_effect_request.words[6] = (int32_t)((ft_math_draw_random_unit() * 6.0 +
            (((FtSimCar *)(car_b_ptr))->mean_axle_velocity_z + ((FtSimCar *)(car_a_ptr))->mean_axle_velocity_z) * 0.5 -
            3.0) * 1024.0);
        g_sim_dynamic_effect_request.words[7] = 1024;
        g_sim_dynamic_effect_request.words[8] = -614;
        g_sim_dynamic_effect_request.words[9] = 0;
        g_sim_dynamic_effect_request.words[10] = 0;
        g_sim_dynamic_effect_request.words[11] = 0;
        g_sim_dynamic_effect_request.words[12] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[13] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[14] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[15] = 0;
        g_sim_dynamic_effect_request.words[16] = 1;
        g_sim_dynamic_effect_request.words[17] = 0;
        g_sim_dynamic_effect_request.words[18] = 0;
        g_sim_dynamic_effect_request.words[19] = 15;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    } while (--count != 0);
}
