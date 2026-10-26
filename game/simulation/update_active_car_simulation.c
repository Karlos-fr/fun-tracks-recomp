/*
 * ft_sim_update_active_car_simulation (0x00442150): an original source file of its own.
 * Boundary with the previous file (update_active_car_input_and_audio): 1.5707963267949
 * at 0x0047A9F8 and 0x0047A9C8; 100.0 at 0x0047AA10 and 0x0047A9D8.
 * Boundary with the next file (integrate_active_car_dynamics): 1.5707963267949 at
 * 0x0047A9F8 and 0x0047AA38; 4.7123889803847 at 0x0047AA00 and 0x0047AA40; 2.0 at
 * 0x0047AA08 and 0x0047AA48.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_active_car_simulation.h"
#include "game/simulation/integrate_active_car_dynamics.h"
#include "game/simulation/update_active_car_sound_and_particle_effects.h"
#include "game/simulation/emit_active_car_sound_and_particle_burst.h"
#include "game/simulation/spawn_active_car_dynamic_effects.h"
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include "game/simulation/update_active_car_sound_response.h"
#include "game/simulation/update_car_looping_sound_voices.h"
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

/* active car simulation */
/*
 * Simulation de la voiture active depuis les commandes du participant actif.
 */


/* Origine : 0x00442150 UpdateActiveCarSimulation. */
/*
 * Met a jour la simulation de la voiture active depuis quatre valeurs de
 * controle. Les commandes sont parfois restaurees depuis une table de secours
 * quand la premiere vaut 0x1F02.
 *
 * Parameters:
 *   control_a: premiere commande, stockee globalement et testee contre 0x1F02.
 *   control_b: deuxieme commande, utilisee pour l'intensite et des seuils.
 *   control_c: troisieme commande, transmise a ft_sim_update_active_car_drive_response.
 *   control_d: mode de transition final, compare a 1 puis 2.
 * Returns: nothing.
 */
void ft_sim_update_active_car_simulation(
    int32_t control_a,
    int32_t control_b,
    int32_t control_c,
    int32_t control_d)
{
    int32_t active_index;
    FtSimCar *car;
    FtSimRaceParticipant *participant;
    FtSimCarBody *motion;
    FtAudioVoice *voice;
    double *field_0534_ptr;
    int32_t countdown;
    int32_t *countdown_ptr;
    int32_t sound_handle;

    g_sim_active_car_last_commands.command_a_00 = control_a;
    g_sim_active_car_last_commands.command_b_04 = control_b;

    active_index = g_app_active_race_participant_index;
    if (control_a == 0x1F02) {
        control_a = FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_a_00;
        control_b = FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_b_04;
        control_c = FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_c_08;
        control_d = FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_d_0c;
    } else {
        FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_a_00 = control_a;
        FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_b_04 = control_b;
        FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_c_08 = control_c;
        FT_ACTIVE_CAR_SIMULATION_SAVED_COMMANDS[active_index].command_d_0c = control_d;
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    if (car->gear > 0) {
        ft_sim_integrate_active_car_dynamics(control_a, 1);
    } else {
        active_index = g_app_active_race_participant_index;
        participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
        if (participant->is_automatic_gearbox == 0) {
            ft_sim_integrate_active_car_dynamics(-control_a, 0);
        } else {
            ft_sim_integrate_active_car_dynamics(-control_b, 0);
        }
    }

    ft_sim_update_active_car_sound_and_particle_effects();

    active_index = g_app_active_race_participant_index;
    participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
    if (participant->vehicle_model == 8) {
        ft_sim_spawn_active_car_dynamic_effects();
    }
    ft_sim_update_active_car_sound_response();
    ft_sim_update_car_looping_sound_voices();

    active_index = g_app_active_race_participant_index;
    participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
    if (participant->is_automatic_gearbox == 0) {
        ft_sim_update_active_car_control_intensity_state(control_b);
        goto after_state_flag_paths;
    }

    ft_sim_update_active_car_control_intensity_state(0);

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    if (car->rear_slip_angle_rad > -1.5707963267949) {
        if (car->rear_slip_angle_rad < 1.5707963267949) {
            goto metric_window_accepted;
        }
    }
    if (car->rear_slip_angle_rad > 4.7123889803847) {
metric_window_accepted:
        active_index = g_app_active_race_participant_index;
        motion = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_MOTION[active_index];
        if (motion->forward_speed_mps > 2.0) {
            ft_sim_update_active_car_control_intensity_state(control_b);
            goto after_low_state_clear;
        }
    }

    if (control_b <= 5) {
        goto after_low_state_clear;
    }
    if (car->gear != 0) {
        active_index = g_app_active_race_participant_index;
        participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
        if (participant->driver_kind != 1) {
            ft_sound_start_positional_sound(
                0, 4, 2, 0, 0xD000, 0x55F0, 0,
                (float)(int32_t)car->rear_axle_x,
                (float)(int32_t)car->rear_axle_z);
        }
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->gear = 0;

after_low_state_clear:
    if (control_a > 50) {
        active_index = g_app_active_race_participant_index;
        car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
        if (car->gear == 0) {
            if (car->gear == 1) {
                goto set_state_flag_one;
            }
            active_index = g_app_active_race_participant_index;
            participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
            if (participant->driver_kind != 1) {
                ft_sound_start_positional_sound(
                    0, 4, 2, 0, 0xD000, 0x55F0, 0,
                    (float)(int32_t)car->rear_axle_x,
                    (float)(int32_t)car->rear_axle_z);
            }
set_state_flag_one:
            active_index = g_app_active_race_participant_index;
            car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
            car->gear = 1;
        }
    }

after_state_flag_paths:
    ft_sim_update_active_car_drive_response(control_c);

    if (control_d == 1) {
        active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    field_0534_ptr = &car->turbo_charge;
    if (*field_0534_ptr >= 100.0) {
        if (car->turbo_mode == 0) {
            if (0.0 > g_race_start_countdown_time) {
                if (car->has_finished == 0) {
                    car->turbo_mode = 1;

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->turbo_sound_delay = 0;

                    ft_sim_emit_active_car_sound_and_particle_burst();

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    sound_handle = car->turbo_sound_handle;
                    if (sound_handle != 0) {
                        voice = ft_audio_resolve_sound_voice_handle(sound_handle);
                        if (voice != 0) {
                            voice->playback_rate_hz = 0;
                        }
                    }

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->turbo_sound_handle = ft_sound_start_positional_sound(
                        0, 3, 0, 0, 0xA000, 0x55F0, 0,
                        (float)(int32_t)car->rear_axle_x,
                        (float)(int32_t)car->rear_axle_z);
                    goto common_countdown;
                }
            }
        }
    }

    if (car->turbo_mode == 0) {
        if (car->turbo_sound_delay <= 0) {
            if (*field_0534_ptr > 20.0) {
                active_index = g_app_active_race_participant_index;
                participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
                if (participant->driver_kind != 1) {
                    car->turbo_sound_handle = ft_sound_start_positional_sound(
                        0, 3, 1, 0, 0x5000, 0x55F0, 0,
                        (float)(int32_t)car->rear_axle_x,
                        (float)(int32_t)car->rear_axle_z);

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->turbo_sound_delay = 30;
                }
            }
        }
    }

common_countdown:
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    countdown_ptr = &car->turbo_sound_delay;
    countdown = *countdown_ptr;
    if (countdown > 0) {
        countdown--;
        *countdown_ptr = countdown;
        return;
    }
    } else {
        if (control_d != 2) {
            return;
        }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->turbo_mode = 2;

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->turbo_sound_delay = 0;

    ft_sim_emit_active_car_sound_and_particle_burst();

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    sound_handle = car->turbo_sound_handle;
    if (sound_handle != 0) {
        voice = ft_audio_resolve_sound_voice_handle(sound_handle);
        if (voice != 0) {
            voice->playback_rate_hz = 0;
        }
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->turbo_sound_handle = ft_sound_start_positional_sound(
        0, 3, 15, 0, 0x10000, 0x55F0, 0,
        (float)(int32_t)car->rear_axle_x,
        (float)(int32_t)car->rear_axle_z);
    }
}

/* Deux premières commandes reçues par ft_sim_update_active_car_simulation, telles qu'elles
 * arrivent (même 0x1F02) ; aucun lecteur connu dans l'original.
 * Origine : 0x00563D58 g_FtObservedAbsoluteData_00563D58. */
FtActiveCarCurrentCommandPair g_sim_active_car_last_commands;
