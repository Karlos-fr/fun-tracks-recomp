/*
 * ft_sim_change_car_mesh_for_state (0x00426B40): an original source file of its own.
 * Boundary with the previous file (update_car_race_state): 50.0 at 0x00479D80 and
 * 0x00479C48; 20.0 at 0x00479D88 and 0x00479C70; 0.25 at 0x00479D90 and 0x00479C88.
 * Boundary with the next file (update_car_track_collision_state): 0.5 at 0x00479DF0 and
 * 0x00479E08.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/car_collision_spatial_kernel.h"
#include "game/simulation/change_car_mesh_for_state.h"
#include "game/data/global_data_links.h"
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
void ft_sim_change_car_mesh_for_state(int32_t car_index, int32_t state_value)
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
    int32_t probe_index;
    int32_t point;
    int32_t word;
    int32_t lap;
    int32_t quarter;
    int32_t absolute_heading;
    int32_t changed_heading;
    int32_t equal_headings;
    int32_t model;
    int32_t wheel;
    int32_t row;
    int32_t *mesh;
    int32_t *source;
    int32_t *destination;
    unsigned char *wheel_destination;
    unsigned char *wheel_source;
    int32_t iterations;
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
        probe = ft_sim_probe_track_contact((int32_t)world_x,
                        (int32_t)(car->position_y + 50.0), (int32_t)world_z);
        if (height == heights && g_race_is_lightning_flash == 1) {
            car = FT_SIM_CAR(car_index);
            extra_probe = ft_sim_update_car_track_collision_state((int32_t)car->position_x,
                              (int32_t)car->position_y, (int32_t)car->position_z, -1, 50);
            if (extra_probe->surface_code == 301) state_value = 1;
        }

        car = FT_SIM_CAR(car_index);
        if (car->lap_quarter == 3 && probe->track_segment == 0 &&
                labs(car->sampled_track_segment) - g_sim_track_segment_count == -1 &&
                car->is_qualified == 0) {
            car->laps_completed++;
            FT_SIM_CAR(car_index)->lap_quarter = 0;
            car = FT_SIM_CAR(car_index);
            if (car->laps_completed >= 3 && g_race_game_mode != 3) {
                car->has_finished = 1;
                car = FT_SIM_CAR(car_index);
                car->finish_position = car->race_position;
                g_race_result_row_count++;
                if (car_index == 0 || (car_index == 1 && g_race_is_two_players == 1)) {
                    /* L'original écrit les deux mots du double à zéro. */
                    g_dynamic_world_object_distance_gate_value = 0.0;
                    g_sim_trackside_camera_index = 3;
                    g_app_observed_car_switch_delay = 100;
                    g_race_finish_banner_timers[car_index] = 0;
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
        quarter = g_sim_track_segment_count / 4;
        if (absolute_heading >= quarter && absolute_heading < quarter * 2) car->lap_quarter = 1;
    } else if (car->lap_quarter == 1) {
        absolute_heading = labs(car->track_segment);
        quarter = g_sim_track_segment_count / 4;
        if (absolute_heading >= quarter * 2 && absolute_heading < quarter * 3) car->lap_quarter = 2;
    } else if (car->lap_quarter == 2) {
        absolute_heading = labs(car->track_segment);
        quarter = g_sim_track_segment_count / 4;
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
                FT_SIM_CAR(car_index)->grip * (*(double *)(void *)(((uint8_t *)&g_sim_computer_car_power_by_model[0]) + (model * 8)));
            model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            FT_SIM_CAR_BODY(car_index)->friction_coefficient =
                ((*(double *)(void *)(((uint8_t *)&g_sim_computer_car_power_by_model[0]) + (model * 8))) *
                 FT_SIM_CAR(car_index)->grip) *
                (*(double *)(void *)(((uint8_t *)&g_sim_computer_difficulty_power[0]) + (g_sim_opponent_configuration_index * 8)));
        } else {
            FT_SIM_CAR_BODY(car_index)->grip_coefficient =
                FT_SIM_CAR(car_index)->grip * g_sim_player_car_power_factor;
            model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            FT_SIM_CAR_BODY(car_index)->friction_coefficient =
                g_sim_player_car_friction_table[g_sim_vehicle_setup_lookup_table[model] + g_sim_opponent_configuration_index * 11] *
                FT_SIM_CAR(car_index)->grip * g_sim_player_car_power_factor;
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
        g_sim_dynamic_effect_request.words[0] = 3;
        car = FT_SIM_CAR(car_index);
        g_sim_dynamic_effect_request.words[1] = (int32_t)(car->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(car->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[4] = car_index;
        g_sim_dynamic_effect_request.words[7] = 1;
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 80;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    /* The -2 and -3 branches each spell out the same effect command; MSVC merges
     * the identical tails into one block (jmp after the -2 header), which is the
     * original flow. A shared `else if (-2 || -3)` adds two jumps. */
    } else if (state_value == -2) {
        FT_SIM_CAR(car_index)->is_recovering_crash = 1;
        g_sim_dynamic_effect_request.words[0] = 7;
        car = FT_SIM_CAR(car_index);
        g_sim_dynamic_effect_request.words[1] = (int32_t)(car->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(car->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 80;
        g_sim_dynamic_effect_request.words[4] = car_index;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    } else if (state_value == -3) {
        FT_SIM_CAR(car_index)->is_recovering_drowned = 1;
        g_sim_dynamic_effect_request.words[0] = 10;
        car = FT_SIM_CAR(car_index);
        g_sim_dynamic_effect_request.words[1] = (int32_t)(car->rear_axle_x * 1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)(car->rear_axle_z * 1024.0);
        g_sim_dynamic_effect_request.words[5] = 0;
        g_sim_dynamic_effect_request.words[6] = 80;
        g_sim_dynamic_effect_request.words[4] = car_index;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    }

    car = FT_SIM_CAR(car_index);
    if (state_value == 1 && car->is_airborne == 0 && car->flip_frames == 0) {
        car->flip_frames = 1;
        iterations = 1;
        do {
            g_sim_dynamic_effect_request.words[0] = 5;
            car = FT_SIM_CAR(car_index);
            g_sim_dynamic_effect_request.words[1] = (int32_t)(car->position_x * 1024.0);
            g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
            g_sim_dynamic_effect_request.words[3] = (int32_t)(car->position_z * 1024.0);
            g_sim_dynamic_effect_request.words[4] = (int32_t)((ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            spread = ft_math_draw_random_unit() * 3.0;
            g_sim_dynamic_effect_request.words[5] = (int32_t)((spread + 3.0) * 1024.0);
            g_sim_dynamic_effect_request.words[6] = (int32_t)((ft_math_draw_random_unit() * 4.0 - 2.0) * 1024.0);
            g_sim_dynamic_effect_request.words[9] = 0;
            g_sim_dynamic_effect_request.words[10] = 0;
            g_sim_dynamic_effect_request.words[11] = 0;
            g_sim_dynamic_effect_request.words[7] = 1024;
            g_sim_dynamic_effect_request.words[8] = -460;
            g_sim_dynamic_effect_request.words[12] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_sim_dynamic_effect_request.words[13] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_sim_dynamic_effect_request.words[14] = (int32_t)((ft_math_draw_random_unit() * 100.0 - 50.0) * 1024.0);
            g_sim_dynamic_effect_request.words[15] = 0;
            g_sim_dynamic_effect_request.words[17] = 0;
            g_sim_dynamic_effect_request.words[18] = 0;
            g_sim_dynamic_effect_request.words[16] = 1;
            g_sim_dynamic_effect_request.words[19] = 30;
            ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        } while (--iterations);
    }
    car = FT_SIM_CAR(car_index);
    if (state_value == 2 && car->is_airborne == 0 && car->position_y - car->ground_height < 50.0 &&
            g_sim_bump_sound_cooldown == 0) {
        ft_sound_start_positional_sound(1, 0, 8, 0, 65536, 22000, 0,
                            (float)(int32_t)car->position_x, (float)(int32_t)car->position_z);
        g_sim_bump_sound_cooldown = 15;
    }
    if (g_sim_bump_sound_cooldown > 0) g_sim_bump_sound_cooldown--;

    if ((state_value == 3 && FT_SIM_CAR(car_index)->flattened_frames == 0) ||
        (FT_SIM_CAR(car_index)->is_flattened == 0 &&
         FT_SIM_CAR(car_index)->is_flattening_locked == 1)) {
        FT_SIM_CAR(car_index)->is_flattened = 1;
        if (FT_SIM_PARTICIPANT(car_index)->driver_kind != 2 || car_index == 0) {
            FT_SIM_CAR(car_index)->is_flattening_locked = 1;
        }
        FT_SIM_CAR(car_index)->flattened_frames = 1;
        model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
        mesh = (int32_t *)g_car_mesh_table[model];
        source = mesh;
        destination = (int32_t *)(void *)((unsigned char *)g_sim_car_mesh_buffers + car_index * 8000);
        word = 0;
        while (word < mesh[0] * 3 + mesh[1] * 11 + 2) {
            *destination++ = *source++;
            word++;
        }
        point = 0;
        source = mesh + 2;
        destination = (int32_t *)(void *)((unsigned char *)g_sim_car_mesh_buffers + car_index * 8000 + 8);
        while (point < mesh[0]) {
            destination[0] = (int32_t)((double)source[0] * 1.2);
            destination[1] = (int32_t)((double)source[1] * 0.2);
            destination[2] = (int32_t)((double)source[2] * 1.6);
            source += 3;
            destination += 3;
            point++;
        }
        if (ft_scene_initialize_spatial_object(&g_car_world_object_base[car_index],
                                    (const FtWorldMesh *)&g_sim_car_mesh_buffers[car_index * 2000], 1,
                                    (unsigned short)(car_index + 100), 0, -1, 0)) {
            ft_diag_debug_log("Error while changing car mesh\n");
        }
        car = FT_SIM_CAR(car_index);
        ft_sound_start_positional_sound(0, 2, 6, 0, 36864, 22000, 0,
                            (float)(int32_t)car->position_x, (float)(int32_t)car->position_z);
    }

    car = FT_SIM_CAR(car_index);
    if (car->flattened_frames > 0) {
        car->flattened_frames++;
        car = FT_SIM_CAR(car_index);
        if (car->flattened_frames >= 200 || (car->is_flattened == 1 && car->is_flattening_locked == 0)) {
                model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
            if (ft_scene_initialize_spatial_object(&g_car_world_object_base[car_index],
                                        g_car_mesh_table[model], 1,
                                        (unsigned short)(car_index + 100), 0, -1, 0)) {
                ft_diag_debug_log("Error while changing car mesh\n");
            }
            wheel_destination = (g_sim_car_wheel_meshes + 8) + car_index * 8320;
            for (wheel = 0; wheel < 4; wheel++) {
                model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                row = model * 4 + wheel;
                wheel_source = (unsigned char *)g_ghost_wheel_mesh_table_anchor[row] + 8;
                destination = (int32_t *)(void *)wheel_destination;
                point = 0;
                while (point < (*(int32_t *)(void *)((unsigned char *)(((unsigned char *)(g_sim_car_mesh_point_table))) + (row * 12)))) {
                    model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                    row = model * 4 + wheel;
                    destination[0] = (*(int32_t *)(void *)(((uint8_t *)&g_race_wheel_offsets_x[0]) + (row * 4))) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 0);
                    destination[1] = FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 4);
                    model = FT_SIM_PARTICIPANT(car_index)->vehicle_model;
                    row = model * 4 + wheel;
                    destination[2] = (*(int32_t *)(void *)(((uint8_t *)&g_race_wheel_offsets_z[0]) + (row * 4))) + FT_CHANGE_CAR_MESH_FOR_STATE_L(wheel_source, 8);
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
                                (float)(int32_t)car->position_x, (float)(int32_t)car->position_z);
        }
        if ((int32_t)(ft_math_draw_random_unit() * 6.0) == 0) {
            g_sim_dynamic_effect_request.sprite.type = 1;
            angle_cos = ft_math_draw_random_unit() * 50.0;
            car = FT_SIM_CAR(car_index);
            g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((angle_cos + car->position_x - 25.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.position_y = (int32_t)((car->position_y + 10.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((ft_math_draw_random_unit() * 50.0 + car->position_z - 25.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)((ft_math_draw_random_unit() - 0.5) * 1024.0);
            g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((ft_math_draw_random_unit() + 1.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)((ft_math_draw_random_unit() - 0.5) * 1024.0);
            g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
            g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
            g_sim_dynamic_effect_request.sprite.resource_index = 5;
            g_sim_dynamic_effect_request.sprite.animation_position = 3072;
            g_sim_dynamic_effect_request.sprite.animation_step = 102;
            spread = ft_math_draw_random_unit() * 150.0;
            g_sim_dynamic_effect_request.sprite.size = (int32_t)((spread + 150.0) * 1024.0);
            spread = ft_math_draw_random_unit() * 3.0;
            g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((spread + 3.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.vertex_x = 0;
            g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
            g_sim_dynamic_effect_request.sprite.vertex_y = 0;
            g_sim_dynamic_effect_request.sprite.vertex_z = 0;
            g_sim_dynamic_effect_request.sprite.angle_x = 0;
            g_sim_dynamic_effect_request.sprite.angle_y = 0;
            g_sim_dynamic_effect_request.sprite.angle_z = 0;
            g_sim_dynamic_effect_request.sprite.lifetime = 50;
            g_sim_dynamic_effect_request.sprite.age = 0;
            ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        }
    }
}

