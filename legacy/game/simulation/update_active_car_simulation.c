/*
 * ft_sim_update_active_car_simulation (0x00442150): an original source file of its own.
 * Boundary with the previous file (update_active_car_input_and_audio): 1.5707963267949
 * at 0x0047A9F8 and 0x0047A9C8; 100.0 at 0x0047AA10 and 0x0047A9D8.
 * Boundary with the next file (integrate_active_car_dynamics): 1.5707963267949 at
 * 0x0047A9F8 and 0x0047AA38; 4.7123889803847 at 0x0047AA00 and 0x0047AA40; 2.0 at
 * 0x0047AA08 and 0x0047AA48.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_active_car_simulation.h"
#include "simulation/integrate_active_car_dynamics.h"
#include "simulation/update_active_car_sound_and_particle_effects.h"
#include "simulation/emit_active_car_sound_and_particle_burst.h"
#include "simulation/spawn_active_car_dynamic_effects.h"
#include "simulation/emit_car_dynamic_particle_effects.h"
#include "simulation/update_active_car_sound_response.h"
#include "simulation/update_car_looping_sound_voices.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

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
    long control_a,
    long control_b,
    long control_c,
    long control_d)
{
    long active_index;
    FtActiveCarSimulationStatePartial *car;
    FtActiveParticipantSimulationPartial *participant;
    FtActiveCarMotionPartial *motion;
    FtAudioVoice *voice;
    double *field_0534_ptr;
    long countdown;
    long *countdown_ptr;
    long sound_handle;

    FT_ACTIVE_CAR_SIMULATION_CURRENT_COMMANDS.command_a_00 = control_a;
    FT_ACTIVE_CAR_SIMULATION_CURRENT_COMMANDS.command_b_04 = control_b;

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
    if (car->field_027c > 0) {
        ft_sim_integrate_active_car_dynamics(control_a, 1);
    } else {
        active_index = g_app_active_race_participant_index;
        participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
        if (participant->control_gate_0c == 0) {
            ft_sim_integrate_active_car_dynamics(-control_a, 0);
        } else {
            ft_sim_integrate_active_car_dynamics(-control_b, 0);
        }
    }

    UpdateActiveCarSoundAndParticleEffects();

    active_index = g_app_active_race_participant_index;
    participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
    if (participant->state_00 == 8) {
        SpawnActiveCarDynamicEffects();
    }
    ft_sim_update_active_car_sound_response();
    ft_sim_update_car_looping_sound_voices();

    active_index = g_app_active_race_participant_index;
    participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
    if (participant->control_gate_0c == 0) {
        ft_sim_update_active_car_control_intensity_state(control_b);
        goto after_state_flag_paths;
    }

    ft_sim_update_active_car_control_intensity_state(0);

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    if (car->angle_metric_0090 > -1.5707963267949) {
        if (car->angle_metric_0090 < 1.5707963267949) {
            goto metric_window_accepted;
        }
    }
    if (car->angle_metric_0090 > 4.7123889803847) {
metric_window_accepted:
        active_index = g_app_active_race_participant_index;
        motion = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_MOTION[active_index];
        if (motion->field_0098 > 2.0) {
            ft_sim_update_active_car_control_intensity_state(control_b);
            goto after_low_state_clear;
        }
    }

    if (control_b <= 5) {
        goto after_low_state_clear;
    }
    if (car->field_027c != 0) {
        active_index = g_app_active_race_participant_index;
        participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
        if (participant->suppress_sound_04 != 1) {
            ft_sound_start_positional_sound(
                0, 4, 2, 0, 0xD000, 0x55F0, 0,
                (float)(long)car->position_x_0048,
                (float)(long)car->position_z_0050);
        }
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->field_027c = 0;

after_low_state_clear:
    if (control_a > 50) {
        active_index = g_app_active_race_participant_index;
        car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
        if (car->field_027c == 0) {
            if (car->field_027c == 1) {
                goto set_state_flag_one;
            }
            active_index = g_app_active_race_participant_index;
            participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
            if (participant->suppress_sound_04 != 1) {
                ft_sound_start_positional_sound(
                    0, 4, 2, 0, 0xD000, 0x55F0, 0,
                    (float)(long)car->position_x_0048,
                    (float)(long)car->position_z_0050);
            }
set_state_flag_one:
            active_index = g_app_active_race_participant_index;
            car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
            car->field_027c = 1;
        }
    }

after_state_flag_paths:
    ft_sim_update_active_car_drive_response(control_c);

    if (control_d == 1) {
        active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    field_0534_ptr = &car->field_0534;
    if (*field_0534_ptr >= 100.0) {
        if (car->mode_053c == 0) {
            if (0.0 > g_FtRaceControlTimeValueByOffset552E48) {
                if (car->field_0528 == 0) {
                    car->mode_053c = 1;

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->countdown_0548 = 0;

                    ft_sim_emit_active_car_sound_and_particle_burst();

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    sound_handle = car->sound_handle_0544;
                    if (sound_handle != 0) {
                        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(sound_handle);
                        if (voice != 0) {
                            voice->playback_rate_hz = 0;
                        }
                    }

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->sound_handle_0544 = ft_sound_start_positional_sound(
                        0, 3, 0, 0, 0xA000, 0x55F0, 0,
                        (float)(long)car->position_x_0048,
                        (float)(long)car->position_z_0050);
                    goto common_countdown;
                }
            }
        }
    }

    if (car->mode_053c == 0) {
        if (car->countdown_0548 <= 0) {
            if (*field_0534_ptr > 20.0) {
                active_index = g_app_active_race_participant_index;
                participant = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_PARTICIPANTS[active_index];
                if (participant->suppress_sound_04 != 1) {
                    car->sound_handle_0544 = ft_sound_start_positional_sound(
                        0, 3, 1, 0, 0x5000, 0x55F0, 0,
                        (float)(long)car->position_x_0048,
                        (float)(long)car->position_z_0050);

                    active_index = g_app_active_race_participant_index;
                    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
                    car->countdown_0548 = 30;
                }
            }
        }
    }

common_countdown:
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    countdown_ptr = &car->countdown_0548;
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
    car->mode_053c = 2;

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->countdown_0548 = 0;

    ft_sim_emit_active_car_sound_and_particle_burst();

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    sound_handle = car->sound_handle_0544;
    if (sound_handle != 0) {
        voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(sound_handle);
        if (voice != 0) {
            voice->playback_rate_hz = 0;
        }
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_SIMULATION_ACTIVE_CARS[active_index];
    car->sound_handle_0544 = ft_sound_start_positional_sound(
        0, 3, 15, 0, 0x10000, 0x55F0, 0,
        (float)(long)car->position_x_0048,
        (float)(long)car->position_z_0050);
    }
}

// GLOBAL: FUNWIN 0x00563D58
uint8_t g_FtObservedAbsoluteData_00563D58[8];
