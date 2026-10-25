/*
 * ft_sim_change_car_mesh_for_state (0x00426B40): an original source file of its own.
 * Boundary with the previous file (update_car_race_state): 50.0 at 0x00479D80 and
 * 0x00479C48; 20.0 at 0x00479D88 and 0x00479C70; 0.25 at 0x00479D90 and 0x00479C88.
 * Boundary with the next file (update_car_track_collision_state): 0.5 at 0x00479DF0 and
 * 0x00479E08.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/change_car_mesh_for_state.h"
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
    FtSimTrackContact records[4];
    double *height;
    FtSimTrackContact *record;
    FtSimTrackContact *probe;
    FtSimTrackContact *extra_probe;
    FtSimCar *car;
    long probe_index;
    long point;
    long word;
    long lap;
    long quarter;
    long absolute_heading;
    long changed_heading;
    long equal_headings;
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
    car = FT_SIM_CAR(car_index);
    car->previous_wheel_surface_codes[0] = car->wheel_surface_codes[0];
    car = FT_SIM_CAR(car_index);
    car->previous_wheel_surface_codes[1] = car->wheel_surface_codes[1];
    car = FT_SIM_CAR(car_index);
    car->previous_wheel_surface_codes[2] = car->wheel_surface_codes[2];
    car = FT_SIM_CAR(car_index);
    car->previous_wheel_surface_codes[3] = car->wheel_surface_codes[3];
    FT_SIM_CAR(car_index)->wheel_surface_codes[0] = -1;
    FT_SIM_CAR(car_index)->wheel_surface_codes[1] = -1;
    FT_SIM_CAR(car_index)->wheel_surface_codes[2] = -1;
    FT_SIM_CAR(car_index)->wheel_surface_codes[3] = -1;

    probe_index = 0;
    record = records;
    height = heights;
    do {
        car = FT_SIM_CAR(car_index);
        angle_cos = cos(car->heading_rad);
        angle_sin = sin(car->heading_rad);
        world_x = (car->body_corner_x[probe_index] * angle_cos -
                   car->body_corner_z[probe_index] * angle_sin) * car->probe_spread + car->position_x;
        world_z = (car->body_corner_z[probe_index] * angle_cos +
                   car->body_corner_x[probe_index] * angle_sin) * car->probe_spread + car->position_z;
        probe = BuildCarCollisionSpatialObject412F00((long)world_x,
                        (long)(car->position_y + 50.0), (long)world_z);
        if (height == heights && (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0xc)) == 1) {
            car = FT_SIM_CAR(car_index);
            extra_probe = ft_sim_update_car_track_collision_state((long)car->position_x,
                              (long)car->position_y, (long)car->position_z, -1, 50);
            if (extra_probe->surface_code == 301) state_value = 1;
        }

        car = FT_SIM_CAR(car_index);
        if (car->lap_quarter == 3 && probe->track_segment == 0 &&
                labs(car->sampled_track_segment) - g_FtRaceParticipantCountByOffset5287F8 == -1 &&
                car->is_qualified == 0) {
            car->laps_completed++;
            FT_SIM_CAR(car_index)->lap_quarter = 0;
            car = FT_SIM_CAR(car_index);
            if (car->laps_completed >= 3 && g_FtCdTrackSelectionByOffset527F6C != 3) {
                car->has_finished = 1;
                car = FT_SIM_CAR(car_index);
                car->finish_position = car->race_position;
                g_FtRaceParticipantProcessingCountByOffset553280++;
                if (car_index == 0 || (car_index == 1 && g_FtRaceModeByOffset55306C == 1)) {
                    /* L'original écrit les deux mots du double à zéro. */
                    g_dynamic_world_object_distance_gate_value = 0.0;
                    g_car_sound_reference_variant = 3;
                    g_app_observed_car_switch_delay = 100;
                    g_FtObservedAbsoluteData_00527F40[car_index] = 0;
                }
            }
            /* Le tour terminé devient le dernier tour, puis le tour n (l'original copie
             * les deux mots de chaque double). */
            car = FT_SIM_CAR(car_index);
            car->lap_times_s[0] = car->lap_time_s;
            lap = car->laps_completed;
            if (lap < 4) {
                car->lap_times_s[lap] = car->lap_time_s;
            }
            car->lap_start_race_time_s = g_race_elapsed_seconds;
        }
        if (probe->track_segment != 10000) {
            FT_SIM_CAR(car_index)->sampled_track_segment = probe->track_segment;
        }

        /* Keep the integer coordinate differences and the x87 term order. */
        *height = (((double)(probe->vertices[1][2] - probe->vertices[0][2]) -
                      (world_z - (double)probe->vertices[0][2])) * (double)probe->normal[2] +
                   ((double)(probe->vertices[1][0] - probe->vertices[0][0]) -
                      (world_x - (double)probe->vertices[0][0])) * (double)probe->normal[0] +
                   (double)(probe->vertices[1][1] - probe->vertices[0][1]) * (double)probe->normal[1]) /
                      (double)probe->normal[1] + (double)probe->vertices[0][1];
        /* These four sums are present in the original even though later code
         * only consumes negative_height_sum. */
        if (height > heights + 1) last_height_sum += *height;
        else first_height_sum += *height;
        if (height == heights || height == heights + 3) outer_height_sum += *height;
        else inner_height_sum += *height;
        *record = *probe;
        height++;
        FT_SIM_CAR(car_index)->wheel_surface_codes[probe_index] = record->surface_code;
        FT_SIM_CAR(car_index)->probe_surface_codes[probe_index] = record->surface_code;
        /* Identical arms preserve the original discarded floating comparison and
         * the rounding store of the sum; a bare expression is optimized away. */
        if (20.0 - height[-1] > FT_SIM_CAR(car_index)->position_y) negative_height_sum -= height[-1];
        else negative_height_sum -= height[-1];
        probe_index++;
        record++;
    } while (height < heights + 4);

    equal_headings = 0;
    if (records[0].track_segment == records[1].track_segment) equal_headings = 1;
    changed_heading = 0;
    car = FT_SIM_CAR(car_index);
    if (car->is_airborne == 1 || car->landing_frames != 0 || probe->surface_code == -1 ||
            !equal_headings || records[0].surface_code >= 100 || car->is_just_recovered == 1) {
        records[0].track_segment = car->track_segment;
        records[0].object_kind = car->track_segment_kind;
    }
    if (records[0].track_segment != 10000) {
        if (records[0].track_segment != car->track_segment) {
            changed_heading = 1;
            car->previous_track_segment = car->track_segment;
        }
        FT_SIM_CAR(car_index)->track_segment = records[0].track_segment;
        FT_SIM_CAR(car_index)->track_segment_kind = records[0].object_kind;
    }
    car = FT_SIM_CAR(car_index);
    if (changed_heading == 1) car->frames_on_segment = 0;
    else if (car->frames_on_segment < 29) car->frames_on_segment++;
    car = FT_SIM_CAR(car_index);
    if (car->lap_quarter == 0) {
        absolute_heading = labs(car->track_segment);
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter && absolute_heading < quarter * 2) car->lap_quarter = 1;
    } else if (car->lap_quarter == 1) {
        absolute_heading = labs(car->track_segment);
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter * 2 && absolute_heading < quarter * 3) car->lap_quarter = 2;
    } else if (car->lap_quarter == 2) {
        absolute_heading = labs(car->track_segment);
        quarter = g_FtRaceParticipantCountByOffset5287F8 / 4;
        if (absolute_heading >= quarter * 3 && absolute_heading < quarter * 4) car->lap_quarter = 3;
    }
    FT_SIM_CAR(car_index)->uses_close_probes = 0;
    car = FT_SIM_CAR(car_index);
    if (car->wheel_surface_codes[0] >= 0 && car->wheel_surface_codes[0] < 30 &&
        car->wheel_surface_codes[1] >= 0 && car->wheel_surface_codes[1] < 30 &&
        car->wheel_surface_codes[2] >= 0 && car->wheel_surface_codes[2] < 30 &&
        car->wheel_surface_codes[3] >= 0 && car->wheel_surface_codes[3] < 30) {
        car->grip = (g_car_motion_slot_weights[car->wheel_surface_codes[2]] +
                           g_car_motion_slot_weights[car->wheel_surface_codes[3]] +
                           g_car_motion_slot_weights[car->wheel_surface_codes[1]] +
                           g_car_motion_slot_weights[car->wheel_surface_codes[0]]) * 0.25;
        if (FT_SIM_PARTICIPANT(car_index)->driver_kind != 1) {
            model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            FT_SIM_CAR_BODY(car_index)->grip_coefficient =
                FT_SIM_CAR(car_index)->grip * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00492348, model * 8);
            model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            FT_SIM_CAR_BODY(car_index)->friction_coefficient =
                (FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00492348, model * 8) *
                 FT_SIM_CAR(car_index)->grip) *
                FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_004929F8, g_sim_opponent_configuration_index * 8);
        } else {
            FT_SIM_CAR_BODY(car_index)->grip_coefficient =
                FT_SIM_CAR(car_index)->grip * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedAbsoluteData_004923A0, 0);
            model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            FT_SIM_CAR_BODY(car_index)->friction_coefficient =
                FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedInitializedBlock_00499928,
                    (g_sim_vehicle_setup_lookup_table[model] + g_sim_opponent_configuration_index * 11) * 8) *
                FT_SIM_CAR(car_index)->grip * FT_CHANGE_CAR_MESH_FOR_STATE_D(g_FtObservedAbsoluteData_004923A0, 0);
        }
    }
    /* Les quatre contacts recopiés dans la voiture (l'original copie mot à mot). */
    for (point = 0; point < 4; point++) {
        FT_SIM_CAR(car_index)->wheel_contacts[point] = records[point];
    }
    car = FT_SIM_CAR(car_index);
    car->previous_ground_height = car->ground_height;
    FT_SIM_CAR(car_index)->ground_height = negative_height_sum * 0.25;

    if (state_value == -1) {
        FT_SIM_CAR(car_index)->is_recovering_fall = 1;
        g_FtDynamicEffectCommand[0] = 3;
        car = FT_SIM_CAR(car_index);
        g_FtDynamicEffectCommand[1] = (long)(car->rear_axle_x * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->position_y * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(car->rear_axle_z * 1024.0);
        g_FtDynamicEffectCommand[4] = car_index;
        g_FtDynamicEffectCommand[7] = 1;
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    /* The -2 and -3 branches each spell out the same effect command; MSVC merges
     * the identical tails into one block (jmp after the -2 header), which is the
     * original flow. A shared `else if (-2 || -3)` adds two jumps. */
    } else if (state_value == -2) {
        FT_SIM_CAR(car_index)->is_recovering_crash = 1;
        g_FtDynamicEffectCommand[0] = 7;
        car = FT_SIM_CAR(car_index);
        g_FtDynamicEffectCommand[1] = (long)(car->rear_axle_x * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->position_y * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(car->rear_axle_z * 1024.0);
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        g_FtDynamicEffectCommand[4] = car_index;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    } else if (state_value == -3) {
        FT_SIM_CAR(car_index)->is_recovering_drowned = 1;
        g_FtDynamicEffectCommand[0] = 10;
        car = FT_SIM_CAR(car_index);
        g_FtDynamicEffectCommand[1] = (long)(car->rear_axle_x * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->position_y * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)(car->rear_axle_z * 1024.0);
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 80;
        g_FtDynamicEffectCommand[4] = car_index;
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
    }

    car = FT_SIM_CAR(car_index);
    if (state_value == 1 && car->is_airborne == 0 && car->flip_frames == 0) {
        car->flip_frames = 1;
        iterations = 1;
        do {
            g_FtDynamicEffectCommand[0] = 5;
            car = FT_SIM_CAR(car_index);
            g_FtDynamicEffectCommand[1] = (long)(car->position_x * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)(car->position_y * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)(car->position_z * 1024.0);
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
    car = FT_SIM_CAR(car_index);
    if (state_value == 2 && car->is_airborne == 0 && car->position_y - car->ground_height < 50.0 &&
            g_FtObservedAbsoluteData_005A20D0 == 0) {
        ft_sound_start_positional_sound(1, 0, 8, 0, 65536, 22000, 0,
                            (float)(long)car->position_x, (float)(long)car->position_z);
        g_FtObservedAbsoluteData_005A20D0 = 15;
    }
    if (g_FtObservedAbsoluteData_005A20D0 > 0) g_FtObservedAbsoluteData_005A20D0--;

    if ((state_value == 3 && FT_SIM_CAR(car_index)->flattened_frames == 0) ||
        (FT_SIM_CAR(car_index)->is_flattened == 0 &&
         FT_SIM_CAR(car_index)->is_flattening_locked == 1)) {
        FT_SIM_CAR(car_index)->is_flattened = 1;
        if (FT_SIM_PARTICIPANT(car_index)->driver_kind != 2 || car_index == 0) {
            FT_SIM_CAR(car_index)->is_flattening_locked = 1;
        }
        FT_SIM_CAR(car_index)->flattened_frames = 1;
        model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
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
        car = FT_SIM_CAR(car_index);
        ft_sound_start_positional_sound(0, 2, 6, 0, 36864, 22000, 0,
                            (float)(long)car->position_x, (float)(long)car->position_z);
    }

    car = FT_SIM_CAR(car_index);
    if (car->flattened_frames > 0) {
        car->flattened_frames++;
        car = FT_SIM_CAR(car_index);
        if (car->flattened_frames >= 200 || (car->is_flattened == 1 && car->is_flattening_locked == 0)) {
                model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            if (ft_scene_initialize_spatial_object((unsigned char *)g_car_world_object_base + car_index * 32,
                                        (void *)(&g_car_mesh_asset_table_anchor)[model], 1,
                                        (unsigned short)(car_index + 100), 0, -1, 0)) {
                ft_diag_debug_log("Error while changing car mesh\n");
            }
            wheel_destination = (g_FtObservedAbsoluteData_005537D0 + 8) + car_index * 8320;
            for (wheel = 0; wheel < 4; wheel++) {
                model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                row = model * 4 + wheel;
                wheel_source = (unsigned char *)g_ghost_wheel_mesh_table_anchor[row] + 8;
                destination = (long *)(void *)wheel_destination;
                point = 0;
                while (point < FT_CHANGE_CAR_MESH_FOR_STATE_L((unsigned char *)(*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC), row * 12)) {
                    model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                    row = model * 4 + wheel;
                    destination[0] = FT_CHANGE_CAR_MESH_FOR_STATE_L(g_FtObservedAbsoluteData_005533B0, row * 4) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 0);
                    destination[1] = FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 4);
                    model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                    row = model * 4 + wheel;
                    destination[2] = FT_CHANGE_CAR_MESH_FOR_STATE_L(g_FtObservedAbsoluteData_00553300, row * 4) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 8);
                    wheel_source += 12;
                    destination += 3;
                    point++;
                    model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                    row = model * 4 + wheel;
                }
                wheel_destination += 2080;
            }
            FT_SIM_CAR(car_index)->flattened_frames = 0;
            car = FT_SIM_CAR(car_index);
            ft_sound_start_positional_sound(0, 2, 7, 0, 36864, 22000, 0,
                                (float)(long)car->position_x, (float)(long)car->position_z);
        }
        if ((long)(ft_math_draw_random_unit() * 6.0) == 0) {
            g_FtDynamicEffectCommand[0] = 1;
            angle_cos = ft_math_draw_random_unit() * 50.0;
            car = FT_SIM_CAR(car_index);
            g_FtDynamicEffectCommand[1] = (long)((angle_cos + car->position_x - 25.0) * 1024.0);
            g_FtDynamicEffectCommand[2] = (long)((car->position_y + 10.0) * 1024.0);
            g_FtDynamicEffectCommand[3] = (long)((ft_math_draw_random_unit() * 50.0 + car->position_z - 25.0) * 1024.0);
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

