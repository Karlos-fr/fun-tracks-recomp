/*
 * ft_sim_update_active_car_input_and_audio (0x004414B0): an original source file of its own.
 * Boundary with the previous file (update_car_heading_alignment_counter):
 * 1.5707963267949 at 0x0047A9C8 and 0x0047A888.
 * Boundary with the next file (update_active_car_simulation): 1.5707963267949 at
 * 0x0047A9C8 and 0x0047A9F8; 100.0 at 0x0047A9D8 and 0x0047AA10.
 * Routines of other units come before it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_active_car_input_and_audio.h"
#include "simulation/update_active_car_simulation.h"
#include "simulation/emit_car_dynamic_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "audio/cd_audio.h"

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
    long throttle;
    long brake;
    long steer;
    long active_index;
    long *selected_item;
    long option_cursor;
    long option_limit;
    long control_mode_first;
    long control_mode_active;
    long input_player;
    short axis_x;
    FtSimCar *active_car;

    throttle = 0;
    brake = 0;
    input_player = 0;
    ft_platform_poll_joystick_input_state();

    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtObservedGlobal_00494970 == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset5530A8 == 0) {
        control_mode_first = FT_SIM_PARTICIPANT(0)->control_device;
        if ((control_mode_first == 1 || control_mode_first == 3) &&
                (FT_SIM_PARTICIPANT(1)->control_device == 1 ||
                 FT_SIM_PARTICIPANT(1)->control_device == 3) &&
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 1) {
            input_player = 1;
        }

        axis_x = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(input_player);
        /* Parenthesized: MSVC 4.2 would fold * 0.01 * 1.57... into one constant. */
        if (axis_x >= 0) {
            steer = (long)(cos(((double)axis_x * 0.01) * 1.5707963267949) *
                           -100.0 + 100.0);
        } else {
            steer = (long)(cos(((double)axis_x * 0.01) * 1.5707963267949) *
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
            throttle = (long)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(input_player) * 100;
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
            brake = (long)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(input_player) * 100;
        }
        if (brake < 0) {
            brake = 0;
        }

        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset55306C == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 0) {
            goto common_actions;
        }
        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset55306C != 1 ||
                (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex != 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex != 1)) {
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
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(0) == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat != 2 && FT_SIM_ACTIVE_CAR->gear > 0) {
                selected_item = &FT_SIM_ACTIVE_CAR->gear;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat = 2;
                --*selected_item;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 0 || (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset55306C == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 1)) {
                    active_car = FT_SIM_ACTIVE_CAR;
                    ft_sound_start_positional_sound(0, 4, 2, 0, 53248, 22000, 0,
                        (float)(long)active_car->rear_axle_x,
                        (float)(long)active_car->rear_axle_z);
                }
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat != 1 && FT_SIM_ACTIVE_CAR->gear < 2) {
                selected_item = &FT_SIM_ACTIVE_CAR->gear;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat = 1;
                ++*selected_item;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 0 || (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset55306C == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex == 1)) {
                    active_car = FT_SIM_ACTIVE_CAR;
                    ft_sound_start_positional_sound(0, 4, 2, 0, 53248, 22000, 0,
                        (float)(long)active_car->rear_axle_x,
                        (float)(long)active_car->rear_axle_z);
                }
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) != 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_B(0) != 1) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtSelectedMenuRepeat = 0;
            }
        }

        if (FT_SIM_ACTIVE_PARTICIPANT->is_automatic_gearbox == 1 &&
                FT_SIM_ACTIVE_CAR->gear != 0) {
            ft_sim_update_car_direction_state(FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtActiveCarIndex);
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
        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtObservedGlobal_00494970 == 1) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) >= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) <= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_X(0) <= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent != 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent = 0;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent != 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = 0;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice--;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice < 0) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice = 3;
                }
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceMode == 4 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice == 1) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice = 0;
                }
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent == -1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice++;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice > 3) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice = 0;
                }
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceMode == 4 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice == 1) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice = 2;
                }
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent == 0) {
                ft_audio_update_cd_audio_status();
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionAvailable == 1) {
                    ft_audio_read_cd_audio_disc_track_information();
                    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor > -1) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor--;
                    }
                    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor == 0) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionTableByProfile[FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionProfileIndex];
                        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent < FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue) {
                            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent;
                        }
                    } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor == -1) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = (long)(ft_math_draw_random_unit() * (double)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent + 1.0);
                    } else {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor;
                    }
                    ft_audio_play_cd_audio_track(FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue);
                }
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent == -1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent == 0) {
                ft_audio_update_cd_audio_status();
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionAvailable == 1) {
                    ft_audio_read_cd_audio_disc_track_information();
                    option_limit = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent;
                    option_cursor = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor;
                    if (option_cursor < option_limit) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor = option_cursor + 1;
                    }
                    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor == 0) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionTableByProfile[FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionProfileIndex];
                        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent < FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue) {
                            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent;
                        }
                    } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor == -1) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = (long)(ft_math_draw_random_unit() * (double)FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionLimitCurrent + 1.0);
                    } else {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCursor;
                    }
                    ft_audio_play_cd_audio_track(FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtOptionCommittedValue);
                }
            }
            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent;
            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent;
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1) {
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice == 0) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtObservedGlobal_00494970 = 0;
                    if (g_race_render_configuration_group != 0 && (long)(g_frame_height * g_frame_width) > 0) {
                        for (active_index = 0; active_index < (long)(g_frame_height * g_frame_width); ++active_index) {
                            ((unsigned char *)(void *)g_frame_buffer)[active_index] = 0;
                        }
                    }
                } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice == 1) {
                    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceViewSelection != 0 || FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceSubModeValue > 0 ||
                            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagA != 0 || FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagB != 0) {
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVideoState = 2;
                        FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuNeedsRefresh = 1;
                    }
                } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuChoice == 2) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVideoState = 1;
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuNeedsRefresh = 1;
                }
            }
        }
    }

    if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtGameStateByOffset5530A8 == 7) {
        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtObservedGlobal_00494970 == 0) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Blocked != 0) return;
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceViewSelection != 0) goto mode7_confirm;
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = -1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = 1;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) >= -25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_AXIS_Y(0) <= 25 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent != 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent = 0;
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent == 1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7CursorX != 200) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7CursorX = 200;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection--;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection < 0) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection = 1;
                }
            }
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent == -1 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7CursorX != 208) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7CursorX = 208;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection++;
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection > 1) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection = 0;
                }
            }
            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousHorizontalIntent = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuHorizontalIntent;
            FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuPreviousVerticalIntent = FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMenuVerticalIntent;
        }
mode7_confirm:
        if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Blocked == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceViewSelection == 0 && FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_INPUT_BUTTON_A(0) == 1 &&
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7ConfirmEnabled == 1) {
            if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceSubModeValue <= 0 || FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Selection != 0) {
                if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagA == 0) {
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7OutputFlag = 0;
                    FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7Blocked = 1;
                }
            } else if (FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagA == 0) {
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7OutputFlag = 1;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtMode7FlagA = 1;
                FT_UPDATE_ACTIVE_CAR_INPUT_AND_AUDIO_g_FtRaceSubModeValue--;
            }
        }
    }
}
