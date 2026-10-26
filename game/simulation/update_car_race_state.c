/*
 * ft_sim_update_car_race_state, ft_sim_rebuild_car_mesh: one original source file (0x00424570, 0x004269A0).
 * Boundary with the previous file (emit_car_impact_sound_and_particles): 50.0 at
 * 0x00479C48 and 0x00479C38; 30.0 at 0x00479C58 and 0x00479C08; 0.5 at 0x00479C78 and
 * 0x00479C00.
 * Boundary with the next file (change_car_mesh_for_state): 50.0 at 0x00479C48 and
 * 0x00479D80; 20.0 at 0x00479C70 and 0x00479D88; 0.5 at 0x00479C78 and 0x00479DF0.
 * No duplicated constant between ft_sim_update_car_race_state and ft_sim_rebuild_car_mesh: kept together.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/car_collision_spatial_kernel.h"
#include "game/simulation/update_car_race_state.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/simulation/update_car_track_collision_state.h"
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

/* Parenthesized products keep two separate multiplications (57.29... then
 * 10.0): MSVC 4.2 would otherwise fold x * a * b into one constant. */

/* Origine : 0x00424570 UpdateCarRaceState. */
/*
 * Met a jour l'etat de course d'une voiture et lance une longue chaine de
 * classification contact/collision/effets.
 *
 * Parameters:
 *   car_index: index de voiture, utilise pour le stride 0x484C.
 * Returns: nothing.
 */
void ft_sim_update_car_race_state(int32_t car_index)
{
    /* random * c + c: computed in two steps, otherwise MSVC factors the
     * shared named constant into (random + 1.0) * c. */
    double spread;
    int32_t flag_10;
    int32_t contact_flag_1c;
    int32_t candidate_index;
    int32_t temp_integer_48;
    int32_t car_offset;
    int32_t surface_flag_28;
    int32_t local_2c;
    int candidate_counter_30;
    int32_t result_id_10;
    int32_t lookup_enabled_68;
    int32_t car_offset_ac;
    int32_t car_offset_b8;
    int32_t second_sample_offset;
    int32_t *second_result_cursor;
    int32_t car_offset_work;
    int32_t slot_reset_value;
    double world_x_bc;
    double world_y_9c;
    double delta_z_10;
    double delta_x_48;
    FtSimCar *car;
    FtSimTrackContact *track_result;
    FtSimTrackContact *spatial_result;
    FtSimTrackContact *second_spatial_result;
    FtSimTrackContact *selected_result;
    FtSimTrackObjectEntry *candidate_cursor;
    int32_t candidate_count;
    int32_t *animated_count_table;
    int32_t *animated_transform_table;
    int32_t animated_type;
    double angle_cos;
    double angle_sin;
    double temp_a;
    double temp_c;
    const char *format_text;
    int32_t display_target;
    double vector_threshold_10;
    int32_t accepted_vector_count;
    double *projection_slot;
    double projection_value;
    double vertical_delta;
    /* MSVC 4.2 choisit ici la pile FPU selon les noms des cinq sommes.
     * Conserver ces noms : la reduction utilise ST(4), ST(2), ST(3), ST(5). */
    double projection_sum_e; /* somme des projections 0 et 3 */
    double projection_sum_a; /* somme des projections 1 et 2 */
    double projection_sum_c; /* somme des projections 0 et 1 */
    double projection_sum_d; /* somme des projections 2 et 3 */
    int32_t result_word_08;
    int32_t result_word_10;
    int32_t result_word_14;
    int32_t copy_index;
    int32_t result_word_18;
    int32_t scan_index;
    int32_t nearby_car_found;
    int32_t table_index;
    int32_t lane_index;
    int32_t copy_step;
    int32_t table_count;
    int32_t *source_words;
    /* Les curseurs des records restent distincts de ceux du maillage.
     * Leur fusion change les durees de vie et l allocation MSVC 4.2. */
    int32_t *saved_record_cursor;
    int32_t remaining_record_words;
    int32_t *missing_record_cursor;
    int32_t *destination_words;
    int32_t *previous_record_cursor;
    int *contact_record_cursor;
    int32_t loop_flag_34;
    int32_t contact_code;
    int post_loop_changed;
    int32_t signed_abs_value;
    int32_t car_offset_a4;
    double projection_sum_b; /* somme negative des hauteurs retenues */
    double angle_108;
    double transition_value_c4;
    double motion_ratio;
    double *motion_vertical_slot;
    double projection_divisor;
    /* Les pentes sont scalaires : ne pas prolonger la vie du tableau des contacts. */
    double normal_y_1;
    double normal_y_2;
    double slope_ratio;
    int32_t participant_offset;
    int32_t motion_offset;
    int32_t participant_index;
    int32_t motion_stride_index;
    int setup_index;
    FtSimRaceParticipant *participant;
    FtSimCarBody *motion;
    FtSimCar *scan_car;
    int32_t effect_count;
    char message_text[100];

    /* Les tableaux de contact cessent de vivre avant les angles et effets.
     * Le tampon de message garde sa portee de fonction : MSVC le place apres
     * les quatre records, comme dans l original (+0x1c4 contre +0xc4). */
    {
        int32_t result_copy_c4[64];
        double vector_values[4]; /* Four contiguous doubles in original ASM. */
        double adjusted_vector[4];
        /* Bloc 01: prologue logique. Ne zeroer ici que les locaux zeroes par l'ASM. */
        local_2c = 0;
        contact_flag_1c = 0;
        projection_sum_b = 0.0;
        surface_flag_28 = 0;
        projection_sum_a = 0.0;
        projection_sum_e = 0.0;
        projection_sum_c = 0.0;
        projection_sum_d = 0.0;

        /* Bloc 01: calcul du stride voiture, en gardant les etapes ASM. */
        car_offset = car_index * sizeof(FtSimCar);

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_wheel_surface_codes[0] =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[0];
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_wheel_surface_codes[1] =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[1];
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_wheel_surface_codes[2] =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[2];
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_wheel_surface_codes[3] =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[3];

        slot_reset_value = -1;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[0] = slot_reset_value;
        car_offset_ac = car_offset;
        car_offset_b8 = car_offset;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[1] = slot_reset_value;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[2] = slot_reset_value;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[3] = slot_reset_value;

        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        projection_slot = &vector_values[0];
        contact_record_cursor = result_copy_c4;

    projection_loop_start:
        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        /* Le point de roue relit la base voiture (0x00563DC0) par son alias
         * existant : l original recharge la base au lieu de la partager
         * avec car (0x004246BA). */
        scan_car = (FtSimCar *)(void *)
            ((unsigned char *)(void *)(*(FtSimCar * *)&g_car_state_base) + car_offset_b8);

        /* Bloc 02: premiere construction FPU et appel 0x00412F00. */
        angle_cos = cos(car->heading_rad);
        angle_sin = sin(car->heading_rad);
        temp_a = scan_car->body_corner_x[0] * angle_cos -
            scan_car->body_corner_z[0] * angle_sin;

        world_x_bc = temp_a *
            car->probe_spread +
            car->position_x;
        temp_c = car->position_y;
        world_y_9c = (scan_car->body_corner_z[0] * angle_cos +
            scan_car->body_corner_x[0] * angle_sin) *
            car->probe_spread +
            car->position_z;

        spatial_result = ft_sim_probe_track_contact(
            (int32_t)world_x_bc,
            (int32_t)(temp_c + 50.0),
            (int32_t)world_y_9c);
        selected_result = spatial_result;

        /* Bloc 03: seul le premier passage parcourt les candidats optionnels. */
        if (projection_slot != &vector_values[0]) {
            goto after_candidate_scan;
        }
        lookup_enabled_68 = 0;

        if (g_race_is_lightning_flash == 1) {
            track_result = (FtSimTrackContact *)ft_sim_update_car_track_collision_state(
                (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x,
                (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y,
                (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z,
                -1,
                50);
            if (track_result->surface_code == 301) {
                surface_flag_28 = 1;
            }
        }

        candidate_counter_30 = 0;
        candidate_count = g_race_track_effect_emitter_count;
        if (candidate_count <= 0) {
            goto after_candidate_scan;
        }

        candidate_cursor = (FtSimTrackObjectEntry *)(void *)
            g_race_track_effect_emitters;

        /* Bloc 04: boucle des candidats. */
        do {
            candidate_index = candidate_cursor->object_index;
            animated_transform_table = (int32_t *)(void *)g_sim_level_object_transforms;

            /* Lecture etroite volatile : l original charge X (puis Y) dans un
             * registre et le convertit via +0x48 ; Z reste un FILD direct. */
            temp_integer_48 = animated_transform_table[candidate_index * 8 + 1];
            delta_x_48 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x -
                (double)temp_integer_48;
            if (delta_x_48 < 200.0) {
                delta_z_10 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z -
                    (double)animated_transform_table[candidate_index * 8 + 3];
                if (delta_z_10 < 200.0) {
                    if (g_app_selected_track_index != 5) {
                        goto fallback_renderer_lookup;
                    }

                    animated_count_table =
                        (int32_t *)(void *)g_sim_level_placements;
                    animated_type = animated_count_table[candidate_index * 5 + 2];
                    if (300 != animated_type) {
                        goto fallback_renderer_lookup;
                    }

                    if (fabs(delta_x_48) < 30.0) {
                        temp_integer_48 = animated_transform_table[candidate_index * 8 + 2];
                        delta_x_48 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y -
                            (double)temp_integer_48;
                        if (fabs(delta_x_48) < 30.0) {
                            if (fabs(delta_z_10) < 30.0) {
                                contact_flag_1c = 1;
                            }
                        }
                    }
                }
            }

            candidate_cursor++;
            candidate_counter_30++;
        } while (candidate_counter_30 <
                 g_race_track_effect_emitter_count);

        goto after_candidate_scan;

        /* Bloc 04 fallback: chemin ft_sim_find_track_surface_near_car. */
    fallback_renderer_lookup:
        track_result = (FtSimTrackContact *)ft_sim_find_track_surface_near_car(
            (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x,
            (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y,
            (int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z,
            car_index);
        if (track_result->surface_code >= 300) {
            lookup_enabled_68 = 1;
            selected_result = track_result;
        }

    after_candidate_scan:
        /* Bloc 05: classification du resultat spatial. */
        if (lookup_enabled_68 == 1) {
            selected_result = track_result;
            result_id_10 = selected_result->surface_code;

            if (result_id_10 == 300) {
                contact_flag_1c = 1;
            }
            if (result_id_10 == 301) {
                surface_flag_28 = 1;
            }
            if (result_id_10 == 305) {
                scan_index = g_race_track_effect_emitter_count;
                if (scan_index > 0) {
                    candidate_cursor = (FtSimTrackObjectEntry *)(void *)
                        g_race_track_effect_emitters;
                    do {
                        candidate_index = candidate_cursor->object_index;
                        animated_transform_table =
                            (int32_t *)(void *)g_sim_level_object_transforms;

                        temp_integer_48 =
                            animated_transform_table[candidate_index * 8 + 1];
                        delta_x_48 = (double)temp_integer_48 -
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x;
                        if (fabs(delta_x_48) < 80.0) {
                            temp_integer_48 =
                                animated_transform_table[candidate_index * 8 + 3];
                            delta_z_10 = (double)temp_integer_48 -
                                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z;
                            if (fabs(delta_z_10) < 80.0) {
                                if (candidate_cursor->trigger_state > 0) {
                                    surface_flag_28 = 1;
                                }
                            }
                        }

                        scan_index--;
                        candidate_cursor++;
                    } while (scan_index != 0);
                }
            }
            if (result_id_10 == 302) {
                surface_flag_28 = 2;
            }
            if (result_id_10 == 303) {
                surface_flag_28 = 3;
            }
            if (result_id_10 == 304) {
                contact_flag_1c = 3;
            }
        }

        /* Bloc 06: premier bloc miroir, gardes et mise a jour temps. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter != 3) {
            goto after_second_mirrored_message;
        }
        if (spatial_result->track_segment != 0) {
            goto after_second_mirrored_message;
        }
        signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->sampled_track_segment;
        signed_abs_value = abs(signed_abs_value);
        if (signed_abs_value - g_sim_track_segment_count != -1) {
            goto after_second_mirrored_message;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_qualified != 0) {
            goto after_second_mirrored_message;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->laps_completed++;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->laps_completed >= 3) {
            if (g_race_game_mode != 3) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->has_finished = 1;
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->finish_position =
                    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->race_position;
                g_race_result_row_count++;
                if (car_index == 0 ||
                        (car_index == 1 && g_race_is_two_players == 1)) {
                    g_dynamic_world_object_distance_gate_value = 0.0;
                    g_sim_trackside_camera_index = 3;
                    g_app_observed_car_switch_delay = 100;
                    ((int32_t *)(int32_t *)&g_race_finish_banner_timers[0])[car_index] = 0;
                }
            }
        }

        /* Le tour terminé devient le dernier tour (lap_times_s[0]), puis le tour n. */
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_times_s[0] =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_time_s;
        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        if (car->laps_completed < 4) {
            double *history_entry;
            /* 0x00424B2E : l adresse de l entree relit la base voiture
             * (alias existant) au lieu de reprendre car. */
            history_entry = &((FtSimCar *)(void *)
                ((unsigned char *)(void *)(*(FtSimCar * *)&g_car_state_base) + car_offset))->
                lap_times_s[car->laps_completed];
            *history_entry = car->lap_time_s;
        }
        /* Instantane du temps de course : une copie double (haut puis bas)
         * sur une seule base voiture, comme 0x00424B55. */
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_start_race_time_s =
            g_race_elapsed_seconds;
        /* Bloc 07: nouveau record et message du premier bloc miroir. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_times_s[0] <
                g_sim_current_lap_record_time) {
            g_sim_current_lap_record_time =
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_times_s[0];
            if (g_settings_race.language == 0) {
                format_text = "LAP RECORD";
                sprintf(message_text, format_text);
            } else if (g_settings_race.language == 1) {
                format_text = "RUNDENREKORD";
                sprintf(message_text, format_text);
            } else if (g_settings_race.language == 2) {
                format_text = "RECORD SUL GIRO";
                sprintf(message_text, format_text);
            } else if (g_settings_race.language == 3) {
                format_text = "RECORD DE VUELTA";
                sprintf(message_text, format_text);
            } else if (g_settings_race.language == 4) {
                format_text = "VARV REKORD";
                sprintf(message_text, format_text);
            } else if (g_settings_race.language == 5) {
                format_text = "RECORD DU TOUR";
                sprintf(message_text, format_text);
            }
            if (car_index == 0 && g_race_is_two_players == 0) {
                display_target = -1;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            } else if (car_index == 0 && g_race_is_two_players == 1) {
                display_target = 0;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            } else if (car_index == 1 && g_race_is_two_players == 1) {
                display_target = 1;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            }
        }

        /* Bloc 08: deuxieme bloc miroir, non factorise. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->laps_completed != 3) {
            goto after_second_mirrored_message;
        }
        if (g_race_game_mode == 3) {
            goto after_second_mirrored_message;
        }
        if (!(FT_CAR_STATE_MOTION_TRACK_COMPARISON_VALUE(g_app_selected_track_index) >
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->race_time_s)) {
            goto after_second_mirrored_message;
        }

        if (g_settings_race.language == 0) {
            format_text = "TRACK RECORD";
            sprintf(message_text, format_text);
        } else if (g_settings_race.language == 1) {
            format_text = "STRECKENREKORD";
            sprintf(message_text, format_text);
        } else if (g_settings_race.language == 2) {
            format_text = "RECORD DELLA PISTA";
            sprintf(message_text, format_text);
        } else if (g_settings_race.language == 3) {
            format_text = "RECORD DE PISTA";
            sprintf(message_text, format_text);
        } else if (g_settings_race.language == 4) {
            format_text = "BAN REKORD";
            sprintf(message_text, format_text);
        } else if (g_settings_race.language == 5) {
            format_text = "RECORD DU CIRCUIT";
            sprintf(message_text, format_text);
        }

        if (car_index == 0 && g_race_is_two_players == 0) {
            display_target = -1;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        } else if (car_index == 0 && g_race_is_two_players == 1) {
            display_target = 0;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        } else if (car_index == 1 && g_race_is_two_players == 1) {
            display_target = 1;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        }

    after_second_mirrored_message:
        /* Bloc 09: projection et copie du record spatial courant. */
        {
            if (spatial_result->track_segment != 10000) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->sampled_track_segment = spatial_result->track_segment;
            }

            /* Lectures etroites volatile : l original convertit ces deux mots
             * depuis leur registre (MOV puis FILD du temporaire), sans refaire
             * FILD sur le champ du record. */
            result_word_18 = spatial_result->vertices[0][2];
            result_word_10 = spatial_result->vertices[0][0];
            result_word_14 = spatial_result->vertices[0][1];
            result_word_08 = spatial_result->normal[1];

            normal_y_1 = (double)result_word_08;
            /* fsubrp keeps the edge difference before the world displacement. */
            projection_value = ((double)(spatial_result->vertices[1][2] - result_word_18) -
                (world_y_9c - (double)result_word_18)) *
                (double)spatial_result->normal[2];
            projection_value = projection_value +
                (((double)(spatial_result->vertices[1][0] - result_word_10) -
                  (world_x_bc - (double)result_word_10)) *
                 (double)spatial_result->normal[0]);
            projection_value = projection_value +
                (double)(spatial_result->vertices[1][1] - result_word_14) * normal_y_1;
            if (result_word_08 != 0) {
                projection_value = projection_value / normal_y_1;
            }

            *projection_slot = (double)result_word_14 + projection_value;
            if (fabs(*projection_slot + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height) >
                    5.0) {
                if (g_app_selected_track_index == 6 &&
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment > 193 &&
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment < 201) {
                    *projection_slot = -FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
                }
            }

            if (projection_slot > &vector_values[1]) {
                projection_sum_d = projection_sum_d + *projection_slot;
            } else {
                projection_sum_c = projection_sum_c + *projection_slot;
            }
            if (projection_slot != &vector_values[0] &&
                    projection_slot != &vector_values[3]) {
                projection_sum_a = projection_sum_a + *projection_slot;
            } else {
                projection_sum_e = projection_sum_e + *projection_slot;
            }

            /* L'original copie les 64 octets par rep movsd, mot +0x3C compris. */
            memcpy(contact_record_cursor, spatial_result, 64);
            projection_value = 20.0 - *projection_slot;

            /* Bloc 10: echelle principale des codes contact, gardee en ordre ASM. */
            contact_code = contact_record_cursor[0];
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset_ac)->wheel_surface_codes[0] = contact_code;
            loop_flag_34 = 0;
            if (!(projection_value > FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y)) {
                loop_flag_34 = 1;
            }
            /* 0x00424F47 : base voiture rechargee apres le test de hauteur. */
            ((FtSimCar *)(void *)
                ((unsigned char *)(void *)(*(FtSimCar * *)&g_car_state_base) + car_offset_ac))->probe_surface_codes[0] = contact_code;

            if (contact_code >= 80) {
                if (contact_code == 80) {
                    goto apply_contact_response;
                }
                if (contact_code == 81) {
                    if (loop_flag_34 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 90) {
                    goto apply_contact_response;
                }
                if (contact_code == 91) {
                    goto apply_contact_response;
                }
                if (contact_code == 92) {
                    if (loop_flag_34 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 93) {
                    if (loop_flag_34 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 110) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 111) {
                    if (loop_flag_34 == 0) {
                        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                            goto apply_contact_response;
                        }
                    }
                }
                if (contact_code == 120) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 121) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 130) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 131) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 140) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 141) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level != 0) {
                        goto after_contact_response_selection;
                    }
                } else {
                    goto after_contact_response_selection;
                }

    apply_contact_response:
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->has_wall_contact = 1;
                if (contact_code == 81) {
                    goto after_contact_loop_delta;
                }
                if (contact_code == 92) {
                    goto after_contact_loop_delta;
                }
                /* Cette polarite conserve JE vers la fin du contact. */
                if (contact_code != 111) {
                    goto after_contact_response_selection;
                } else {
                    goto after_contact_loop_delta;
                }

            } else {

                if (contact_code >= 10) {
                    if (contact_code < 20) {
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level = 1;
                        goto after_contact_response_selection;
                    }
                }
                if (contact_code >= 0) {
                    if (contact_code < 10) {
                        if (loop_flag_34 == 0) {
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level = 0;
                        }
                    }
                }
                goto after_contact_response_selection;
            }

    after_contact_response_selection:
            projection_sum_b = projection_sum_b - *projection_slot;
            local_2c++;

    after_contact_loop_delta:
            ;
        }

        contact_record_cursor += 16;
        car_offset_ac = car_offset_ac + (4);
        projection_slot++;
        car_offset_b8 = car_offset_b8 + 8;
        if (projection_slot < vector_values + 4) {
            goto projection_loop_start;
        }

        /* Bloc 11 : portes après la boucle, mise à jour de track_segment et track_segment_kind. */
        flag_10 = 0;
        /* 0x00425127 : compare le mot 14 (segment de piste) des deux premiers contacts copiés. */
        if (result_copy_c4[14] == result_copy_c4[30]) {
            flag_10 = 1;
        }

        post_loop_changed = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne == 1) {
            goto use_current_car_state_after_loop;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->landing_frames != 0) {
            goto use_current_car_state_after_loop;
        }
        if (spatial_result->surface_code == -1) {
            goto use_current_car_state_after_loop;
        }
        if (flag_10 == 0) {
            goto use_current_car_state_after_loop;
        }
        if (result_copy_c4[0] >= 100) {
            goto use_current_car_state_after_loop;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_just_recovered != 1) {
            goto apply_saved_car_state_after_loop;
        }

    use_current_car_state_after_loop:
        result_copy_c4[14] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment;
        result_copy_c4[15] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment_kind;

    apply_saved_car_state_after_loop:
        if (result_copy_c4[14] != 10000) {
            if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment != result_copy_c4[14]) {
                post_loop_changed = 1;
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_track_segment = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment;
            }
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment = result_copy_c4[14];
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment_kind = result_copy_c4[15];
        }

        if (post_loop_changed == 1) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->frames_on_segment = 0;
        } else {
            if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->frames_on_segment < 29) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->frames_on_segment++;
            }
        }

        /* Bloc 11 suite : progression de lap_quarter par quarts de tour. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter == 0) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= g_sim_track_segment_count / 4 &&
                    signed_abs_value < (g_sim_track_segment_count / 4) * 2) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter = 1;
            }
        } else if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter == 1) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= (g_sim_track_segment_count / 4) * 2 &&
                    signed_abs_value < (g_sim_track_segment_count / 4) * 3) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter = 2;
            }
        } else if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter == 2) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= (g_sim_track_segment_count / 4) * 3 &&
                    signed_abs_value < (g_sim_track_segment_count / 4) * 4) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->lap_quarter = 3;
            }
        }

        if (result_copy_c4[0] < 0 && result_copy_c4[16] < 0 &&
                result_copy_c4[32] < 0 && result_copy_c4[48] < 0) {
            contact_flag_1c = 1;
        }
        if (result_copy_c4[0] > 40 && result_copy_c4[16] > 40 &&
                result_copy_c4[32] > 40 && result_copy_c4[48] > 40 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne == 0) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->stuck_frames++;
                if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->stuck_frames > 5) {
                    contact_flag_1c = 1;
                }
        } else {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->stuck_frames = 0;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes = 0;

        /* Bloc 12: porte vers la deuxieme phase. */
        if (result_copy_c4[0] > 19) {
            goto enter_second_motion_phase;
        }
        if (result_copy_c4[16] > 19) {
            goto enter_second_motion_phase;
        }
        if (result_copy_c4[32] > 19) {
            goto enter_second_motion_phase;
        }
        if (result_copy_c4[48] <= 19) {
            goto after_second_motion_phase;
        }

    enter_second_motion_phase:
        projection_sum_b = 0.0;
        projection_sum_c = 0.0;
        projection_sum_d = 0.0;
        projection_sum_e = 0.0;
        projection_sum_a = 0.0;

        car_offset_a4 = car_offset;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes = 1;
        projection_slot = &vector_values[0];
        local_2c = 4;

        participant_offset = 0;

        /* Bloc 13: deuxieme boucle de projection et appel spatial. */
        second_sample_offset = car_offset;
        second_result_cursor = result_copy_c4;
        projection_slot = &vector_values[0];

    second_projection_loop_start:
        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        /* Meme rechargement de la base qu en 0x00425443. */
        scan_car = (FtSimCar *)(void *)
            ((unsigned char *)(void *)(*(FtSimCar * *)&g_car_state_base) + second_sample_offset);

        angle_cos = cos(car->heading_rad);
        angle_sin = sin(car->heading_rad);
        temp_a = scan_car->body_corner_x[0] * angle_cos -
            scan_car->body_corner_z[0] * angle_sin;

        world_x_bc = temp_a *
            car->probe_spread * 0.5 +
            car->position_x;
        temp_c = car->position_y;
        world_y_9c = (scan_car->body_corner_z[0] * angle_cos +
            scan_car->body_corner_x[0] * angle_sin) *
            car->probe_spread * 0.5 +
            car->position_z;

        second_spatial_result = ft_sim_probe_track_contact(
            (int32_t)world_x_bc,
            (int32_t)(temp_c + 50.0),
            (int32_t)world_y_9c);
        selected_result = second_spatial_result;

        /* Meme forme que la premiere projection : trois mots convertis
         * depuis leur registre ; le test du diviseur relit normal[1]. */
        result_word_10 = second_spatial_result->vertices[0][0];
        result_word_14 = second_spatial_result->vertices[0][1];
        result_word_08 = second_spatial_result->normal[1];
        result_word_18 = second_spatial_result->vertices[0][2];

        normal_y_2 = (double)result_word_08;
        projection_value = ((double)(second_spatial_result->vertices[1][2] - result_word_18) -
            (world_y_9c - (double)result_word_18)) *
            (double)second_spatial_result->normal[2];
        projection_value = projection_value +
            (((double)(second_spatial_result->vertices[1][0] - result_word_10) -
              (world_x_bc - (double)result_word_10)) *
             (double)second_spatial_result->normal[0]);
        projection_value = projection_value +
            (double)(second_spatial_result->vertices[1][1] - result_word_14) * normal_y_2;
        if (second_spatial_result->normal[1] != 0) {
            projection_value = projection_value / normal_y_2;
        }

        *projection_slot = (double)result_word_14 + projection_value;
        if (fabs(*projection_slot + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height) > 5.0) {
            if (g_app_selected_track_index == 6) {
                if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment > 0xC1) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->track_segment < 0xC9) {
                        *projection_slot = -FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
                    }
                }
            }
        }

        if (projection_slot > &vector_values[1]) {
            projection_sum_d = projection_sum_d + *projection_slot;
        } else {
            projection_sum_c = projection_sum_c + *projection_slot;
        }

        if (projection_slot != &vector_values[0] &&
                projection_slot != &vector_values[3]) {
            projection_sum_a = projection_sum_a + *projection_slot;
        } else {
            projection_sum_e = projection_sum_e + *projection_slot;
        }

        memcpy(second_result_cursor, selected_result, 64);

        contact_code = second_result_cursor[0];
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset_a4)->wheel_surface_codes[0] = contact_code;

        if (contact_code >= 10) {
            if (contact_code < 20) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level = 1;
            }
        } else {
            if (contact_code >= 0) {
                if (contact_code < 10) {
                    if (loop_flag_34 == 0) {
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_on_upper_level = 0;
                    }
                }
            }
        }

        projection_sum_b = projection_sum_b - *projection_slot;
        car_offset_a4 = car_offset_a4 + 4;
        second_result_cursor = second_result_cursor + 16;
        projection_slot++;
        second_sample_offset = second_sample_offset + 8;
        if (projection_slot < vector_values + 4) {
            goto second_projection_loop_start;
        }

    after_second_motion_phase:
        ;

        /* Bloc 14: recopie des records voiture manquants. */
        if (result_copy_c4[0] < 0) {
            if (result_copy_c4[16] < 0) {
                if (result_copy_c4[32] < 0) {
                    if (result_copy_c4[48] < 0) {
                        contact_flag_1c = 1;
                    }
                }
            }
        }

        missing_record_cursor = result_copy_c4;
        /* Les quatre contacts se parcourent comme 64 mots consécutifs. */
        previous_record_cursor = (int32_t *)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_contacts;
    bloc14_record_copy_loop:
        if (missing_record_cursor[0] < 0) {
            memcpy(missing_record_cursor, previous_record_cursor, 64);
        }
        previous_record_cursor = previous_record_cursor + 16;
        missing_record_cursor = missing_record_cursor + 16;
        if (missing_record_cursor < result_copy_c4 + 64) {
            goto bloc14_record_copy_loop;
        }

        accepted_vector_count = 0;
        adjusted_vector[0] = vector_values[0];
        adjusted_vector[1] = vector_values[1];
        adjusted_vector[2] = vector_values[2];
        adjusted_vector[3] = vector_values[3];
        vector_threshold_10 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->speed_kmh * 0.5 +
            100.0;

        signed_abs_value = (int32_t)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height - vector_values[0]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[0] >= 80) {
            adjusted_vector[0] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
            accepted_vector_count++;
        }

        signed_abs_value = (int32_t)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height - vector_values[1]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[16] >= 80) {
            adjusted_vector[1] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
            accepted_vector_count++;
        }

        signed_abs_value = (int32_t)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height - vector_values[2]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[32] >= 80) {
            adjusted_vector[2] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
            accepted_vector_count++;
        }

        signed_abs_value = (int32_t)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height - vector_values[3]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[48] >= 80) {
            adjusted_vector[3] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
            accepted_vector_count++;
        }

        nearby_car_found = accepted_vector_count;

        /* Bloc 15: scan intermediaire depuis 0x004258D4. */
        if (nearby_car_found > 0) {
            if (nearby_car_found < 4) {
                vector_values[0] = adjusted_vector[0];
                vector_values[1] = adjusted_vector[1];
                vector_values[2] = adjusted_vector[2];
                vector_values[3] = adjusted_vector[3];

                projection_sum_b = 0.0;

                projection_sum_d = 0.0;
                projection_sum_c = 0.0;
                projection_sum_e = 0.0;
                projection_sum_a = 0.0;

                projection_slot = &vector_values[0];
    bloc15_reduction_loop:
                projection_sum_b = projection_sum_b - *projection_slot;
                if (projection_slot > &vector_values[1]) {
                    projection_sum_d = projection_sum_d + *projection_slot;
                } else {
                    projection_sum_c = projection_sum_c + *projection_slot;
                }
                if (projection_slot != &vector_values[0] &&
                        projection_slot != &vector_values[3]) {
                    projection_sum_a = projection_sum_a + *projection_slot;
                } else {
                    projection_sum_e = projection_sum_e + *projection_slot;
                }
                projection_slot++;
                if (projection_slot < vector_values + 4) {
                    goto bloc15_reduction_loop;
                }
            }
        }

        /* Bloc 15: borne globale sur la valeur de moyenne courante. */
        projection_value = projection_sum_b * 0.25;
        if (projection_value > 1800.0 ||
                projection_value < -1800.0) {
            g_game_unread_cd_audio_word = 0;
        }

        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[0] >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[0] < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[1] >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[1] < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[2] >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[2] < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[3] >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[3] < 30) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->grip =
                (g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[3]] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[2]] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[0]] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->wheel_surface_codes[1]]) *
                0.25;

            /* Bloc 15 suite: chemin participant different de 1. */
            participant_offset = car_index + car_index * 8;
            participant_offset = car_index + participant_offset * 2;
            participant_offset = participant_offset * 4;
            participant = (FtSimRaceParticipant *)(void *)
                ((unsigned char *)(void *)((uint8_t *)g_race_participant_base) + participant_offset);
            participant_index = participant->vehicle_model;
            if (participant->driver_kind != 1) {
                motion_stride_index = car_index * 8;
                motion_stride_index = motion_stride_index - car_index;
                motion_stride_index = car_index + motion_stride_index * 4;
                motion_offset = motion_stride_index << 4;
                motion = (FtSimCarBody *)(void *)
                    ((unsigned char *)(void *)((uint8_t *)g_car_motion_base) + motion_offset);
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->grip_coefficient = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->grip *
                    (*(double *)(void *)(((uint8_t *)&g_sim_computer_car_power_by_model[0]) + ((FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->vehicle_model) * 8)));
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->friction_coefficient = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->grip *
                    (*(double *)(void *)(((uint8_t *)&g_sim_computer_car_power_by_model[0]) + ((FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->vehicle_model) * 8))) *
                    (*(double *)(void *)(((uint8_t *)&g_sim_computer_difficulty_power[0]) + ((g_sim_opponent_configuration_index) * 8)));
            } else {
                motion_stride_index = car_index * 8;
                motion_stride_index = motion_stride_index - car_index;
                motion_stride_index = car_index + motion_stride_index * 4;
                motion_offset = motion_stride_index << 4;
                motion = (FtSimCarBody *)(void *)
                    ((unsigned char *)(void *)((uint8_t *)g_car_motion_base) + motion_offset);
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->grip_coefficient = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->grip *
                    (*(double *)(void *)(((uint8_t *)&g_sim_player_car_power_factor) + ((0) * 8)));
                setup_index = g_sim_vehicle_setup_lookup_table[FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->vehicle_model];
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->friction_coefficient = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->grip *
                    g_sim_player_car_friction_table[setup_index + g_sim_opponent_configuration_index * 11] *
                    (*(double *)(void *)(((uint8_t *)&g_sim_player_car_power_factor) + ((0) * 8)));
            }
        }

        /* Bloc 16: increment before the +0x16c store starts at car +0x170. */
        /* Offset absolu dans la table : pas d addition du stride dans la boucle. */
        car_offset_work = car_offset;
        saved_record_cursor = result_copy_c4;
        copy_index = 4;
    bloc16_record_copy_outer:
        remaining_record_words = 16;
    bloc16_record_copy_inner:
        car_offset_work = car_offset_work + 4;
        ((int32_t *)(void *)((unsigned char *)(void *)((uint8_t *)g_car_state_base) + 0x16C + car_offset_work))[0] =
            saved_record_cursor[0];
        saved_record_cursor++;
        remaining_record_words--;
        if (remaining_record_words != 0) {
            goto bloc16_record_copy_inner;
        }
        copy_index--;
        if (copy_index != 0) {
            goto bloc16_record_copy_outer;
        }

        if (local_2c > 0) {
            projection_sum_b = projection_sum_b / (double)local_2c;
        } else {
            projection_sum_b = (double)result_copy_c4[5];
        }

    }

    /* Bloc 16 suite : transitions quand is_airborne vaut zéro. */
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne == 0) {
        projection_sum_c = projection_sum_c * 0.5;
        projection_sum_d = projection_sum_d * 0.5;
        projection_sum_a = projection_sum_a * 0.5;
        projection_sum_e = projection_sum_e * 0.5;

        /* 0x00425C41 : facteur commun conserve pour les deux pentes. */
        projection_divisor = (double)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes + 1);
        motion_ratio = fabs((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_corner_x[0] - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_corner_x[3]) *
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->probe_spread);
        motion_ratio = motion_ratio / projection_divisor;
        projection_value = projection_sum_d - projection_sum_c;
        slope_ratio = projection_value / motion_ratio;
        if (slope_ratio > 0.95) {
            slope_ratio = 0.95;
        }
        if (slope_ratio < -0.95) {
            slope_ratio = -0.95;
        }

        transition_value_c4 = asin(slope_ratio);
        if (transition_value_c4 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad > 0.1) {
            transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad + 0.1;
        }
        if (transition_value_c4 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad < -0.1) {
            transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad - 0.1;
        }

        motion_ratio = fabs(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_corner_z[0] - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_corner_z[1]);
        motion_ratio = motion_ratio / projection_divisor;
        projection_value = projection_sum_e - projection_sum_a;
        slope_ratio = projection_value / motion_ratio;
        if (slope_ratio > 0.95) {
            slope_ratio = 0.95;
        }
        if (slope_ratio < -0.95) {
            slope_ratio = -0.95;
        }

        angle_108 = asin(slope_ratio * (-0.6));
        if (angle_108 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad > 0.1) {
            angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad + 0.1;
        }
        if (angle_108 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad < -0.1) {
            angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad - 0.1;
        }
    } else {
        angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad;
        transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad;
    }

    /* Bloc 17 debut: appliquer les doubles courants et precedents. */
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_ground_height = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height;
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height = projection_sum_b;

    if ((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes == 1 &&
         FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_uses_close_probes == 0) ||
        (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes == 0 &&
         FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_uses_close_probes == 1)) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_ground_height = projection_sum_b;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_uses_close_probes = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->uses_close_probes;

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne == 0) {
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad = angle_108;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad = transition_value_c4;
            goto after_field_554_transition;
        }
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames > 0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames++;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad = fmod((double)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames * 0.078,
                              6.2831853071796);
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames > 80) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_roll_tenth_deg = (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->roll_rad * 57.295779513082195) *
                10.0;
            /* L'original écrit les deux mots du double à zéro, un par un. */
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->body_pitch_tenth_deg = 0.0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad = 0.0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames = 0;
        }
        goto after_field_554_transition;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad < 0.78539816339745) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->airborne_pitch_rate_rad + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pitch_rad;
    }

after_field_554_transition:
    ;

    /* Bloc 18 debut: commande d'effet dynamique pour contact 1, 2 ou 3. */
    if (contact_flag_1c <= 0) {
        goto after_contact_effect_command;
    }

    if (contact_flag_1c == 1) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_recovering_fall = 1;
        g_sim_dynamic_effect_request.words[0] = 3;
        g_sim_dynamic_effect_request.words[1] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[7] = 1;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 80;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        goto after_contact_effect_command;
    }

    if (contact_flag_1c == 2) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_recovering_crash = 1;
        g_sim_dynamic_effect_request.words[0] = 7;
        goto build_contact_effect_common;
    }

    if (contact_flag_1c != 3) {
        goto after_contact_effect_command;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_recovering_drowned = 1;
    g_sim_dynamic_effect_request.words[0] = 10;

build_contact_effect_common:
    g_sim_dynamic_effect_request.words[1] =
        (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->rear_axle_x * 1024.0);
    g_sim_dynamic_effect_request.words[2] =
        (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y * 1024.0);
    g_sim_dynamic_effect_request.words[3] =
        (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->rear_axle_z * 1024.0);
    g_sim_dynamic_effect_request.words[5] = 0;
    g_sim_dynamic_effect_request.words[6] = 80;
    g_sim_dynamic_effect_request.words[4] = car_index;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

after_contact_effect_command:
    ;

    /* Bloc 19 debut: demarrage de transition verticale avant effets aleatoires. */
    if (surface_flag_28 <= 0) {
        goto bloc21_countdown_and_timer;
    }
    if (surface_flag_28 != 1) {
        goto after_surface_effect_phase_a;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne != 0 || FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames != 0) {
        goto after_surface_effect_phase_a;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flip_frames = 1;
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - 8.0;
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y < -10.0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y = -10.0;
    }

    effect_count = 1;
    do {
        g_sim_dynamic_effect_request.words[0] = 5;
        g_sim_dynamic_effect_request.words[1] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] =
            (int32_t)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z * 1024.0);
        g_sim_dynamic_effect_request.words[4] =
            (int32_t)(((double)ft_math_draw_random_unit() * 4.0 -
                    2.0) * 1024.0);
        spread = (double)ft_math_draw_random_unit() * 3.0;
        g_sim_dynamic_effect_request.words[5] = (int32_t)((spread + 3.0) * 1024.0);
        g_sim_dynamic_effect_request.words[6] =
            (int32_t)(((double)ft_math_draw_random_unit() * 4.0 -
                    2.0) * 1024.0);
        g_sim_dynamic_effect_request.words[9] = 0;
        g_sim_dynamic_effect_request.words[10] = 0;
        g_sim_dynamic_effect_request.words[11] = 0;
        g_sim_dynamic_effect_request.words[7] = 0x400;
        g_sim_dynamic_effect_request.words[8] = -460;
        g_sim_dynamic_effect_request.words[12] =
            (int32_t)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[13] =
            (int32_t)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[14] =
            (int32_t)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_sim_dynamic_effect_request.words[15] = 0;
        g_sim_dynamic_effect_request.words[17] = 0;
        g_sim_dynamic_effect_request.words[18] = 0;
        g_sim_dynamic_effect_request.words[16] = 1;
        g_sim_dynamic_effect_request.words[19] = 30;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    } while (--effect_count != 0);

after_surface_effect_phase_a:
    ;

    /* Bloc 20: impact vertical et son court pour surface_flag_28 == 2. */
    if (surface_flag_28 != 2) {
        goto after_surface_effect_phase_b;
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne != 0) {
        goto after_surface_effect_phase_b;
    }

    vertical_delta = fabs(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->ground_height);
    if (!(vertical_delta < 50.0)) {
        goto after_surface_effect_phase_b;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y = (double)ft_math_draw_random_unit() *
        (-3.0) + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - 4.5;

    motion_stride_index = car_index * 8;
    motion_stride_index = motion_stride_index - car_index;
    motion_stride_index = car_index + motion_stride_index * 4;
    motion_offset = motion_stride_index << 4;
    /* 0x00426385-0x0042639C : adresse conservee, valeur lue apres l appel. */
    motion_vertical_slot = (double *)(void *)((unsigned char *)(void *)((uint8_t *)g_car_motion_base) +
        motion_offset + 0x30);
    *motion_vertical_slot = (double)ft_math_draw_random_unit() * (-1.5) +
        *motion_vertical_slot - 2.5;

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne = 1;
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y < -10.0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y = -10.0;
    }

    if (g_sim_bump_sound_cooldown != 0) {
        goto after_surface_effect_phase_b;
    }

    ft_sound_start_positional_sound(
        1,
        0,
        8,
        0,
        0x10000,
        0x55F0,
        0,
        (float)(int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x,
        (float)(int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z);
    g_sim_bump_sound_cooldown = 15;

after_surface_effect_phase_b:
    ;

    /* Bloc 21: entree et sortie du mode mesh special. */
    if (surface_flag_28 == 3) {
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames == 0) {
            goto bloc21_enter_mesh_state;
        }
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_flattened != 0) {
        goto bloc21_countdown_and_timer;
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_flattening_locked != 1) {
        goto bloc21_countdown_and_timer;
    }

bloc21_enter_mesh_state:
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_flattened = 1;
    participant_offset = car_index + car_index * 8;
    participant_offset = car_index + participant_offset * 2;
    participant_offset = participant_offset * 4;
    participant = (FtSimRaceParticipant *)(void *)
        ((unsigned char *)(void *)((uint8_t *)g_race_participant_base) + participant_offset);
    if (participant->driver_kind != 2 || car_index == 0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_flattening_locked = 1;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames = 1;
    ft_sim_rebuild_car_mesh(car_index);

bloc21_countdown_and_timer:
    if (g_sim_bump_sound_cooldown > 0) {
        g_sim_bump_sound_cooldown--;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames <= 0) {
        goto bloc21_after_mesh_state;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames++;
    /* 0x00426506 : pointeur voiture materialise (EBP), puis la boucle
     * des voisins recharge la base par son alias. */
    car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
    if (car->flattened_frames >= 200) {
        goto bloc21_scan_nearby_cars;
    }
    if (car->is_flattened != 1) {
        goto bloc21_random_effect_gate;
    }
    if (car->is_flattening_locked != 0) {
        goto bloc21_random_effect_gate;
    }

bloc21_scan_nearby_cars:
    nearby_car_found = 0;
    scan_index = 0;
    if (g_sim_active_car_count <= 0) {
        goto bloc21_after_scan_nearby_cars;
    }
    scan_car = (FtSimCar *)(void *)(*(FtSimCar * *)&g_car_state_base);

bloc21_scan_loop:
    projection_value = fabs(car->position_x - scan_car->position_x);
    if (!(projection_value < 30.0)) {
        goto bloc21_next_scan_car;
    }
    vertical_delta = fabs(car->position_z - scan_car->position_z);
    if (!(vertical_delta < 30.0)) {
        goto bloc21_next_scan_car;
    }
    if (scan_index != car_index) {
        nearby_car_found = 1;
        goto bloc21_after_scan_nearby_cars;
    }

bloc21_next_scan_car:
    scan_car++;
    scan_index++;
    if (g_sim_active_car_count > scan_index) {
        goto bloc21_scan_loop;
    }

bloc21_after_scan_nearby_cars:
    if (nearby_car_found == 0) {
        car->is_flattened = 0;
        participant_offset = car_index + car_index * 8;
        participant_offset = car_index + participant_offset * 2;
        participant_offset = participant_offset * 4;
        participant = (FtSimRaceParticipant *)(void *)
            ((unsigned char *)(void *)((uint8_t *)g_race_participant_base) + participant_offset);
        if (participant->driver_kind != 2 || car_index == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_flattening_locked = 0;
        }

        if (ft_scene_initialize_spatial_object(
                (void *)(((uint8_t *)g_car_world_object_base) + car_index * 32),
                (void *)g_car_mesh_table
                    [FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->vehicle_model],
                1,
                (unsigned short)(car_index + 100),
                0,
                -1,
                0) != 0) {
            ft_diag_debug_log("Error while changing car mesh\n");
            exit(1);
        }

        participant = FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset);
        lane_index = 0;
        destination_words = (int32_t *)(void *)
            ((g_sim_car_wheel_meshes + 8) + car_index * 0x2080);

bloc21_lane_copy_loop:
        table_index = lane_index + participant->vehicle_model * 4;
        source_words = (int32_t *)(void *)
            g_ghost_wheel_mesh_table_anchor[table_index];
        table_count = FT_CAR_STATE_MOTION_WHEEL_MESH_COUNTS[table_index * 3];
        copy_step = 0;
        if (table_count <= 0) {
            goto bloc21_next_lane_copy;
        }
        source_words = source_words + 2;

bloc21_inner_copy_loop:
        destination_words[copy_step * 3] =
            g_race_wheel_offsets_x[lane_index + participant->vehicle_model * 4] +
            source_words[copy_step * 3];
        destination_words[copy_step * 3 + 1] = source_words[copy_step * 3 + 1];
        destination_words[copy_step * 3 + 2] =
            g_race_wheel_offsets_z[lane_index + participant->vehicle_model * 4] +
            source_words[copy_step * 3 + 2];
        copy_step++;
        if (FT_CAR_STATE_MOTION_WHEEL_MESH_COUNTS[(lane_index + participant->vehicle_model * 4) * 3] >
                copy_step) {
            goto bloc21_inner_copy_loop;
        }

bloc21_next_lane_copy:
        lane_index++;
        destination_words = (int32_t *)(void *)
            ((unsigned char *)(void *)destination_words + 0x820);
        if (lane_index < 4) {
            goto bloc21_lane_copy_loop;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->is_airborne == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->velocity_y - 6.0;
        }
        ft_sound_start_positional_sound(
            0,
            2,
            7,
            0,
            0x10000,
            0x55F0,
            0,
            (float)(int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x,
            (float)(int32_t)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z);
    } else {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->flattened_frames = 200;
    }
    goto bloc21_random_effect_gate;

bloc21_after_mesh_state:
    goto bloc22_after_random_effect;

bloc21_random_effect_gate:
    /* Bloc 22: effet aleatoire final autour de la voiture. */
    if ((int32_t)((double)ft_math_draw_random_unit() * 6.0) != 0) {
        goto bloc22_after_random_effect;
    }

    g_sim_dynamic_effect_request.sprite.type = 1;
    g_sim_dynamic_effect_request.sprite.position_x =
        (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_x - 25.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_y =
        (int32_t)((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_y + 10.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_z =
        (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->position_z - 25.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_x =
        (int32_t)(((double)ft_math_draw_random_unit() - 0.5) *
            1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_y =
        (int32_t)(((double)ft_math_draw_random_unit() + 1.0) *
            1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_z =
        (int32_t)(((double)ft_math_draw_random_unit() - 0.5) *
            1024.0);
    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
    g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x400;
    g_sim_dynamic_effect_request.sprite.resource_index = 5;
    g_sim_dynamic_effect_request.sprite.animation_position = 0xC00;
    g_sim_dynamic_effect_request.sprite.animation_step = 0x66;
    spread = (double)ft_math_draw_random_unit() * 150.0;
    g_sim_dynamic_effect_request.sprite.size = (int32_t)((spread + 150.0) * 1024.0);
    spread = (double)ft_math_draw_random_unit() * 3.0;
    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((spread + 3.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
    g_sim_dynamic_effect_request.sprite.angle_x = 0;
    g_sim_dynamic_effect_request.sprite.angle_y = 0;
    g_sim_dynamic_effect_request.sprite.angle_z = 0;
    g_sim_dynamic_effect_request.sprite.age = 0;
    g_sim_dynamic_effect_request.sprite.lifetime = 50;

    /* Bloc 23: insertion finale puis etat final. */
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

bloc22_after_random_effect:
    if (g_race_network_mode != 2) {
        if (contact_flag_1c > 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->network_event = -contact_flag_1c;
        } else if (surface_flag_28 > 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->network_event = surface_flag_28;
        }
    }
}

/* Origine : 0x004269A0 RebuildCarMesh. */
/* Copy and scale the selected car mesh, rebuild its spatial object and play
 * its positional sound. Parameter: car_index selects the car. Returns: nothing. */
void ft_sim_rebuild_car_mesh(int32_t car_index)
{
    FtCarMeshAssetPartial *source;
    int32_t word_count;
    int32_t *destination_vertex;
    int32_t *source_vertex;
    int32_t vertex_index;
    FtAnimatedObjectTransform *object_base;

    source = (FtCarMeshAssetPartial *)(uintptr_t)
        FT_CAR_STATE_MOTION_MESH_ASSET_TABLE[FT_CAR_STATE_MOTION_MESH_PARTICIPANTS[car_index].vehicle_model];

    for (word_count = 0;
            word_count < source->vertex_count_00 * 3 +
                source->polygon_count_04 * 11 + 2;
            ++word_count) {
        ((int32_t *)&FT_CAR_STATE_MOTION_CAR_MESH_BUFFERS[car_index])[word_count] =
            ((int32_t *)source)[word_count];
    }

    vertex_index = 0;
    if (source->vertex_count_00 > 0) {
        source_vertex = source->data_08;
        destination_vertex =
            FT_CAR_STATE_MOTION_CAR_MESH_VERTEX_DATA + car_index * (0x1f40 / 4);
        do {
            destination_vertex[0] =
                (int32_t)(source_vertex[0] * 1.2);
            destination_vertex[1] =
                (int32_t)(source_vertex[1] * 0.2);
            destination_vertex[2] =
                (int32_t)(source_vertex[2] * 1.6);
            source_vertex += 3;
            destination_vertex += 3;
            ++vertex_index;
        } while (source->vertex_count_00 > vertex_index);
    }

    object_base = FT_CAR_STATE_MOTION_CAR_WORLD_OBJECT_BASE;
    if (ft_scene_initialize_spatial_object(
            &object_base[car_index],
            (const FtWorldMesh *)&FT_CAR_STATE_MOTION_CAR_MESH_BUFFERS[car_index], 1,
            (unsigned short)(car_index + 100), 0, -1, 0) != 0) {
        ft_diag_debug_log(FT_CAR_STATE_MOTION_CAR_MESH_CHANGE_ERROR);
    }

    ft_sound_start_positional_sound(
        0, 2, 6, 0, 0x10000u, 0x55F0u, 0,
        (float)(int32_t)FT_CAR_STATE_MOTION_CAR_POSITIONS[car_index].position_x,
        (float)(int32_t)FT_CAR_STATE_MOTION_CAR_POSITIONS[car_index].position_z);
}



