/**
 * @file process_race_frame_input_and_state.c
 * @brief Touches de la course, conduite au clavier et enregistrements (0x00420EA0-0x0042267B).
 *
 * Fichier d'origine de ft_app_process_race_frame_input_and_state,
 * ft_app_process_active_car_keyboard_controls et ft_app_save_ghost_car_recording : aucune valeur ne se
 * répète entre leurs réserves (0x00479A20-0x00479A4F) ; ft_app_update_race_cars répète 1.
 */
#include <stdio.h>
#include "game/race/ghost_file.h"
#include "game/application/pause_render_options.h"
#include "platform/ft_input.h"
#include "render/ft_render.h"
#include "game/application/process_race_frame_input_and_state.h"
#include "game/application/race_participant.h"
#include "game/players/local_players.h"
#include "game/players/players_menu.h"
#include "game/players/race_humans.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/math/game_math.h"
#include "platform/ft_math.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/audio/cd_audio.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/multiplayer_notifications.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/confirmation_prompt_overlay.h"
#include "game/ui/pause_menu_overlay.h"
#define FT_FRAME_BUFFER_BYTES ((unsigned char *)(uintptr_t)g_frame_buffer)

/** Recomp (docs/MULTIPLAYER_PLAN.md) : joueur qui a mis la course en pause ; son appareil pilote le
 *  menu de pause. */
static int s_pause_player;

/**
 * @brief Recomp : retient le joueur qui vient de mettre la course en pause.
 */
static void note_pausing_player(void)
{
    s_pause_player = ft_local_players_find_pausing_player(ft_race_human_count());
}

/**
 * @brief Recomp : dernière ligne du menu pause, JOUEURS quand les réglages tiennent dans l'image.
 * @return Rang de la ligne.
 */
static int last_pause_line(void)
{
    return ft_players_menu_settings_fit((int32_t)g_frame_width, (int32_t)g_frame_height) ? FT_PAUSE_MENU_PLAYERS_LINE :
                                                                                         FT_PAUSE_MENU_OPTIONS_LINE;
}

/**
 * @brief Recomp (étape 10) : touches données aux boutons de la manette pendant la course, pour les
 *        menus seulement. En conduite, aucune : chaque manette conduit la voiture de son joueur par
 *        ses actions (docs/MULTIPLAYER_PLAN.md, game/players/local_players) ; Start met en pause
 *        (Échap). En pause et sur l'écran des résultats : A valide, B revient ; à plusieurs, seule la
 *        manette de celui qui a mis en pause pilote le menu. Question oui/non : A répond oui (touche
 *        de la langue), B répond non.
 */
static void set_race_gamepad_keys(void)
{
    static const int yes_keys[6] = {FT_KEY_Y, FT_KEY_J, FT_KEY_S, FT_KEY_S, FT_KEY_J, FT_KEY_O};
    FtInputGamepadKeys keys = {0};

    if (g_race_is_prompt_active == 1) {
        keys.a = g_settings_race.language >= 0 && g_settings_race.language < 6 ?
                     yes_keys[g_settings_race.language] : FT_KEY_Y;
        keys.b = FT_KEY_N;
    } else if (g_game_paused != 0 || g_race_results_screen_step != 0) {
        keys.a = FT_KEY_RETURN;
        keys.b = FT_KEY_ESCAPE;
        keys.start = FT_KEY_ESCAPE;
        /* À plusieurs, seul l'appareil de celui qui a mis en pause pilote le menu. */
        if (g_game_paused != 0 && ft_race_human_count() > 1) {
            keys.is_one_device = 1;
            keys.device = ft_local_player(s_pause_player)->device;
        }
    } else {
        /* Conduite : les directions ne donnent plus les flèches des menus. */
        keys.up = FT_INPUT_GAMEPAD_NO_KEY;
        keys.down = FT_INPUT_GAMEPAD_NO_KEY;
        keys.left = FT_INPUT_GAMEPAD_NO_KEY;
        keys.right = FT_INPUT_GAMEPAD_NO_KEY;
        keys.start = FT_KEY_ESCAPE;
    }
    ft_input_set_gamepad_keys(&keys);
}

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md) : un joueur du poste autre que le premier a-t-il fini dans
 *        les trois premiers (championnat : le podium est montré) ?
 * @return 1 si oui, 0 sinon.
 */
static int any_other_human_on_podium(void)
{
    int32_t car;

    for (car = 1; car < ft_race_human_count(); ++car) {
        if (g_car_state_base[car].finish_position < 4) {
            return 1;
        }
    }
    return 0;
}

/* Origine : 0x00420EA0 ProcessRaceFrameInputAndState. */
/** Traite les touches de la course : pause, questions, écrans de fin,
 *  captures d'écran et changement de vue. */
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

    /* Recomp (étape 10) : boutons de la manette selon l'état de la course (platform/ft_input). */
    set_race_gamepad_keys();
    /* Recomp : phares des voitures des joueurs (action PHARES). */
    if (g_game_paused == 0) {
        ft_race_humans_update_headlights();
    }

    /* Recomp : réglages d'un joueur ouverts dans la pause ; ils lisent eux-mêmes son appareil
     * (players_menu). La touche tenue à leur fermeture ne compte pas une seconde fois. */
    if (g_game_paused == 1 && ft_players_menu_is_settings_open()) {
        g_race_last_key_code = ft_platform_get_keyboard_key_state(FT_KEY_ESCAPE) == 1 ? FT_KEY_ESCAPE :
                               ft_platform_get_keyboard_key_state(FT_KEY_RETURN) == 1 ? FT_KEY_RETURN : 0;
        return;
    }

    /* Bloc 01: key FT_KEY_P toggles pause and clears transient overlay state. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_P) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_P) {
            g_game_paused ^= 1;
            if (g_game_paused != 0) {
                note_pausing_player();
            }
            if (g_game_paused != 0 && g_race_is_sound_effects_enabled == 1 && g_race_network_mode == 2) {
                ft_audio_clear_sound_output_buffer_forwarder();
            }
            ft_app_compute_frame_delta();
            g_race_pause_menu_selection = 0;
            g_ui_confirmation_prompt_mode = 0;
            ft_pause_render_options_close();
            if (g_game_paused == 0 && g_race_render_configuration_group != 0) {
                for (byte_index = 0; byte_index < ((int32_t)g_frame_width) * ((int32_t)g_frame_height); ++byte_index) {
                    FT_FRAME_BUFFER_BYTES[byte_index] = 0;
                }
            }
        }
        g_race_last_key_code = FT_KEY_P;
    }

    /* Bloc 02: key FT_KEY_F12 saves a framebuffer screenshot. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_F12) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_F12) {
            g_race_last_key_code = FT_KEY_F12;
            ft_gfx_save_indexed_framebuffer_screenshot();
        }
    }

    /* Bloc 03: key FT_KEY_KP_PLUS increments graphics mode. Recomp : sans effet en 3D (la scène
     * est tracée à la taille de la fenêtre, docs/WIDESCREEN_PLAN.md, étape 5). */
    if (ft_platform_get_keyboard_key_state(FT_KEY_KP_PLUS) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_KP_PLUS && ft_render_active_engine() == FT_RENDER_ENGINE_SOFTWARE) {
            g_race_last_key_code = FT_KEY_KP_PLUS;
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

    /* Bloc 04: key FT_KEY_KP_MINUS decrements graphics mode (recomp : sans effet en 3D). */
    if (ft_platform_get_keyboard_key_state(FT_KEY_KP_MINUS) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_KP_MINUS && ft_render_active_engine() == FT_RENDER_ENGINE_SOFTWARE) {
            g_race_last_key_code = FT_KEY_KP_MINUS;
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

    /* Bloc 05: key FT_KEY_EQUALS decrements view selection under double guard. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_EQUALS) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_EQUALS &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            g_race_last_key_code = FT_KEY_EQUALS;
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

    /* Bloc 06: key FT_KEY_MINUS increments view selection under double guard. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_MINUS) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_MINUS &&
                g_dynamic_world_object_distance_gate_value == (-1.0)) {
            g_race_last_key_code = FT_KEY_MINUS;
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
    if (ft_platform_get_keyboard_key_state(FT_KEY_ESCAPE) == 1) {
        handled = 1;
        if (ft_pause_render_options_is_open()) {
            /* Recomp : Échap ferme la page OPTIONS du menu pause. */
            if (g_race_last_key_code != FT_KEY_ESCAPE) {
                ft_pause_render_options_press(FT_KEY_ESCAPE);
            }
        } else if (g_ui_confirmation_prompt_mode == 0) {
            if (g_race_is_prompt_active == 1) {
                g_game_mode7_output_flag = 2;
                g_app_simulation_threshold_reached = 1;
            } else if (g_race_last_key_code != FT_KEY_ESCAPE) {
                g_game_paused ^= 1;
                if (g_game_paused != 0) {
                    note_pausing_player();
                }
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
        g_race_last_key_code = FT_KEY_ESCAPE;
    }

    /* Bloc 08: enter/confirm state machine. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_RETURN) == 1 || ft_platform_get_keyboard_key_state(FT_KEY_KP_ENTER) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_RETURN) {
            g_race_last_key_code = FT_KEY_RETURN;
            if (g_game_paused == 1 && ft_pause_render_options_is_open()) {
                ft_pause_render_options_press(FT_KEY_RETURN);
            } else if (g_game_paused == 1 && g_race_pause_menu_selection == FT_PAUSE_MENU_OPTIONS_LINE) {
                /* Recomp : la ligne OPTIONS ouvre la page des améliorations du rendu. */
                ft_pause_render_options_open();
            } else if (g_game_paused == 1 && g_race_pause_menu_selection == FT_PAUSE_MENU_PLAYERS_LINE) {
                /* Recomp : la ligne JOUEURS ouvre les réglages du joueur qui a mis en pause. */
                ft_players_menu_open_settings(s_pause_player);
            } else if (g_game_paused == 1) {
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
                if (car->finish_position < 4 || any_other_human_on_podium()) {
                    g_race_revealed_result_rows = 0;
                    g_race_result_reveal_row = g_sim_active_car_count - 1;
                    g_sim_trackside_camera_index++;
                    g_race_results_screen_step = 4;
                    g_race_result_reveal_width = 319;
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
                            participant_offset += (int32_t)sizeof(FtSimCar);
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

    /* Bloc 09: key FT_KEY_TAB cycles the state index. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_TAB) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_TAB) {
            g_race_last_key_code = FT_KEY_TAB;
            if (g_app_simulation_threshold_reached == 0) {
                g_sim_trackside_camera_index++;
                if (g_sim_trackside_camera_index > 3) {
                    g_sim_trackside_camera_index = 0;
                }
            }
        }
    }

    /* Bloc 10: key FT_KEY_GRAVE toggles observed display/debug flag. */
    if (ft_platform_get_keyboard_key_state(FT_KEY_GRAVE) == 1) {
        handled = 1;
        if (g_race_last_key_code != FT_KEY_GRAVE) {
            g_race_last_key_code = FT_KEY_GRAVE;
            g_race_is_score_table_visible ^= 1;
        }
    }

    /* Blocs 11-14: paused overlay cursor and CD track keys. */
    if (g_game_paused == 1 && g_ui_confirmation_prompt_mode == 0 && ft_pause_render_options_is_open()) {
        /* Recomp : flèches de la page OPTIONS, une fois par appui. */
        static const int k_arrows[4] = { FT_KEY_UP, FT_KEY_DOWN, FT_KEY_LEFT, FT_KEY_RIGHT };
        int arrow;

        for (arrow = 0; arrow < 4; ++arrow) {
            if (ft_platform_get_keyboard_key_state(k_arrows[arrow]) == 1) {
                handled = 1;
                if (g_race_last_key_code != k_arrows[arrow]) {
                    g_race_last_key_code = k_arrows[arrow];
                    ft_pause_render_options_press(k_arrows[arrow]);
                }
                break;
            }
        }
    } else if (g_game_paused == 1 && g_ui_confirmation_prompt_mode == 0) {
        cursor_key = FT_KEY_UP;
        if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
            handled = 1;
            if (g_race_last_key_code != cursor_key) {
                g_race_last_key_code = cursor_key;
                g_race_pause_menu_selection--;
                /* Recomp : le menu ne boucle plus (on s'y perdait) ; ligne OPTIONS en cinquième. */
                if (g_race_pause_menu_selection < 0) {
                    g_race_pause_menu_selection = 0;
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
            cursor_key = FT_KEY_DOWN;
            if (ft_platform_get_keyboard_key_state(cursor_key) == 1) {
                handled = 1;
                if (g_race_last_key_code != cursor_key) {
                    g_race_last_key_code = cursor_key;
                    g_race_pause_menu_selection++;
                    if (g_race_pause_menu_selection > last_pause_line()) {
                        g_race_pause_menu_selection = last_pause_line();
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
                cursor_key = FT_KEY_LEFT;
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
                    cursor_key = FT_KEY_RIGHT;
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
        cursor_key = FT_KEY_UP;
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
        cursor_key = FT_KEY_DOWN;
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
        if ((ft_platform_get_keyboard_key_state(FT_KEY_Y) == 1 && g_settings_race.language == 0) ||
            (ft_platform_get_keyboard_key_state(FT_KEY_J) == 1 && g_settings_race.language == 1) ||
            (ft_platform_get_keyboard_key_state(FT_KEY_S) == 1 && g_settings_race.language == 2) ||
            (ft_platform_get_keyboard_key_state(FT_KEY_S) == 1 && g_settings_race.language == 3) ||
            (ft_platform_get_keyboard_key_state(FT_KEY_J) == 1 && g_settings_race.language == 4) ||
            (ft_platform_get_keyboard_key_state(FT_KEY_O) == 1 && g_settings_race.language == 5)) {
            if (g_race_session_stage > 1 && g_race_session_stage < 4) {
                g_race_end_request = 1;
            }
            if (g_ui_confirmation_prompt_mode == 0) {
                if (g_race_network_mode != 3) {
                    g_game_mode7_output_flag = 1;
                    g_app_simulation_threshold_reached = 1;
                } else {
                    g_app_pending_multiplayer_event_code = 101;
                    g_app_host_restart_notification_age = 1;
                }
                handled = 1;
            } else if (g_ui_confirmation_prompt_mode == 2) {
                g_game_mode7_output_flag = 1;
                if (g_race_network_mode == 3) {
                    g_app_pending_multiplayer_event_code = 101;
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
                    g_app_pending_multiplayer_event_code = 102;
                    g_app_pending_multiplayer_participant_index = 0;
                } else {
                    g_race_end_request = 1;
                }
            }
        }

        /* Bloc 18: key FT_KEY_N cancels/backtracks from modal state. */
        if (ft_platform_get_keyboard_key_state(FT_KEY_N) == 1 && g_race_last_key_code != FT_KEY_N) {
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
         g_app_active_race_participant_index * (int32_t)sizeof(FtSimCar)))

/**
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 2) : action de conduite du participant actif tenue.
 *        Sa touche du clavier compte quand son joueur conduit au clavier (touches du participant, comme
 *        en 1997, inversées en miroir), et la manette de son joueur, quel que soit son appareil.
 * @param key Action (FtRaceKey).
 * @return 1 si tenue, 0 sinon (comme ft_platform_get_keyboard_key_state).
 */
static uint32_t race_key_state(int key)
{
    int player = ft_local_player_of_car(g_app_active_race_participant_index);
    int action = key;

    if ((player < 0 || ft_local_player_reads_keyboard(player)) &&
        ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[key]) == 1) {
        return 1;
    }
    if (player < 0) {
        return 0;
    }
    /* Miroir : la manette tourne comme le clavier, gauche et droite échangées. */
    if (g_sim_opponent_configuration_index >= 3 && (key == FT_RACE_KEY_LEFT || key == FT_RACE_KEY_RIGHT)) {
        action = key == FT_RACE_KEY_LEFT ? FT_RACE_KEY_RIGHT : FT_RACE_KEY_LEFT;
    }
    return ft_local_player_gamepad_action_value(player, (FtPlayerAction)action) > 0.5f ? 1u : 0u;
}

/** Recomp (issue 11) : zone morte des sticks et gâchettes de la manette, qui ne reviennent jamais
 *  tout à fait à zéro ; la course progressive commence après. */
#define FT_RACE_PAD_DEADZONE 0.15f

/**
 * @brief Recomp (issue 11) : part d'une action de conduite du participant actif, de 0 à 100 : 100 pour
 *        sa touche du clavier (comme race_key_state), la course du stick ou de la gâchette de sa
 *        manette sinon, après la zone morte (un bouton donne 100).
 * @param key Action (FtRaceKey).
 * @return De 0 à 100.
 */
static int32_t race_key_amount(int key)
{
    int player = ft_local_player_of_car(g_app_active_race_participant_index);
    int action = key;
    float value;

    if ((player < 0 || ft_local_player_reads_keyboard(player)) &&
        ft_platform_get_keyboard_key_state(FT_ACTIVE_PARTICIPANT21BC0->key_bindings[key]) == 1) {
        return 100;
    }
    if (player < 0) {
        return 0;
    }
    if (g_sim_opponent_configuration_index >= 3 && (key == FT_RACE_KEY_LEFT || key == FT_RACE_KEY_RIGHT)) {
        action = key == FT_RACE_KEY_LEFT ? FT_RACE_KEY_RIGHT : FT_RACE_KEY_LEFT;
    }
    value = ft_local_player_gamepad_action_value(player, (FtPlayerAction)action);
    if (value <= FT_RACE_PAD_DEADZONE) {
        return 0;
    }
    if (value >= 1.0f) {
        return 100;
    }
    return (int32_t)((value - FT_RACE_PAD_DEADZONE) / (1.0f - FT_RACE_PAD_DEADZONE) * 100.0f + 0.5f);
}

/**
 * @brief Recomp (issue 11) : braquage du clavier ou de la manette, d'une part de direction : 100 pour
 *        une touche ou un stick à fond ; un stick à moitié braque doucement, selon la courbe du
 *        joystick de 1997 (ft_sim_update_active_car_input_and_audio), précise autour du centre.
 * @param amount Part de 0 à 100 (race_key_amount).
 * @return Braquage de 0 à 100.
 */
static int32_t race_steering_of_amount(int32_t amount)
{
    if (amount >= 100) {
        return 100;
    }
    return (int32_t)(100.0 - ft_cos((double)amount * 0.01 * 1.5707963267949) * 100.0);
}

/**
 * @brief Recomp : jeton d'une touche de rapport, pour ne compter qu'un appui : son code de touche, ou
 *        celui de l'action pour un joueur sans touche (manette seule).
 * @param key Action (FT_RACE_KEY_GEAR_UP ou FT_RACE_KEY_GEAR_DOWN).
 * @return Jeton non nul.
 */
static int32_t race_key_token(int key)
{
    int32_t code = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[key];

    return code != 0 ? code : 0x100 + key;
}

/* Origine : 0x00421BC0 ProcessActiveCarKeyboardControls. */
/** Lit les touches de conduite de la voiture du joueur. */
void ft_app_process_active_car_keyboard_controls(void)
{
    FtSimCar *car;
    int32_t *centering_value;
    int32_t right_value;
    int32_t left_value;
    int32_t heading_index;
    double field_as_double;
    int32_t steer_left;
    int32_t steer_right;

    /* Les bases et l index sont recharges apres appels et ecritures. */
    right_value = 0;
    left_value = 0;

    if (FT_ACTIVE_PARTICIPANT21BC0->input_device == 0) {
        /* Recomp (issue 11) : accélérateur, frein et direction progressifs à la manette (gâchettes,
         * stick) ; une touche ou un bouton donne 100, comme en 1997. */
        left_value = race_key_amount(FT_RACE_KEY_ACCELERATE);
        right_value = race_key_amount(FT_RACE_KEY_BRAKE);
        steer_left = race_key_amount(FT_RACE_KEY_LEFT);
        steer_right = race_key_amount(FT_RACE_KEY_RIGHT);

        if (steer_left > 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_steering_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_LEFT];
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->track_segment;
            if (heading_index >= 0) {
                car->keyboard_steering_target_rad = g_race_track_segments[heading_index].forward_heading_rad - 1.5707963267949;
            } else {
                car->keyboard_steering_target_rad = g_race_track_segments[abs(heading_index)].reverse_heading_rad - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->keyboard_steering_hold = 50;
            FT_ACTIVE_CAR21BC0->keyboard_steering = -race_steering_of_amount(steer_left);
        }

        if (steer_right > 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_steering_key = FT_ACTIVE_PARTICIPANT21BC0->key_bindings[FT_RACE_KEY_RIGHT];
            car = FT_ACTIVE_CAR21BC0;
            heading_index = car->track_segment;
            if (heading_index >= 0) {
                car->keyboard_steering_target_rad = g_race_track_segments[heading_index].forward_heading_rad - 1.5707963267949;
            } else {
                car->keyboard_steering_target_rad = g_race_track_segments[abs(heading_index)].reverse_heading_rad - 1.5707963267949;
            }
            FT_ACTIVE_CAR21BC0->keyboard_steering_hold = -50;
            FT_ACTIVE_CAR21BC0->keyboard_steering = race_steering_of_amount(steer_right);
        }

        if (steer_left == 0 && steer_right == 0) {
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

        if (race_key_state(FT_RACE_KEY_TURBO) == 1 &&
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
                race_key_state(FT_RACE_KEY_REAR_VIEW) == 1) {
            FT_ACTIVE_CAR21BC0->is_second_button_held = 1;
        } else if (FT_ACTIVE_CAR21BC0->is_second_button_held == 1 &&
                race_key_state(FT_RACE_KEY_REAR_VIEW) == 0) {
            FT_ACTIVE_CAR21BC0->is_second_button_held = 0;
        }

        ft_sim_update_active_car_simulation(left_value, right_value,
                                       FT_ACTIVE_CAR21BC0->keyboard_steering, FT_ACTIVE_CAR21BC0->turbo_request);
    }

    if (race_key_state(FT_RACE_KEY_GEAR_UP) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_gear_key != race_key_token(FT_RACE_KEY_GEAR_UP) && FT_ACTIVE_PARTICIPANT21BC0->gearbox == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = race_key_token(FT_RACE_KEY_GEAR_UP);
            if (FT_ACTIVE_CAR21BC0->gear < 2) {
                FT_ACTIVE_CAR21BC0->gear++;
            }
        }
    }

    if (race_key_state(FT_RACE_KEY_GEAR_DOWN) == 1) {
        if (FT_ACTIVE_PARTICIPANT21BC0->last_gear_key != race_key_token(FT_RACE_KEY_GEAR_DOWN) && FT_ACTIVE_PARTICIPANT21BC0->gearbox == 0) {
            FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = race_key_token(FT_RACE_KEY_GEAR_DOWN);
            if (FT_ACTIVE_CAR21BC0->gear > 0) {
                FT_ACTIVE_CAR21BC0->gear--;
            }
        }
    }

    if (race_key_state(FT_RACE_KEY_GEAR_DOWN) == 0 &&
            race_key_state(FT_RACE_KEY_GEAR_UP) == 0) {
        FT_ACTIVE_PARTICIPANT21BC0->last_gear_key = 0;
    }

    if (FT_ACTIVE_PARTICIPANT21BC0->gearbox == 1 && FT_ACTIVE_CAR21BC0->gear != 0) {
        ft_sim_update_car_direction_state(g_app_active_race_participant_index);
    }

    FT_ACTIVE_CAR21BC0->previous_turbo_request = FT_ACTIVE_CAR21BC0->turbo_request;
}
#undef FT_ACTIVE_PARTICIPANT21BC0
#undef FT_ACTIVE_CAR21BC0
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
/** Enregistre le fantôme du meilleur tour dans son fichier GHOSTS\*.GST. */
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
            (*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + offsetof(FtSimCar, race_time_s)))) {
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
                arena, 302412);
            /* Fichier écrit champ par champ (game/race/ghost_file.c). */
            ghost_header.car_index = (int16_t)*(int32_t *)(uintptr_t)FT_PARTICIPANT_BASE_FOR_GHOST;
            ghost_header.track_index = (int16_t)FT_SELECTED_TRACK_FOR_GHOST;
            ghost_header.time_cs =
                (int16_t)((double)(*(double *)(void *)((unsigned char *)FT_PRIMARY_CAR_STATE + offsetof(FtSimCar, race_time_s))) *
                    100.0);
            snprintf(ghost_header.driver_name, sizeof(ghost_header.driver_name), "%s",
                (char *)(uintptr_t)(((uint8_t *)FT_PARTICIPANT_BASE_FOR_GHOST) + 60));
            ft_ghost_file_encode(&ghost_header, (const int16_t *)(const void *)FT_SAVE_FRAME_BYTES, recording);

            sprintf(file_name, "GHOSTS\\%s.GST", g_track_level_name);
            if (ft_file_write_exact_file_contents(file_name, recording, 302412) == 0) {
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
                participant = (unsigned char *)FT_PRIMARY_CAR_STATE + offsetof(FtSimCar, finish_position);
                score_cursor = FT_TRACK_SCORE_BASE;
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
                recording = (unsigned char *)FT_PRIMARY_CAR_STATE + offsetof(FtSimCar, finish_position);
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
/** Met à jour les réglages et meilleurs temps et les écrit dans fun_win.btz. */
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


#include "game/application/race_session.h"
