/**
 * @file update_car_heading_alignment_counter.c
 * @brief Compteur d'alignement du cap d'une voiture (0x0043EF10).
 *
 * Fichier d'origine à part. Limite : 1,5707963267949 répété avec
 * update_active_car_input_and_audio (après).
 */
#include "game/simulation/update_car_heading_alignment_counter.h"
#include "game/math/game_math.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"



/* Origine : 0x0043EF10 UpdateCarHeadingAlignmentCounter. */
/**
 * @brief Avance le compteur d'alignement du cap d'une voiture
 *        (voir update_car_heading_alignment_counter.h).
 */
void ft_sim_update_car_heading_alignment_counter(
    int32_t car_index,
    double adjustment)
{
    int32_t direction_index;
    double target_heading;

    direction_index = FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].track_segment;
    target_heading =
        (direction_index >= 0) ?
            FT_CAR_HEADING_ALIGNMENT_TRACK_DIRECTION_RECORDS[direction_index].forward_heading_rad -
                1.5707963267949 :
            FT_CAR_HEADING_ALIGNMENT_TRACK_DIRECTION_RECORDS[abs(direction_index)].reverse_heading_rad -
                1.5707963267949;
    target_heading =
        ft_math_wrap_to_period(
            target_heading, 6.2831853071796);

    target_heading = fabs(
        target_heading - ft_math_wrap_to_period(
            FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].heading_rad,
            6.2831853071796));

    /* Literal thresholds make MSVC compare the stored angle first, as in original. */
    if (target_heading > 2.0943951023932 &&
        target_heading < 4.1887902047864) {
        int32_t *alignment_counter;

        alignment_counter =
            &FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].wrong_way_frames;
        *alignment_counter =
            (int32_t)((double)*alignment_counter + adjustment);
        if (FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].wrong_way_frames > 120) {
            FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].wrong_way_frames = 120;
        }
    } else {
        int32_t *alignment_counter;

        alignment_counter =
            &FT_CAR_HEADING_ALIGNMENT_CAR_HEADING_RECORDS[car_index].wrong_way_frames;
        if (*alignment_counter > 0) {
            *alignment_counter =
                (int32_t)((double)*alignment_counter - adjustment);
        }
    }
}
