#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_update_race_participant_rankings and ft_app_update_eligible_car_race_times
 * (0x00440DB0-0x00441285). Separate original file: format_race_time lies
 * before it and timed_messages after it. The routines without constants after
 * it stay with it (no evidence either way).
 */
#include "application/update_race_participant_rankings.h"
#include "reconstruction/global_data_links.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Keep the extent check at the former array definition: it also preserves
 * the following ranking routine's MSVC declaration context. */

/* Origine : 0x0058C3B0 g_FtObservedAbsoluteData_0058C3B0. */
/** Comparaison avec le fantôme à l'arrivée (1 : le fantôme est devant, 2 : le joueur), écrite et
 *  lue par aucun code. */
uint8_t g_race_unread_ghost_comparison[4];

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
#define FT_LONG_IN(block_) (*(long *)(void *)(block_))
#define FT_CAR_STATE_AT(index_) \
    ((FtRaceRankingCarStatePartial *)(void *) \
        ((unsigned char *)(uintptr_t)g_car_state_base + ((index_) * FT_CAR_STATE_STRIDE)))
#define FT_CAR_STATE_FROM_OFFSET(offset_) \
    ((FtRaceRankingCarStatePartial *)(void *) \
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
    long participant_index;
    /* Retain the initial local context: removing these counters changes registers. */
    long stack_index;
    long computed_key;
    long first_key;
    long *index_cursor;
    long progress_value;
    long absolute_value;
    long active_delta;
    int sort_outer;
    long current_index;
    int sort_position;
    int current_key;
    int previous_index;
    int previous_key;
    int sort_inner;
    long outer_offset;
    long group_sort_inner;
    long group_sort_outer;
    int inner_offset;
    int group_write_index;
    FtRaceRankingDoubleWords *group_cursor;
    long outer_index;
    long table_index;
    long fallback_offset;
    long threshold_selector;
    int participant_count;
    int threshold_value;
    long stack_byte_offset;
    double previous_group_value;
    double current_group_value;
    unsigned long current_high;
    unsigned long previous_low;
    unsigned char *progress_cursor;
    unsigned long previous_high;
    long inner_index;
    unsigned long current_low;
    FtRaceRankingCarStatePartial *outer_participant;
    FtRaceRankingCarStatePartial *participant;
    FtRaceRankingCarStatePartial *inner_participant;

    participant_count = g_sim_active_car_count;
    g_race_frame_counter = 0;
    participant_index = 0;

    if (participant_count > participant_index) {
        stack_index = 0;
        stack_byte_offset = 0;
        progress_cursor = (unsigned char *)(uintptr_t)g_car_state_base + 884;
        do {
            if (((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->active_flag_528 == 0) {
                progress_value = g_FtRaceParticipantCountByOffset5287F8 + 10;
                progress_value *= ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->progress_scale_374;
                absolute_value = abs(((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->signed_progress_offset_364);
                computed_key = ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->key_base_608 +
                    ((progress_value + absolute_value) * 30);
                *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;

                computed_key = g_FtRaceParticipantCountByOffset5287F8;
                if ((computed_key / 4) <= absolute_value &&
                        ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->inactive_skip_flag_378 == 0) {
                    progress_value += progress_value;
                    computed_key = ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->key_base_608 + ((progress_value * 3) * 5);
                    *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                }
            } else {
                if (g_FtCdTrackSelectionByOffset527F6C != 3) {
                    active_delta = g_sim_active_car_count - ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->second_rank_or_group_3a0;
                    computed_key = active_delta + active_delta * 4;
                    progress_value = g_FtRaceParticipantCountByOffset5287F8 + 10;
                    progress_value *= ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->progress_scale_374;
                    computed_key = ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->key_base_608 +
                        ((progress_value + computed_key * 2) * 30);
                    *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                    /* The literal preserves FLD time / FCOMP limit and the
                     * original unordered path; the external byte view does not. */
                    if (!(g_ghost_frame_time >= 250.0)) {
                        computed_key -= 11;
                        *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                    }
                } else {
                    progress_value = g_FtRaceParticipantCountByOffset5287F8 + 10;
                    progress_value *= ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->progress_scale_374;
                    computed_key = ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->second_rank_or_group_3a0;
                    computed_key = computed_key + computed_key * 4;
                    computed_key += computed_key;
                    progress_value -= computed_key;
                    computed_key = ((FtRaceRankingCarStatePartial *)(void *)(progress_cursor - 884))->key_base_608 + (progress_value * 30);
                    *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = computed_key;
                }
            }

            *(long *)((unsigned char *)local_frame.index_stack + stack_byte_offset) = participant_index;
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
                    previous_key = *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset - 4);
                    current_key = *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset);
                    if (previous_key < current_key) {
                        current_index = *(long *)((unsigned char *)local_frame.index_stack + stack_byte_offset);
                        *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset) = previous_key;
                        previous_index = *(long *)((unsigned char *)local_frame.index_stack + stack_byte_offset - 4);
                        *(long *)((unsigned char *)local_frame.key_stack + stack_byte_offset - 4) = current_key;
                        *(long *)((unsigned char *)local_frame.index_stack + stack_byte_offset) = previous_index;
                        *(long *)((unsigned char *)local_frame.index_stack + stack_byte_offset - 4) = current_index;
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
            participant->first_rank_39c = sort_position + 1;
            sort_position++;
        } while (g_sim_active_car_count > sort_position);
    }

    outer_index = 0;
    if (g_sim_active_car_count > 0) {
        outer_offset = 0;
        do {
            outer_participant = FT_CAR_STATE_FROM_OFFSET(outer_offset);
            if (outer_participant->active_flag_528 == 1) {
                inner_index = outer_index + 1;
                if (g_sim_active_car_count > inner_index) {
                    inner_offset = inner_index * FT_CAR_STATE_STRIDE;
                    do {
                        /* Keep the two observed base reads distinct. The
                         * finished outer pointer then holds the copy base. */
                        inner_participant = (FtRaceRankingCarStatePartial *)
                            ((unsigned char *)(uintptr_t)
                             *(FtAddress32 *)&g_car_state_base + inner_offset);
                        if (inner_participant->active_flag_528 == 1) {
                            outer_participant = (FtRaceRankingCarStatePartial *)(uintptr_t)g_car_state_base;
                            if (((FtRaceRankingCarStatePartial *)
                                 ((unsigned char *)outer_participant + outer_offset))->second_rank_or_group_3a0 ==
                                    inner_participant->second_rank_or_group_3a0) {
                                /* Three cursors retain the raw double-word copies. */
                                table_index = 0;
                                if (g_sim_active_car_count > 0) {
                                    group_cursor = local_frame.group_value_stack;
                                    index_cursor = local_frame.index_stack;
                                    progress_cursor = (unsigned char *)&outer_participant->group_sort_value_3a4;
                                    do {
                                        current_high = ((unsigned long *)progress_cursor)[1];
                                        current_low = ((unsigned long *)progress_cursor)[0];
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
                                        participant->second_rank_or_group_3a0 = group_write_index + 1;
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
        if (participant->active_flag_528 == 0) {
            table_index = 0;
            if (g_sim_active_car_count > 0) {
                do {
                    participant = FT_CAR_STATE_FROM_OFFSET(fallback_offset);
                    participant->first_rank_39c = FT_FALLBACK_RANK(table_index) + 1;
                    table_index++;
                    fallback_offset += FT_CAR_STATE_STRIDE;
                } while (g_sim_active_car_count > table_index);
            }
        }
    }

    if (g_race_is_ghost_car_enabled == 1) {
        participant = FT_CAR_STATE_AT(0);
        if (participant->active_flag_528 == 0) {
            threshold_selector = (*(long *)(g_track_region_name + 0x14));
            threshold_value = FT_GHOST_THRESHOLD_WORD(threshold_selector);
            first_key = local_frame.key_stack[0];
            participant = FT_CAR_STATE_AT(0);
            if (threshold_value > first_key) {
                participant->first_rank_39c = 2;
                FT_LONG_IN(g_race_unread_ghost_comparison) = 1;
                return;
            }
            participant->first_rank_39c = 1;
            FT_LONG_IN(g_race_unread_ghost_comparison) = 2;
        }
    }
}
#undef FT_LONG_IN
#undef FT_CAR_STATE_AT
#undef FT_CAR_STATE_FROM_OFFSET
#undef FT_FALLBACK_RANK
#undef FT_GHOST_THRESHOLD_WORD
#define FT_SELECTION_MODE g_FtCdTrackSelectionByOffset527F6C
#define FT_RACE_ELAPSED_SECONDS g_race_elapsed_seconds
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_CAR_STATE_BASE g_car_state_base

/* Origine : 0x004411E0 UpdateEligibleCarRaceTimes. */
/*
 * Update race time and time since field_3d4 for eligible active cars.
 * Parameters: none. Returns: nothing.
 * Keep both mode tests and repeated base reads in original source order.
 */
void ft_app_update_eligible_car_race_times(void)
{
    FtCarStatePartial *car;
    long car_index;

    for (car_index = 0; car_index < FT_ACTIVE_CAR_COUNT; ++car_index) {
        if ((FT_SELECTION_MODE != 3 &&
             ((FtCarStatePartial *)FT_CAR_STATE_BASE)[car_index].field_374 < 3) ||
            (FT_SELECTION_MODE == 3 &&
             ((FtCarStatePartial *)FT_CAR_STATE_BASE)[car_index].state_flag_528 == 0)) {
            car = &((FtCarStatePartial *)FT_CAR_STATE_BASE)[car_index];
            if (car->state_flag_528 == 0) {
                car->race_time_3a4 = FT_RACE_ELAPSED_SECONDS;
                ((FtCarStatePartial *)FT_CAR_STATE_BASE)[car_index].elapsed_from_3d4_3ac =
                    FT_RACE_ELAPSED_SECONDS -
                    ((FtCarStatePartial *)FT_CAR_STATE_BASE)[car_index].field_3d4;
            }
        }
    }
}
#undef FT_SELECTION_MODE
#undef FT_RACE_ELAPSED_SECONDS
#undef FT_ACTIVE_CAR_COUNT
#undef FT_CAR_STATE_BASE
