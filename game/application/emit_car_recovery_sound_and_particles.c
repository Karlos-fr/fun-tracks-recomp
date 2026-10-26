/**
 * @file emit_car_recovery_sound_and_particles.c
 * @brief Son et particules d'une voiture qui revient en piste (0x00423AA0).
 *
 * Fichier d'origine : réserve 0x00479B30-0x00479B9F ; car_simulation_runtime suit (0x00423EA0).
 */
#include "game/application/emit_car_recovery_sound_and_particles.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/race_timing_reset.h"

#define I32_AT(p,o) (*(int32_t *)((uint8_t *)(p) + (o)))
#define D64_AT(p,o) (*(double *)((uint8_t *)(p) + (o)))
#define CURRENT_CAR (((unsigned char *)(uintptr_t)g_car_state_base) + car_offset)

/* Origine : 0x00423AA0 EmitCarRecoverySoundAndParticles. */
/** Son et particules d'une voiture qui revient en piste. */
void ft_app_emit_car_recovery_sound_and_particles(int32_t car_index)
{
    int32_t car_offset;
    int32_t mode;
    int32_t intensity;
    double impact_delta;
    double floor_ref;

    car_offset = car_index * (int32_t)sizeof(FtSimCar);
    impact_delta = ((FtSimCar *)(CURRENT_CAR))->previous_ground_height - ((FtSimCar *)(CURRENT_CAR))->ground_height;
    if (fabs(((FtSimCar *)(CURRENT_CAR))->speed_kmh) < 50.0 && fabs(impact_delta) > 4.0) {
        impact_delta = 0.0;
    }
    if (fabs(((FtSimCar *)(CURRENT_CAR))->speed_kmh * 0.05) < impact_delta) {
        impact_delta = 0.0;
    }

    ((FtSimCar *)(CURRENT_CAR))->velocity_y += 0.2;
    ((FtSimCar *)(CURRENT_CAR))->position_y -= ((FtSimCar *)(CURRENT_CAR))->velocity_y;

    floor_ref = ((FtSimCar *)(CURRENT_CAR))->ground_height + 5.0;
    if (floor_ref <= ((FtSimCar *)(CURRENT_CAR))->position_y) {
        goto cleanup;
    }
    ((FtSimCar *)(CURRENT_CAR))->position_y = floor_ref;

    if (((FtSimCar *)(CURRENT_CAR))->is_airborne == 0) {
        ((FtSimCar *)(CURRENT_CAR))->velocity_y = impact_delta;
        goto cleanup;
    }
    if (((FtSimCar *)(CURRENT_CAR))->is_airborne != 1) {
        goto cleanup;
    }

    if (((FtSimCar *)(CURRENT_CAR))->velocity_y > 8.0) {
        ((FtSimCar *)(CURRENT_CAR))->velocity_y *= (-0.2);
    } else {
        ((FtSimCar *)(CURRENT_CAR))->velocity_y *= 0.5;
    }
    if (((FtSimCar *)(CURRENT_CAR))->velocity_y < (-15.0)) {
        ((FtSimCar *)(CURRENT_CAR))->velocity_y = -15.0;
    }
    ((FtSimCar *)(CURRENT_CAR))->is_airborne = 0;
    ((FtSimCar *)(CURRENT_CAR))->landing_frames = 1;

    mode = I32_AT(CURRENT_CAR, 0x170);
    if (mode == 100 ||
        ((((mode >= 110 && mode <= 130) || (mode >= 20 && mode < 30)) &&
          ((FtSimCar *)(CURRENT_CAR))->is_on_upper_level == 1)) ||
        (-35.0) > impact_delta) {
        ((FtSimCar *)(CURRENT_CAR))->is_recovering_fall = 1;
        g_sim_dynamic_effect_request.words[0] = 3;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[7] = 1;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 0x50;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        ((FtSimCar *)(CURRENT_CAR))->network_event = -1;
    }

    {
        int32_t mode2;
        uint8_t *state_car;
        state_car = ((unsigned char *)(uintptr_t)g_car_state_base) + car_offset;
    mode2 = I32_AT(state_car, 0x170);
    if (mode2 == 101 ||
        (((mode2 >= 130 && mode2 <= 150) || (mode2 >= 30 && mode2 < 40)) &&
         ((FtSimCar *)(state_car))->is_on_upper_level == 1)) {
        ((FtSimCar *)(state_car))->is_recovering_crash = 1;
        g_sim_dynamic_effect_request.words[0] = 7;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(((FtSimCar *)(CURRENT_CAR))->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 0x50;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        ((FtSimCar *)(CURRENT_CAR))->network_event = -2;
    }
    }

    intensity = (int32_t)(fabs(((FtSimCar *)(CURRENT_CAR))->velocity_y * 64.0) + 4096.0);
    if (intensity > 0x10000) {
        intensity = 0x10000;
    }

    ft_sound_start_positional_sound(
        0, 2, 3, 0, intensity, 0x55f0, 0,
        (float)(int32_t)((FtSimCar *)(CURRENT_CAR))->position_x,
        (float)(int32_t)((FtSimCar *)(CURRENT_CAR))->position_z);

cleanup:
    if (I32_AT(((unsigned char *)(uintptr_t)g_car_state_base), 0x528) == 1 &&
        I32_AT(((unsigned char *)(uintptr_t)g_car_state_base), 0x604) == 1) {
        int32_t i, reset_offset;
        i = 1;
        if (g_sim_active_car_count > i) {
            reset_offset = (int32_t)sizeof(FtSimCar);
            do {
                reset_offset += (int32_t)sizeof(FtSimCar);
                ++i;
                D64_AT(((unsigned char *)(uintptr_t)g_car_state_base) + reset_offset - (int32_t)sizeof(FtSimCar), 0x08) = 1800.0;
            } while (g_sim_active_car_count > i);
        }
    }
}
#undef I32_AT
#undef D64_AT
#undef CURRENT_CAR


#include "game/application/race_session.h"
