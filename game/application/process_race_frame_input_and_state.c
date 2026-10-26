#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* Race frame input, keyboard controls and saves (0x00420EA0-0x0042267B).
 * Original file of ft_app_process_race_frame_input_and_state,
 * ft_app_process_active_car_keyboard_controls and ft_app_save_ghost_car_recording: no value
 * repeated between their pools (0x00479A20-0x00479A4F); ft_app_update_race_cars repeats
 * 1 (0x00479A28 here, 0x00479A60 there). The routines without constants after
 * it stay with it (no evidence either way).
 */
#include <stdio.h>
#include "game/race/ghost_file.h"
#include "game/application/process_race_frame_input_and_state.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/math/game_math.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/audio/cd_audio.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/multiplayer_notifications.h"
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
    int32_t handled;
    int32_t participant_offset;
    int32_t cursor_key;
    FtSimCar *car;
    int32_t byte_index;
    int32_t *participant_flag;
    int32_t participant_index;

    handled = 0;

    /* Bloc 01: key 0x19 toggles pause and clears transient overlay state. */
    if (ft_platform_get_keyboard_key_state(0x19) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x19) {
            g_game_paused ^= 1;
            if (g_game_paused != 0 && g_race_is_sound_effects_enabled == 1 && g_race_network_mode == 2) {
                ft_audio_clear_sound_output_buffer_forwarder();
            }
            ft_app_compute_frame_delta();
            g_race_pause_menu_selection = 0;
            g_ui_confirmation_prompt_mode = 0;
            if (g_game_paused == 0 && g_race_render_configuration_group != 0) {
                for (byte_index = 0; byte_index < ((int32_t)g_frame_width) * ((int32_t)g_frame_height); ++byte_index) {
                    FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                }
            }
        }
        g_race_last_key_code = 0x19;
    }

    /* Bloc 02: key 0x58 saves a framebuffer screenshot. */
    if (ft_platform_get_keyboard_key_state(0x58) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x58) {
            g_race_last_key_code = 0x58;
            ft_gfx_save_indexed_framebuffer_screenshot();
        }
    }

    /* Bloc 03: key 0x4E increments graphics mode. */
    if (ft_platform_get_keyboard_key_state(0x4e) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x4e) {
            g_race_last_key_code = 0x4e;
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
        if (g_race_last_key_code != 0x4a) {
            g_race_last_key_code = 0x4a;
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
        if (g_race_last_key_code != 0x0d &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            g_race_last_key_code = 0x0d;
            g_race_render_configuration_group--;
            if (g_race_render_configuration_group < 0) {
                g_race_render_configuration_group = 0;
            } else {
                ft_gfx_configure_race_viewports_and_rasterizer();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
            g_race_view_size_index = g_race_render_configuration_group;
        }
    }

    /* Bloc 06: key 0x0C increments view selection under double guard. */
    if (ft_platform_get_keyboard_key_state(0x0c) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x0c &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            g_race_last_key_code = 0x0c;
            g_race_render_configuration_group++;
            if (g_race_render_configuration_group > 3) {
                g_race_render_configuration_group = 3;
            } else {
                ft_gfx_configure_race_viewports_and_rasterizer();
                ft_app_select_race_render_configuration();
                ft_app_apply_race_renderer_resource_set();
            }
            g_race_view_size_index = g_race_render_configuration_group;
        }
    }

    /* Bloc 07: key 1 toggles pause or accepts a modal prompt. */
    if (ft_platform_get_keyboard_key_state(1) == 1) {
        handled = 1;
        if (g_ui_confirmation_prompt_mode == 0) {
            if (g_race_is_prompt_active == 1) {
                g_game_mode7_output_flag = 2;
                g_app_simulation_threshold_reached = 1;
            } else if (g_race_last_key_code != 1) {
                g_game_paused ^= 1;
                g_ui_confirmation_prompt_mode = 0;
                g_race_pause_menu_selection = 0;
                if (g_game_paused != 0 && g_race_is_sound_effects_enabled == 1 && g_race_network_mode == 2) {
                    ft_audio_clear_sound_output_buffer_forwarder();
                }
                ft_app_compute_frame_delta();
                if (g_game_paused == 0 && g_race_render_configuration_group != 0) {
                    for (byte_index = 0; byte_index < ((int32_t)g_frame_width) * ((int32_t)g_frame_height); ++byte_index) {
                        FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                    }
                }
            }
        } else {
            g_ui_confirmation_prompt_mode = 0;
            g_race_is_prompt_active = 0;
        }
        g_race_last_key_code = 1;
    }

    /* Bloc 08: enter/confirm state machine. */
    if (ft_platform_get_keyboard_key_state(0x1c) == 1 || ft_platform_get_keyboard_key_state(0x9c) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x1c) {
            g_race_last_key_code = 0x1c;
            if (g_game_paused == 1) {
                if (g_race_pause_menu_selection == 0) {
                    g_game_paused = 0;
                    if (g_race_render_configuration_group != 0) {
                        for (byte_index = 0; byte_index < ((int32_t)g_frame_width) * ((int32_t)g_frame_height); ++byte_index) {
                            FT_FRAME_BUFFER_BYTES[byte_index] = 0;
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
            } else if (g_race_results_screen_step == 8) {
                g_game_mode7_output_flag = 0;
                g_app_simulation_threshold_reached = 1;
            } else if (g_race_results_screen_step == 7 && g_app_simulation_threshold_reached == 0 &&
                       g_race_game_mode == 0 && g_ui_confirmation_prompt_mode == 0) {
                if (g_game_mode7_confirm_enabled == 1) {
                    if (g_race_championship_retries_left <= 0 || g_race_retry_or_quit_choice != 0) {
                        g_game_mode7_output_flag = 0;
                        g_app_simulation_threshold_reached = 1;
                    } else if (g_race_is_results_retry_taken == 0) {
                        g_game_mode7_output_flag = 1;
                        g_race_is_results_retry_taken = 1;
                        g_race_championship_retries_left--;
                    }
                } else {
                    g_game_mode7_output_flag = 0;
                    g_app_simulation_threshold_reached = 1;
                }
            } else if (g_race_results_screen_step == 5 && g_app_simulation_threshold_reached == 0 &&
                       g_race_game_mode == 0) {
                if (g_game_mode7_confirm_enabled == 1) {
                    g_game_mode7_output_flag = 1;
                    g_app_simulation_threshold_reached = 1;
                } else if (g_race_is_two_players == 0) {
                    g_race_results_screen_step = 6;
                } else {
                    g_race_results_screen_step = 8;
                }
            } else if (g_race_results_screen_step == 3 && g_race_game_mode == 0) {
                car = (FtSimCar *)(uintptr_t)g_car_state_base;
                /* The mode guard is followed by a fresh car-base read in the ASM. */
                if (car->finish_position < 4 ||
                        (g_race_is_two_players == 1 &&
                         ((FtSimCar *)
                          ((unsigned char *)g_car_state_base +
                           0x484c))->finish_position < 4)) {
                    g_race_revealed_result_rows = 0;
                    g_race_result_reveal_row = g_sim_active_car_count - 1;
                    g_sim_trackside_camera_index++;
                    g_race_results_screen_step = 4;
                    g_race_result_reveal_width = 0x13f;
                    if (g_sim_trackside_camera_index > 3) {
                        g_sim_trackside_camera_index = 0;
                    }
                    ft_app_update_race_participant_rankings();
                    /* Curseur en octets distinct : stride prouve 0x484c.
                     * Le pointeur de champ conserve le LEA du code original. */
                    participant_offset = 0;
                    participant_index = 0;
                    if (g_sim_active_car_count > 0) {
                        do {
                            car = (FtSimCar *)(void *)((unsigned char *)g_car_state_base + participant_offset);
                            participant_flag = &car->has_finished;
                            if (*participant_flag == 0) {
                                *participant_flag = 1;
                                car = (FtSimCar *)(void *)((unsigned char *)g_car_state_base + participant_offset);
                                car->finish_position = car->race_position;
                            }
                            participant_offset += 0x484c;
                            participant_index++;
                        } while (participant_index < g_sim_active_car_count);
                    }
                } else {
                    g_race_results_screen_step = 6;
                }
            } else if (g_race_results_screen_step == 1 && g_race_game_mode == 0) {
                g_race_revealed_result_rows = 0;
                g_race_results_screen_step = 2;
                g_race_result_row_count = 6;
                g_sim_trackside_camera_index++;
                if (g_sim_trackside_camera_index > 3) {
                    g_sim_trackside_camera_index = 0;
                }
        }
        }
    }

    /* Bloc 09: key 0x0F cycles the state index. */
    if (ft_platform_get_keyboard_key_state(0x0f) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x0f) {
            g_race_last_key_code = 0x0f;
            if (g_app_simulation_threshold_reached == 0) {
                g_sim_trackside_camera_index++;
                if (g_sim_trackside_camera_index > 3) {
                    g_sim_trackside_camera_index = 0;
                }
            }
        }
    }

    /* Bloc 10: key 0x29 toggles observed display/debug flag. */
    if (ft_platform_get_keyboard_key_state(0x29) == 1) {
        handled = 1;
        if (g_race_last_key_code != 0x29) {
            g_race_last_key_code = 0x29;
            g_race_is_score_table_visible ^= 1;
        }
    }

    /* Blocs 11-14: paused overlay cursor and CD track keys. */
    if (g_game_paused == 1 && g_ui_confirmation_prompt_mode == 0) {
        cursor_key = 0xc8;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if (g_race_last_key_code != cursor_key) {
                g_race_last_key_code = cursor_key;
                g_race_pause_menu_selection--;
                if (g_race_pause_menu_selection < 0) {
                    g_race_pause_menu_selection = 3;
                }
                if (g_race_network_mode == 4) {
                    if (g_race_pause_menu_selection == 1) {
                        g_race_pause_menu_selection = 0;
                    }
                }
                if (g_race_pause_menu_selection == 1 &&
                        (g_race_is_results_retry_taken == 1 || g_race_pause_restart_ticks == 1 ||
                         g_race_championship_retries_left <= 0 || g_race_results_screen_step > 5)) {
                    g_race_pause_menu_selection = 0;
                }
            }
        } else {
            cursor_key = 0xd0;
            if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                handled = 1;
                if (g_race_last_key_code != cursor_key) {
                    g_race_last_key_code = cursor_key;
                    g_race_pause_menu_selection++;
                    if (g_race_pause_menu_selection > 3) {
                        g_race_pause_menu_selection = 0;
                    }
                    if (g_race_network_mode == 4) {
                        if (g_race_pause_menu_selection == 1) {
                            g_race_pause_menu_selection = 2;
                        }
                    }
                    if (g_race_pause_menu_selection == 1 &&
                            (g_race_is_results_retry_taken == 1 || g_race_pause_restart_ticks == 1 ||
                             g_race_championship_retries_left <= 0 || g_race_results_screen_step > 5)) {
                        g_race_pause_menu_selection = 2;
                    }
                }
            } else {
                cursor_key = 0xcb;
                if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                    handled = 1;
                    if (g_race_last_key_code != cursor_key) {
                        g_race_last_key_code = cursor_key;
                        if (g_race_pause_menu_selection == 3) {
                            ft_audio_update_cd_audio_status();
                            if (g_audio_cd_state.is_media_present == 1) {
                                ft_audio_read_cd_audio_disc_track_information();
                                if (g_settings_race.cd_track > -1) {
                                    g_settings_race.cd_track--;
                                }
                                if (g_settings_race.cd_track == 0) {
                                    g_race_cd_track_number = g_race_default_cd_track_by_track[g_app_selected_track_index];
                                    if (g_race_cd_track_number > g_audio_cd_state.track_count) {
                                        g_race_cd_track_number = g_audio_cd_state.track_count;
                                    }
                                } else if (g_settings_race.cd_track == -1) {
                                    g_race_cd_track_number = (int32_t)(ft_math_draw_random_unit() *
                                        g_audio_cd_state.track_count + 1.0);
                                } else {
                                    g_race_cd_track_number = g_settings_race.cd_track;
                                }
                                ft_audio_play_cd_audio_track(g_race_cd_track_number);
                            }
                        }
                    }
                } else {
                    cursor_key = 0xcd;
                    if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                        handled = 1;
                        if (g_race_last_key_code != cursor_key) {
                            g_race_last_key_code = cursor_key;
                            if (g_race_pause_menu_selection == 3) {
                                ft_audio_update_cd_audio_status();
                                if (g_audio_cd_state.is_media_present == 1) {
                                    ft_audio_read_cd_audio_disc_track_information();
                                    if (g_settings_race.cd_track < g_audio_cd_state.track_count) {
                                        g_settings_race.cd_track++;
                                    }
                                    if (g_settings_race.cd_track == 0) {
                                        g_race_cd_track_number = g_race_default_cd_track_by_track[g_app_selected_track_index];
                                        if (g_race_cd_track_number > g_audio_cd_state.track_count) {
                                            g_race_cd_track_number = g_audio_cd_state.track_count;
                                        }
                                    } else if (g_settings_race.cd_track == -1) {
                                        g_race_cd_track_number = (int32_t)(ft_math_draw_random_unit() *
                                            g_audio_cd_state.track_count + 1.0);
                                    } else {
                                        g_race_cd_track_number = g_settings_race.cd_track;
                                    }
                                    ft_audio_play_cd_audio_track(g_race_cd_track_number);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /* Bloc 15: state 7 two-choice option. */
    if (g_race_results_screen_step == 7 && g_ui_confirmation_prompt_mode == 0 &&
            g_game_paused == 0 && g_app_simulation_threshold_reached == 0 &&
            g_race_game_mode == 0) {
        cursor_key = 0xc8;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if (g_race_last_key_code != cursor_key) {
                g_race_last_key_code = cursor_key;
                g_race_retry_or_quit_choice--;
                if (g_race_retry_or_quit_choice < 0) {
                    g_race_retry_or_quit_choice = 1;
                }
            }
        }
        cursor_key = 0xd0;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if (g_race_last_key_code != cursor_key) {
                g_race_last_key_code = cursor_key;
                g_race_retry_or_quit_choice++;
                if (g_race_retry_or_quit_choice > 1) {
                    g_race_retry_or_quit_choice = 0;
                }
            }
        }
    }

    /* Blocs 16-17: modal key mapping and accept action. */
    if (g_race_is_prompt_active == 1) {
        if ((ft_platform_get_keyboard_key_state(0x15) == 1 && g_settings_race.language == 0) ||
            (ft_platform_get_keyboard_key_state(0x24) == 1 && g_settings_race.language == 1) ||
            (ft_platform_get_keyboard_key_state(0x1f) == 1 && g_settings_race.language == 2) ||
            (ft_platform_get_keyboard_key_state(0x1f) == 1 && g_settings_race.language == 3) ||
            (ft_platform_get_keyboard_key_state(0x24) == 1 && g_settings_race.language == 4) ||
            (ft_platform_get_keyboard_key_state(0x18) == 1 && g_settings_race.language == 5)) {
            if (g_race_session_stage > 1 && g_race_session_stage < 4) {
                g_race_end_request = 1;
            }
            if (g_ui_confirmation_prompt_mode == 0) {
                if (g_race_network_mode != 3) {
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
                if (g_race_network_mode == 3) {
                    g_app_pending_multiplayer_event_code = 0x65;
                }
                if (g_race_game_mode == 0) {
                    g_race_pause_restart_ticks = 1;
                    g_race_championship_retries_left--;
                } else if (g_race_network_mode != 3) {
                    g_race_end_request = 1;
                }
            } else if (g_ui_confirmation_prompt_mode == 1) {
                g_game_mode7_output_flag = 0;
                if (g_race_network_mode == 3) {
                    g_app_pending_multiplayer_event_code = 100;
                } else if (g_race_network_mode == 4) {
                    g_app_pending_multiplayer_event_code = 0x66;
                    g_app_pending_multiplayer_participant_index = 0;
                } else {
                    g_race_end_request = 1;
                }
            }
        }

        /* Bloc 18: key 0x31 cancels/backtracks from modal state. */
        if (ft_platform_get_keyboard_key_state(0x31) == 1 && g_race_last_key_code != 0x31) {
            if (g_ui_confirmation_prompt_mode == 0) {
                if (g_race_network_mode != 3) {
                    g_game_mode7_output_flag = 2;
                    g_app_simulation_threshold_reached = 1;
                } else {
                    g_app_pending_multiplayer_event_code = 100;
                    g_app_host_quit_notification_age = 1;
                }
                handled = 1;
            } else {
                g_ui_confirmation_prompt_mode = 0;
                g_race_is_prompt_active = 0;
            }
        }
    }

    /* Bloc 19: no key means debounce is reset. */
    if (!handled) {
        g_race_last_key_code = 0;
    }
}
#undef FT_FRAME_BUFFER_BYTES
#define FT_ACTIVE_PARTICIPANT21BC0 \
    (((FtRaceParticipant *)(uintptr_t)g_race_participant_base) + \
     g_app_active_race_participant_index)
#define FT_ACTIVE_CAR21BC0 \
    ((FtSimCar *)(void *) \
        ((unsigned char *)(uintptr_t)g_car_state_base + \
         g_app_active_race_participant_index * 0x484c))
#define FT_HEADING_TABLE21BC0 \
    ((unsigned char *)(uintptr_t)g_race_track_segments)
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
    FtSimCar *car;
    int32_t *centering_value;
    int32_t right_value;
    int32_t left_value;
    int32_t heading_index;
    double field_as_double;

    /* Les bases et l index sont recharges apres appels et ecritures. */
    right_value = 0;
    left_value = 0;

    if (FT_ACTIVE_PARTICIPANT21BC0->input_device == 0) {
        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_ACCELERATE]) == 1) {
            left_value = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_BRAKE]) == 1) {
            right_value = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_LEFT]) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_steering_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_LEFT];
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->track_segment;
            if (heading_index >= 0) {
                /* Form the triplet first to preserve the original table/index registers. */
                heading_index = heading_index + heading_index * 2;
                car->keyboard_steering_target_rad = *(double *)(void *)(FT_HEADING_TABLE21BC0 + heading_index * 8 + 4) - 1.5707963267949;
            } else {
                car->keyboard_steering_target_rad = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->keyboard_steering_hold = 0x32;
            FT_ACTIVE_CAR21BC0->keyboard_steering = -100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_RIGHT]) == 1) {
            FT_ACTIVE_PARTICIPANT21BC0->last_steering_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_RIGHT];
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->track_segment;
            if (heading_index >= 0) {
                car->keyboard_steering_target_rad = FT_TABLE_DOUBLE21BC0(heading_index, 4) - 1.5707963267949;
            } else {
                car->keyboard_steering_target_rad = FT_TABLE_DOUBLE21BC0(abs(heading_index), 0x10) - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->keyboard_steering_hold = -0x32;
            FT_ACTIVE_CAR21BC0->keyboard_steering = 100;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_LEFT]) == 0 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_RIGHT]) == 0) {
            centering_value = &FT_ACTIVE_CAR21BC0->keyboard_steering_hold;
            field_as_double = (double)*centering_value;
            *centering_value = (int32_t)(field_as_double - ft_math_classify_sign(field_as_double));
            FT_ACTIVE_CAR21BC0->keyboard_steering = 0;
        }

        if (FT_ACTIVE_PARTICIPANT21BC0->auto_accelerate == 1 && right_value == 0) {
            left_value = 100;
        }

        if (FT_ACTIVE_CAR21BC0->flattened_frames > 0) {
            FT_ACTIVE_CAR21BC0->keyboard_steering = -FT_ACTIVE_CAR21BC0->keyboard_steering;
        }

        if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_TURBO]) == 1 &&
                FT_ACTIVE_CAR21BC0->is_recovering_fall == 0 && FT_ACTIVE_CAR21BC0->is_recovering_drowned == 0 && FT_ACTIVE_CAR21BC0->is_recovering_crash == 0) {
            FT_ACTIVE_CAR21BC0->turbo_request = 1;
        } else {
            FT_ACTIVE_CAR21BC0->turbo_request = 0;
        }

        if (FT_ACTIVE_CAR21BC0->race_time_s < 0.25 &&
                FT_ACTIVE_CAR21BC0->turbo_request == 1 &&
                FT_ACTIVE_CAR21BC0->previous_turbo_request == 0 &&
                FT_ACTIVE_CAR21BC0->turbo_mode == 0) {
            FT_ACTIVE_CAR21BC0->turbo_request = 2;
        }

        if (FT_ACTIVE_CAR21BC0->is_second_button_held == 0 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_REAR_VIEW]) == 1) {
            FT_ACTIVE_CAR21BC0->is_second_button_held = 1;
        } else if (FT_ACTIVE_CAR21BC0->is_second_button_held == 1 &&
                ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_REAR_VIEW]) == 0) {
            FT_ACTIVE_CAR21BC0->is_second_button_held = 0;
        }

        ft_sim_update_active_car_simulation(left_value, right_value,
                                       FT_ACTIVE_CAR21BC0->keyboard_steering, FT_ACTIVE_CAR21BC0->turbo_request);
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_UP]) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_gear_key != FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_UP] && FT_ACTIVE_PARTICIPANT21BC0->gearbox == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_UP];
            if (FT_ACTIVE_CAR21BC0->gear < 2) {
                FT_ACTIVE_CAR21BC0->gear++;
            }
        }
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_DOWN]) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_gear_key != FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_DOWN] && FT_ACTIVE_PARTICIPANT21BC0->gearbox == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_DOWN];
            if (FT_ACTIVE_CAR21BC0->gear > 0) {
                FT_ACTIVE_CAR21BC0->gear--;
            }
        }
    }

    if (ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_DOWN]) == 0 &&
            ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_GEAR_UP]) == 0) {
        FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = 0;
    }

    if (FT_ACTIVE_PARTICIPANT21BC0->gearbox == 1 && FT_ACTIVE_CAR21BC0->gear != 0) {
        ft_sim_update_car_direction_state(g_app_active_race_participant_index);
    }

    FT_ACTIVE_CAR21BC0->previous_turbo_request = FT_ACTIVE_CAR21BC0->turbo_request;
}
#undef FT_ACTIVE_PARTICIPANT21BC0
#undef FT_ACTIVE_CAR21BC0
#undef FT_HEADING_TABLE21BC0
#undef FT_TABLE_DOUBLE21BC0
#define FT_GHOST_FRAME_CURSOR g_ghost_frame_cursor
#define FT_GHOST_BUFFER_FULL g_ghost_recording_buffer_full
#define FT_RACE_MODE g_race_game_mode
#define FT_GHOST_TIME_SOURCE g_race_ghost_time_cs
#define FT_ACTIVE_CAR_COUNT_FOR_GHOST g_sim_active_car_count
#define FT_NEXT_TRACK_RESULT g_race_next_track_index
#define FT_SELECTED_TRACK_FOR_GHOST g_app_selected_track_index
#define FT_PARTICIPANT_BASE_FOR_GHOST g_race_participant_base
#define FT_TRACK_SCORE_BASE ((int32_t *)&g_race_track_scores[0])
#define FT_CAMPAIGN_CODE g_settings_race.track_index
#define FT_RESULT_POSITION_BASE ((int32_t *)&g_settings_race.participant_order[0])
#define FT_PRIMARY_CAR_STATE ((FtSimCar *)g_car_state_base)
/* Every word copy reloads these globals in the original. */
#define FT_SAVE_FRAME_BYTES ((unsigned char *)g_ghost_frame_buffer)
#define FT_SAVE_FRAME_INDEX (*(int32_t *)&g_ghost_frame_cursor)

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
    int32_t arena;
    unsigned char *recording;
    int32_t frame_offset;
    int32_t cursor;
    int32_t active_count;
    int32_t *score_cursor;
    int source_index;
    short word;
    int32_t remaining;
    FtGhostFileHeader ghost_header;
    int32_t score;
    unsigned char *participant;
    int32_t car_state;

    if (FT_RACE_MODE == 2 && FT_GHOST_BUFFER_FULL == 0) {
        if ((double)FT_GHOST_TIME_SOURCE * 0.01 >
            (*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4))) {
            cursor = FT_GHOST_FRAME_CURSOR;
            if (cursor < FT_GHOST_FRAME_COUNT) {
                frame_offset = cursor * FT_GHOST_FRAME_SIZE;
                /* Fixed source frame; state is deliberately untouched. */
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
            /* Fichier écrit champ par champ (game/race/ghost_file.c). */
            ghost_header.car_index = (int16_t)*(int32_t *)(uintptr_t)FT_PARTICIPANT_BASE_FOR_GHOST;
            ghost_header.track_index = (int16_t)FT_SELECTED_TRACK_FOR_GHOST;
            ghost_header.time_cs =
                (int16_t)((double)(*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + 0x3A4)) *
                    100.0);
            snprintf(ghost_header.driver_name, sizeof(ghost_header.driver_name), "%s",
                (char *)(uintptr_t)(((uint8_t *)FT_PARTICIPANT_BASE_FOR_GHOST) + 0x3C));
            ft_ghost_file_encode(&ghost_header, (const int16_t *)(const void *)FT_SAVE_FRAME_BYTES, recording);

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
                    car_state = *(int32_t *)participant;
                    participant += FT_CAR_STATE_STRIDE;
                    *score_cursor += g_race_points_by_place[car_state - 1];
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
                    car_state = *(int32_t *)recording;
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
#undef FT_PRIMARY_CAR_STATE
#undef FT_SAVE_FRAME_BYTES
#undef FT_SAVE_FRAME_INDEX
#undef FT_GHOST_FRAME_CURSOR
#undef FT_GHOST_BUFFER_FULL
#define FT_FUN_WIN_BTZ_ORDER g_settings_race.participant_order
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_CD_TRACK_SELECTION g_race_game_mode
#define FT_RACE_MODE g_race_network_mode
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_SESSION_SAVE_SOURCE_STATE \
    g_race_view_size_index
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
    ft_file_write_settings(FT_FUN_WIN_BTZ_FILE_NAME, &g_settings_race);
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
#include "game/application/race_session.h"
