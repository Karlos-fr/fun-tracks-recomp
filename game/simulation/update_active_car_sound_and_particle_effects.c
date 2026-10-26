/*
 * ft_sim_update_active_car_control_intensity_state, ft_sim_update_active_car_sound_and_particle_effects: one
 * original source file (0x00442E90, 0x00442FE0).
 * Boundary with the previous file (integrate_active_car_dynamics): 0.4 at 0x0047AAB8 and
 * 0x0047AA30; -1.0 at 0x0047AAC0 and 0x0047AA90; 2.0 at 0x0047AAC8 and 0x0047AA48.
 * Boundary with the next file (emit_active_car_sound_and_particle_burst): 2.0 at
 * 0x0047AAC8 and 0x0047AB20; 20.0 at 0x0047AAE0 and 0x0047AB28.
 * No duplicated constant between ft_sim_update_active_car_control_intensity_state and
 * ft_sim_update_active_car_sound_and_particle_effects: kept together.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_active_car_sound_and_particle_effects.h"
#include "game/data/global_data_links.h"
#include "game/simulation/emit_active_car_sound_and_particle_burst.h"
#include "game/simulation/emit_active_car_particle_effects.h"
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

/* update active car control intensity */

/* Origine : 0x00442E90 UpdateActiveCarControlIntensityState. */
/* Applies the caller's intensity to the active car's control flags. */
void ft_sim_update_active_car_control_intensity_state(int32_t intensity)
{
    FtSimCar *car;
    car = FT_SIM_ACTIVE_CAR;
    if (car->has_finished == 1 && car->is_qualified == 0) {
        /* C0 also accepts an unordered comparison in the original. */
        if (!((g_sim_active_car_count - car->finish_position) *
              0.4 + car->race_time_s >=
              g_race_elapsed_seconds))
            intensity = 100;
    }
    if (intensity > 50)
        FT_SIM_ACTIVE_CAR_BODY->is_sliding = 1;
    else
        FT_SIM_ACTIVE_CAR_BODY->is_sliding = 0;
    /* The literal keeps FLD time / FCOMP threshold; extern reverses them. */
    if (g_race_start_countdown_time > -1.0)
        FT_SIM_ACTIVE_CAR_BODY->is_sliding = 1;
    if (intensity > 80 && FT_SIM_ACTIVE_CAR_BODY->forward_speed_mps > 2.0)
        FT_SIM_ACTIVE_CAR->forced_skid_frames = 10;
}

/* active car sound and particles */
/* Active-car sound requests and temporary motion effects.
 */

/* Origine : 0x00442FE0 UpdateActiveCarSoundAndParticleEffects. */
/* Updates sound handles, temporary motion values and particle emission.
 * Literal constants retain the original operands; the merged pool is compared memberwise.
 * Parameters: none. Returns: nothing.
 */
void ft_sim_update_active_car_sound_and_particle_effects(void)
{
    FtSimCar *car;
    FtSimCarBody *motion;
    FtSimRaceParticipant *participant;
    unsigned char *voice;
    double *field;
    int32_t handle;
    int32_t mode;
    float extra;

    if (FT_SIM_ACTIVE_CAR->turbo_burst_request == 1) {
        ft_sim_emit_active_car_sound_and_particle_burst();
        handle = FT_SIM_ACTIVE_CAR->turbo_sound_handle;
        if (handle != 0) {
            voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(handle);
            if (voice != 0)
                FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(voice,0x10) = 0;
        }
        car = FT_SIM_ACTIVE_CAR;
        car->turbo_sound_handle = ft_sound_start_positional_sound(0,3,0,0,40960,22000,0,
            (float)(int32_t)car->rear_axle_x,
            (float)(int32_t)car->rear_axle_z);
        FT_SIM_ACTIVE_CAR->turbo_burst_request = 0;
    }
    car = FT_SIM_ACTIVE_CAR;
    mode = car->turbo_mode;
    if (mode != 0) {
        car->turbo_charge -= 2.5;
        field = &FT_SIM_ACTIVE_CAR->turbo_charge;
        /* Original compares zero with the field; unordered skips clearing. */
        if (0.0 >= *field) {
            *field = 0.0;
            FT_SIM_ACTIVE_CAR->turbo_mode = 0;
            FT_SIM_ACTIVE_CAR->turbo_frames = 0;
        }
        motion = FT_SIM_ACTIVE_CAR_BODY;
        extra = (float)((20.0 - motion->forward_speed_mps) * 10000.0);
        if (!(extra >= 0.0f))
            extra = 0.0f;
        car = FT_SIM_ACTIVE_CAR;
        if (car->turbo_mode == 1) {
            participant = FT_SIM_ACTIVE_PARTICIPANT;
            if (participant->driver_kind != 1)
                motion->drive_force =
                    g_sim_computer_car_effect_coefficient_by_model[participant->vehicle_model] *
                    car->turbo_charge + motion->drive_force + extra;
            else {
                motion->drive_force =
                    g_sim_player_car_effect_coefficient * car->turbo_charge + motion->drive_force + extra;
            }
        } else if (car->turbo_mode == 2) {
            motion->drive_force = car->turbo_charge * 20000.0 + motion->drive_force + extra;
            field = &FT_SIM_ACTIVE_CAR_BODY->velocity_x_mps;
            car = FT_SIM_ACTIVE_CAR;
            *field += cos(car->heading_rad) * car->turbo_charge * 0.01;
            field = &FT_SIM_ACTIVE_CAR_BODY->velocity_z_mps;
            car = FT_SIM_ACTIVE_CAR;
            *field += sin(car->heading_rad) * car->turbo_charge * 0.01;
        }
    } else {
        field = &car->turbo_charge;
        if (!(*field >= 100.0) && mode == 0) {
            participant = FT_SIM_ACTIVE_PARTICIPANT;
            *field += *(const double *)(const void *)(((uint8_t *)&g_sim_car_effect_rate_by_model[0]) + participant->vehicle_model * 8);
        } else if (*field > 100.0) {
            if (g_app_active_race_participant_index == 0 ||
                (g_race_is_two_players == 1 && g_app_active_race_participant_index == 1)) {
                car->turbo_sound_handle = ft_sound_start_positional_sound(0,3,2,0,65536,22000,0,
                    (float)(int32_t)car->rear_axle_x,
                    (float)(int32_t)car->rear_axle_z);
            }
            FT_SIM_ACTIVE_CAR->turbo_charge = 100.0;
        }
    }
    if (FT_SIM_ACTIVE_CAR->turbo_mode > 0)
        ft_sim_emit_active_car_particle_effects();
}

/* Defined by update_script_player_object_transforms.c (0x004923D8). */

/* Defined by update_script_player_object_transforms.c (0x00492404). */
