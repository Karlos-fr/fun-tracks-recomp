/*
 * ft_sim_update_car_mesh_state (0x00435910): an original source file of its own.
 * Boundary with the next file (update_car_physics_state): 1.5707963267949 at 0x0047A540
 * and 0x0047A748; 6.2831853071796 at 0x0047A550 and 0x0047A710.
 * Routines of other units come before and after it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_car_mesh_state.h"
#include "simulation/update_car_track_collision_state.h"
#include "simulation/update_car_and_wheel_objects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* update car mesh state */
/*
 * Active car mesh state rebuild.
 */

/* Origine : 0x00435910 UpdateCarMeshState. */
/*
 * Rebuilds the active car mesh state, placement and related render objects.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_car_mesh_state(void)
{

    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen. */    double mesh_angle;
    double derived_height;
    long vertex_a;
    unsigned char *mesh_state_record;
    long car_offset;
    int car_index;
    double car_z;
    unsigned char *car;
    unsigned char *mesh_index_table;
    long avg_y;
    unsigned char *triangle_cursor;
    unsigned char *participant;
    long vertex_c;
    /* Cursor through the negative-state field, independent of fallback record. */
    unsigned char *body;
    unsigned char *point_destination;
    long abs_mesh_state;
    int mesh_state;
    int vertex_count;
    int selected_record;
    long mesh_record_index;
    unsigned char *track_record;
    long mesh_base_index;
    long vertex_sum_x;
    long vertex_sum_y;
    long vertex_sum_z;
    long triangle_count;
    int vertex_b;
    long origin_x;
    int origin_z;
    long origin_y;
    long avg_x;
    int avg_z;
    long renderer_y;
    long collision_y;
    long loop_index;
    int inner_index;
    long point_count;
    long local_table_index;
    long *collision_record;
    unsigned char *point_source;

    vertex_sum_x = 0;
    vertex_sum_y = 0;
    vertex_sum_z = 0;
    vertex_count = 0;
    car_index = g_app_active_race_participant_index;
    car_offset = car_index * FT_UPDATE_CAR_MESH_STATE_CAR_STRIDE_35910;
    car = FT_UPDATE_CAR_MESH_STATE_CAR_BASE_35910 + car_offset;

    mesh_state = FT_UPDATE_CAR_MESH_STATE_L_35910(car, 0x364);
    abs_mesh_state = abs(mesh_state);

    if (abs_mesh_state + 2 < g_FtRaceParticipantCountByOffset5287F8) {
        if (mesh_state >= 0) {
            mesh_state_record = FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910 + mesh_state * FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910;
            selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_state_record, 0x30);
            mesh_angle = FT_UPDATE_CAR_MESH_STATE_D_35910(mesh_state_record, 0x34) - 1.5707963267949;
            if (mesh_angle < 0.0) {
                mesh_angle += 6.2831853071796;
            }
        } else {
            mesh_state_record = FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910 + abs_mesh_state * FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910;
            /* This cursor survives the 10000 fallback to a different record. */
            body = mesh_state_record + 0x3c;
            selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(body, 0);
            mesh_angle = FT_UPDATE_CAR_MESH_STATE_D_35910(mesh_state_record, 0x40) - 1.5707963267949;
            if (mesh_angle < 0.0) {
                mesh_angle += 6.2831853071796;
            }
            if (selected_record == 10000) {
                mesh_state_record = FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910 + mesh_state * FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910;
                selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_state_record, 0x30);
                mesh_angle = FT_UPDATE_CAR_MESH_STATE_D_35910(mesh_state_record, 0x34) - 1.5707963267949;
                if (mesh_angle < 0.0) {
                    mesh_angle += 6.2831853071796;
                }
            }
            if (selected_record == -2) {
                loop_index = 0;
                while (selected_record == -2) {
                    body += FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910;
                    selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(body, 0);
                    loop_index++;
                }
                mesh_state_record = FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910 + (loop_index + abs_mesh_state) * FT_UPDATE_CAR_MESH_STATE_MESH_STATE_STRIDE_35910;
                selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_state_record, 0x30);
                mesh_angle = FT_UPDATE_CAR_MESH_STATE_D_35910(mesh_state_record, 0x34) - 1.5707963267949;
                if (mesh_angle < 0.0) {
                    mesh_angle += 6.2831853071796;
                }
            }
        }
    } else {
        mesh_state_record = FT_UPDATE_CAR_MESH_STATE_TABLE_552F60_35910;
        selected_record = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_state_record, 0);
        mesh_angle = FT_UPDATE_CAR_MESH_STATE_D_35910(mesh_state_record, 4) - 1.5707963267949;
        if (mesh_angle < 0.0) {
            mesh_angle += 6.2831853071796;
        }
    }

    track_record = FT_UPDATE_CAR_MESH_STATE_TRACK_RECORDS_35910 + selected_record * FT_UPDATE_CAR_MESH_STATE_TRACK_ENTRY_STRIDE_35910;
    origin_x = FT_UPDATE_CAR_MESH_STATE_L_35910(track_record, 0x0c) + 25600;
    origin_y = FT_UPDATE_CAR_MESH_STATE_L_35910(track_record, 0x10);
    origin_z = FT_UPDATE_CAR_MESH_STATE_L_35910(track_record, 0x14) + 25600;
    mesh_record_index = FT_UPDATE_CAR_MESH_STATE_L_35910(track_record, 4);
    mesh_index_table = FT_UPDATE_CAR_MESH_STATE_LEVEL_MESH_35910 + mesh_record_index * 4;
    mesh_base_index = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 0);
    triangle_cursor = mesh_index_table + mesh_base_index * 12 + 8;
    triangle_count = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 4);

    while (triangle_count > 0) {
        /* Vertex numbers are scaled to long indexes (three longs per vertex). */
        vertex_a = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 4) * 3;
        vertex_b = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 8) * 3;
        vertex_c = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 12) * 3;
        if (((unsigned long)FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 0) & 0xffff0000UL) < 0x280000UL) {
            vertex_sum_x += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 8 + vertex_a * 4) + origin_x;
            vertex_sum_x += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 8 + vertex_b * 4) + origin_x;
            vertex_sum_x += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 8 + vertex_c * 4) + origin_x;
            vertex_sum_y -= FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 12 + vertex_a * 4);
            vertex_sum_y += origin_y;
            vertex_sum_y -= FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 12 + vertex_b * 4);
            vertex_sum_y += origin_y;
            vertex_sum_y -= FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 12 + vertex_c * 4);
            vertex_sum_z += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 16 + vertex_a * 4) + origin_z;
            vertex_sum_y = vertex_sum_y + (origin_y);
            vertex_sum_z += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 16 + vertex_b * 4) + origin_z;
            vertex_sum_z += FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 16 + vertex_c * 4) + origin_z;

            vertex_count += 3;
        }
        triangle_cursor += 0x2c;
        triangle_count--;
    }

    avg_x = vertex_sum_x / vertex_count;
    avg_y = vertex_sum_y / vertex_count;
    avg_z = vertex_sum_z / vertex_count;
    collision_y = avg_y + 250;
    renderer_y = collision_y + 500;

    *(long *)(void *)g_FtObservedAbsoluteData_005C53A8 = FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_TABLE_552E40_35910, selected_record * 12);
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x38) = 0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0) = (double)avg_x;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 8) = (double)renderer_y;
    car_z = (double)avg_z;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x10) = car_z;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x18) = 850.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x20) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x28) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x7c) = 0;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x80) = FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_CAR_EXTRA_35910, g_app_active_race_participant_index * 200 + 0x58);
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x84) = FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_CAR_EXTRA_35910, g_app_active_race_participant_index * 200 + 0x5c);
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x88) = (long)FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_CAR_EXTRA_35910, g_app_active_race_participant_index * 200 + 0x60);
    ft_scene_collect_nearby_world_spatial_objects();

    collision_record = (long *)ft_sim_update_car_track_collision_state(avg_x, collision_y, avg_z, -1, 50);
    if (collision_record[0] == -1) {
        avg_x -= 20;
        collision_record = (long *)ft_sim_update_car_track_collision_state(avg_x, collision_y, avg_z, -1, 50);
        if (collision_record[0] == -1) {
            ft_diag_debug_log("N\344 nu ger jag upp! Ingen yta under bilen vid restart!");
        }
    }

    loop_index = 0;
    while (loop_index < 0x40) {
        inner_index = 0;
        while (inner_index < 0x10) {
            ((long *)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_contacts)[loop_index + inner_index] =
                collision_record[inner_index];
            inner_index++;
        }
        loop_index += 0x10;
    }

    /* Preserve the original grouping of the three extended x87 products. */
    derived_height = (double)collision_record[5] +
        (((double)collision_record[1] *
            ((double)(collision_record[7] - collision_record[4]) -
             (double)(avg_x - collision_record[4])) +
          (double)collision_record[3] *
            ((double)(collision_record[9] - collision_record[6]) -
             (double)(avg_z - collision_record[6]))) +
         (double)(collision_record[8] - collision_record[5]) *
             (double)collision_record[2]) /
        (double)collision_record[2];

    if (FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->flattened_frames != 0) {
        FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_flattened = 0;
        participant = FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_STRIDE_35910;
        if (FT_UPDATE_CAR_MESH_STATE_L_35910(participant, 4) != 2 || g_app_active_race_participant_index == 0) {
            FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_flattening_locked = 0;
        }
        if (ft_scene_initialize_spatial_object(FT_UPDATE_CAR_MESH_STATE_WORLD_OBJECT_BASE_35910 +
                             g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_WORLD_OBJECT_STRIDE_35910,
                         (void *)(uintptr_t)
                             FT_UPDATE_CAR_MESH_STATE_MESH_ASSET_TABLE_35910[FT_UPDATE_CAR_MESH_STATE_L_35910(participant, 0)],
                         1, (unsigned short)(g_app_active_race_participant_index + 100),
                         0, -1, 0) != 0) {
            ft_diag_debug_log("Error while changing car mesh\n");
        }

        point_destination = (g_FtObservedAbsoluteData_005537D0 + 8) + g_app_active_race_participant_index * 0x2080;
        participant = FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_STRIDE_35910;
        loop_index = 0;
        while (loop_index < 4) {
            local_table_index = loop_index + FT_UPDATE_CAR_MESH_STATE_L_35910(participant, 0) * 4;
            point_count = ((long *)(uintptr_t)*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_00563DAC)[local_table_index * 3];
            if (point_count > 0) {
                point_source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_MESH_STATE_POINT_TABLE_552E60_35910[local_table_index] + 8;
                inner_index = 0;
                while (inner_index < ((long *)(uintptr_t)*(FtAddress32 *)(void *)g_FtObservedAbsoluteData_00563DAC)[(loop_index + FT_UPDATE_CAR_MESH_STATE_L_35910(participant, 0) * 4) * 3]) {
                    local_table_index = loop_index + FT_UPDATE_CAR_MESH_STATE_L_35910(participant, 0) * 4;
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12) =
                        ((long *)(void *)g_FtObservedAbsoluteData_005533B0)[local_table_index] +
                        FT_UPDATE_CAR_MESH_STATE_L_35910(point_source, inner_index * 12);
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12 + 4) =
                        FT_UPDATE_CAR_MESH_STATE_L_35910(point_source, inner_index * 12 + 4);
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12 + 8) =
                        ((long *)(void *)g_FtObservedAbsoluteData_00553300)[local_table_index] +
                        FT_UPDATE_CAR_MESH_STATE_L_35910(point_source, inner_index * 12 + 8);
                    inner_index++;
                }
            }
            point_destination = point_destination + (0x820);
            loop_index++;
        }
        FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->flattened_frames = 0;
    }

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_x = (double)avg_x;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_y = (double)collision_y;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_z = car_z;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->velocity_x = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->velocity_y = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->velocity_z = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->previous_velocity_x = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->previous_velocity_y = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->previous_velocity_z = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->roll_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad = mesh_angle;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->motion_heading_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->pitch_rad = 0.0;

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_x = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_x - (double)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_distance * cos(FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad);
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_z = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_z - (double)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_distance * sin(FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad);
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_x = (double)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_distance * cos(FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad) + FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_x;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_z = (double)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_distance * sin(FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad) + FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_z;

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_velocity_x = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_axle_velocity_z = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_velocity_x = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_axle_velocity_z = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_surface_codes[0] = -1;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_surface_codes[1] = -1;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_surface_codes[2] = -1;

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_surface_codes[3] = -1;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->ground_height = -derived_height;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->previous_ground_height = -derived_height;

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_airborne = 1;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->keyboard_steering = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->unused_cleared_at_restart_a = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->unused_cleared_at_restart_b = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->gear = 1;
    FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_STRIDE_35910, 0x10) = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_just_recovered = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_rear_skidding = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_front_skidding = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->speed_kmh = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_on_upper_level = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->landing_frames = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->engine_rpm_percent = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->forced_skid_frames = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->weather_effect_frames = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->keyboard_steering = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->unused_cleared_at_restart_a = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->unused_cleared_at_restart_b = 0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->track_segment = FT_UPDATE_CAR_MESH_STATE_NEXT_STATE_TABLE_35910[selected_record * 3];
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->previous_track_segment = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->track_segment;

    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_motion_heading_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->rear_slip_angle_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_motion_heading_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->front_slip_angle_rad = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->steering_angle_deg = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_roll_tilt_deg = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_pitch_tilt_deg = 0.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_roll_tenth_deg = (FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->roll_rad * 57.295779513082195 + FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_roll_tilt_deg) * 10.0;
    FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_pitch_tenth_deg = (FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->pitch_rad * 57.295779513082195 + FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->body_pitch_tilt_deg) * 10.0;

    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_CAR_EXTRA_35910 + g_app_active_race_participant_index * 200, 0xc0) = 0.0;

    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x28) = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x30) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x68) = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_x * 0.04596;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x70) = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_z * 0.04596;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x78) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x80) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x88) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x90) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0x98) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0xac) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_ACTIVE_BODY_35910, 0xd4) = 0;

    ft_sim_update_car_and_wheel_objects(g_app_active_race_participant_index);
}


