/*
 * ft_sim_update_car_mesh_state (0x00435910): an original source file of its own.
 * Boundary with the next file (update_car_physics_state): 1.5707963267949 at 0x0047A540
 * and 0x0047A748; 6.2831853071796 at 0x0047A550 and 0x0047A710.
 * Routines of other units come before and after it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_car_mesh_state.h"
#include "game/data/global_data_links.h"
#include "game/simulation/update_car_track_collision_state.h"
#include "game/simulation/update_car_and_wheel_objects.h"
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
    int32_t vertex_a;
    FtSimTrackSegment *mesh_state_record;
    int car_index;
    double car_z;
    FtSimCar *car;
    unsigned char *mesh_index_table;
    int32_t avg_y;
    unsigned char *triangle_cursor;
    unsigned char *participant;
    int32_t vertex_c;
    /* Parcourt les segments suivants pour le sens inverse, indépendamment du segment retenu. */
    FtSimTrackSegment *reverse_segment;
    unsigned char *point_destination;
    int32_t abs_mesh_state;
    int mesh_state;
    int vertex_count;
    int selected_record;
    int32_t mesh_record_index;
    FtSimPlacement *track_record;
    int32_t mesh_base_index;
    int32_t vertex_sum_x;
    int32_t vertex_sum_y;
    int32_t vertex_sum_z;
    int32_t triangle_count;
    int vertex_b;
    int32_t origin_x;
    int origin_z;
    int32_t origin_y;
    int32_t avg_x;
    int avg_z;
    int32_t renderer_y;
    int32_t collision_y;
    int32_t loop_index;
    int inner_index;
    int32_t point_count;
    int32_t local_table_index;
    int32_t *collision_record;
    unsigned char *point_source;

    vertex_sum_x = 0;
    vertex_sum_y = 0;
    vertex_sum_z = 0;
    vertex_count = 0;
    car_index = g_app_active_race_participant_index;
    car = FT_SIM_CAR(car_index);

    mesh_state = car->track_segment;
    abs_mesh_state = abs(mesh_state);

    if (abs_mesh_state + 2 < g_sim_track_segment_count) {
        if (mesh_state >= 0) {
            mesh_state_record = FT_SIM_TRACK_SEGMENTS + mesh_state;
            selected_record = mesh_state_record[2].forward_placement;
            mesh_angle = mesh_state_record[2].forward_heading_rad - 1.5707963267949;
            if (mesh_angle < 0.0) {
                mesh_angle += 6.2831853071796;
            }
        } else {
            mesh_state_record = FT_SIM_TRACK_SEGMENTS + abs_mesh_state;
            /* This cursor survives the 10000 fallback to a different record. */
            reverse_segment = &mesh_state_record[2];
            selected_record = reverse_segment->reverse_placement;
            mesh_angle = mesh_state_record[2].reverse_heading_rad - 1.5707963267949;
            if (mesh_angle < 0.0) {
                mesh_angle += 6.2831853071796;
            }
            if (selected_record == 10000) {
                mesh_state_record = FT_SIM_TRACK_SEGMENTS + mesh_state;
                selected_record = mesh_state_record[2].forward_placement;
                mesh_angle = mesh_state_record[2].forward_heading_rad - 1.5707963267949;
                if (mesh_angle < 0.0) {
                    mesh_angle += 6.2831853071796;
                }
            }
            if (selected_record == -2) {
                loop_index = 0;
                while (selected_record == -2) {
                    reverse_segment++;
                    selected_record = reverse_segment->reverse_placement;
                    loop_index++;
                }
                mesh_state_record = FT_SIM_TRACK_SEGMENTS + (loop_index + abs_mesh_state);
                selected_record = mesh_state_record[2].forward_placement;
                mesh_angle = mesh_state_record[2].forward_heading_rad - 1.5707963267949;
                if (mesh_angle < 0.0) {
                    mesh_angle += 6.2831853071796;
                }
            }
        }
    } else {
        mesh_state_record = FT_SIM_TRACK_SEGMENTS;
        selected_record = mesh_state_record->forward_placement;
        mesh_angle = mesh_state_record->forward_heading_rad - 1.5707963267949;
        if (mesh_angle < 0.0) {
            mesh_angle += 6.2831853071796;
        }
    }

    track_record = &FT_SIM_LEVEL_PLACEMENTS->records[selected_record];
    origin_x = track_record->x + 25600;
    origin_y = track_record->y;
    origin_z = track_record->z + 25600;
    mesh_record_index = track_record->mesh_index;
    mesh_index_table = FT_UPDATE_CAR_MESH_STATE_LEVEL_MESH_35910 + mesh_record_index * 4;
    mesh_base_index = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 0);
    triangle_cursor = mesh_index_table + mesh_base_index * 12 + 8;
    triangle_count = FT_UPDATE_CAR_MESH_STATE_L_35910(mesh_index_table, 4);

    while (triangle_count > 0) {
        /* Vertex numbers are scaled to long indexes (three longs per vertex). */
        vertex_a = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 4) * 3;
        vertex_b = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 8) * 3;
        vertex_c = FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 12) * 3;
        if (((uint32_t)FT_UPDATE_CAR_MESH_STATE_L_35910(triangle_cursor, 0) & 0xffff0000UL) < 0x280000UL) {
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

    g_render_world_object_filter = FT_UPDATE_CAR_MESH_STATE_L_35910(FT_UPDATE_CAR_MESH_STATE_TABLE_552E40_35910, selected_record * 12);
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x38) = 0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0) = (double)avg_x;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 8) = (double)renderer_y;
    car_z = (double)avg_z;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x10) = car_z;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x18) = 850.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x20) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_D_35910((void *)(uintptr_t)g_world_renderer_state, 0x28) = 0.0;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x7c) = 0;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x80) = FT_SIM_ACTIVE_CAR_CAMERA->projection_scale_x;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x84) = FT_SIM_ACTIVE_CAR_CAMERA->projection_scale_y;
    FT_UPDATE_CAR_MESH_STATE_L_35910((void *)(uintptr_t)g_world_renderer_state, 0x88) = (int32_t)FT_SIM_ACTIVE_CAR_CAMERA->depth_bias;
    ft_scene_collect_nearby_world_spatial_objects();

    collision_record = (int32_t *)ft_sim_update_car_track_collision_state(avg_x, collision_y, avg_z, -1, 50);
    if (collision_record[0] == -1) {
        avg_x -= 20;
        collision_record = (int32_t *)ft_sim_update_car_track_collision_state(avg_x, collision_y, avg_z, -1, 50);
        if (collision_record[0] == -1) {
            ft_diag_debug_log("N\344 nu ger jag upp! Ingen yta under bilen vid restart!");
        }
    }

    loop_index = 0;
    while (loop_index < 0x40) {
        inner_index = 0;
        while (inner_index < 0x10) {
            ((int32_t *)FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->wheel_contacts)[loop_index + inner_index] =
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
        if (FT_SIM_ACTIVE_PARTICIPANT->driver_kind != 2 || g_app_active_race_participant_index == 0) {
            FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->is_flattening_locked = 0;
        }
        if (ft_scene_initialize_spatial_object(&g_car_world_object_base[g_app_active_race_participant_index],
                         FT_UPDATE_CAR_MESH_STATE_MESH_ASSET_TABLE_35910[FT_SIM_ACTIVE_PARTICIPANT->vehicle_model],
                         1, (unsigned short)(g_app_active_race_participant_index + 100),
                         0, -1, 0) != 0) {
            ft_diag_debug_log("Error while changing car mesh\n");
        }

        point_destination = (g_sim_car_wheel_meshes + 8) + g_app_active_race_participant_index * 0x2080;
        participant = FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_BASE_35910 + g_app_active_race_participant_index * FT_UPDATE_CAR_MESH_STATE_PARTICIPANT_STRIDE_35910;
        loop_index = 0;
        while (loop_index < 4) {
            local_table_index = loop_index + FT_SIM_ACTIVE_PARTICIPANT->vehicle_model * 4;
            point_count = ((int32_t *)(uintptr_t)g_sim_car_mesh_point_table)[local_table_index * 3];
            if (point_count > 0) {
                point_source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_MESH_STATE_POINT_TABLE_552E60_35910[local_table_index] + 8;
                inner_index = 0;
                while (inner_index < ((int32_t *)(uintptr_t)g_sim_car_mesh_point_table)[(loop_index + FT_SIM_ACTIVE_PARTICIPANT->vehicle_model * 4) * 3]) {
                    local_table_index = loop_index + FT_SIM_ACTIVE_PARTICIPANT->vehicle_model * 4;
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12) =
                        g_race_wheel_offsets_x[local_table_index] +
                        FT_UPDATE_CAR_MESH_STATE_L_35910(point_source, inner_index * 12);
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12 + 4) =
                        FT_UPDATE_CAR_MESH_STATE_L_35910(point_source, inner_index * 12 + 4);
                    FT_UPDATE_CAR_MESH_STATE_L_35910(point_destination, inner_index * 12 + 8) =
                        g_race_wheel_offsets_z[local_table_index] +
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
    FT_SIM_ACTIVE_PARTICIPANT->gear_change_frames = 0;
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

    FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset = 0.0;

    FT_SIM_ACTIVE_CAR_BODY->heading_rad = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->heading_rad;
    FT_SIM_ACTIVE_CAR_BODY->yaw_rate_rad = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->position_x_m = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_x * 0.04596;
    FT_SIM_ACTIVE_CAR_BODY->position_z_m = FT_UPDATE_CAR_MESH_STATE_ACTIVE_CAR_35910->position_z * 0.04596;
    FT_SIM_ACTIVE_CAR_BODY->velocity_x_mps = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->velocity_z_mps = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->unused_cleared_a = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->unused_cleared_b = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->forward_speed_mps = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->steering_rad = 0.0;
    FT_SIM_ACTIVE_CAR_BODY->is_sliding = 0;

    ft_sim_update_car_and_wheel_objects(g_app_active_race_participant_index);
}


