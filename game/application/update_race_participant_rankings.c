#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_update_race_participant_rankings and ft_app_update_eligible_car_race_times
 * (0x00440DB0-0x00441285). Separate original file: format_race_time lies
 * before it and timed_messages after it. The routines without constants after
 * it stay with it (no evidence either way).
 */
#include "game/application/update_race_participant_rankings.h"
#include "game/data/global_data_links.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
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

/* Keep the extent check at the former array definition: it also preserves
 * the following ranking routine's MSVC declaration context. */

/* Origine : 0x0058C3B0 g_FtObservedAbsoluteData_0058C3B0. */
/** Comparaison avec le fantôme à l'arrivée (1 : le fantôme est devant, 2 : le joueur), écrite et
 *  lue par aucun code. */
int32_t g_race_unread_ghost_comparison;

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"
#define FT_CAR_STATE_AT(index_) \
    ((FtSimCar *)(void *) \
        ((unsigned char *)(uintptr_t)g_car_state_base + ((index_) * FT_CAR_STATE_STRIDE)))
#define FT_CAR_STATE_FROM_OFFSET(offset_) \
    ((FtSimCar *)(void *) \
        ((unsigned char *)(uintptr_t)g_car_state_base + (offset_)))
#define FT_FALLBACK_RANK(index_) \
    g_race_participant_start_order[index_]
#define FT_GHOST_THRESHOLD_WORD(selector_) \
    (*(short *)(void *)((unsigned char *)(uintptr_t)g_ghost_frame_buffer + \
        ((((selector_) << 3) - (selector_)) * 2) + 12))

/* Origine : 0x00440DB0 UpdateRaceParticipantRankings. */
/*
 * Recomputes the two rank/order fields for the current car state table.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_update_race_participant_rankings(void)
{
    /* Local order preserves the closer MSVC 4.2 allocation in this unit. */
    /* Array capacities/overlays follow the original148-byte local frame. */
    FtRaceRankingLocalFramePartial local_frame;
    int32_t participant_index;
    /* Retain the initial local context: removing these counters changes registers. */
    int32_t stack_index;
    int32_t computed_key;
    int32_t first_key;
    int32_t *index_cursor;
    int32_t progress_value;
    int32_t absolute_value;
    int32_t active_delta;
    int sort_outer;
    int32_t current_index;
    int sort_position;
    int current_key;
    int previous_index;
    int previous_key;
    int sort_inner;
    int32_t outer_offset;
    int32_t group_sort_inner;
    int32_t group_sort_outer;
    int inner_offset;
    int group_write_index;
    FtRaceRankingDoubleWords *group_cursor;
    int32_t outer_index;
    int32_t table_index;
    int32_t fallback_offset;
    int32_t threshold_selector;
    int participant_count;
    int threshold_value;
    int32_t stack_byte_offset;
    double previous_group_value;
    double current_group_value;
    uint32_t current_high;
    uint32_t previous_low;
    unsigned char *progress_cursor;
    uint32_t previous_high;
    int32_t inner_index;
    uint32_t current_low;
    FtSimCar *outer_participant;
    FtSimCar *participant;
    FtSimCar *inner_participant;

    participant_count = g_sim_active_car_count;
    g_race_frame_counter = 0;
    participant_index = 0;

    if (participant_count > participant_index) {
        stack_index = 0;
        stack_byte_offset = 0;
        progress_cursor = (unsigned char *)(uintptr_t)g_car_state_base + 884;
        do {
            if (((FtSimCar *)(void *)(progress_cursor - 884))->has_finished == 0) {
                progress_value = g_sim_track_segment_count + 10;
                progress_value *= ((FtSimCar *)(void *)(progress_cursor - 884))->laps_completed;
                absolute_value = abs(((FtSimCar *)(void *)(progress_cursor - 884))->track_segment);
                computed_key = ((FtSimCar *)(void *)(progress_cursor - 884))->frames_on_segment +
                    ((progress_value + absolute_value) * 30);
                *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;

                computed_key = g_sim_track_segment_count;
                if ((computed_key / 4) <= absolute_value &&
                        ((FtSimCar *)(void *)(progress_cursor - 884))->lap_quarter == 0) {
                    progress_value += progress_value;
                    computed_key = ((FtSimCar *)(void *)(progress_cursor - 884))->frames_on_segment + ((progress_value * 3) * 5);
                    *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                }
            } else {
                if (g_race_game_mode != 3) {
                    active_delta = g_sim_active_car_count - ((FtSimCar *)(void *)(progress_cursor - 884))->finish_position;
                    computed_key = active_delta + active_delta * 4;
                    progress_value = g_sim_track_segment_count + 10;
                    progress_value *= ((FtSimCar *)(void *)(progress_cursor - 884))->laps_completed;
                    computed_key = ((FtSimCar *)(void *)(progress_cursor - 884))->frames_on_segment +
                        ((progress_value + computed_key * 2) * 30);
                    *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                    /* The literal preserves FLD time / FCOMP limit and the
                     * original unordered path; the external byte view does not. */
                    if (!(g_ghost_frame_time >= 250.0)) {
                        computed_key -= 11;
                        *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                    }
                } else {
                    progress_value = g_sim_track_segment_count + 10;
                    progress_value *= ((FtSimCar *)(void *)(progress_cursor - 884))->laps_completed;
                    computed_key = ((FtSimCar *)(void *)(progress_cursor - 884))->finish_position;
                    computed_key = computed_key + computed_key * 4;
                    computed_key += computed_key;
                    progress_value -= computed_key;
                    computed_key = ((FtSimCar *)(void *)(progress_cursor - 884))->frames_on_segment + (progress_value * 30);
                    *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                }
            }

            *(int32_t *)((unsigned char *)local_frame.index_stack + stack_byte_offset) = participant_index;
            stack_index++;
            stack_byte_offset += 4;
            progress_cursor += FT_CAR_STATE_STRIDE;
            participant_index++;
        } while (g_sim_active_car_count > participant_index);
    }

    participant_count = g_sim_active_car_count;
    if (participant_count > 1) {
        sort_outer = participant_count - 1;
        while (sort_outer >= 0) {
            if (sort_outer >= 1) {
                stack_byte_offset = 4;
                sort_inner = sort_outer;
                do {
                    previous_key = *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset - 4);
                    current_key = *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset);
                    if (previous_key < current_key) {
                        current_index = *(int32_t *)((unsigned char *)local_frame.index_stack + stack_byte_offset);
                        *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = previous_key;
                        previous_index = *(int32_t *)((unsigned char *)local_frame.index_stack + stack_byte_offset - 4);
                        *(int32_t *)((unsigned char *)local_frame.key_stack + stack_byte_offset - 4) = current_key;
                        *(int32_t *)((unsigned char *)local_frame.index_stack + stack_byte_offset) = previous_index;
                        *(int32_t *)((unsigned char *)local_frame.index_stack + stack_byte_offset - 4) = current_index;
                    }
                    stack_byte_offset += 4;
                } while (--sort_inner != 0);
            }
            sort_outer--;
        }
    }

    sort_position = 0;
    if (g_sim_active_car_count > 0) {
        do {
            participant = FT_CAR_STATE_AT(local_frame.index_stack[sort_position]);
            participant->race_position = sort_position + 1;
            sort_position++;
        } while (g_sim_active_car_count > sort_position);
    }

    outer_index = 0;
    if (g_sim_active_car_count > 0) {
        outer_offset = 0;
        do {
            outer_participant = FT_CAR_STATE_FROM_OFFSET(outer_offset);
            if (outer_participant->has_finished == 1) {
                inner_index = outer_index + 1;
                if (g_sim_active_car_count > inner_index) {
                    inner_offset = inner_index * FT_CAR_STATE_STRIDE;
                    do {
                        /* Keep the two observed base reads distinct. The
                         * finished outer pointer then holds the copy base. */
                        inner_participant = (FtSimCar *)
                            ((unsigned char *)g_car_state_base + inner_offset);
                        if (inner_participant->has_finished == 1) {
                            outer_participant = (FtSimCar *)(uintptr_t)g_car_state_base;
                            if (((FtSimCar *)
                                 ((unsigned char *)outer_participant + outer_offset))->finish_position ==
                                    inner_participant->finish_position) {
                                /* Three cursors retain the raw double-word copies. */
                                table_index = 0;
                                if (g_sim_active_car_count > 0) {
                                    group_cursor = local_frame.group_value_stack;
                                    index_cursor = local_frame.index_stack;
                                    progress_cursor = (unsigned char *)&outer_participant->race_time_s;
                                    do {
                                        current_high = ((uint32_t *)progress_cursor)[1];
                                        current_low = ((uint32_t *)progress_cursor)[0];
                                        group_cursor->words.high = current_high;
                                        *index_cursor = table_index;
                                        group_cursor->words.low = current_low;
                                        progress_cursor += FT_CAR_STATE_STRIDE;
                                        index_cursor++;
                                        group_cursor++;
                                        table_index++;
                                    } while (g_sim_active_car_count > table_index);
                                }

                                group_sort_outer = g_sim_active_car_count - 1;
                                while (group_sort_outer >= 0) {
                                    if (group_sort_outer > 0) {
                                        index_cursor = &local_frame.index_stack[0];
                                        group_cursor = &local_frame.group_value_stack[1];
                                        group_sort_inner = group_sort_outer;
                                        do {
                                            previous_group_value = group_cursor[-1].value;
                                            current_group_value = group_cursor[0].value;
                                            if (!(current_group_value >= previous_group_value)) {
                                                previous_high = group_cursor[-1].words.high;
                                                previous_low = group_cursor[-1].words.low;
                                                previous_index = index_cursor[0];
                                                current_high = group_cursor[0].words.high;
                                                group_cursor[-1].words.high = current_high;
                                                current_low = group_cursor[0].words.low;
                                                group_cursor[-1].words.low = current_low;
                                                current_index = index_cursor[1];
                                                index_cursor[0] = current_index;
                                                group_cursor[0].words.high = previous_high;
                                                group_cursor[0].words.low = previous_low;
                                                index_cursor[1] = previous_index;
                                            }
                                            ++index_cursor;
                                            ++group_cursor;
                                        } while (--group_sort_inner != 0);
                                    }
                                    group_sort_outer--;
                                }

                                group_write_index = 0;
                                if (g_sim_active_car_count > 0) {
                                    do {
                                        participant = FT_CAR_STATE_AT(local_frame.index_stack[group_write_index]);
                                        participant->finish_position = group_write_index + 1;
                                        group_write_index++;
                                    } while (g_sim_active_car_count > group_write_index);
                                }
                            }
                        }

                        inner_offset += FT_CAR_STATE_STRIDE;
                        inner_index++;
                    } while (g_sim_active_car_count > inner_index);
                }
            }

            outer_offset += FT_CAR_STATE_STRIDE;
            outer_index++;
        } while (g_sim_active_car_count > outer_index);
    }

    if (!(g_ghost_frame_time >= 250.0)) {
        participant = FT_CAR_STATE_AT(0);
        fallback_offset = 0;
        if (participant->has_finished == 0) {
            table_index = 0;
            if (g_sim_active_car_count > 0) {
                do {
                    participant = FT_CAR_STATE_FROM_OFFSET(fallback_offset);
                    participant->race_position = FT_FALLBACK_RANK(table_index) + 1;
                    table_index++;
                    fallback_offset += FT_CAR_STATE_STRIDE;
                } while (g_sim_active_car_count > table_index);
            }
        }
    }

    if (g_race_is_ghost_car_enabled == 1) {
        participant = FT_CAR_STATE_AT(0);
        if (participant->has_finished == 0) {
            threshold_selector = g_ghost_frame_cursor;
            threshold_value = FT_GHOST_THRESHOLD_WORD(threshold_selector);
            first_key = local_frame.key_stack[0];
            participant = FT_CAR_STATE_AT(0);
            if (threshold_value > first_key) {
                participant->race_position = 2;
                g_race_unread_ghost_comparison = 1;
                return;
            }
            participant->race_position = 1;
            g_race_unread_ghost_comparison = 2;
        }
    }
}
#undef FT_CAR_STATE_AT
#undef FT_CAR_STATE_FROM_OFFSET
#undef FT_FALLBACK_RANK
#undef FT_GHOST_THRESHOLD_WORD
#define FT_SELECTION_MODE g_race_game_mode
#define FT_RACE_ELAPSED_SECONDS g_race_elapsed_seconds
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_CAR_STATE_BASE g_car_state_base

/* Origine : 0x004411E0 UpdateEligibleCarRaceTimes. */
/*
 * Update race time and time since lap_start_race_time_s for eligible active cars.
 * Parameters: none. Returns: nothing.
 * Keep both mode tests and repeated base reads in original source order.
 */
void ft_app_update_eligible_car_race_times(void)
{
    FtSimCar *car;
    int32_t car_index;

    for (car_index = 0; car_index < FT_ACTIVE_CAR_COUNT; ++car_index) {
        if ((FT_SELECTION_MODE != 3 &&
             ((FtSimCar *)FT_CAR_STATE_BASE)[car_index].laps_completed < 3) ||
            (FT_SELECTION_MODE == 3 &&
             ((FtSimCar *)FT_CAR_STATE_BASE)[car_index].has_finished == 0)) {
            car = &((FtSimCar *)FT_CAR_STATE_BASE)[car_index];
            if (car->has_finished == 0) {
                car->race_time_s = FT_RACE_ELAPSED_SECONDS;
                ((FtSimCar *)FT_CAR_STATE_BASE)[car_index].lap_time_s =
                    FT_RACE_ELAPSED_SECONDS -
                    ((FtSimCar *)FT_CAR_STATE_BASE)[car_index].lap_start_race_time_s;
            }
        }
    }
}
#undef FT_SELECTION_MODE
#undef FT_RACE_ELAPSED_SECONDS
#undef FT_ACTIVE_CAR_COUNT
#undef FT_CAR_STATE_BASE
