/*
 * ft_sim_emit_car_impact_sound_and_particles (0x004242B0): an original source file of its own.
 * Boundary with the previous file (update_car_planar_response): 0.5 at 0x00479C00 and
 * 0x00479BB8; 3.0 at 0x00479C28 and 0x00479BD8.
 * Boundary with the next file (update_car_race_state): 0.5 at 0x00479C00 and 0x00479C78;
 * 30.0 at 0x00479C08 and 0x00479C58; 1024.0 at 0x00479C18 and 0x00479CF0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/emit_car_impact_sound_and_particles.h"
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

/* Origine : 0x004242B0 EmitCarImpactSoundAndParticles. */
/* Emit one positional impact sound and six dynamic particle records.
 * Parameters: car_a and car_b select 18508-byte car and 464-byte motion records.
 * Returns: nothing. */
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

    sound_car = (FtSimCar *)((unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_a * 18508);
    ft_sound_start_positional_sound(0, 2, 0, 0, volume, 22000, 0, (float)sound_car->position_x, (float)sound_car->position_z);

    count = 6;
    do {
        motion_a = ((uint8_t *)g_car_motion_base) + car_a * 464;
        car_a_ptr = (unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_a * 18508;
        car_b_ptr = (unsigned char *)(*(FtSimCar * *)&g_car_state_base) + car_b * 18508;
        g_sim_dynamic_effect_request.words[0] = 5;
        g_sim_dynamic_effect_request.words[1] = (int32_t)(FT_CAR_STATE_MOTION_D64(motion_a, 0x1c0) * 22282.24);
        /* Parenthesized: MSVC 4.2 would fold * 0.5 * 1024.0 into one constant. */
        g_sim_dynamic_effect_request.words[2] = (int32_t)(((FT_CAR_STATE_MOTION_D64(car_b_ptr, 0x08) +
            FT_CAR_STATE_MOTION_D64(car_a_ptr, 0x08)) * 0.5) * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(FT_CAR_STATE_MOTION_D64(motion_a, 0x1c8) * 22282.24);
        g_sim_dynamic_effect_request.words[4] = (int32_t)((ft_math_draw_random_unit() * 6.0 +
            (FT_CAR_STATE_MOTION_D64(car_b_ptr, 0x640) + FT_CAR_STATE_MOTION_D64(car_a_ptr, 0x640)) * 0.5 -
            3.0) * 1024.0);
        spread = ft_math_draw_random_unit() * 3.0;
        g_sim_dynamic_effect_request.words[5] = (int32_t)((spread + 3.0) * 1024.0);
        g_sim_dynamic_effect_request.words[6] = (int32_t)((ft_math_draw_random_unit() * 6.0 +
            (FT_CAR_STATE_MOTION_D64(car_b_ptr, 0x648) + FT_CAR_STATE_MOTION_D64(car_a_ptr, 0x648)) * 0.5 -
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
