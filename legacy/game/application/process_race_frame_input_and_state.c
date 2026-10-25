#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* Race frame input, keyboard controls and saves (0x00420EA0-0x0042267B).
 * Original file of ft_app_process_race_frame_input_and_state,
 * ft_app_process_active_car_keyboard_controls and ft_app_save_ghost_car_recording: no value
 * repeated between their pools (0x00479A20-0x00479A4F); ft_app_update_race_cars repeats
 * 1 (0x00479A28 here, 0x00479A60 there). The routines without constants after
 * it stay with it (no evidence either way).
 */
#include "application/process_race_frame_input_and_state.h"
#include "settings/game_settings.h"
#include "math/game_math.h"
extern long g_graphics_mode_selection;
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "audio/cd_audio.h"
#define FT_FRAME_BUFFER_BYTES ((unsigned char *)(uintptr_t)g_frame_buffer)

/* Origine : 0x00420EA0 ProcessRaceFrameInputAndState. */
/*
 * Processes one race/menu input frame.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_process_race_frame_input_and_state(void)
{
    long handled;
    long participant_offset;
    long cursor_key;
    FtRaceCarState20EA0 *car;
    long byte_index;
    long *participant_flag;
    long participant_index;

    handled = 0;

    /* Bloc 01: key 0x19 toggles pause and clears transient overlay state. */
    if (ft_platform_get_keyboard_key_state(0x19) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x19) {
            g_game_paused ^= 1;
            if (g_game_paused != 0 && g_FtObservedAbsoluteData_00563DBC == 1 && g_FtRaceModeByOffset552F10 == 2) {
                ft_audio_clear_direct_sound_output_buffer_forwarder();
            }
            ft_app_compute_frame_delta();
            g_FtPauseMenuSelectionByOffset563C04 = 0;
            g_ui_confirmation_prompt_mode = 0;
            if (g_game_paused == 0 && g_race_render_configuration_group != 0) {
                for (byte_index = 0; byte_index < g_frame_width * g_frame_height; ++byte_index) {
                    FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                }
            }
        }
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x19;
    }

    /* Bloc 02: key 0x58 saves a framebuffer screenshot. */
    if (ft_platform_get_keyboard_key_state(0x58) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x58) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x58;
            ft_gfx_save_indexed_framebuffer_screenshot();
        }
    }

    /* Bloc 03: key 0x4E increments graphics mode. */
    if (ft_platform_get_keyboard_key_state(0x4e) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x4e) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x4e;
            g_graphics_mode_selection++;
            if (g_graphics_mode_selection > 2) {
                g_graphics_mode_selection = 2;
            } else {
                ft_gfx_configure_race_graphics_mode();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
        }
    }

    /* Bloc 04: key 0x4A decrements graphics mode. */
    if (ft_platform_get_keyboard_key_state(0x4a) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x4a) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x4a;
            g_graphics_mode_selection--;
            if (g_graphics_mode_selection < 0) {
                g_graphics_mode_selection = 0;
            } else {
                ft_gfx_configure_race_graphics_mode();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
        }
    }

    /* Bloc 05: key 0x0D decrements view selection under double guard. */
    if (ft_platform_get_keyboard_key_state(0x0d) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0d &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0d;
            g_race_render_configuration_group--;
            if (g_race_render_configuration_group < 0) {
                g_race_render_configuration_group = 0;
            } else {
                ft_gfx_configure_race_viewports_and_rasterizer();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
            (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = g_race_render_configuration_group;
        }
    }

    /* Bloc 06: key 0x0C increments view selection under double guard. */
    if (ft_platform_get_keyboard_key_state(0x0c) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0c &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0c;
            g_race_render_configuration_group++;
            if (g_race_render_configuration_group > 3) {
                g_race_render_configuration_group = 3;
            } else {
                ft_gfx_configure_race_viewports_and_rasterizer();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
            (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = g_race_render_configuration_group;
        }
    }

    /* Bloc 07: key 1 toggles pause or accepts a modal prompt. */
    if (ft_platform_get_keyboard_key_state(1) == 1) {
        handled = 1;
        if (g_ui_confirmation_prompt_mode == 0) {
            if ((*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) == 1) {
                g_game_mode7_output_flag = 2;
                g_app_simulation_threshold_reached = 1;
            } else if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 1) {
                g_game_paused ^= 1;
                g_ui_confirmation_prompt_mode = 0;
                g_FtPauseMenuSelectionByOffset563C04 = 0;
                if (g_game_paused != 0 && g_FtObservedAbsoluteData_00563DBC == 1 && g_FtRaceModeByOffset552F10 == 2) {
                    ft_audio_clear_direct_sound_output_buffer_forwarder();
                }
                ft_app_compute_frame_delta();
                if (g_game_paused == 0 && g_race_render_configuration_group != 0) {
                    for (byte_index = 0; byte_index < g_frame_width * g_frame_height; ++byte_index) {
                        FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                    }
                }
            }
        } else {
            g_ui_confirmation_prompt_mode = 0;
            (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 0;
        }
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 1;
    }

    /* Bloc 08: enter/confirm state machine. */
    if (ft_platform_get_keyboard_key_state(0x1c) == 1 || ft_platform_get_keyboard_key_state(0x9c) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x1c) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x1c;
            if (g_game_paused == 1) {
                if (g_FtPauseMenuSelectionByOffset563C04 == 0) {
                    g_game_paused = 0;
                    if (g_race_render_configuration_group != 0) {
                        for (byte_index = 0; byte_index < g_frame_width * g_frame_height; ++byte_index) {
                            FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                        }
                    }
                } else if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                    if (g_FtCdTrackSelectionByOffset527F6C != 0 || g_FtRaceParticipantCountByOffset552F28 > 0 ||
                            g_FtRaceStateFlagByOffset563DA8 != 0 || g_FtRaceStateFlagByOffset563DB4 != 0) {
                        g_ui_confirmation_prompt_mode = 2;
                        (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;
                    }
                } else if (g_FtPauseMenuSelectionByOffset563C04 == 2) {
                    g_ui_confirmation_prompt_mode = 1;
                    (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 1;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 8) {
                g_game_mode7_output_flag = 0;
                g_app_simulation_threshold_reached = 1;
            } else if (g_FtRaceSetupStateByOffset5530A8 == 7 && g_app_simulation_threshold_reached == 0 &&
                       g_FtCdTrackSelectionByOffset527F6C == 0 && g_ui_confirmation_prompt_mode == 0) {
                if (g_game_mode7_confirm_enabled == 1) {
                    if (g_FtRaceParticipantCountByOffset552F28 <= 0 || (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) != 0) {
                        g_game_mode7_output_flag = 0;
                        g_app_simulation_threshold_reached = 1;
                    } else if (g_FtRaceStateFlagByOffset563DA8 == 0) {
                        g_game_mode7_output_flag = 1;
                        g_FtRaceStateFlagByOffset563DA8 = 1;
                        g_FtRaceParticipantCountByOffset552F28--;
                    }
                } else {
                    g_game_mode7_output_flag = 0;
                    g_app_simulation_threshold_reached = 1;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 5 && g_app_simulation_threshold_reached == 0 &&
                       g_FtCdTrackSelectionByOffset527F6C == 0) {
                if (g_game_mode7_confirm_enabled == 1) {
                    g_game_mode7_output_flag = 1;
                    g_app_simulation_threshold_reached = 1;
                } else if (g_FtRaceModeByOffset55306C == 0) {
                    g_FtRaceSetupStateByOffset5530A8 = 6;
                } else {
                    g_FtRaceSetupStateByOffset5530A8 = 8;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 3 && g_FtCdTrackSelectionByOffset527F6C == 0) {
                car = (FtRaceCarState20EA0 *)(uintptr_t)g_car_state_base;
                /* The mode guard is followed by a fresh car-base read in the ASM. */
                if (car->field_03a0 < 4 ||
                        (g_FtRaceModeByOffset55306C == 1 &&
                         ((FtRaceCarState20EA0 *)
                          ((unsigned char *)*(FtAddress32 *)&g_car_state_base +
                           0x484c))->field_03a0 < 4)) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_00553070) = 0;
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F9D0) = g_sim_active_car_count - 1;
                    g_car_sound_reference_variant++;
                    g_FtRaceSetupStateByOffset5530A8 = 4;
                    (*(long *)(void *)g_FtObservedAbsoluteData_00563E08) = 0x13f;
                    if (g_car_sound_reference_variant > 3) {
                        g_car_sound_reference_variant = 0;
                    }
                    ft_app_update_race_participant_rankings();
                    /* Curseur en octets distinct : stride prouve 0x484c.
                     * Le pointeur de champ conserve le LEA du code original. */
                    participant_offset = 0;
                    participant_index = 0;
                    if (g_sim_active_car_count > 0) {
                        do {
                            car = (FtRaceCarState20EA0 *)(void *)((unsigned char *)g_car_state_base + participant_offset);
                            participant_flag = &car->field_0528;
                            if (*participant_flag == 0) {
                                *participant_flag = 1;
                                car = (FtRaceCarState20EA0 *)(void *)((unsigned char *)g_car_state_base + participant_offset);
                                car->field_03a0 = car->field_039c;
                            }
                            participant_offset += 0x484c;
                            participant_index++;
                        } while (participant_index < g_sim_active_car_count);
                    }
                } else {
                    g_FtRaceSetupStateByOffset5530A8 = 6;
                }
            } else if (g_FtRaceSetupStateByOffset5530A8 == 1 && g_FtCdTrackSelectionByOffset527F6C == 0) {
                (*(long *)(void *)g_FtObservedAbsoluteData_00553070) = 0;
                g_FtRaceSetupStateByOffset5530A8 = 2;
                g_FtRaceParticipantProcessingCountByOffset553280 = 6;
                g_car_sound_reference_variant++;
                if (g_car_sound_reference_variant > 3) {
                    g_car_sound_reference_variant = 0;
                }
        }
        }
    }

    /* Bloc 09: key 0x0F cycles the state index. */
    if (ft_platform_get_keyboard_key_state(0x0f) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x0f) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x0f;
            if (g_app_simulation_threshold_reached == 0) {
                g_car_sound_reference_variant++;
                if (g_car_sound_reference_variant > 3) {
                    g_car_sound_reference_variant = 0;
                }
            }
        }
    }

    /* Bloc 10: key 0x29 toggles observed display/debug flag. */
    if (ft_platform_get_keyboard_key_state(0x29) == 1) {
        handled = 1;
        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x29) {
            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0x29;
            (*(long *)(g_FtObservedAbsoluteData_0054F974 + 0x4)) ^= 1;
        }
    }

    /* Blocs 11-14: paused overlay cursor and CD track keys. */
    if (g_game_paused == 1 && g_ui_confirmation_prompt_mode == 0) {
        cursor_key = 0xc8;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                g_FtPauseMenuSelectionByOffset563C04--;
                if (g_FtPauseMenuSelectionByOffset563C04 < 0) {
                    g_FtPauseMenuSelectionByOffset563C04 = 3;
                }
                if (g_FtRaceModeByOffset552F10 == 4) {
                    if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                        g_FtPauseMenuSelectionByOffset563C04 = 0;
                    }
                }
                if (g_FtPauseMenuSelectionByOffset563C04 == 1 &&
                        (g_FtRaceStateFlagByOffset563DA8 == 1 || g_FtRaceStateFlagByOffset563DB4 == 1 ||
                         g_FtRaceParticipantCountByOffset552F28 <= 0 || g_FtRaceSetupStateByOffset5530A8 > 5)) {
                    g_FtPauseMenuSelectionByOffset563C04 = 0;
                }
            }
        } else {
            cursor_key = 0xd0;
            if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                handled = 1;
                if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                    (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                    g_FtPauseMenuSelectionByOffset563C04++;
                    if (g_FtPauseMenuSelectionByOffset563C04 > 3) {
                        g_FtPauseMenuSelectionByOffset563C04 = 0;
                    }
                    if (g_FtRaceModeByOffset552F10 == 4) {
                        if (g_FtPauseMenuSelectionByOffset563C04 == 1) {
                            g_FtPauseMenuSelectionByOffset563C04 = 2;
                        }
                    }
                    if (g_FtPauseMenuSelectionByOffset563C04 == 1 &&
                            (g_FtRaceStateFlagByOffset563DA8 == 1 || g_FtRaceStateFlagByOffset563DB4 == 1 ||
                             g_FtRaceParticipantCountByOffset552F28 <= 0 || g_FtRaceSetupStateByOffset5530A8 > 5)) {
                        g_FtPauseMenuSelectionByOffset563C04 = 2;
                    }
                }
            } else {
                cursor_key = 0xcb;
                if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                    handled = 1;
                    if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                        if (g_FtPauseMenuSelectionByOffset563C04 == 3) {
                            ft_audio_update_cd_audio_status();
                            if ((*(long *)&g_cd_audio_state_storage) == 1) {
                                ReadCdAudioDiscTrackInformation();
                                if (g_settings_race.cd_track > -1) {
                                    g_settings_race.cd_track--;
                                }
                                if (g_settings_race.cd_track == 0) {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = ((const long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[g_app_selected_track_index];
                                    if (g_FtSelectedCdTrackNumberByOffset552E54 > (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124));
                                    }
                                } else if (g_settings_race.cd_track == -1) {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = (long)(ft_math_draw_random_unit() *
                                        (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) + 1.0);
                                } else {
                                    g_FtSelectedCdTrackNumberByOffset552E54 = g_settings_race.cd_track;
                                }
                                ft_audio_play_cd_audio_track(g_FtSelectedCdTrackNumberByOffset552E54);
                            }
                        }
                    }
                } else {
                    cursor_key = 0xcd;
                    if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                        handled = 1;
                        if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                            (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                            if (g_FtPauseMenuSelectionByOffset563C04 == 3) {
                                ft_audio_update_cd_audio_status();
                                if ((*(long *)&g_cd_audio_state_storage) == 1) {
                                    ReadCdAudioDiscTrackInformation();
                                    if (g_settings_race.cd_track < (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))) {
                                        g_settings_race.cd_track++;
                                    }
                                    if (g_settings_race.cd_track == 0) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = ((const long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[g_app_selected_track_index];
                                        if (g_FtSelectedCdTrackNumberByOffset552E54 > (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124))) {
                                            g_FtSelectedCdTrackNumberByOffset552E54 = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124));
                                        }
                                    } else if (g_settings_race.cd_track == -1) {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = (long)(ft_math_draw_random_unit() *
                                            (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) + 1.0);
                                    } else {
                                        g_FtSelectedCdTrackNumberByOffset552E54 = g_settings_race.cd_track;
                                    }
                                    ft_audio_play_cd_audio_track(g_FtSelectedCdTrackNumberByOffset552E54);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /* Bloc 15: state 7 two-choice option. */
    if (g_FtRaceSetupStateByOffset5530A8 == 7 && g_ui_confirmation_prompt_mode == 0 &&
            g_game_paused == 0 && g_app_simulation_threshold_reached == 0 &&
            g_FtCdTrackSelectionByOffset527F6C == 0) {
        cursor_key = 0xc8;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                (*(long *)(void *)g_FtObservedAbsoluteData_0054F988)--;
                if ((*(long *)(void *)g_FtObservedAbsoluteData_0054F988) < 0) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) = 1;
                }
            }
        }
        cursor_key = 0xd0;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if ((*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != cursor_key) {
                (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = cursor_key;
                (*(long *)(void *)g_FtObservedAbsoluteData_0054F988)++;
                if ((*(long *)(void *)g_FtObservedAbsoluteData_0054F988) > 1) {
                    (*(long *)(void *)g_FtObservedAbsoluteData_0054F988) = 0;
                }
            }
        }
    }

    /* Blocs 16-17: modal key mapping and accept action. */
    if ((*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) == 1) {
        if ((ft_platform_get_keyboard_key_state(0x15) == 1 && g_settings_race.language == 0) ||
            (ft_platform_get_keyboard_key_state(0x24) == 1 && g_settings_race.language == 1) ||
            (ft_platform_get_keyboard_key_state(0x1f) == 1 && g_settings_race.language == 2) ||
            (ft_platform_get_keyboard_key_state(0x1f) == 1 && g_settings_race.language == 3) ||
            (ft_platform_get_keyboard_key_state(0x24) == 1 && g_settings_race.language == 4) ||
            (ft_platform_get_keyboard_key_state(0x18) == 1 && g_settings_race.language == 5)) {
            if (g_FtObservedAbsoluteData_00552F18 > 1 && g_FtObservedAbsoluteData_00552F18 < 4) {
                g_FtObservedAbsoluteData_00563D8C = 1;
            }
            if (g_ui_confirmation_prompt_mode == 0) {
                if (g_FtRaceModeByOffset552F10 != 3) {
                    g_game_mode7_output_flag = 1;
                    g_app_simulation_threshold_reached = 1;
                } else {
                    g_app_pending_multiplayer_event_code = 0x65;
                    g_app_host_restart_notification_age = 1;
                }
                /* Keep the shared input flag after the mode-specific stores:
                 * MSVC 4.2 otherwise shares their constant with ESI. */
                handled = 1;
            } else if (g_ui_confirmation_prompt_mode == 2) {
                g_game_mode7_output_flag = 1;
                if (g_FtRaceModeByOffset552F10 == 3) {
                    g_app_pending_multiplayer_event_code = 0x65;
                }
                if (g_FtCdTrackSelectionByOffset527F6C == 0) {
                    g_FtRaceStateFlagByOffset563DB4 = 1;
                    g_FtRaceParticipantCountByOffset552F28--;
                } else if (g_FtRaceModeByOffset552F10 != 3) {
                    g_FtObservedAbsoluteData_00563D8C = 1;
                }
            } else if (g_ui_confirmation_prompt_mode == 1) {
                g_game_mode7_output_flag = 0;
                if (g_FtRaceModeByOffset552F10 == 3) {
                    g_app_pending_multiplayer_event_code = 100;
                } else if (g_FtRaceModeByOffset552F10 == 4) {
                    g_app_pending_multiplayer_event_code = 0x66;
                    g_app_pending_multiplayer_participant_index = 0;
                } else {
                    g_FtObservedAbsoluteData_00563D8C = 1;
                }
            }
        }

        /* Bloc 18: key 0x31 cancels/backtracks from modal state. */
        if (ft_platform_get_keyboard_key_state(0x31) == 1 && (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) != 0x31) {
            if (g_ui_confirmation_prompt_mode == 0) {
                if (g_FtRaceModeByOffset552F10 != 3) {
                    g_game_mode7_output_flag = 2;
                    g_app_simulation_threshold_reached = 1;
                } else {
                    g_app_pending_multiplayer_event_code = 100;
                    g_app_host_quit_notification_age = 1;
                }
                handled = 1;
            } else {
                g_ui_confirmation_prompt_mode = 0;
                (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x4)) = 0;
            }
        }
    }

    /* Bloc 19: no key means debounce is reset. */
    if (!handled) {
        (*(long *)(g_FtObservedAbsoluteData_00563C14 + 0x4)) = 0;
    }
}
#undef FT_FRAME_BUFFER_BYTES
#define FT_ACTIVE_PARTICIPANT21BC0 \
    (((FtActiveParticipantControl21BC0 *)(uintptr_t)g_race_participant_base) + \
     g_app_active_race_participant_index)
#define FT_ACTIVE_CAR21BC0 \
    ((FtActiveCarControl21BC0 *)(void *) \
        ((unsigned char *)(uintptr_t)g_car_state_base + \
         g_app_active_race_participant_index * 0x484c))
#define FT_HEADING_TABLE21BC0 \
    ((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20)))
#define FT_TABLE_DOUBLE21BC0(index_, offset_) \
    (*(double *)(void *)(FT_HEADING_TABLE21BC0 + ((index_) * 24) + (offset_)))

/* Origine : 0x00421BC0 ProcessActiveCarKeyboardControls. */
/*
 * Processes active car keyboard controls.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_process_active_car_keyboard_controls(void)
{
    /* The original callees consume a byte key and return the sign in ST(0).
     * Keep these declarations local: the shared header still has the wider
     * keyboard view. Unnamed parameters preserve the exact CU neighbors. */
    FtActiveCarControl21BC0 *car;
    long *centering_value;
    long right_value;
    long left_value;
    long heading_index;
    double field_as_double;

    /* Les bases et l index sont recharges apres appels et ecritures. */
    right_value = 0;
    left_value = 0;

    if (FT_ACTIVE_PARTICIPANT21BC0->control_mode_08 == 0) {
        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1e) == 1) {
            left_value = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1f) == 1) {
            right_value = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1c) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_24 = FT_ACTIVE_PARTICIPANT21BC0->key_1c;
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->field_364;
            if (heading_index >= 0) {
                /* Form the triplet first to preserve the original table/index registers. */
                heading_index = heading_index + heading_index * 2;
                car->field_9a8 = *(double *)(void *)(FT_HEADING_TABLE21BC0 + heading_index * 8 + 4) - 1.5707963267949;
            } else {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->field_9a4 = 0x32;
            FT_ACTIVE_CAR21BC0->field_344 = -100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1d) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_24 = FT_ACTIVE_PARTICIPANT21BC0->key_1d;
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->field_364;
            if (heading_index >= 0) {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(heading_index, 4) - 1.5707963267949;
            } else {
                car->field_9a8 = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->field_9a4 = -0x32;
            FT_ACTIVE_CAR21BC0->field_344 = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1c) == 0 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_1d) == 0) {
            centering_value = &FT_ACTIVE_CAR21BC0->field_9a4;
            field_as_double = (double)*centering_value;
            *centering_value = (long)(field_as_double - ft_math_classify_sign(field_as_double));
            FT_ACTIVE_CAR21BC0->field_344 = 0;
        }

        if (FT_ACTIVE_PARTICIPANT21BC0->field_18 == 1 && right_value == 0) {
            left_value = 100;
        }

        if (FT_ACTIVE_CAR21BC0->field_558 > 0) {
            FT_ACTIVE_CAR21BC0->field_344 = -FT_ACTIVE_CAR21BC0->field_344;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_22) == 1 &&
                FT_ACTIVE_CAR21BC0->field_354 == 0 && FT_ACTIVE_CAR21BC0->field_35c == 0 && FT_ACTIVE_CAR21BC0->field_358 == 0) {
            FT_ACTIVE_CAR21BC0->field_52c = 1;
        } else {
            FT_ACTIVE_CAR21BC0->field_52c = 0;
        }

        if (FT_ACTIVE_CAR21BC0->field_3a4 < 0.25 &&
                FT_ACTIVE_CAR21BC0->field_52c == 1 &&
                FT_ACTIVE_CAR21BC0->field_530 == 0 &&
                FT_ACTIVE_CAR21BC0->field_53c == 0) {
            FT_ACTIVE_CAR21BC0->field_52c = 2;
        }

        if (FT_ACTIVE_CAR21BC0->field_5a4 == 0 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_23) == 1) {
            FT_ACTIVE_CAR21BC0->field_5a4 = 1;
        } else if (FT_ACTIVE_CAR21BC0->field_5a4 == 1 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_23) == 0) {
            FT_ACTIVE_CAR21BC0->field_5a4 = 0;
        }

        ft_sim_update_active_car_simulation(left_value, right_value,
                                       FT_ACTIVE_CAR21BC0->field_344, FT_ACTIVE_CAR21BC0->field_52c);
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_20) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_key_28 != FT_ACTIVE_PARTICIPANT21BC0->key_20 && FT_ACTIVE_PARTICIPANT21BC0->field_0c == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = FT_ACTIVE_PARTICIPANT21BC0->key_20;
            if (FT_ACTIVE_CAR21BC0->field_27c < 2) {
                FT_ACTIVE_CAR21BC0->field_27c++;
            }
        }
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_21) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_key_28 != FT_ACTIVE_PARTICIPANT21BC0->key_21 && FT_ACTIVE_PARTICIPANT21BC0->field_0c == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = FT_ACTIVE_PARTICIPANT21BC0->key_21;
            if (FT_ACTIVE_CAR21BC0->field_27c > 0) {
                FT_ACTIVE_CAR21BC0->field_27c--;
            }
        }
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_21) == 0 &&
            ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_20) == 0) {
        FT_ACTIVE_PARTICIPANT21BC0->last_key_28 = 0;
    }

    if (FT_ACTIVE_PARTICIPANT21BC0->field_0c == 1 && FT_ACTIVE_CAR21BC0->field_27c != 0) {
        ft_sim_update_car_direction_state(g_app_active_race_participant_index);
    }

    FT_ACTIVE_CAR21BC0->field_530 = FT_ACTIVE_CAR21BC0->field_52c;
}
#undef FT_ACTIVE_PARTICIPANT21BC0
#undef FT_ACTIVE_CAR21BC0
#undef FT_HEADING_TABLE21BC0
#undef FT_TABLE_DOUBLE21BC0
#define FT_GHOST_FRAME_CURSOR (*(long *)(g_track_region_name + 0x14))
#define FT_GHOST_BUFFER_FULL g_ghost_recording_buffer_full
#define FT_RACE_MODE g_FtCdTrackSelectionByOffset527F6C
#define FT_GHOST_TIME_SOURCE (*(long *)g_FtObservedAbsoluteData_00525E44)
#define FT_ACTIVE_CAR_COUNT_FOR_GHOST g_sim_active_car_count
#define FT_NEXT_TRACK_RESULT (*(long *)g_FtObservedAbsoluteData_005A20E0)
#define FT_SELECTED_TRACK_FOR_GHOST g_app_selected_track_index
#define FT_PARTICIPANT_BASE_FOR_GHOST g_race_participant_base
#define FT_TRACK_SCORE_BASE ((long *)g_FtObservedAbsoluteData_00563D00)
#define FT_CAMPAIGN_CODE g_settings_race.track_index
#define FT_RESULT_POSITION_BASE ((long *)&g_settings_race.participant_order[0])
#define FT_POINTS_BY_PLACE ((const long *)(g_FtObservedInitializedBlock_004929F8 + 28))
#define FT_PRIMARY_CAR_STATE ((FtGhostRecordingCarPartial *)g_car_state_base)
/* Every word copy reloads these globals in the original. */
#define FT_SAVE_FRAME_BYTES ((unsigned char *)(*(FtAddress32 *)&g_ghost_frame_buffer))
#define FT_SAVE_FRAME_INDEX (*(long *)&(*(long *)(g_track_region_name + 0x14)))

/* Origine : 0x004222B0 SaveGhostCarRecording. */
/*
 * Saves the active ghost recording buffer to a GST file when the race state is
 * eligible, then updates campaign score helper arrays before saving fun_win.btz.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_save_ghost_car_recording(void)
{
    /* Captures before local advances preserve the measured copy scheduling. */
    char file_name[52];
    FtAddress32 arena;
    unsigned char *recording;
    long frame_offset;
    long cursor;
    long active_count;
    long *score_cursor;
    int source_index;
    short word;
    long remaining;
    unsigned char *destination;
    long score;
    unsigned char *participant;
    long car_state;

    if (FT_RACE_MODE == 2 && FT_GHOST_BUFFER_FULL == 0) {
        if ((double)FT_GHOST_TIME_SOURCE * 0.01 >
            (*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4))) {
            cursor = FT_GHOST_FRAME_CURSOR;
            if (cursor < FT_GHOST_FRAME_COUNT) {
                frame_offset = cursor * FT_GHOST_FRAME_SIZE;
                /* Fixed source frame; state_0c is deliberately untouched. */
                do {
                    source_index = FT_SAVE_FRAME_INDEX;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + source_index * 14 -14);
                    frame_offset += FT_GHOST_FRAME_SIZE;
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -14) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -12);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -12) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -10);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -10) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -8);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -8) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -6);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -6) = word;
                    word = *(short *)(FT_SAVE_FRAME_BYTES + FT_SAVE_FRAME_INDEX * 14 -4);
                    *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -4) = word;
                } while (frame_offset < 302400);
            }

            arena = ft_platform_create_named_memory_arena(0);
            recording = (unsigned char *)(uintptr_t)ft_platform_allocate_from_memory_arena(
                arena, 0x49D4C);
            *(short *)(void *)(recording + 0) =
                (short)*(long *)(uintptr_t)FT_PARTICIPANT_BASE_FOR_GHOST;
            *(short *)(void *)(recording + 2) = (short)FT_SELECTED_TRACK_FOR_GHOST;
            *(short *)(void *)(recording + 4) =
                (short)((double)(*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4)) *
                    100.0);
            sprintf((char *)(recording + 6),
                "%s",
                (char *)(uintptr_t)(FT_PARTICIPANT_BASE_FOR_GHOST + 0x3C));

            destination = recording + 10;
            frame_offset = 0;
            do {
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset);
                destination += FT_GHOST_FRAME_SIZE;
                *(short *)(destination - 14) = word;
                frame_offset += FT_GHOST_FRAME_SIZE;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -12);
                *(short *)(destination -12) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -10);
                *(short *)(destination -10) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -8);
                *(short *)(destination -8) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -6);
                *(short *)(destination -6) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -4);
                *(short *)(destination -4) = word;
                word = *(short *)(FT_SAVE_FRAME_BYTES + frame_offset -2);
                *(short *)(destination -2) = word;
            } while (frame_offset < 302400);

            sprintf(file_name, "GHOSTS\\%s.GST", g_track_level_name);
            if (ft_file_write_exact_file_contents(file_name, recording, 0x49D4C) == 0) {
                ft_diag_debug_log("Error while saving ghostcar!\n");
                exit(1);
            }
            ft_platform_release_named_memory_arena(arena);
        }
    }

    if (FT_RACE_MODE == 0) {
        if (FT_NEXT_TRACK_RESULT > FT_SELECTED_TRACK_FOR_GHOST) {
            ++FT_CAMPAIGN_CODE;
            if (FT_CAMPAIGN_CODE > 6) {
                FT_CAMPAIGN_CODE = 6;
            }
            remaining = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
            if (remaining > 0) {
                participant = (unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A0;
                score_cursor = FT_TRACK_SCORE_BASE;
                /* This countdown starts after the cursors. Together with the
                 * compound score update, MSVC 4.2 keeps the original EAX
                 * capture and ECX loop counter without reloading the global. */
                cursor = remaining;
                do {
                    car_state = *(long *)participant;
                    participant += FT_CAR_STATE_STRIDE;
                    *score_cursor += FT_POINTS_BY_PLACE[car_state];
                    ++score_cursor;
                    --cursor;
                } while (cursor != 0);
            }
            active_count = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
            if (active_count > 0) {
                /* The file buffer is released above; reuse its finished
                 * pointer for this independent car-state traversal. */
                recording = (unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A0;
                score_cursor = FT_RESULT_POSITION_BASE;
                active_count = FT_ACTIVE_CAR_COUNT_FOR_GHOST;
                do {
                    car_state = *(long *)recording;
                    score = 6 - car_state;
                    recording += FT_CAR_STATE_STRIDE;
                    *score_cursor = score;
                    ++score_cursor;
                    --active_count;
                } while (active_count != 0);
            }
        }
    }

    ft_app_save_fun_win_btz_state();
}
#undef FT_RACE_MODE
#undef FT_GHOST_TIME_SOURCE
#undef FT_ACTIVE_CAR_COUNT_FOR_GHOST
#undef FT_NEXT_TRACK_RESULT
#undef FT_SELECTED_TRACK_FOR_GHOST
#undef FT_PARTICIPANT_BASE_FOR_GHOST
#undef FT_TRACK_SCORE_BASE
#undef FT_CAMPAIGN_CODE
#undef FT_RESULT_POSITION_BASE
#undef FT_POINTS_BY_PLACE
#undef FT_PRIMARY_CAR_STATE
#undef FT_SAVE_FRAME_BYTES
#undef FT_SAVE_FRAME_INDEX
#undef FT_GHOST_FRAME_CURSOR
#undef FT_GHOST_BUFFER_FULL
#define FT_FUN_WIN_BTZ_ORDER g_settings_race.participant_order
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_CD_TRACK_SELECTION g_FtCdTrackSelectionByOffset527F6C
#define FT_RACE_MODE g_FtRaceModeByOffset552F10
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_SESSION_SAVE_SOURCE_STATE \
    (*(long *)(void *)(g_FtObservedAbsoluteData_00563C64 + 8))
#define FT_GRAPHICS_MODE_SELECTION g_graphics_mode_selection

/* Origine : 0x004225D0 SaveFunWinBtzState. */
/*
 * Shuffles the saved fun_win.btz participant table when the current race state
 * requires it, records the current persisted state fields, then writes the
 * 1431-byte fun_win.btz buffer.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_save_fun_win_btz_state(void)
{
    int first_value;
    int entry_count;
    int shuffle_step;
    int first_index;
    int second_index;

    if (FT_CD_TRACK_SELECTION != 0 &&
        (entry_count = FT_ACTIVE_CAR_COUNT) > 1 && FT_RACE_MODE == 2)
    {
        shuffle_step = 0;
        if (entry_count > 0)
        {
            do
            {
                ++shuffle_step;
                first_index = (int)(ft_math_draw_random_unit() * entry_count);
                second_index = (int)(ft_math_draw_random_unit() * FT_ACTIVE_CAR_COUNT);
                first_value = FT_FUN_WIN_BTZ_ORDER[first_index];
                FT_FUN_WIN_BTZ_ORDER[first_index] = FT_FUN_WIN_BTZ_ORDER[second_index];
                entry_count = FT_ACTIVE_CAR_COUNT;
                FT_FUN_WIN_BTZ_ORDER[second_index] = first_value;
            } while (shuffle_step < entry_count);
        }
    }
    /* La taille de vue et la résolution changées pendant la course sont gardées. */
    g_settings_race.view_size_index = FT_SESSION_SAVE_SOURCE_STATE;
    g_settings_race.resolution = FT_GRAPHICS_MODE_SELECTION;
    ft_file_write_exact_file_contents(FT_FUN_WIN_BTZ_FILE_NAME, &g_settings_race, sizeof(g_settings_race));
}
#undef FT_FUN_WIN_BTZ_ORDER
#undef FT_FUN_WIN_BTZ_FILE_NAME
#undef FT_CD_TRACK_SELECTION
#undef FT_RACE_MODE
#undef FT_ACTIVE_CAR_COUNT
#undef FT_SESSION_SAVE_SOURCE_STATE
#undef FT_GRAPHICS_MODE_SELECTION


/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
