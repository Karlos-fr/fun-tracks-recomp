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
#include "simulation/update_car_race_state.h"
#include "settings/game_settings.h"
#include "simulation/update_car_track_collision_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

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
void ft_sim_update_car_race_state(long car_index)
{
    /* random * c + c: computed in two steps, otherwise MSVC factors the
     * shared named constant into (random + 1.0) * c. */
    double spread;
    long flag_10;
    long contact_flag_1c;
    long candidate_index;
    long temp_integer_48;
    long car_offset;
    long surface_flag_28;
    long local_2c;
    int candidate_counter_30;
    long result_id_10;
    long lookup_enabled_68;
    long car_offset_ac;
    long car_offset_b8;
    long second_sample_offset;
    long *second_result_cursor;
    long car_offset_work;
    long slot_reset_value;
    double world_x_bc;
    double world_y_9c;
    double delta_z_10;
    double delta_x_48;
    FtRaceStateCarPartial *car;
    FtSpatialResult412F00Partial *track_result;
    FtSpatialResult412F00Partial *spatial_result;
    FtSpatialResult412F00Partial *second_spatial_result;
    FtSpatialResult412F00Partial *selected_result;
    FtWorldCandidateEntryPartial *candidate_cursor;
    long candidate_count;
    long *animated_count_table;
    long *animated_transform_table;
    long animated_type;
    double angle_cos;
    double angle_sin;
    double temp_a;
    double temp_c;
    const char *format_text;
    long display_target;
    double vector_threshold_10;
    long accepted_vector_count;
    double *projection_slot;
    double projection_value;
    double vertical_delta;
    /* MSVC 4.2 choisit ici la pile FPU selon les noms des cinq sommes.
     * Conserver ces noms : la reduction utilise ST(4), ST(2), ST(3), ST(5). */
    double projection_sum_e; /* somme des projections 0 et 3 */
    double projection_sum_a; /* somme des projections 1 et 2 */
    double projection_sum_c; /* somme des projections 0 et 1 */
    double projection_sum_d; /* somme des projections 2 et 3 */
    long result_word_08;
    long result_word_10;
    long result_word_14;
    long copy_index;
    long result_word_18;
    long scan_index;
    long nearby_car_found;
    long table_index;
    long lane_index;
    long copy_step;
    long table_count;
    long *source_words;
    /* Les curseurs des records restent distincts de ceux du maillage.
     * Leur fusion change les durees de vie et l allocation MSVC 4.2. */
    long *saved_record_cursor;
    long remaining_record_words;
    long *missing_record_cursor;
    long *destination_words;
    long *previous_record_cursor;
    int *contact_record_cursor;
    long loop_flag_34;
    long contact_code;
    int post_loop_changed;
    long signed_abs_value;
    long car_offset_a4;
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
    long participant_offset;
    long motion_offset;
    long participant_index;
    long motion_stride_index;
    int setup_index;
    FtRaceParticipantPartial *participant;
    FtCarMotionPartial *motion;
    FtRaceStateCarPartial *scan_car;
    long effect_count;
    char message_text[100];

    /* Les tableaux de contact cessent de vivre avant les angles et effets.
     * Le tampon de message garde sa portee de fonction : MSVC le place apres
     * les quatre records, comme dans l original (+0x1c4 contre +0xc4). */
    {
        long result_copy_c4[64];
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
        car_offset = car_index * sizeof(FtRaceStateCarPartial);

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_slot_160 =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_150;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_slot_164 =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_154;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_slot_168 =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_158;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->previous_slot_16c =
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_15c;

        slot_reset_value = -1;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_150 = slot_reset_value;
        car_offset_ac = car_offset;
        car_offset_b8 = car_offset;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_154 = slot_reset_value;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_158 = slot_reset_value;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_15c = slot_reset_value;

        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        projection_slot = &vector_values[0];
        contact_record_cursor = result_copy_c4;

    projection_loop_start:
        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        /* Le point de roue relit la base voiture (0x00563DC0) par son alias
         * existant : l original recharge la base au lieu de la partager
         * avec car (0x004246BA). */
        scan_car = (FtRaceStateCarPartial *)(void *)
            ((unsigned char *)(void *)(*(FtCarRecSound * *)&g_car_state_base) + car_offset_b8);

        /* Bloc 02: premiere construction FPU et appel 0x00412F00. */
        angle_cos = cos(car->angle_0f8);
        angle_sin = sin(car->angle_0f8);
        temp_a = scan_car->field_2fc * angle_cos -
            scan_car->field_31c * angle_sin;

        world_x_bc = temp_a *
            car->field_5cc +
            car->pos_000;
        temp_c = car->pos_008;
        world_y_9c = (scan_car->field_31c * angle_cos +
            scan_car->field_2fc * angle_sin) *
            car->field_5cc +
            car->pos_010;

        spatial_result = BuildCarCollisionSpatialObject412F00(
            (long)world_x_bc,
            (long)(temp_c + 50.0),
            (long)world_y_9c);
        selected_result = spatial_result;

        /* Bloc 03: seul le premier passage parcourt les candidats optionnels. */
        if (projection_slot != &vector_values[0]) {
            goto after_candidate_scan;
        }
        lookup_enabled_68 = 0;

        if ((*(long *)(g_FtObservedAbsoluteData_005285C4 + 0xc)) == 1) {
            track_result = (FtSpatialResult412F00Partial *)ft_sim_update_car_track_collision_state(
                (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000,
                (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008,
                (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010,
                -1,
                50);
            if (track_result->field_00 == 301) {
                surface_flag_28 = 1;
            }
        }

        candidate_counter_30 = 0;
        candidate_count = (*(long *)(g_track_region_name + 0x38));
        if (candidate_count <= 0) {
            goto after_candidate_scan;
        }

        candidate_cursor = (FtWorldCandidateEntryPartial *)(void *)
            (*(FtAddress32 *)(g_FtObservedAbsoluteData_00525E68 + 0x4));

        /* Bloc 04: boucle des candidats. */
        do {
            candidate_index = candidate_cursor->field_00;
            animated_transform_table = (long *)(void *)g_sim_animated_object_transforms;

            /* Lecture etroite volatile : l original charge X (puis Y) dans un
             * registre et le convertit via +0x48 ; Z reste un FILD direct. */
            temp_integer_48 = animated_transform_table[candidate_index * 8 + 1];
            delta_x_48 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000 -
                (double)temp_integer_48;
            if (delta_x_48 < 200.0) {
                delta_z_10 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010 -
                    (double)animated_transform_table[candidate_index * 8 + 3];
                if (delta_z_10 < 200.0) {
                    if (g_app_selected_track_index != 5) {
                        goto fallback_renderer_lookup;
                    }

                    animated_count_table =
                        (long *)(void *)g_sim_animated_object_count_pointer;
                    animated_type = animated_count_table[candidate_index * 5 + 2];
                    if (300 != animated_type) {
                        goto fallback_renderer_lookup;
                    }

                    if (fabs(delta_x_48) < 30.0) {
                        temp_integer_48 = animated_transform_table[candidate_index * 8 + 2];
                        delta_x_48 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 -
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
                 (*(long *)(g_track_region_name + 0x38)));

        goto after_candidate_scan;

        /* Bloc 04 fallback: chemin ft_sim_find_track_surface_near_car. */
    fallback_renderer_lookup:
        track_result = (FtSpatialResult412F00Partial *)ft_sim_find_track_surface_near_car(
            (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000,
            (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008,
            (long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010,
            car_index);
        if (track_result->field_00 >= 300) {
            lookup_enabled_68 = 1;
            selected_result = track_result;
        }

    after_candidate_scan:
        /* Bloc 05: classification du resultat spatial. */
        if (lookup_enabled_68 == 1) {
            selected_result = track_result;
            result_id_10 = selected_result->field_00;

            if (result_id_10 == 300) {
                contact_flag_1c = 1;
            }
            if (result_id_10 == 301) {
                surface_flag_28 = 1;
            }
            if (result_id_10 == 305) {
                scan_index = (*(long *)(g_track_region_name + 0x38));
                if (scan_index > 0) {
                    candidate_cursor = (FtWorldCandidateEntryPartial *)(void *)
                        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00525E68 + 0x4));
                    do {
                        candidate_index = candidate_cursor->field_00;
                        animated_transform_table =
                            (long *)(void *)g_sim_animated_object_transforms;

                        temp_integer_48 =
                            animated_transform_table[candidate_index * 8 + 1];
                        delta_x_48 = (double)temp_integer_48 -
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000;
                        if (fabs(delta_x_48) < 80.0) {
                            temp_integer_48 =
                                animated_transform_table[candidate_index * 8 + 3];
                            delta_z_10 = (double)temp_integer_48 -
                                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010;
                            if (fabs(delta_z_10) < 80.0) {
                                if (candidate_cursor->field_0c > 0) {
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
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 != 3) {
            goto after_second_mirrored_message;
        }
        if (spatial_result->field_38 != 0) {
            goto after_second_mirrored_message;
        }
        signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_370;
        signed_abs_value = abs(signed_abs_value);
        if (signed_abs_value - g_FtRaceParticipantCountByOffset5287F8 != -1) {
            goto after_second_mirrored_message;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_604 != 0) {
            goto after_second_mirrored_message;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_374++;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_374 >= 3) {
            if (g_FtCdTrackSelectionByOffset527F6C != 3) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_528 = 1;
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3a0 =
                    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_39c;
                g_FtRaceParticipantProcessingCountByOffset553280++;
                if (car_index == 0 ||
                        (car_index == 1 && g_FtRaceModeByOffset55306C == 1)) {
                    g_dynamic_world_object_distance_gate_value = 0.0;
                    g_car_sound_reference_variant = 3;
                    g_app_observed_car_switch_delay = 100;
                    ((long *)g_FtObservedAbsoluteData_00527F40)[car_index] = 0;
                }
            }
        }

        /* +0x3AC/+0x3B0 forment le temps du tour courant (double) : la copie
         * double donne MOV haut puis bas sur une seule base, comme 0x00424B03. */
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3b4_history[0].value =
            ((FtDoubleLongPair *)&FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3ac)->value;
        car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
        if (car->field_374 < 4) {
            FtDoubleLongPair *history_entry;
            /* 0x00424B2E : l adresse de l entree relit la base voiture
             * (alias existant) au lieu de reprendre car. */
            history_entry = &((FtRaceStateCarPartial *)(void *)
                ((unsigned char *)(void *)(*(FtCarRecSound * *)&g_car_state_base) + car_offset))->
                field_3b4_history[car->field_374];
            history_entry->value = ((FtDoubleLongPair *)&car->field_3ac)->value;
        }
        /* Instantane du temps de course : une copie double (haut puis bas)
         * sur une seule base voiture, comme 0x00424B55. */
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3d4.value =
            g_race_elapsed_seconds;
        /* Bloc 07: nouveau record et message du premier bloc miroir. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3b4_history[0].value <
                g_sim_current_lap_record_time.value) {
            g_sim_current_lap_record_time.dword.high =
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3b4_history[0].dword.high;
            g_sim_current_lap_record_time.dword.low =
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3b4_history[0].dword.low;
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
            if (car_index == 0 && g_FtRaceModeByOffset55306C == 0) {
                display_target = -1;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            } else if (car_index == 0 && g_FtRaceModeByOffset55306C == 1) {
                display_target = 0;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            } else if (car_index == 1 && g_FtRaceModeByOffset55306C == 1) {
                display_target = 1;
                ft_app_add_timed_message(message_text, 80, 8, display_target);
            }
        }

        /* Bloc 08: deuxieme bloc miroir, non factorise. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_374 != 3) {
            goto after_second_mirrored_message;
        }
        if (g_FtCdTrackSelectionByOffset527F6C == 3) {
            goto after_second_mirrored_message;
        }
        if (!(FT_CAR_STATE_MOTION_TRACK_COMPARISON_VALUE(g_app_selected_track_index) >
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_3a4)) {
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

        if (car_index == 0 && g_FtRaceModeByOffset55306C == 0) {
            display_target = -1;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        } else if (car_index == 0 && g_FtRaceModeByOffset55306C == 1) {
            display_target = 0;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        } else if (car_index == 1 && g_FtRaceModeByOffset55306C == 1) {
            display_target = 1;
            ft_app_add_timed_message(message_text, 80, 8, display_target);
        }

    after_second_mirrored_message:
        /* Bloc 09: projection et copie du record spatial courant. */
        {
            if (spatial_result->field_38 != 10000) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_370 = spatial_result->field_38;
            }

            /* Lectures etroites volatile : l original convertit ces deux mots
             * depuis leur registre (MOV puis FILD du temporaire), sans refaire
             * FILD sur le champ du record. */
            result_word_18 = spatial_result->field_18;
            result_word_10 = spatial_result->field_10;
            result_word_14 = spatial_result->field_14;
            result_word_08 = spatial_result->field_08;

            normal_y_1 = (double)result_word_08;
            /* fsubrp keeps the edge difference before the world displacement. */
            projection_value = ((double)(spatial_result->field_24 - result_word_18) -
                (world_y_9c - (double)result_word_18)) *
                (double)spatial_result->field_0c;
            projection_value = projection_value +
                (((double)(spatial_result->field_1c - result_word_10) -
                  (world_x_bc - (double)result_word_10)) *
                 (double)spatial_result->field_04);
            projection_value = projection_value +
                (double)(spatial_result->field_20 - result_word_14) * normal_y_1;
            if (result_word_08 != 0) {
                projection_value = projection_value / normal_y_1;
            }

            *projection_slot = (double)result_word_14 + projection_value;
            if (fabs(*projection_slot + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120) >
                    5.0) {
                if (g_app_selected_track_index == 6 &&
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 > 193 &&
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 < 201) {
                    *projection_slot = -FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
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

            /* Original copies all 64 bytes with rep movsd, including field_3c. */
            memcpy(contact_record_cursor, spatial_result, 64);
            projection_value = 20.0 - *projection_slot;

            /* Bloc 10: echelle principale des codes contact, gardee en ordre ASM. */
            contact_code = contact_record_cursor[0];
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset_ac)->current_slot_150 = contact_code;
            loop_flag_34 = 0;
            if (!(projection_value > FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008)) {
                loop_flag_34 = 1;
            }
            /* 0x00424F47 : base voiture rechargee apres le test de hauteur. */
            ((FtRaceStateCarPartial *)(void *)
                ((unsigned char *)(void *)(*(FtCarRecSound * *)&g_car_state_base) + car_offset_ac))->field_5d8 = contact_code;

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
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 111) {
                    if (loop_flag_34 == 0) {
                        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                            goto apply_contact_response;
                        }
                    }
                }
                if (contact_code == 120) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 121) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 130) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 131) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 140) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 == 0) {
                        goto apply_contact_response;
                    }
                }
                if (contact_code == 141) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 != 0) {
                        goto after_contact_response_selection;
                    }
                } else {
                    goto after_contact_response_selection;
                }

    apply_contact_response:
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_57c = 1;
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
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 = 1;
                        goto after_contact_response_selection;
                    }
                }
                if (contact_code >= 0) {
                    if (contact_code < 10) {
                        if (loop_flag_34 == 0) {
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 = 0;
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

        /* Bloc 11: portes post-boucle et mise a jour field_364/field_36C. */
        flag_10 = 0;
        /* 0x00425127: compare field_38 of the first two copied records. */
        if (result_copy_c4[14] == result_copy_c4[30]) {
            flag_10 = 1;
        }

        post_loop_changed = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 == 1) {
            goto use_current_car_state_after_loop;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_278 != 0) {
            goto use_current_car_state_after_loop;
        }
        if (spatial_result->field_00 == -1) {
            goto use_current_car_state_after_loop;
        }
        if (flag_10 == 0) {
            goto use_current_car_state_after_loop;
        }
        if (result_copy_c4[0] >= 100) {
            goto use_current_car_state_after_loop;
        }
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_350 != 1) {
            goto apply_saved_car_state_after_loop;
        }

    use_current_car_state_after_loop:
        result_copy_c4[14] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364;
        result_copy_c4[15] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_36c;

    apply_saved_car_state_after_loop:
        if (result_copy_c4[14] != 10000) {
            if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 != result_copy_c4[14]) {
                post_loop_changed = 1;
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_368 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364;
            }
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 = result_copy_c4[14];
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_36c = result_copy_c4[15];
        }

        if (post_loop_changed == 1) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_608 = 0;
        } else {
            if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_608 < 29) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_608++;
            }
        }

        /* Bloc 11 suite: progression field_378 par quarts de gate. */
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 == 0) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= g_FtRaceParticipantCountByOffset5287F8 / 4 &&
                    signed_abs_value < (g_FtRaceParticipantCountByOffset5287F8 / 4) * 2) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 = 1;
            }
        } else if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 == 1) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= (g_FtRaceParticipantCountByOffset5287F8 / 4) * 2 &&
                    signed_abs_value < (g_FtRaceParticipantCountByOffset5287F8 / 4) * 3) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 = 2;
            }
        } else if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 == 2) {
            signed_abs_value = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364;
            signed_abs_value = abs(signed_abs_value);
            if (signed_abs_value >= (g_FtRaceParticipantCountByOffset5287F8 / 4) * 3 &&
                    signed_abs_value < (g_FtRaceParticipantCountByOffset5287F8 / 4) * 4) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_378 = 3;
            }
        }

        if (result_copy_c4[0] < 0 && result_copy_c4[16] < 0 &&
                result_copy_c4[32] < 0 && result_copy_c4[48] < 0) {
            contact_flag_1c = 1;
        }
        if (result_copy_c4[0] > 40 && result_copy_c4[16] > 40 &&
                result_copy_c4[32] > 40 && result_copy_c4[48] > 40 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 == 0) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5c8++;
                if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5c8 > 5) {
                    contact_flag_1c = 1;
                }
        } else {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5c8 = 0;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc = 0;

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
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc = 1;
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
        scan_car = (FtRaceStateCarPartial *)(void *)
            ((unsigned char *)(void *)(*(FtCarRecSound * *)&g_car_state_base) + second_sample_offset);

        angle_cos = cos(car->angle_0f8);
        angle_sin = sin(car->angle_0f8);
        temp_a = scan_car->field_2fc * angle_cos -
            scan_car->field_31c * angle_sin;

        world_x_bc = temp_a *
            car->field_5cc * 0.5 +
            car->pos_000;
        temp_c = car->pos_008;
        world_y_9c = (scan_car->field_31c * angle_cos +
            scan_car->field_2fc * angle_sin) *
            car->field_5cc * 0.5 +
            car->pos_010;

        second_spatial_result = BuildCarCollisionSpatialObject412F00(
            (long)world_x_bc,
            (long)(temp_c + 50.0),
            (long)world_y_9c);
        selected_result = second_spatial_result;

        /* Meme forme que la premiere projection : trois mots convertis
         * depuis leur registre ; le test du diviseur relit field_08. */
        result_word_10 = second_spatial_result->field_10;
        result_word_14 = second_spatial_result->field_14;
        result_word_08 = second_spatial_result->field_08;
        result_word_18 = second_spatial_result->field_18;

        normal_y_2 = (double)result_word_08;
        projection_value = ((double)(second_spatial_result->field_24 - result_word_18) -
            (world_y_9c - (double)result_word_18)) *
            (double)second_spatial_result->field_0c;
        projection_value = projection_value +
            (((double)(second_spatial_result->field_1c - result_word_10) -
              (world_x_bc - (double)result_word_10)) *
             (double)second_spatial_result->field_04);
        projection_value = projection_value +
            (double)(second_spatial_result->field_20 - result_word_14) * normal_y_2;
        if (second_spatial_result->field_08 != 0) {
            projection_value = projection_value / normal_y_2;
        }

        *projection_slot = (double)result_word_14 + projection_value;
        if (fabs(*projection_slot + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120) > 5.0) {
            if (g_app_selected_track_index == 6) {
                if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 > 0xC1) {
                    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_364 < 0xC9) {
                        *projection_slot = -FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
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
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset_a4)->current_slot_150 = contact_code;

        if (contact_code >= 10) {
            if (contact_code < 20) {
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 = 1;
            }
        } else {
            if (contact_code >= 0) {
                if (contact_code < 10) {
                    if (loop_flag_34 == 0) {
                        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_274 = 0;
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
        previous_record_cursor = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->record_table_170;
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
        vector_threshold_10 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_118 * 0.5 +
            100.0;

        signed_abs_value = (long)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120 - vector_values[0]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[0] >= 80) {
            adjusted_vector[0] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
            accepted_vector_count++;
        }

        signed_abs_value = (long)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120 - vector_values[1]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[16] >= 80) {
            adjusted_vector[1] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
            accepted_vector_count++;
        }

        signed_abs_value = (long)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120 - vector_values[2]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[32] >= 80) {
            adjusted_vector[2] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
            accepted_vector_count++;
        }

        signed_abs_value = (long)(-FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120 - vector_values[3]);
        signed_abs_value = abs(signed_abs_value);
        if ((double)signed_abs_value > vector_threshold_10 ||
                result_copy_c4[48] >= 80) {
            adjusted_vector[3] = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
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
            g_FtGameStateByOffset4949C0 = 0;
        }

        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_150 >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_150 < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_154 >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_154 < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_158 >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_158 < 30 &&
                FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_15c >= 0 && FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_15c < 30) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_148 =
                (g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_15c] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_158] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_150] +
                 g_car_motion_slot_weights[FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->current_slot_154]) *
                0.25;

            /* Bloc 15 suite: chemin participant different de 1. */
            participant_offset = car_index + car_index * 8;
            participant_offset = car_index + participant_offset * 2;
            participant_offset = participant_offset * 4;
            participant = (FtRaceParticipantPartial *)(void *)
                ((unsigned char *)(void *)g_race_participant_base + participant_offset);
            participant_index = participant->field_00;
            if (participant->field_04 != 1) {
                motion_stride_index = car_index * 8;
                motion_stride_index = motion_stride_index - car_index;
                motion_stride_index = car_index + motion_stride_index * 4;
                motion_offset = motion_stride_index << 4;
                motion = (FtCarMotionPartial *)(void *)
                    ((unsigned char *)(void *)g_car_motion_base + motion_offset);
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->field_0c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_148 *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedInitializedBlock_00492348,
                                    FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->field_00);
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->field_0cc = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_148 *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedInitializedBlock_00492348,
                                    FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->field_00) *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedInitializedBlock_004929F8,
                                    g_sim_opponent_configuration_index);
            } else {
                motion_stride_index = car_index * 8;
                motion_stride_index = motion_stride_index - car_index;
                motion_stride_index = car_index + motion_stride_index * 4;
                motion_offset = motion_stride_index << 4;
                motion = (FtCarMotionPartial *)(void *)
                    ((unsigned char *)(void *)g_car_motion_base + motion_offset);
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->field_0c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_148 *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedAbsoluteData_004923A0, 0);
                setup_index = g_sim_vehicle_setup_lookup_table[FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->field_00];
                FT_CAR_STATE_MOTION_CAR_MOTION_AT_OFFSET(motion_offset)->field_0cc = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_148 *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedInitializedBlock_00499928,
                                    setup_index + g_sim_opponent_configuration_index * 11) *
                    FT_CAR_STATE_MOTION_TABLE_DOUBLE(g_FtObservedAbsoluteData_004923A0, 0);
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
        ((long *)(void *)((unsigned char *)(void *)g_car_state_base + 0x16C + car_offset_work))[0] =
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

    /* Bloc 16 suite: transitions quand field_270 vaut zero. */
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 == 0) {
        projection_sum_c = projection_sum_c * 0.5;
        projection_sum_d = projection_sum_d * 0.5;
        projection_sum_a = projection_sum_a * 0.5;
        projection_sum_e = projection_sum_e * 0.5;

        /* 0x00425C41 : facteur commun conserve pour les deux pentes. */
        projection_divisor = (double)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc + 1);
        motion_ratio = fabs((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_2fc - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_314) *
                            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5cc);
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
        if (transition_value_c4 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 > 0.1) {
            transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 + 0.1;
        }
        if (transition_value_c4 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 < -0.1) {
            transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 - 0.1;
        }

        motion_ratio = fabs(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_31c - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_324);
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
        if (angle_108 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 > 0.1) {
            angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 + 0.1;
        }
        if (angle_108 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 < -0.1) {
            angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 - 0.1;
        }
    } else {
        angle_108 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108;
        transition_value_c4 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110;
    }

    /* Bloc 17 debut: appliquer les doubles courants et precedents. */
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_128 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120;
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120 = projection_sum_b;

    if ((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc == 1 &&
         FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_600 == 0) ||
        (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc == 0 &&
         FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_600 == 1)) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_128 = projection_sum_b;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_600 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_5fc;

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 == 0) {
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 = angle_108;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 = transition_value_c4;
            goto after_field_554_transition;
        }
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 > 0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554++;
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 = fmod((double)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 * 0.078,
                              6.2831853071796);
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 > 80) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_584 = (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_108 * 57.295779513082195) *
                10.0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_58c = 0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_590 = 0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 = 0.0;
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 = 0;
        }
        goto after_field_554_transition;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 < 0.78539816339745) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_130 + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_110;
    }

after_field_554_transition:
    ;

    /* Bloc 18 debut: commande d'effet dynamique pour contact 1, 2 ou 3. */
    if (contact_flag_1c <= 0) {
        goto after_contact_effect_command;
    }

    if (contact_flag_1c == 1) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_354 = 1;
        g_FtDynamicEffectCommand[0] = 3;
        g_FtDynamicEffectCommand[1] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_048 * 1024.0);
        g_FtDynamicEffectCommand[2] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 * 1024.0);
        g_FtDynamicEffectCommand[3] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_050 * 1024.0);
        g_FtDynamicEffectCommand[4] = car_index;
        g_FtDynamicEffectCommand[7] = 1;
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        goto after_contact_effect_command;
    }

    if (contact_flag_1c == 2) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_358 = 1;
        g_FtDynamicEffectCommand[0] = 7;
        goto build_contact_effect_common;
    }

    if (contact_flag_1c != 3) {
        goto after_contact_effect_command;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_35c = 1;
    g_FtDynamicEffectCommand[0] = 10;

build_contact_effect_common:
    g_FtDynamicEffectCommand[1] =
        (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_048 * 1024.0);
    g_FtDynamicEffectCommand[2] =
        (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 * 1024.0);
    g_FtDynamicEffectCommand[3] =
        (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_050 * 1024.0);
    g_FtDynamicEffectCommand[5] = 0;
    g_FtDynamicEffectCommand[6] = 80;
    g_FtDynamicEffectCommand[4] = car_index;
    ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);

after_contact_effect_command:
    ;

    /* Bloc 19 debut: demarrage de transition verticale avant effets aleatoires. */
    if (surface_flag_28 <= 0) {
        goto bloc21_countdown_and_timer;
    }
    if (surface_flag_28 != 1) {
        goto after_surface_effect_phase_a;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 != 0 || FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 != 0) {
        goto after_surface_effect_phase_a;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_554 = 1;
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - 8.0;
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 < -10.0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 = -10.0;
    }

    effect_count = 1;
    do {
        g_FtDynamicEffectCommand[0] = 5;
        g_FtDynamicEffectCommand[1] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000 * 1024.0);
        g_FtDynamicEffectCommand[2] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 * 1024.0);
        g_FtDynamicEffectCommand[3] =
            (long)(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010 * 1024.0);
        g_FtDynamicEffectCommand[4] =
            (long)(((double)ft_math_draw_random_unit() * 4.0 -
                    2.0) * 1024.0);
        spread = (double)ft_math_draw_random_unit() * 3.0;
        g_FtDynamicEffectCommand[5] = (long)((spread + 3.0) * 1024.0);
        g_FtDynamicEffectCommand[6] =
            (long)(((double)ft_math_draw_random_unit() * 4.0 -
                    2.0) * 1024.0);
        g_FtDynamicEffectCommand[9] = 0;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = 0;
        g_FtDynamicEffectCommand[7] = 0x400;
        g_FtDynamicEffectCommand[8] = -460;
        g_FtDynamicEffectCommand[12] =
            (long)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_FtDynamicEffectCommand[13] =
            (long)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_FtDynamicEffectCommand[14] =
            (long)(((double)ft_math_draw_random_unit() * 100.0 -
                    50.0) * 1024.0);
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[16] = 1;
        g_FtDynamicEffectCommand[19] = 30;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    } while (--effect_count != 0);

after_surface_effect_phase_a:
    ;

    /* Bloc 20: impact vertical et son court pour surface_flag_28 == 2. */
    if (surface_flag_28 != 2) {
        goto after_surface_effect_phase_b;
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 != 0) {
        goto after_surface_effect_phase_b;
    }

    vertical_delta = fabs(FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 - FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_120);
    if (!(vertical_delta < 50.0)) {
        goto after_surface_effect_phase_b;
    }

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 = (double)ft_math_draw_random_unit() *
        (-3.0) + FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - 4.5;

    motion_stride_index = car_index * 8;
    motion_stride_index = motion_stride_index - car_index;
    motion_stride_index = car_index + motion_stride_index * 4;
    motion_offset = motion_stride_index << 4;
    /* 0x00426385-0x0042639C : adresse conservee, valeur lue apres l appel. */
    motion_vertical_slot = (double *)(void *)((unsigned char *)(void *)g_car_motion_base +
        motion_offset + 0x30);
    *motion_vertical_slot = (double)ft_math_draw_random_unit() * (-1.5) +
        *motion_vertical_slot - 2.5;

    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 = 1;
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 < -10.0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 = -10.0;
    }

    if (g_FtObservedAbsoluteData_005A20D0 != 0) {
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
        (float)(long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000,
        (float)(long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010);
    g_FtObservedAbsoluteData_005A20D0 = 15;

after_surface_effect_phase_b:
    ;

    /* Bloc 21: entree et sortie du mode mesh special. */
    if (surface_flag_28 == 3) {
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558 == 0) {
            goto bloc21_enter_mesh_state;
        }
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_55c != 0) {
        goto bloc21_countdown_and_timer;
    }
    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_560 != 1) {
        goto bloc21_countdown_and_timer;
    }

bloc21_enter_mesh_state:
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_55c = 1;
    participant_offset = car_index + car_index * 8;
    participant_offset = car_index + participant_offset * 2;
    participant_offset = participant_offset * 4;
    participant = (FtRaceParticipantPartial *)(void *)
        ((unsigned char *)(void *)g_race_participant_base + participant_offset);
    if (participant->field_04 != 2 || car_index == 0) {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_560 = 1;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558 = 1;
    ft_sim_rebuild_car_mesh(car_index);

bloc21_countdown_and_timer:
    if (g_FtObservedAbsoluteData_005A20D0 > 0) {
        g_FtObservedAbsoluteData_005A20D0--;
    }

    if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558 <= 0) {
        goto bloc21_after_mesh_state;
    }
    FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558++;
    /* 0x00426506 : pointeur voiture materialise (EBP), puis la boucle
     * des voisins recharge la base par son alias. */
    car = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset);
    if (car->field_558 >= 200) {
        goto bloc21_scan_nearby_cars;
    }
    if (car->field_55c != 1) {
        goto bloc21_random_effect_gate;
    }
    if (car->field_560 != 0) {
        goto bloc21_random_effect_gate;
    }

bloc21_scan_nearby_cars:
    nearby_car_found = 0;
    scan_index = 0;
    if (g_sim_active_car_count <= 0) {
        goto bloc21_after_scan_nearby_cars;
    }
    scan_car = (FtRaceStateCarPartial *)(void *)(*(FtCarRecSound * *)&g_car_state_base);

bloc21_scan_loop:
    projection_value = fabs(car->pos_000 - scan_car->pos_000);
    if (!(projection_value < 30.0)) {
        goto bloc21_next_scan_car;
    }
    vertical_delta = fabs(car->pos_010 - scan_car->pos_010);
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
        car->field_55c = 0;
        participant_offset = car_index + car_index * 8;
        participant_offset = car_index + participant_offset * 2;
        participant_offset = participant_offset * 4;
        participant = (FtRaceParticipantPartial *)(void *)
            ((unsigned char *)(void *)g_race_participant_base + participant_offset);
        if (participant->field_04 != 2 || car_index == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_560 = 0;
        }

        if (ft_scene_initialize_spatial_object(
                (void *)(g_car_world_object_base + car_index * 32),
                (void *)((FtAddress32 *)(void *)&g_car_mesh_asset_table_anchor)
                    [FT_CAR_STATE_MOTION_RACE_PARTICIPANT_AT_OFFSET(participant_offset)->field_00],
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
        destination_words = (long *)(void *)
            ((g_FtObservedAbsoluteData_005537D0 + 8) + car_index * 0x2080);

bloc21_lane_copy_loop:
        table_index = lane_index + participant->field_00 * 4;
        source_words = (long *)(void *)
            ((FtAddress32 *)(void *)&g_ghost_wheel_mesh_table_anchor)[table_index];
        table_count = FT_CAR_STATE_MOTION_WHEEL_MESH_COUNTS[table_index * 3];
        copy_step = 0;
        if (table_count <= 0) {
            goto bloc21_next_lane_copy;
        }
        source_words = source_words + 2;

bloc21_inner_copy_loop:
        destination_words[copy_step * 3] =
            ((long *)(void *)&g_FtObservedAbsoluteData_005533B0)[lane_index + participant->field_00 * 4] +
            source_words[copy_step * 3];
        destination_words[copy_step * 3 + 1] = source_words[copy_step * 3 + 1];
        destination_words[copy_step * 3 + 2] =
            ((long *)(void *)&g_FtObservedAbsoluteData_00553300)[lane_index + participant->field_00 * 4] +
            source_words[copy_step * 3 + 2];
        copy_step++;
        if (FT_CAR_STATE_MOTION_WHEEL_MESH_COUNTS[(lane_index + participant->field_00 * 4) * 3] >
                copy_step) {
            goto bloc21_inner_copy_loop;
        }

bloc21_next_lane_copy:
        lane_index++;
        destination_words = (long *)(void *)
            ((unsigned char *)(void *)destination_words + 0x820);
        if (lane_index < 4) {
            goto bloc21_lane_copy_loop;
        }

        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558 = 0;
        if (FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_270 == 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 = FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_020 - 6.0;
        }
        ft_sound_start_positional_sound(
            0,
            2,
            7,
            0,
            0x10000,
            0x55F0,
            0,
            (float)(long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000,
            (float)(long)FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010);
    } else {
        FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->field_558 = 200;
    }
    goto bloc21_random_effect_gate;

bloc21_after_mesh_state:
    goto bloc22_after_random_effect;

bloc21_random_effect_gate:
    /* Bloc 22: effet aleatoire final autour de la voiture. */
    if ((long)((double)ft_math_draw_random_unit() * 6.0) != 0) {
        goto bloc22_after_random_effect;
    }

    g_FtDynamicEffectCommand[0] = 1;
    g_FtDynamicEffectCommand[1] =
        (long)(((double)ft_math_draw_random_unit() * 50.0 +
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_000 - 25.0) * 1024.0);
    g_FtDynamicEffectCommand[2] =
        (long)((FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_008 + 10.0) * 1024.0);
    g_FtDynamicEffectCommand[3] =
        (long)(((double)ft_math_draw_random_unit() * 50.0 +
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->pos_010 - 25.0) * 1024.0);
    g_FtDynamicEffectCommand[4] =
        (long)(((double)ft_math_draw_random_unit() - 0.5) *
            1024.0);
    g_FtDynamicEffectCommand[5] =
        (long)(((double)ft_math_draw_random_unit() + 1.0) *
            1024.0);
    g_FtDynamicEffectCommand[6] =
        (long)(((double)ft_math_draw_random_unit() - 0.5) *
            1024.0);
    g_FtDynamicEffectCommand[8] = 0;
    g_FtDynamicEffectCommand[7] = 0x400;
    g_FtDynamicEffectCommand[9] = 5;
    g_FtDynamicEffectCommand[10] = 0xC00;
    g_FtDynamicEffectCommand[11] = 0x66;
    spread = (double)ft_math_draw_random_unit() * 150.0;
    g_FtDynamicEffectCommand[12] = (long)((spread + 150.0) * 1024.0);
    spread = (double)ft_math_draw_random_unit() * 3.0;
    g_FtDynamicEffectCommand[13] = (long)((spread + 3.0) * 1024.0);
    g_FtDynamicEffectCommand[15] = 0;
    g_FtDynamicEffectCommand[16] = 0;
    g_FtDynamicEffectCommand[17] = 0;
    g_FtDynamicEffectCommand[14] =
        (long)(void *)&g_FtActiveCarSurfaceEffectResourceAnchor;
    g_FtDynamicEffectCommand[18] = 0;
    g_FtDynamicEffectCommand[19] = 0;
    g_FtDynamicEffectCommand[20] = 0;
    g_FtDynamicEffectCommand[21] = 0;
    g_FtDynamicEffectCommand[22] = 50;

    /* Bloc 23: insertion finale puis etat final. */
    ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);

bloc22_after_random_effect:
    if (g_FtRaceModeByOffset552F10 != 2) {
        if (contact_flag_1c > 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->state_4844 = -contact_flag_1c;
        } else if (surface_flag_28 > 0) {
            FT_CAR_STATE_MOTION_RACE_CAR_AT_OFFSET(car_offset)->state_4844 = surface_flag_28;
        }
    }
}

/* Origine : 0x004269A0 RebuildCarMesh. */
/* Copy and scale the selected car mesh, rebuild its spatial object and play
 * its positional sound. Parameter: car_index selects the car. Returns: nothing. */
void ft_sim_rebuild_car_mesh(long car_index)
{
    FtCarMeshAssetPartial *source;
    long word_count;
    long *destination_vertex;
    long *source_vertex;
    long vertex_index;
    FtAddress32 object_base;

    source = (FtCarMeshAssetPartial *)(uintptr_t)
        FT_CAR_STATE_MOTION_MESH_ASSET_TABLE[FT_CAR_STATE_MOTION_MESH_PARTICIPANTS[car_index].mesh_asset_index_00];

    for (word_count = 0;
            word_count < source->vertex_count_00 * 3 +
                source->polygon_count_04 * 11 + 2;
            ++word_count) {
        ((long *)&FT_CAR_STATE_MOTION_CAR_MESH_BUFFERS[car_index])[word_count] =
            ((long *)source)[word_count];
    }

    vertex_index = 0;
    if (source->vertex_count_00 > 0) {
        source_vertex = source->data_08;
        destination_vertex =
            FT_CAR_STATE_MOTION_CAR_MESH_VERTEX_DATA + car_index * (0x1f40 / 4);
        do {
            destination_vertex[0] =
                (long)(source_vertex[0] * 1.2);
            destination_vertex[1] =
                (long)(source_vertex[1] * 0.2);
            destination_vertex[2] =
                (long)(source_vertex[2] * 1.6);
            source_vertex += 3;
            destination_vertex += 3;
            ++vertex_index;
        } while (source->vertex_count_00 > vertex_index);
    }

    object_base = FT_CAR_STATE_MOTION_CAR_WORLD_OBJECT_BASE;
    if (ft_scene_initialize_spatial_object(
            (void *)(uintptr_t)(object_base + car_index * 0x20),
            &FT_CAR_STATE_MOTION_CAR_MESH_BUFFERS[car_index], 1,
            (unsigned short)(car_index + 100), 0, -1, 0) != 0) {
        ft_diag_debug_log(FT_CAR_STATE_MOTION_CAR_MESH_CHANGE_ERROR);
    }

    ft_sound_start_positional_sound(
        0, 2, 6, 0, 0x10000u, 0x55F0u, 0,
        (float)(long)FT_CAR_STATE_MOTION_CAR_POSITIONS[car_index].position_00,
        (float)(long)FT_CAR_STATE_MOTION_CAR_POSITIONS[car_index].position_10);
}



