/**
 * @file update_active_car_sound_and_particle_effects.c
 * @brief Intensité des commandes, sons et particules de la voiture active
 * (0x00442E90, 0x00442FE0), un seul fichier d'origine.
 *
 * Limites : 0,4, -1,0 et 2,0 répétés avec integrate_active_car_dynamics (avant) ; 2,0 et 20,0 avec
 * emit_active_car_sound_and_particle_burst (après).
 */
#include "game/simulation/update_active_car_sound_and_particle_effects.h"
#include "game/players/race_humans.h"
#include "game/audio/audio.h"
#include "game/data/global_data_links.h"
#include "game/simulation/emit_active_car_sound_and_particle_burst.h"
#include "game/simulation/emit_active_car_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/race_timing_reset.h"


/* Origine : 0x00442E90 UpdateActiveCarControlIntensityState. */
/**
 * @brief Applique l'intensité de commande aux drapeaux de la voiture active
 *        (voir update_active_car_sound_and_particle_effects.h).
 */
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


/* Origine : 0x00442FE0 UpdateActiveCarSoundAndParticleEffects. */
/** Sons, valeurs de mouvement temporaires et particules de
 *  la voiture active. */
void ft_sim_update_active_car_sound_and_particle_effects(void)
{
    FtSimCar *car;
    FtSimCarBody *motion;
    FtSimRaceParticipant *participant;
    FtAudioVoice *voice;
    double *field;
    int32_t handle;
    int32_t mode;
    float extra;

    if (FT_SIM_ACTIVE_CAR->turbo_burst_request == 1) {
        ft_sim_emit_active_car_sound_and_particle_burst();
        handle = FT_SIM_ACTIVE_CAR->turbo_sound_handle;
        if (handle != 0) {
            voice = ft_audio_resolve_sound_voice_handle(handle);
            if (voice != 0)
                voice->playback_rate_hz = 0;
        }
        car = FT_SIM_ACTIVE_CAR;
        car->turbo_sound_handle = ft_sound_start_positional_sound(0,3,0,0,40960,FT_SOUND_RATE_HZ,0,
            (float)(int32_t)car->rear_axle_x,
            (float)(int32_t)car->rear_axle_z);
        FT_SIM_ACTIVE_CAR->turbo_burst_request = 0;
    }
    car = FT_SIM_ACTIVE_CAR;
    mode = car->turbo_mode;
    if (mode != 0) {
        car->turbo_charge -= 2.5;
        field = &FT_SIM_ACTIVE_CAR->turbo_charge;
        /* L'original compare zéro au champ ; un résultat non ordonné saute l'effacement. */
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
            if (ft_race_is_human_car(g_app_active_race_participant_index)) {
                car->turbo_sound_handle = ft_sound_start_positional_sound(0,3,2,0,65536,FT_SOUND_RATE_HZ,0,
                    (float)(int32_t)car->rear_axle_x,
                    (float)(int32_t)car->rear_axle_z);
            }
            FT_SIM_ACTIVE_CAR->turbo_charge = 100.0;
        }
    }
    if (FT_SIM_ACTIVE_CAR->turbo_mode > 0)
        ft_sim_emit_active_car_particle_effects();
}


/* Defined by update_script_player_object_transforms.c (0x00492404). */
