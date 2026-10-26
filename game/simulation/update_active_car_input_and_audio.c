/*
 * ft_sim_update_active_car_input_and_audio (0x004414B0): an original source file of its own.
 * Boundary with the previous file (update_car_heading_alignment_counter):
 * 1.5707963267949 at 0x0047A9C8 and 0x0047A888.
 * Boundary with the next file (update_active_car_simulation): 1.5707963267949 at
 * 0x0047A9C8 and 0x0047A9F8; 100.0 at 0x0047A9D8 and 0x0047AA10.
 * Routines of other units come before it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_active_car_input_and_audio.h"
#include "game/simulation/update_active_car_simulation.h"
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/audio/cd_audio.h"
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
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/confirmation_prompt_overlay.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* update active car input and audio */
/*
 * Active car input and menu/audio control update.
 */

/* Origine : 0x004414B0 UpdateActiveCarInputAndAudio. */
/*
 * Polls input and maps the active player controls to car simulation and menu state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_active_car_input_and_audio(void)
{
    int32_t throttle;
    int32_t brake;
    int32_t steer;
    int32_t active_index;
    int32_t *selected_item;
    int32_t option_cursor;
    int32_t option_limit;
    int32_t control_mode_first;
    int32_t control_mode_active;
    int32_t input_player;
    short axis_x;
    FtSimCar *active_car;

    throttle = 0;
    brake = 0;
    input_player = 0;
    ft_platform_poll_joystick_input_state();

    if (g_game_paused == 0 && g_race_results_screen_step == 0) {
        control_mode_first = FT_SIM_PARTICIPANT(0)->control_device;
        if ((control_mode_first == 1 || control_mode_first == 3) &&
                (FT_SIM_PARTICIPANT(1)->control_device == 1 ||
                 FT_SIM_PARTICIPANT(1)->control_device == 3) &&
                g_app_active_race_participant_index == 1) {
            input_player = 1;
        }

        axis_x = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(input_player);
        /* Parenthesized: MSVC 4.2 would fold * 0.01 * 1.57... into one constant. */
        if (axis_x >= 0) {
            steer = (int32_t)(cos(((double)axis_x * 0.01) * 1.5707963267949) *
                           -100.0 + 100.0);
        } else {
            steer = (int32_t)(cos(((double)axis_x * 0.01) * 1.5707963267949) *
                           100.0 - 100.0);
        }

        control_mode_active = FT_SIM_ACTIVE_PARTICIPANT->control_device;
        if (control_mode_active == 1) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player) <= 0) {
                throttle = -FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player);
            }
        } else if (control_mode_active == 2) {
            throttle = -FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player);
        } else if (control_mode_active == 3) {
            throttle = (int32_t)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(input_player) * 100;
        }
        if (throttle < 0) {
            throttle = 0;
        }

        if (control_mode_active == 1) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player) > 0) {
                brake = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player);
            }
        } else if (control_mode_active == 2) {
            brake = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player);
        } else if (control_mode_active == 3) {
            brake = (int32_t)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(input_player) * 100;
        }
        if (brake < 0) {
            brake = 0;
        }

        if (g_race_is_two_players == 0 && g_app_active_race_participant_index == 0) {
            goto common_actions;
        }
        if (g_race_is_two_players != 1 ||
                (g_app_active_race_participant_index != 0 && g_app_active_race_participant_index != 1)) {
            goto actions_done;
        }
        if (!((control_mode_first > 0 && FT_SIM_PARTICIPANT(1)->control_device == 0) ||
              (control_mode_first == 0 && FT_SIM_PARTICIPANT(1)->control_device > 0) ||
              (control_mode_first == 3 && FT_SIM_PARTICIPANT(1)->control_device == 3))) {
            goto actions_done;
        }
common_actions:
        if (control_mode_active > 0 && control_mode_active != 3) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(input_player) == 1 && FT_SIM_ACTIVE_CAR->is_recovering_fall == 0 &&
                    FT_SIM_ACTIVE_CAR->is_recovering_drowned == 0 && FT_SIM_ACTIVE_CAR->is_recovering_crash == 0) {
                FT_SIM_ACTIVE_CAR->turbo_request = 1;
            } else {
                FT_SIM_ACTIVE_CAR->turbo_request = 0;
            }
            if (!(FT_SIM_ACTIVE_CAR->race_time_s >= 0.25) && FT_SIM_ACTIVE_CAR->turbo_request == 1 &&
                    FT_SIM_ACTIVE_CAR->previous_turbo_request == 0 && FT_SIM_ACTIVE_CAR->turbo_mode == 0) {
                FT_SIM_ACTIVE_CAR->turbo_request = 2;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(input_player) == 1 && FT_SIM_ACTIVE_CAR->is_second_button_held == 0) {
                FT_SIM_ACTIVE_CAR->is_second_button_held = 1;
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(input_player) == 0 && FT_SIM_ACTIVE_CAR->is_second_button_held == 1) {
                FT_SIM_ACTIVE_CAR->is_second_button_held = 0;
            }
        } else if (control_mode_active == 3) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player) < -50 && FT_SIM_ACTIVE_CAR->is_recovering_fall == 0 &&
                    FT_SIM_ACTIVE_CAR->is_recovering_drowned == 0 && FT_SIM_ACTIVE_CAR->is_recovering_crash == 0) {
                FT_SIM_ACTIVE_CAR->turbo_request = 1;
            } else {
                FT_SIM_ACTIVE_CAR->turbo_request = 0;
            }
            if (!(FT_SIM_ACTIVE_CAR->race_time_s >= 0.25) && FT_SIM_ACTIVE_CAR->turbo_request == 1 &&
                    FT_SIM_ACTIVE_CAR->previous_turbo_request == 0 && FT_SIM_ACTIVE_CAR->turbo_mode == 0) {
                FT_SIM_ACTIVE_CAR->turbo_request = 2;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player) > 50 && FT_SIM_ACTIVE_CAR->is_second_button_held == 0) {
                FT_SIM_ACTIVE_CAR->is_second_button_held = 1;
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(input_player) < 50 && FT_SIM_ACTIVE_CAR->is_second_button_held == 1) {
                FT_SIM_ACTIVE_CAR->is_second_button_held = 0;
            }
        }
actions_done:

        FT_SIM_ACTIVE_CAR->previous_turbo_request = FT_SIM_ACTIVE_CAR->turbo_request;
        if (FT_SIM_ACTIVE_PARTICIPANT->is_automatic_gearbox == 0 &&
                FT_SIM_ACTIVE_PARTICIPANT->control_device == 2) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(0) == 1 && g_app_selected_menu_repeat != 2 && FT_SIM_ACTIVE_CAR->gear > 0) {
                selected_item = &FT_SIM_ACTIVE_CAR->gear;
                g_app_selected_menu_repeat = 2;
                --*selected_item;
                if (g_app_active_race_participant_index == 0 || (g_race_is_two_players == 1 && g_app_active_race_participant_index == 1)) {
                    active_car = FT_SIM_ACTIVE_CAR;
                    ft_sound_start_positional_sound(0, 4, 2, 0, 53248, 22000, 0,
                        (float)(int32_t)active_car->rear_axle_x,
                        (float)(int32_t)active_car->rear_axle_z);
                }
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1 && g_app_selected_menu_repeat != 1 && FT_SIM_ACTIVE_CAR->gear < 2) {
                selected_item = &FT_SIM_ACTIVE_CAR->gear;
                g_app_selected_menu_repeat = 1;
                ++*selected_item;
                if (g_app_active_race_participant_index == 0 || (g_race_is_two_players == 1 && g_app_active_race_participant_index == 1)) {
                    active_car = FT_SIM_ACTIVE_CAR;
                    ft_sound_start_positional_sound(0, 4, 2, 0, 53248, 22000, 0,
                        (float)(int32_t)active_car->rear_axle_x,
                        (float)(int32_t)active_car->rear_axle_z);
                }
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) != 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(0) != 1) {
                g_app_selected_menu_repeat = 0;
            }
        }

        if (FT_SIM_ACTIVE_PARTICIPANT->is_automatic_gearbox == 1 &&
                FT_SIM_ACTIVE_CAR->gear != 0) {
            ft_sim_update_car_direction_state(g_app_active_race_participant_index);
        }
        if (FT_SIM_ACTIVE_PARTICIPANT->has_auto_accelerate == 1 && brake == 0) {
            throttle = 100;
        }
        if (FT_SIM_ACTIVE_CAR->flattened_frames > 0) {
            steer = -steer;
        }
        if (g_sim_opponent_configuration_index == 3) {
            steer = -steer;
        }
        ft_sim_update_active_car_simulation(throttle, brake, steer, FT_SIM_ACTIVE_CAR->turbo_request);
    } else {
        if (g_game_paused == 1) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) >= 25 && g_menu_previous_horizontal_intent == 0) {
                g_menu_horizontal_intent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) <= -25 && g_menu_previous_horizontal_intent == 0) {
                g_menu_horizontal_intent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) <= 25 && g_menu_previous_horizontal_intent != 0) {
                g_menu_horizontal_intent = 0;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= 25 && g_menu_previous_vertical_intent == 0) {
                g_menu_vertical_intent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= -25 && g_menu_previous_vertical_intent == 0) {
                g_menu_vertical_intent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= 25 && g_menu_previous_vertical_intent != 0) {
                g_menu_vertical_intent = 0;
            }
            if (g_menu_vertical_intent == 1 && g_menu_previous_vertical_intent == 0) {
                g_race_pause_menu_selection--;
                if (g_race_pause_menu_selection < 0) {
                    g_race_pause_menu_selection = 3;
                }
                if (g_race_network_mode == 4 && g_race_pause_menu_selection == 1) {
                    g_race_pause_menu_selection = 0;
                }
            } else if (g_menu_vertical_intent == -1 && g_menu_previous_vertical_intent == 0) {
                g_race_pause_menu_selection++;
                if (g_race_pause_menu_selection > 3) {
                    g_race_pause_menu_selection = 0;
                }
                if (g_race_network_mode == 4 && g_race_pause_menu_selection == 1) {
                    g_race_pause_menu_selection = 2;
                }
            } else if (g_menu_horizontal_intent == 1 && g_menu_previous_horizontal_intent == 0) {
                ft_audio_update_cd_audio_status();
                if (g_audio_cd_state.is_media_present == 1) {
                    ft_audio_read_cd_audio_disc_track_information();
                    if (g_settings_race.cd_track > -1) {
                        g_settings_race.cd_track--;
                    }
                    if (g_settings_race.cd_track == 0) {
                        g_race_cd_track_number = g_race_default_cd_track_by_track[g_app_selected_track_index];
                        if (g_audio_cd_state.track_count < g_race_cd_track_number) {
                            g_race_cd_track_number = g_audio_cd_state.track_count;
                        }
                    } else if (g_settings_race.cd_track == -1) {
                        g_race_cd_track_number = (int32_t)(ft_math_draw_random_unit() * (double)g_audio_cd_state.track_count + 1.0);
                    } else {
                        g_race_cd_track_number = g_settings_race.cd_track;
                    }
                    ft_audio_play_cd_audio_track(g_race_cd_track_number);
                }
            } else if (g_menu_horizontal_intent == -1 && g_menu_previous_horizontal_intent == 0) {
                ft_audio_update_cd_audio_status();
                if (g_audio_cd_state.is_media_present == 1) {
                    ft_audio_read_cd_audio_disc_track_information();
                    option_limit = g_audio_cd_state.track_count;
                    option_cursor = g_settings_race.cd_track;
                    if (option_cursor < option_limit) {
                        g_settings_race.cd_track = option_cursor + 1;
                    }
                    if (g_settings_race.cd_track == 0) {
                        g_race_cd_track_number = g_race_default_cd_track_by_track[g_app_selected_track_index];
                        if (g_audio_cd_state.track_count < g_race_cd_track_number) {
                            g_race_cd_track_number = g_audio_cd_state.track_count;
                        }
                    } else if (g_settings_race.cd_track == -1) {
                        g_race_cd_track_number = (int32_t)(ft_math_draw_random_unit() * (double)g_audio_cd_state.track_count + 1.0);
                    } else {
                        g_race_cd_track_number = g_settings_race.cd_track;
                    }
                    ft_audio_play_cd_audio_track(g_race_cd_track_number);
                }
            }
            g_menu_previous_horizontal_intent = g_menu_horizontal_intent;
            g_menu_previous_vertical_intent = g_menu_vertical_intent;
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1) {
                if (g_race_pause_menu_selection == 0) {
                    g_game_paused = 0;
                    if (g_race_render_configuration_group != 0 && (int32_t)(g_frame_height * g_frame_width) > 0) {
                        for (active_index = 0; active_index < (int32_t)(g_frame_height * g_frame_width); ++active_index) {
                            ((unsigned char *)(void *)g_frame_buffer)[active_index] = 0;
                        }
                    }
                } else if (g_race_pause_menu_selection == 1) {
                    if (g_race_game_mode != 0 || g_race_championship_retries_left > 0 ||
                            g_race_is_results_retry_taken != 0 || g_race_pause_restart_ticks != 0) {
                        g_ui_confirmation_prompt_mode = 2;
                        g_race_is_prompt_active = 1;
                    }
                } else if (g_race_pause_menu_selection == 2) {
                    g_ui_confirmation_prompt_mode = 1;
                    g_race_is_prompt_active = 1;
                }
            }
        }
    }

    if (g_race_results_screen_step == 7) {
        if (g_game_paused == 0) {
            if (g_app_simulation_threshold_reached != 0) return;
            if (g_race_game_mode != 0) goto mode7_confirm;
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= 25 && g_menu_previous_vertical_intent == 0) {
                g_menu_vertical_intent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= -25 && g_menu_previous_vertical_intent == 0) {
                g_menu_vertical_intent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= 25 && g_menu_previous_vertical_intent != 0) {
                g_menu_vertical_intent = 0;
            }
            if (g_menu_vertical_intent == 1 && g_menu_previous_vertical_intent == 0 && g_race_last_key_code != 200) {
                g_race_last_key_code = 200;
                g_race_retry_or_quit_choice--;
                if (g_race_retry_or_quit_choice < 0) {
                    g_race_retry_or_quit_choice = 1;
                }
            }
            if (g_menu_vertical_intent == -1 && g_menu_previous_vertical_intent == 0 && g_race_last_key_code != 208) {
                g_race_last_key_code = 208;
                g_race_retry_or_quit_choice++;
                if (g_race_retry_or_quit_choice > 1) {
                    g_race_retry_or_quit_choice = 0;
                }
            }
            g_menu_previous_horizontal_intent = g_menu_horizontal_intent;
            g_menu_previous_vertical_intent = g_menu_vertical_intent;
        }
mode7_confirm:
        if (g_app_simulation_threshold_reached == 0 && g_race_game_mode == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1 &&
                g_game_mode7_confirm_enabled == 1) {
            if (g_race_championship_retries_left <= 0 || g_race_retry_or_quit_choice != 0) {
                if (g_race_is_results_retry_taken == 0) {
                    g_game_mode7_output_flag = 0;
                    g_app_simulation_threshold_reached = 1;
                }
            } else if (g_race_is_results_retry_taken == 0) {
                g_game_mode7_output_flag = 1;
                g_race_is_results_retry_taken = 1;
                g_race_championship_retries_left--;
            }
        }
    }
}
