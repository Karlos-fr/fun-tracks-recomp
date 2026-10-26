#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_emit_car_recovery_sound_and_particles (0x00423AA0). Original file: pool
 * 0x00479B30-0x00479B9F; car_simulation_runtime follows (0x00423EA0).
 */
#include "game/application/emit_car_recovery_sound_and_particles.h"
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

#define I32_AT(p,o) (*(int32_t *)((uint8_t *)(p) + (o)))
#define D64_AT(p,o) (*(double *)((uint8_t *)(p) + (o)))
#define CURRENT_CAR (((unsigned char *)(uintptr_t)g_car_state_base) + car_offset)

/* Origine : 0x00423AA0 EmitCarRecoverySoundAndParticles. */
void ft_app_emit_car_recovery_sound_and_particles(int32_t car_index)
{
    int32_t car_offset;
    int32_t mode;
    int32_t intensity;
    double impact_delta;
    double floor_ref;

    car_offset = car_index * 0x484c;
    impact_delta = D64_AT(CURRENT_CAR, 0x128) - D64_AT(CURRENT_CAR, 0x120);
    if (fabs(D64_AT(CURRENT_CAR, 0x118)) < 50.0 && fabs(impact_delta) > 4.0) {
        impact_delta = 0.0;
    }
    if (fabs(D64_AT(CURRENT_CAR, 0x118) * 0.05) < impact_delta) {
        impact_delta = 0.0;
    }

    D64_AT(CURRENT_CAR, 0x20) += 0.2;
    D64_AT(CURRENT_CAR, 0x08) -= D64_AT(CURRENT_CAR, 0x20);

    floor_ref = D64_AT(CURRENT_CAR, 0x120) + 5.0;
    if (floor_ref <= D64_AT(CURRENT_CAR, 0x08)) {
        goto cleanup;
    }
    D64_AT(CURRENT_CAR, 0x08) = floor_ref;

    if (I32_AT(CURRENT_CAR, 0x270) == 0) {
        D64_AT(CURRENT_CAR, 0x20) = impact_delta;
        goto cleanup;
    }
    if (I32_AT(CURRENT_CAR, 0x270) != 1) {
        goto cleanup;
    }

    if (D64_AT(CURRENT_CAR, 0x20) > 8.0) {
        D64_AT(CURRENT_CAR, 0x20) *= (-0.2);
    } else {
        D64_AT(CURRENT_CAR, 0x20) *= 0.5;
    }
    if (D64_AT(CURRENT_CAR, 0x20) < (-15.0)) {
        D64_AT(CURRENT_CAR, 0x20) = -15.0;
    }
    I32_AT(CURRENT_CAR, 0x270) = 0;
    I32_AT(CURRENT_CAR, 0x278) = 1;

    mode = I32_AT(CURRENT_CAR, 0x170);
    if (mode == 100 ||
        ((((mode >= 110 && mode <= 130) || (mode >= 20 && mode < 30)) &&
          I32_AT(CURRENT_CAR, 0x274) == 1)) ||
        (-35.0) > impact_delta) {
        I32_AT(CURRENT_CAR, 0x354) = 1;
        g_sim_dynamic_effect_request.words[0] = 3;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(D64_AT(CURRENT_CAR, 0x48) * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(D64_AT(CURRENT_CAR, 0x08) * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(D64_AT(CURRENT_CAR, 0x50) * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[7] = 1;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 0x50;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        I32_AT(CURRENT_CAR, 0x4844) = -1;
    }

    {
        int32_t mode2;
        uint8_t *state_car;
        state_car = ((unsigned char *)(uintptr_t)g_car_state_base) + car_offset;
    mode2 = I32_AT(state_car, 0x170);
    if (mode2 == 101 ||
        (((mode2 >= 130 && mode2 <= 150) || (mode2 >= 30 && mode2 < 40)) &&
         I32_AT(state_car, 0x274) == 1)) {
        I32_AT(state_car, 0x358) = 1;
        g_sim_dynamic_effect_request.words[0] = 7;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(D64_AT(CURRENT_CAR, 0x48) * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(D64_AT(CURRENT_CAR, 0x08) * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(D64_AT(CURRENT_CAR, 0x50) * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 0x50;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        I32_AT(CURRENT_CAR, 0x4844) = -2;
    }
    }

    intensity = (int32_t)(fabs(D64_AT(CURRENT_CAR, 0x20) * 64.0) + 4096.0);
    if (intensity > 0x10000) {
        intensity = 0x10000;
    }

    ft_sound_start_positional_sound(
        0, 2, 3, 0, intensity, 0x55f0, 0,
        (float)(int32_t)D64_AT(CURRENT_CAR, 0x00),
        (float)(int32_t)D64_AT(CURRENT_CAR, 0x10));

cleanup:
    if (I32_AT(((unsigned char *)(uintptr_t)g_car_state_base), 0x528) == 1 &&
        I32_AT(((unsigned char *)(uintptr_t)g_car_state_base), 0x604) == 1) {
        int32_t i, reset_offset;
        i = 1;
        if (g_sim_active_car_count > i) {
            reset_offset = 0x484c;
            do {
                reset_offset += 0x484c;
                ++i;
                D64_AT(((unsigned char *)(uintptr_t)g_car_state_base) + reset_offset - 0x484c, 0x08) = 1800.0;
            } while (g_sim_active_car_count > i);
        }
    }
}
#undef I32_AT
#undef D64_AT
#undef CURRENT_CAR


/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"
