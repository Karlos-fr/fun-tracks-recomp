/*
 * ft_sim_change_car_mesh_for_state (0x00426B40): an original source file of its own.
 * Boundary with the previous file (update_car_race_state): 50.0 at 0x00479D80 and
 * 0x00479C48; 20.0 at 0x00479D88 and 0x00479C70; 0.25 at 0x00479D90 and 0x00479C88.
 * Boundary with the next file (update_car_track_collision_state): 0.5 at 0x00479DF0 and
 * 0x00479E08.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/change_car_mesh_for_state.h"
#include "reconstruction/global_data_links.h"
#include "simulation/update_car_track_collision_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* change car mesh for state */
/* Four-point terrain sampling and car mesh/state effects.
 */

/* The caller copies the first 64 bytes of each spatial query result. */

/* Indexed views preserve the existing owners; their total extents are unknown. */

/* Origine : 0x00426B40 ChangeCarMeshForState. */
/* Sample four car-relative points and update terrain, lap and mesh state.
 * Parameters: car_index, active car index; state_value, observed state code.
 * Returns: nothing.
 */
void ft_sim_change_car_mesh_for_state(long car_index, long state_value)
{
    double negative_height_sum;
    double last_height_sum;
    double first_height_sum;
    double inner_height_sum;
    double outer_height_sum;
    double heights[4];
    FtMeshSurfaceRecord26B40 records[4];
    double *height;
    FtMeshSurfaceRecord26B40 *record;
    FtMeshSurfaceRecord26B40 *probe;
    FtMeshSurfaceRecord26B40 *extra_probe;
    unsigned char *car;
    unsigned char *other_car;
    unsigned char *participant;
    long car_offset;
    long coordinate_offset;
    long surface_offset;
    long point;
    long word;
    long lap;
    long quarter;
    long absolute_heading;
    long changed_heading;
    long equal_headings;
    long participant_offset;
    long body_offset;
    long model;
    long wheel;
    long row;
    long *mesh;
    long *source;
    long *destination;
    unsigned char *wheel_destination;
    unsigned char *wheel_source;
    long iterations;
    double angle_cos;
    double angle_sin;
    double world_x;
    double world_z;
    double spread;

    /* random * C + C is computed in two steps; MSVC otherwise factors
     * the shared named constant into (random + 1.0) * C. */
    negative_height_sum = 0.0;
    last_height_sum = 0.0;
    first_height_sum = 0.0;
    inner_height_sum = 0.0;
    outer_height_sum = 0.0;
    car_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_CAR_STRIDE_26B40;
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x160) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x150);
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x164) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x154);
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x168) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x158);
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x16c) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x15c);
    FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x150) = -1;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x154) = -1;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x158) = -1;
    FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x15c) = -1;

    surface_offset = car_offset;
    coordinate_offset = car_offset;
    record = records;
    height = heights;
    do {
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        other_car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + coordinate_offset;
        angle_cos = cos(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0xf8));
        angle_sin = sin(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0xf8));
        world_x = (FT_CHANGE_CAR_MESH_FOR_STATE_D(other_car, 0x2fc) * angle_cos -
                   FT_CHANGE_CAR_MESH_FOR_STATE_D(other_car, 0x31c) * angle_sin) * FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x5cc) + FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0);
        world_z = (FT_CHANGE_CAR_MESH_FOR_STATE_D(other_car, 0x31c) * angle_cos +
                   FT_CHANGE_CAR_MESH_FOR_STATE_D(other_car, 0x2fc) * angle_sin) * FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x5cc) + FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10);
        probe = BuildCarCollisionSpatialObject412F00((long)world_x,
                        (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) + 50.0), (long)world_z);
        if (height == heights && (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0xc)) == 1) {
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            extra_probe = ft_sim_update_car_track_collision_state((long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0),
                              (long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8), (long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10), -1, 50);
            if (extra_probe->words[0] == 301) state_value = 1;
        }

        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) == 3 && probe->words[14] == 0 &&
                labs(FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x370)) - g_FtRaceParticipantCountByOffset5287F8 == -1 &&
                FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x604) == 0) {
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x374)++;
            FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x378) = 0;
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x374) >= 3 && g_FtCdTrackSelectionByOffset527F6C != 3) {
                FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x528) = 1;
                car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
                FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3a0) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x39c);
                g_FtRaceParticipantProcessingCountByOffset553280++;
                if (car_index == 0 || (car_index == 1 && g_race_is_two_players == 1)) {
                    FT_CHANGE_CAR_MESH_FOR_STATE_DISTANCE_WORD_26B40(0) = 0;
                    FT_CHANGE_CAR_MESH_FOR_STATE_DISTANCE_WORD_26B40(1) = 0;
                    g_car_sound_reference_variant = 3;
                    g_app_observed_car_switch_delay = 100;
                    g_race_finish_banner_timers[car_index] = 0;
                }
            }
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3b8) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3b0);
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3b4) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3ac);
            other_car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            lap = FT_CHANGE_CAR_MESH_FOR_STATE_L(other_car, 0x374);
            if (lap < 4) {
                car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset + lap * 8;
                FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3b8) = FT_CHANGE_CAR_MESH_FOR_STATE_L(other_car, 0x3b0);
                FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3b4) = FT_CHANGE_CAR_MESH_FOR_STATE_L(other_car, 0x3ac);
            }
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3d8) = FT_CHANGE_CAR_MESH_FOR_STATE_TIME_WORD_26B40(1);
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x3d4) = FT_CHANGE_CAR_MESH_FOR_STATE_TIME_WORD_26B40(0);
        }
        if (probe->words[14] != 10000) {
            FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x370) = probe->words[14];
        }

        /* Keep the integer coordinate differences and the x87 term order. */
        *height = (((double)(probe->words[9] - probe->words[6]) -
                      (world_z - (double)probe->words[6])) * (double)probe->words[3] +
                   ((double)(probe->words[7] - probe->words[4]) -
                      (world_x - (double)probe->words[4])) * (double)probe->words[1] +
                   (double)(probe->words[8] - probe->words[5]) * (double)probe->words[2]) /
                      (double)probe->words[2] + (double)probe->words[5];
        /* These four sums are present in the original even though later code
         * only consumes negative_height_sum. */
        if (height > heights + 1) last_height_sum += *height;
        else first_height_sum += *height;
        if (height == heights || height == heights + 3) outer_height_sum += *height;
        else inner_height_sum += *height;
        *record = *probe;
        height++;
        surface_offset += 4;
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + surface_offset, 0x14c) = record->words[0];
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + surface_offset, 0x5d4) = record->words[0];
        /* Identical arms preserve the original discarded floating comparison and
         * the rounding store of the sum; a bare expression is optimized away. */
        if (20.0 - height[-1] > FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 8)) negative_height_sum -= height[-1];
        else negative_height_sum -= height[-1];
        coordinate_offset += 8;
        record++;
    } while (height < heights + 4);

    equal_headings = 0;
    if (records[0].words[14] == records[1].words[14]) equal_headings = 1;
    changed_heading = 0;
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x270) == 1 || FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x278) != 0 || probe->words[0] == -1 ||
            !equal_headings || records[0].words[0] >= 100 || FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x350) == 1) {
        records[0].words[14] = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364);
        records[0].words[15] = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x36c);
    }
    if (records[0].words[14] != 10000) {
        if (records[0].words[14] != FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364)) {
            changed_heading = 1;
            FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x368) = FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364);
        }
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x364) = records[0].words[14];
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x36c) = records[0].words[15];
    }
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (changed_heading == 1) FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x608) = 0;
    else if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x608) < 29) FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x608)++;
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) == 0) {
        absolute_heading = labs(FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364));
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter && absolute_heading < quarter * 2) FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) = 1;
    } else if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) == 1) {
        absolute_heading = labs(FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364));
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter * 2 && absolute_heading < quarter * 3) FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) = 2;
    } else if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) == 2) {
        absolute_heading = labs(FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x364));
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter * 3 && absolute_heading < quarter * 4) FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x378) = 3;
    }
    FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x5fc) = 0;
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x150) >= 0 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x150) < 30 &&
        FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x154) >= 0 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x154) < 30 &&
        FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x158) >= 0 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x158) < 30 &&
        FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x15c) >= 0 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x15c) < 30) {
        FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x148) = (g_car_motion_slot_weights[FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x158)] +
                           g_car_motion_slot_weights[FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x15c)] +
                           g_car_motion_slot_weights[FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x154)] +
                           g_car_motion_slot_weights[FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x150)]) * 0.25;
        participant_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_PARTICIPANT_STRIDE_26B40;
        body_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_BODY_STRIDE_26B40;
        participant = (unsigned char *)g_race_participant_base + participant_offset;
        if (FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 4) != 1) {
            model = FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 0);
            FT_CHANGE_CAR_MESH_FOR_STATE_D((unsigned char *)g_car_motion_base + body_offset, 0xc4) =
                FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x148) * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00492348, model * 8);
            model = FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)g_race_participant_base + participant_offset, 0);
            FT_CHANGE_CAR_MESH_FOR_STATE_D((unsigned char *)g_car_motion_base + body_offset, 0xcc) =
                (FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00492348, model * 8) *
                 FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x148)) *
                FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_004929F8, g_sim_opponent_configuration_index * 8);
        } else {
            FT_CHANGE_CAR_MESH_FOR_STATE_D((unsigned char *)g_car_motion_base + body_offset, 0xc4) =
                FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x148) * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedAbsoluteData_004923A0, 0);
            model = FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)g_race_participant_base + participant_offset, 0);
            FT_CHANGE_CAR_MESH_FOR_STATE_D((unsigned char *)g_car_motion_base + body_offset, 0xcc) =
                FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00499928,
                    (g_sim_vehicle_setup_lookup_table[model] + g_sim_opponent_configuration_index * 11) * 8) *
                FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x148) * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedAbsoluteData_004923A0, 0);
        }
    }
    car_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_CAR_STRIDE_26B40;
    for (point = 0; point < 4; point++) {
        for (word = 0; word < 16; word++) {
            car_offset += 4;
            FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x16c) = records[point].words[word];
        }
    }
    car_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_CAR_STRIDE_26B40;
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    /* One double assignment captures the base for both original MOV words. */
    FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x128) = FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x120);
    FT_CHANGE_CAR_MESH_FOR_STATE_D(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x120) = negative_height_sum * 0.25;

    if (state_value == -1) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x354) = 1;
        g_FtDynamicEffectCommand[0] = 3;
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        g_FtDynamicEffectCommand[1] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x48) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x50) * 1024.0);
        g_FtDynamicEffectCommand[4] = car_index;
        g_FtDynamicEffectCommand[7] = 1;
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    /* The -2 and -3 branches each spell out the same effect command; MSVC merges
     * the identical tails into one block (jmp after the -2 header), which is the
     * original flow. A shared `else if (-2 || -3)` adds two jumps. */
    } else if (state_value == -2) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x358) = 1;
        g_FtDynamicEffectCommand[0] = 7;
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        g_FtDynamicEffectCommand[1] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x48) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x50) * 1024.0);
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        g_FtDynamicEffectCommand[4] = car_index;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    } else if (state_value == -3) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x35c) = 1;
        g_FtDynamicEffectCommand[0] = 10;
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        g_FtDynamicEffectCommand[1] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x48) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x50) * 1024.0);
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        g_FtDynamicEffectCommand[4] = car_index;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }

    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (state_value == 1 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x270) == 0 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x554) == 0) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x554) = 1;
        iterations = 1;
        do {
            g_FtDynamicEffectCommand[0] = 5;
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            g_FtDynamicEffectCommand[1] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)(FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10) * 1024.0);
            g_FtDynamicEffectCommand[4] = (long)((ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            spread = ft_math_draw_random_unit() * 3.0;
            g_FtDynamicEffectCommand[5] = (long)((spread + 3.0) * 1024.0);
            g_FtDynamicEffectCommand[6] = (long)((ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_FtDynamicEffectCommand[9] = 0;
            g_FtDynamicEffectCommand[10] = 0;
            g_FtDynamicEffectCommand[11] = 0;
            g_FtDynamicEffectCommand[7] = 1024;
            g_FtDynamicEffectCommand[8] = -460;
            g_FtDynamicEffectCommand[12] = (long)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_FtDynamicEffectCommand[13] = (long)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_FtDynamicEffectCommand[14] = (long)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_FtDynamicEffectCommand[15] = 0;
            g_FtDynamicEffectCommand[17] = 0;
            g_FtDynamicEffectCommand[18] = 0;
            g_FtDynamicEffectCommand[16] = 1;
            g_FtDynamicEffectCommand[19] = 30;
            ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        } while (--iterations);
    }
    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (state_value == 2 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x270) == 0 && FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) - FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x120) < 50.0 &&
            g_FtObservedAbsoluteData_005A20D0 == 0) {
        ft_sound_start_positional_sound(1, 0, 8, 0, 65536, 22000, 0,
                            (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0), (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10));
        g_FtObservedAbsoluteData_005A20D0 = 15;
    }
    if (g_FtObservedAbsoluteData_005A20D0 > 0) g_FtObservedAbsoluteData_005A20D0--;

    if ((state_value == 3 && FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x558) == 0) ||
        (FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x55c) == 0 &&
         FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x560) == 1)) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x55c) = 1;
        participant_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_PARTICIPANT_STRIDE_26B40;
        if (FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)g_race_participant_base + participant_offset, 4) != 2 || car_index == 0) {
            FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x560) = 1;
        }
        FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x558) = 1;
        model = FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)g_race_participant_base + participant_offset, 0);
        mesh = (long *)(&g_car_mesh_asset_table_anchor)[model];
        source = mesh;
        destination = (long *)(void *)((unsigned char *)g_car_mesh_buffer_anchor + car_index * 8000);
        word = 0;
        while (word < mesh[0] * 3 + mesh[1] * 11 + 2) {
            *destination++ = *source++;
            word++;
        }
        point = 0;
        source = mesh + 2;
        destination = (long *)(void *)((unsigned char *)g_car_mesh_buffer_anchor + car_index * 8000 + 8);
        while (point < mesh[0]) {
            destination[0] = (long)((double)source[0] * 1.2);
            destination[1] = (long)((double)source[1] * 0.2);
            destination[2] = (long)((double)source[2] * 1.6);
            source += 3;
            destination += 3;
            point++;
        }
        if (ft_scene_initialize_spatial_object((unsigned char *)g_car_world_object_base + car_index * 32,
                                    (unsigned char *)g_car_mesh_buffer_anchor + car_index * 8000, 1,
                                    (unsigned short)(car_index + 100), 0, -1, 0)) {
            ft_diag_debug_log("Error while changing car mesh\n");
        }
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        ft_sound_start_positional_sound(0, 2, 6, 0, 36864, 22000, 0,
                            (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0), (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10));
    }

    car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
    if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x558) > 0) {
        FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x558)++;
        car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
        if (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x558) >= 200 || (FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x55c) == 1 && FT_CHANGE_CAR_MESH_FOR_STATE_L(car, 0x560) == 0)) {
            participant_offset = car_index * FT_CHANGE_CAR_MESH_FOR_STATE_PARTICIPANT_STRIDE_26B40;
            model = FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)g_race_participant_base + participant_offset, 0);
            if (ft_scene_initialize_spatial_object((unsigned char *)g_car_world_object_base + car_index * 32,
                                        (void *)(&g_car_mesh_asset_table_anchor)[model], 1,
                                        (unsigned short)(car_index + 100), 0, -1, 0)) {
                ft_diag_debug_log("Error while changing car mesh\n");
            }
            participant = (unsigned char *)g_race_participant_base + participant_offset;
            wheel_destination = (g_FtObservedAbsoluteData_005537D0 + 8) + car_index * 8320;
            for (wheel = 0; wheel < 4; wheel++) {
                model = FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 0);
                row = model * 4 + wheel;
                wheel_source = (unsigned char *)g_ghost_wheel_mesh_table_anchor[row] + 8;
                destination = (long *)(void *)wheel_destination;
                point = 0;
                while (point < (*(long *)(void *)((unsigned char *)(((unsigned char *)(g_sim_car_mesh_point_table))) + (row * 12)))) {
                    model = FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 0);
                    row = model * 4 + wheel;
                    destination[0] = (*(long *)(void *)(((uint8_t *)&g_race_wheel_offsets_x[0]) + (row * 4))) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 0);
                    destination[1] = FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 4);
                    model = FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 0);
                    row = model * 4 + wheel;
                    destination[2] = (*(long *)(void *)(((uint8_t *)&g_race_wheel_offsets_z[0]) + (row * 4))) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 8);
                    wheel_source += 12;
                    destination += 3;
                    point++;
                    model = FT_CHANGE_CAR_MESH_FOR_STATE_L(participant, 0);
                    row = model * 4 + wheel;
                }
                wheel_destination += 2080;
            }
            FT_CHANGE_CAR_MESH_FOR_STATE_L(FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset, 0x558) = 0;
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            ft_sound_start_positional_sound(0, 2, 7, 0, 36864, 22000, 0,
                                (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0), (float)(long)FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10));
        }
        if ((long)(ft_math_draw_random_unit() * 6.0) == 0) {
            g_FtDynamicEffectCommand[0] = 1;
            angle_cos = ft_math_draw_random_unit() * 50.0;
            car = FT_CHANGE_CAR_MESH_FOR_STATE_CAR_BASE_26B40 + car_offset;
            g_FtDynamicEffectCommand[1] = (long)((angle_cos + FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0) - 25.0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)((FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 8) + 10.0) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)((ft_math_draw_random_unit() * 50.0 + FT_CHANGE_CAR_MESH_FOR_STATE_D(car, 0x10) - 25.0) * 1024.0);
            g_FtDynamicEffectCommand[4] = (long)((ft_math_draw_random_unit() - 0.5) * 1024.0);
            g_FtDynamicEffectCommand[5] = (long)((ft_math_draw_random_unit() + 1.0) * 1024.0);
            g_FtDynamicEffectCommand[6] = (long)((ft_math_draw_random_unit() - 0.5) * 1024.0);
            g_FtDynamicEffectCommand[8] = 0;
            g_FtDynamicEffectCommand[7] = 1024;
            g_FtDynamicEffectCommand[9] = 5;
            g_FtDynamicEffectCommand[10] = 3072;
            g_FtDynamicEffectCommand[11] = 102;
            spread = ft_math_draw_random_unit() * 150.0;
            g_FtDynamicEffectCommand[12] = (long)((spread + 150.0) * 1024.0);
            spread = ft_math_draw_random_unit() * 3.0;
            g_FtDynamicEffectCommand[13] = (long)((spread + 3.0) * 1024.0);
            g_FtDynamicEffectCommand[15] = 0;
            g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
            g_FtDynamicEffectCommand[16] = 0;
            g_FtDynamicEffectCommand[17] = 0;
            g_FtDynamicEffectCommand[18] = 0;
            g_FtDynamicEffectCommand[19] = 0;
            g_FtDynamicEffectCommand[20] = 0;
            g_FtDynamicEffectCommand[22] = 50;
            g_FtDynamicEffectCommand[21] = 0;
            ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        }
    }
}

