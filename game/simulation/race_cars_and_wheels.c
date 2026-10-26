/* Race cars and wheels setup (0x0041D180). Original file proven by its constant pool 0x00479890-0x0047994F: its 0.0 (0x004798A0) and 1.0 (0x00479908) repeat those of the preceding files. */
#include "game/simulation/race_cars_and_wheels.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/renderer_byte_lookup.h"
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
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_LONG_PTR(address) ((int32_t *)(uintptr_t)(address))
#define FT_PARTICIPANT_RECORD_SIZE 76
#define FT_CAR_STATE_STRIDE 18508
#define FT_CAR_MOTION_STRIDE 464
#define FT_CAR_MESH_ASSET_SLOT_SIZE 4
#define FT_TRACK_PLACEMENT_RECORD_SIZE 20
#define FT_CAR_MESH_RECORD_STRIDE 12
#define FT_WHEEL_RECORD_BASE g_sim_car_mesh_point_table
#define FT_WHEEL_X(index) (((int32_t *)(uintptr_t)((uint8_t *)&g_race_wheel_offsets_x[0]))[index])
#define FT_WHEEL_Z(index) (((int32_t *)(uintptr_t)((uint8_t *)&g_race_wheel_offsets_z[0]))[index])
#undef FT_PLACEMENT
#define FT_PLACEMENT(offset, field) (*FT_LONG_PTR(g_car_placement_data + (offset) + (field)))
#undef FT_PLACEMENT_COUNT
#define FT_PLACEMENT_COUNT (*FT_LONG_PTR(g_car_placement_data))
/* Enregistrements de la voiture et du participant courants (décalages en octets). */
#define FT_PARTICIPANT_AT(offset) ((FtSimRaceParticipant *)(uintptr_t)(((uint8_t *)g_race_participant_base) + (offset)))
#define FT_DOUBLE_PTR(address) ((double *)(uintptr_t)(address))
#define FT_CAR ((FtSimCar *)(uintptr_t)(((uint8_t *)g_car_state_base) + car_offset))
#define FT_BODY ((FtSimCarBody *)(uintptr_t)(((uint8_t *)g_car_motion_base) + motion_offset))
#define FT_PI_OVER_TWO 1.5707963267949
#define FT_START_DISTANCE -200.0
#define FT_TEN 10.0
#define FT_FOUR 4.0
#define FT_DEGREES_PER_RADIAN 57.295779513082195
#define FT_MOTION_SCALE 0.04596
#define FT_ONE_AND_HALF 1.5
#define FT_TWO 2.0
#define FT_BOUND_SCALE 1.1
#define FT_MOTION_BOUND_SCALE (FT_BOUND_SCALE * 0.04596)
#define FT_START_RANK(index) g_race_participant_start_order[index]
#define FT_DIRECTION_HEADING (*FT_DOUBLE_PTR(((uint8_t *)g_race_track_segments) + 4))

/* Origine : 0x0041D180 InitializeRaceCarsAndWheels. */
/*
 * Allocates race records, normalizes eleven vehicle models, binds their wheels
 * and builds participant wheel meshes, positions, physics records and bounds.
 * Parameters: none. Returns: nothing.
 */
void ft_sim_initialize_race_cars_and_wheels(void)
{
    int32_t *mesh_cursor;
    int32_t *mesh_values;
    int32_t *control;
    int32_t *fallback;
    short *curve_output;
    unsigned char *wheel_output;
    FtSimRaceParticipant *participant;
    int32_t *body_mesh;
    int32_t *special_bounds;
    int32_t *shadow_bounds;
    int32_t radius_x[11];
    int32_t radius_z[11];
    int32_t active_car_count;
    int32_t allocation_size;
    int32_t model_code;
    int32_t participant_offset;
    int wheel_table_index;
    int32_t body_offset;
    int32_t wheel_record_offset;
    int32_t body_index;
    int32_t found_body;
    int32_t wheel_index;
    int32_t wheel_offset;
    int32_t wheel_placement_index;
    int32_t found_wheel;
    int32_t maximum_value;
    int32_t maximum_wheel_z;
    int32_t mesh_count;
    int32_t scan_count;
    int32_t copy_index;
    int32_t car_index;
    int32_t car_offset;
    int motion_offset;
    int32_t start_offset;
    int32_t rank;
    int32_t half_rank;
    int32_t longitudinal;
    int32_t lateral;
    int32_t maximum_x;
    int32_t maximum_z;
    int32_t minimum_x;
    int32_t minimum_z;
    double origin_x;
    double origin_y;
    double origin_z;
    double angle;
    active_car_count = g_sim_active_car_count;
    allocation_size = (((active_car_count << 8) + active_car_count) * 9 * 2 +
        active_car_count) * 4;
    g_car_state_base = ft_platform_allocate_from_memory_arena(
        g_race_memory_arena, (uint32_t)allocation_size);
    active_car_count = g_sim_active_car_count;
    g_game_arena_allocated_byte_count += (uint32_t)
        ((((active_car_count << 8) + active_car_count) * 9 * 2 + active_car_count) * 4);
    if (g_car_state_base == 0) {
        ft_app_fatal_out_of_memory();
    }

    FT_WHEEL_RECORD_BASE = ft_platform_allocate_from_memory_arena(
        g_race_memory_arena, 528);
    g_game_arena_allocated_byte_count +=
        (uint32_t)g_sim_active_car_count * 48;
    if (FT_WHEEL_RECORD_BASE == 0) {
        ft_app_fatal_out_of_memory();
    }

    active_car_count = g_sim_active_car_count;
    allocation_size = ((active_car_count << 3) - active_car_count);
    allocation_size = (active_car_count + allocation_size * 4) << 4;
    g_car_motion_base = ft_platform_allocate_from_memory_arena(
        g_race_memory_arena, (uint32_t)allocation_size);
    active_car_count = g_sim_active_car_count;
    g_game_arena_allocated_byte_count += (uint32_t)
        ((active_car_count + ((active_car_count << 3) - active_car_count) * 4) << 4);
    if (g_car_motion_base == 0) {
        ft_app_fatal_out_of_memory();
    }

    /* First control row ends at 0x00492574; its eight LONGs begin at 0x00492558. */
    control = ((int32_t *)(uintptr_t)((uint8_t *)&g_sim_car_drive_profiles[0][7]));
    ft_app_configure_race_participant_vehicles();
    curve_output = (short *)(void *)g_sim_car_direction_tables;
    participant_offset = 0;
    wheel_table_index = 0;
    car_index = 0;
    wheel_record_offset = 0;
    model_code = 0;
    do {
        found_body = 0;
        body_index = 0;
        if (FT_PLACEMENT_COUNT > 0) {
            body_offset = 0;
            do {
                if (FT_PLACEMENT(body_offset, 8) == model_code) {
                    found_body = 1;
                    g_car_mesh_table[car_index] =
                        (FtWorldMesh *)(g_car_mesh_data + FT_PLACEMENT(body_offset, 4) * 4);
                    mesh_values = FT_LONG_PTR(g_car_mesh_data + FT_PLACEMENT(body_offset, 4) * 4);
                    mesh_count = mesh_values[0];
                    maximum_value = -1000;
                    if (mesh_count > 0) {
                        mesh_cursor = mesh_values + 3;
                        scan_count = mesh_count;
                        do {
                            if (maximum_value < *mesh_cursor) {
                                maximum_value = *mesh_cursor;
                            }
                            mesh_cursor += 3;
                            --scan_count;
                        } while (0 != scan_count);
                    }
                    scan_count = 0;
                    if (mesh_count > 0) {
                        mesh_cursor = mesh_values + 3;
                        do {
                            *mesh_cursor -= maximum_value;
                            mesh_cursor += 3;
                            ++scan_count;
                        } while (mesh_values[0] > scan_count);
                    }
                    if (g_keyboard_cheat_toggle_flags[0] == 1) {
                        scan_count = 0;
                        if (mesh_values[0] > 0) {
                            mesh_cursor = mesh_values + 3;
                            do {
                                *mesh_cursor *= 3;
                                mesh_cursor += 3;
                                ++scan_count;
                            } while (mesh_values[0] > scan_count);
                        }
                    }

                    wheel_offset = wheel_record_offset;
                    wheel_index = 0;
                    do {
                        found_wheel = 0;
                        wheel_placement_index = 0;
                        copy_index = 0;
                        if (FT_PLACEMENT_COUNT > 0) {
                            do {
                                if (FT_PLACEMENT(copy_index, 8) - wheel_index - model_code == 1) {
                                    mesh_values = FT_LONG_PTR(g_car_mesh_data + FT_PLACEMENT(copy_index, 4) * 4);
                                    found_wheel = 1;
                                    g_ghost_wheel_mesh_table_anchor[wheel_table_index + wheel_index] =
                                        (FtWorldMesh *)mesh_values;
                                    if (3 * mesh_values[0] + 11 * mesh_values[1] + 2 > 520) {
                                        ft_diag_debug_log("TOO LITTLE WHEEL MSH MEMORY!!\n");
                                        exit(1);
                                    }
                                    maximum_wheel_z = -1000;
                                    FT_WHEEL_X(wheel_table_index + wheel_index) =
                                        FT_PLACEMENT(copy_index, 12) - FT_PLACEMENT(body_offset, 12);
                                    FT_WHEEL_Z(wheel_table_index + wheel_index) =
                                        FT_PLACEMENT(copy_index, 20) - FT_PLACEMENT(body_offset, 20);
                                    scan_count = mesh_values[0];
                                    if (0 < scan_count) {
                                        mesh_cursor = mesh_values + 4;
                                        do {
                                            if (*mesh_cursor > maximum_wheel_z) {
                                                maximum_wheel_z = *mesh_cursor;
                                            }
                                            mesh_cursor += 3;
                                            scan_count -= 1;
                                        } while (scan_count != 0);
                                    }
                                }
                                copy_index += 20;
                                ++wheel_placement_index;
                            } while (FT_PLACEMENT_COUNT > wheel_placement_index);
                        }
                        radius_x[car_index] = abs(FT_WHEEL_X(wheel_table_index + 2));
                        radius_z[car_index] = abs(FT_WHEEL_X(wheel_table_index));
                        *FT_LONG_PTR(FT_WHEEL_RECORD_BASE + wheel_offset) = mesh_values[0];
                        *FT_LONG_PTR(FT_WHEEL_RECORD_BASE + wheel_offset + 4) = abs(maximum_wheel_z);
                        *FT_LONG_PTR(FT_WHEEL_RECORD_BASE + wheel_offset + 8) =
                            abs(FT_WHEEL_Z(wheel_table_index + wheel_index));
                        if (!found_wheel) {
                            ft_diag_debug_log("DIDN'T FOUND WHEEL %d ON CAR %d!!\n", wheel_index, FT_PARTICIPANT_AT(participant_offset)->vehicle_model);
                            exit(1);
                        }
                        wheel_offset += 12;
                        wheel_index += 1;
                    } while (4 > wheel_index);

                    if (FT_PARTICIPANT_AT(participant_offset)->driver_kind != 1) {
                        ft_math_sample_cubic_segments(control[-7], control[-6], control[-5], control[-4],
                            control[-3], control[-2], control[-1], control[0], curve_output);
                        ft_math_sample_cubic_segments(control[1], control[2], control[3], control[4],
                            control[5], control[6], control[7], control[8], curve_output + 200);
                        ft_math_sample_cubic_segments(control[9], control[10], control[11], control[12],
                            control[13], control[14], control[15], control[16], curve_output + 400);
                    } else {
                        fallback = ((int32_t *)(uintptr_t)((uint8_t *)&g_sim_player_drive_profiles[0][0]));
                        ft_math_sample_cubic_segments(fallback[0], fallback[1], fallback[2], fallback[3],
                            fallback[4], fallback[5], fallback[6], fallback[7], curve_output);
                        ft_math_sample_cubic_segments(fallback[8], fallback[9], fallback[10], fallback[11],
                            fallback[12], fallback[13], fallback[14], fallback[15], curve_output + 200);
                        ft_math_sample_cubic_segments(fallback[16], fallback[17], fallback[18], fallback[19],
                            fallback[20], fallback[21], fallback[22], fallback[23], curve_output + 400);
                    }
                }
                body_offset += 20;
                ++body_index;
            } while (FT_PLACEMENT_COUNT > body_index);
        }
        if (!found_body) {
            ft_diag_debug_log("DIDN'T FOUND CAR %d!!\n", FT_PARTICIPANT_AT(participant_offset)->vehicle_model);
            exit(1);
        }
        control += 24;
        curve_output += 600;
        participant_offset += 76;
        wheel_table_index += 4;
        car_index += 1;
        wheel_record_offset += 48;
        model_code += 10;
    } while (model_code < 110);

    active_car_count = g_sim_active_car_count;
    if (active_car_count > 0) {
        wheel_output = g_sim_car_wheel_meshes;
        participant = (FtSimRaceParticipant *)FT_BYTE_PTR(g_race_participant_base);
        do {
            wheel_index = 0;
            do {
                wheel_placement_index = 0;
                if (FT_PLACEMENT_COUNT > 0) {
                    mesh_cursor = FT_LONG_PTR(g_car_placement_data + 8);
                    do {
                        if (participant->vehicle_model * 10 - mesh_cursor[0] + wheel_index == -1) {
                            mesh_values = FT_LONG_PTR(g_car_mesh_data + mesh_cursor[-1] * 4);
                            copy_index = 0;
                            if (3 * mesh_values[0] + 11 * mesh_values[1] + 2 > 0) {
                                do {
                                    FT_LONG_PTR(wheel_output)[copy_index] = mesh_values[copy_index];
                                    ++copy_index;
                                } while (3 * mesh_values[0] + 11 * mesh_values[1] + 2 > copy_index);
                            }
                            scan_count = 0;
                            if (0 < mesh_values[0]) {
                                body_mesh = FT_LONG_PTR(wheel_output + 8);
                                do {
                                    body_mesh[0] += FT_WHEEL_X(participant->vehicle_model * 4 + wheel_index);
                                    body_mesh[2] += FT_WHEEL_Z(participant->vehicle_model * 4 + wheel_index);
                                    body_mesh += 3;
                                    ++scan_count;
                                } while (mesh_values[0] > scan_count);
                            }
                        }
                        mesh_cursor += 5;
                        ++wheel_placement_index;
                    } while (FT_PLACEMENT_COUNT > wheel_placement_index);
                }
                wheel_output += 2080;
                ++wheel_index;
            } while (wheel_index < 4);
            participant++;
            --active_car_count;
        } while (active_car_count != 0);
    }

    motion_offset = 0;
    car_index = 0;
    if (g_sim_active_car_count > 0) {
        special_bounds = FT_LONG_PTR(g_sim_car_special_bounds);
        car_offset = 0;
        participant_offset = 0;
        shadow_bounds = FT_LONG_PTR(g_sim_car_shadow_bounds);
        do {
            if (g_sim_active_car_count != 1) {
                start_offset = *FT_LONG_PTR(g_race_track_segments) * 20;
                origin_x = (double)(*FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 12) + 25600);
                origin_y = (double)(30 - *FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 16));
                origin_z = (double)(*FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 20) + 25600);
                angle = ft_math_wrap_radians(FT_DIRECTION_HEADING - FT_PI_OVER_TWO);
                rank = FT_START_RANK(car_index);
                half_rank = rank / 2;
                lateral = (uint32_t)(half_rank * 2 - rank) < 1 ? 60 : -60;
                longitudinal = -half_rank * 180 - 200;
                origin_x = origin_x + ((double)longitudinal * cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) -
                    (double)lateral * sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO));
                origin_z = origin_z + ((double)longitudinal * sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) +
                    (double)lateral * cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO));
            } else {
                start_offset = *FT_LONG_PTR(g_race_track_segments) * 20;
                origin_x = (double)(*FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 12) + 25600);
                origin_y = (double)(40 - *FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 16));
                origin_z = (double)(*FT_LONG_PTR(((uint8_t *)g_sim_level_placements) + start_offset + 20) + 25600);
                angle = ft_math_wrap_radians(FT_DIRECTION_HEADING - FT_PI_OVER_TWO);
                origin_x = origin_x + cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) * FT_START_DISTANCE;
                origin_z = origin_z + (sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) * FT_START_DISTANCE);
            }
            FT_CAR->start_track_segment = 0;
            FT_CAR->position_x = origin_x;
            FT_CAR->position_y = origin_y;
            FT_CAR->position_z = origin_z;
            FT_CAR->roll_rad = 0.0;
            FT_CAR->heading_rad = angle;
            FT_CAR->motion_heading_rad = 0.0;
            FT_CAR->pitch_rad = 0.0;
            /* This first geometry uses car ordinal, not participant model ID. */
            FT_CAR->rear_axle_x = FT_CAR->position_x - cos(angle) * (double)radius_x[car_index];
            FT_CAR->rear_axle_z = FT_CAR->position_z - sin(angle) * (double)radius_x[car_index];
            FT_CAR->front_axle_x = FT_CAR->position_x + cos(angle) * (double)radius_z[car_index];
            FT_CAR->front_axle_z = FT_CAR->position_z + sin(angle) * (double)radius_z[car_index];
            FT_CAR->rear_axle_velocity_x = 0.0;
            FT_CAR->rear_axle_velocity_z = 0.0;
            FT_CAR->front_axle_velocity_x = 0.0;
            FT_CAR->front_axle_velocity_z = 0.0;
            FT_CAR->steering_rate_deg = 10.0;
            FT_CAR->body_roll_damping = 0.97;
            FT_CAR->body_pitch_damping = 0.97;
            FT_CAR->body_roll_limit_deg = 35.0;
            FT_CAR->body_pitch_limit_deg = 20.0;
            FT_CAR->unused_set_to_50 = 50.0;
            FT_CAR->unused_set_to_80 = 80.0;
            FT_CAR->wheel_surface_codes[0] = 0;
            FT_CAR->wheel_surface_codes[1] = 0;
            FT_CAR->wheel_surface_codes[2] = 0;
            FT_CAR->wheel_surface_codes[3] = 0;
            FT_CAR->ground_height = origin_y;
            FT_CAR->previous_ground_height = origin_y;
            FT_CAR->grip = 0.4;
            FT_CAR->is_airborne = 0;
            FT_CAR->airborne_pitch_rate_rad = 0.01;
            FT_CAR->keyboard_steering = 0;
            FT_CAR->unused_cleared_at_restart_a = 0;
            FT_CAR->unused_cleared_at_restart_b = 0;
            FT_CAR->gear = 1;
            FT_CAR->unused_cleared_at_start_a = 0.0;
            FT_CAR->gear_display = (double)(FT_CAR->gear * 5 - 5);
            FT_CAR->is_just_recovered = 0;
            FT_CAR->track_segment = FT_CAR->start_track_segment;
            FT_CAR->previous_track_segment = FT_CAR->track_segment;
            FT_CAR->track_segment_kind = 0;
            FT_CAR->sampled_track_segment = 0;
            /* Listes de contacts des sondes vidées (premier mot de chaque liste). */
            FT_CAR->probe_contact_objects[0][0] = 0;
            FT_CAR->probe_contact_objects[1][0] = 0;
            FT_CAR->probe_contact_objects[2][0] = 0;
            FT_CAR->probe_contact_objects[3][0] = 0;
            FT_CAR->probe_contact_faces[0][0] = 0;
            FT_CAR->probe_contact_faces[1][0] = 0;
            FT_CAR->probe_contact_faces[2][0] = 0;
            FT_CAR->probe_contact_faces[3][0] = 0;
            FT_CAR->collision_mass = 10.0f;
            FT_CAR->collision_inertia = 4000.0f;
            FT_CAR->engine_overrev_bonus = 0;
            FT_CAR->engine_overrev_frames = 0;
            FT_CAR->has_finished = 0;
            FT_CAR->race_position = FT_START_RANK(car_index);
            FT_CAR->finish_position = 0;
            FT_CAR->turbo_charge = 100.0;
            FT_CAR->turbo_mode = 0;
            FT_CAR->hud_blink_frame = 0;
            FT_CAR->turbo_sound_handle = 0;
            FT_CAR->turbo_sound_delay = 0;
            FT_CAR->turbo_frames = 0;
            FT_CAR->flip_frames = 0;
            FT_CAR->flattened_frames = 0;
            FT_CAR->unused_cleared_at_start_c = 0;
            FT_CAR->lap_quarter = (int32_t)(((double)(FT_CAR->start_track_segment + 4) /
                (double)g_sim_track_segment_count) * FT_FOUR);
            FT_CAR->unused_cleared_at_start_b = 0;
            FT_CAR->nearby_border_origin_x = 0.0;
            FT_CAR->nearby_border_origin_z = 0.0;
            FT_CAR->wrong_way_frames = 0;
            /* B8 and C0 retain the allocation's previous values in the original. */
            FT_CAR->body_roll_tenth_deg = (FT_CAR->roll_rad * FT_DEGREES_PER_RADIAN + FT_CAR->body_roll_tilt_deg) * FT_TEN;
            FT_CAR->body_pitch_tenth_deg = (FT_CAR->pitch_rad * FT_DEGREES_PER_RADIAN + FT_CAR->body_pitch_tilt_deg) * FT_TEN;
            FT_CAR->catch_up_bonus = 1.0;
            FT_CAR->catch_up_update_time = 0.0;
            FT_CAR->rear_axle_distance = radius_x[FT_PARTICIPANT_AT(participant_offset)->vehicle_model];
            FT_CAR->front_axle_distance = radius_z[FT_PARTICIPANT_AT(participant_offset)->vehicle_model];
            FT_CAR->burst_sound_handle = 0;
            FT_CAR->is_qualified = 0;
            FT_CAR->turbo_burst_request = 0;
            FT_CAR->weather_values[0] = 0.0;
            FT_CAR->weather_values[1] = 0.0;
            FT_CAR->weather_values[2] = 0.0;
            FT_CAR->weather_values[3] = 0.0;
            FT_CAR->weather_values[4] = 0.0;
            FT_BODY->mass_kg = (double)g_app_vehicle_initial_motion_values[FT_PARTICIPANT_AT(participant_offset)->vehicle_model];
            FT_BODY->yaw_inertia = 8000.0;
            FT_BODY->unused_set_to_0_6 = 0.6;
            FT_BODY->front_axle_length_m = fabs((double)FT_WHEEL_X(FT_PARTICIPANT_AT(participant_offset)->vehicle_model * 4) * FT_MOTION_SCALE) * FT_ONE_AND_HALF;
            FT_BODY->rear_axle_length_m = fabs((double)FT_WHEEL_X(FT_PARTICIPANT_AT(participant_offset)->vehicle_model * 4 + 2) * FT_MOTION_SCALE) * FT_TWO;
            FT_BODY->heading_rad = FT_CAR->heading_rad;
            scan_count = 3;
            FT_BODY->yaw_rate_rad = 0.0;
            do {
                --scan_count;
                FT_BODY->start_position_x_m[2 - scan_count] = FT_CAR->position_x * FT_MOTION_SCALE;
                FT_BODY->start_position_z_m[2 - scan_count] = FT_CAR->position_z * FT_MOTION_SCALE;
            } while (scan_count != 0);
            FT_BODY->position_x_m = FT_CAR->position_x * FT_MOTION_SCALE;
            FT_BODY->position_z_m = FT_CAR->position_z * FT_MOTION_SCALE;
            FT_BODY->velocity_x_mps = 0.0;
            FT_BODY->velocity_z_mps = 0.0;
            FT_BODY->unused_cleared_a = 0.0;
            FT_BODY->unused_cleared_b = 0.0;
            FT_BODY->forward_speed_mps = 0.0;
            FT_BODY->slope_forward_rad = 0.0;
            FT_BODY->slope_side_rad = 0.0;
            FT_BODY->grip_coefficient = 4.2;
            FT_BODY->friction_coefficient = 4.2;
            FT_BODY->is_sliding = 0;
            FT_BODY->steering_rad = 0.0;
            FT_BODY->drive_force = 0.0;
            participant = FT_PARTICIPANT_AT(participant_offset);
            if (participant->vehicle_model == 7) {
                special_bounds[0] = 4;
                special_bounds[1] = 4;
                special_bounds[2] = 15;
                special_bounds[3] = -10;
                special_bounds[4] = 10;
                special_bounds[5] = 15;
                special_bounds[6] = -25;
                special_bounds[7] = 10;
                special_bounds[8] = 15;
                special_bounds[9] = -40;
                special_bounds[10] = 10;
                special_bounds[11] = 15;
                special_bounds[12] = -55;
                special_bounds[13] = 10;
                special_bounds[14] = 11;
                special_bounds[15] = 0;
                special_bounds[16] = 1;
                special_bounds[17] = 244;
                special_bounds[18] = 11;
                special_bounds[19] = 1;
                special_bounds[20] = 2;
                special_bounds[21] = 244;
                special_bounds[22] = 11;
                special_bounds[23] = 2;
                special_bounds[24] = 3;
                special_bounds[25] = 244;
                special_bounds[26] = 7;
                special_bounds[27] = 3;
                special_bounds[28] = 0;
                special_bounds[29] = 29952;
                special_bounds[30] = 7936;
                special_bounds[31] = 37888;
                special_bounds[32] = 0;
                special_bounds[33] = g_race_view_width_scale * 50;
                special_bounds[34] = g_race_view_height_scale * 50;
            }
            if (car_offset == 0) {
                g_sim_first_car_start_position[0] = (int32_t)*FT_DOUBLE_PTR(g_car_state_base);
                g_sim_first_car_start_position[1] = (int32_t)*FT_DOUBLE_PTR(((uint8_t *)g_car_state_base) + 8);
                g_sim_first_car_start_position[2] = (int32_t)*FT_DOUBLE_PTR(((uint8_t *)g_car_state_base) + 16);
            }
            maximum_x = -1000;
            minimum_x = 1000;
            maximum_z = -1000;
            minimum_z = 1000;
            mesh_values = FT_LONG_PTR(g_car_mesh_table[participant->vehicle_model]);
            scan_count = mesh_values[0];
            if (0 < scan_count) {
                mesh_cursor = mesh_values + 2;
                do {
                    if (maximum_x < mesh_cursor[0]) maximum_x = mesh_cursor[0];
                    if (mesh_cursor[2] > maximum_z) maximum_z = mesh_cursor[2];
                    if (minimum_x > mesh_cursor[0]) minimum_x = mesh_cursor[0];
                    if (mesh_cursor[2] < minimum_z) minimum_z = mesh_cursor[2];
                    mesh_cursor += 3;
                    --scan_count;
                } while (0 != scan_count);
            }
            FT_CAR->body_corner_x[0] = (double)minimum_x * FT_BOUND_SCALE;
            FT_CAR->body_corner_z[0] = (double)minimum_z * FT_BOUND_SCALE;
            FT_CAR->body_corner_x[1] = (double)minimum_x * FT_BOUND_SCALE;
            FT_CAR->body_corner_z[1] = (double)maximum_z * FT_BOUND_SCALE;
            FT_CAR->body_corner_x[2] = (double)maximum_x * FT_BOUND_SCALE;
            FT_CAR->body_corner_z[2] = (double)maximum_z * FT_BOUND_SCALE;
            FT_CAR->body_corner_x[3] = (double)maximum_x * FT_BOUND_SCALE;
            FT_CAR->body_corner_z[3] = (double)minimum_z * FT_BOUND_SCALE;
            FT_BODY->corner_local_x_m[0] = (double)minimum_x * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_z_m[0] = (double)minimum_z * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_x_m[1] = (double)minimum_x * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_z_m[1] = (double)maximum_z * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_x_m[2] = (double)maximum_x * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_z_m[2] = (double)maximum_z * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_x_m[3] = (double)maximum_x * FT_MOTION_BOUND_SCALE;
            FT_BODY->corner_local_z_m[3] = (double)minimum_z * FT_MOTION_BOUND_SCALE;
            FT_BODY->unused_set_to_4 = 4.0;
            FT_CAR->body_max_x = maximum_x;
            FT_CAR->body_min_x = minimum_x;
            FT_CAR->body_max_z = maximum_z;
            FT_CAR->body_min_z = minimum_z;
            shadow_bounds[0] = 4;
            shadow_bounds[1] = 2;
            shadow_bounds[2] = maximum_x;
            shadow_bounds[3] = 0;
            shadow_bounds[4] = maximum_z;
            shadow_bounds[5] = minimum_x;
            shadow_bounds[6] = 0;
            shadow_bounds[7] = maximum_z;
            shadow_bounds[8] = maximum_x;
            shadow_bounds[9] = 0;
            shadow_bounds[10] = minimum_z;
            shadow_bounds[11] = minimum_x;
            shadow_bounds[12] = 0;
            shadow_bounds[13] = minimum_z;
            shadow_bounds[14] = 20;
            shadow_bounds[15] = 0;
            shadow_bounds[16] = 1;
            shadow_bounds[17] = 3;
            shadow_bounds[18] = 40;
            shadow_bounds[19] = 20;
            shadow_bounds += 30;
            motion_offset += 464;
            special_bounds += 50;
            shadow_bounds[-10] = 0;
            participant_offset += 76;
            shadow_bounds[-9] = 3;
            car_offset += 18508;
            shadow_bounds[-8] = 2;
            shadow_bounds[-7] = 40;
            shadow_bounds[-6] = 0;
            ++car_index;
        } while (g_sim_active_car_count > car_index);
    }
}
#undef FT_BYTE_PTR
#undef FT_LONG_PTR
#undef FT_ADDRESS_PTR
#undef FT_PARTICIPANT_RECORD_SIZE
#undef FT_CAR_STATE_STRIDE
#undef FT_CAR_MOTION_STRIDE
#undef FT_CAR_MESH_ASSET_SLOT_SIZE
#undef FT_TRACK_PLACEMENT_RECORD_SIZE
#undef FT_CAR_MESH_RECORD_STRIDE
#undef FT_WHEEL_RECORD_BASE
#undef FT_WHEEL_X
#undef FT_WHEEL_Z
#undef FT_PLACEMENT
#undef FT_PLACEMENT_COUNT
#undef FT_PARTICIPANT_AT
#undef FT_DOUBLE_PTR
#undef FT_CAR
#undef FT_BODY
#undef FT_PI_OVER_TWO
#undef FT_START_DISTANCE
#undef FT_TEN
#undef FT_FOUR
#undef FT_DEGREES_PER_RADIAN
#undef FT_MOTION_SCALE
#undef FT_ONE_AND_HALF
#undef FT_TWO
#undef FT_BOUND_SCALE
#undef FT_MOTION_BOUND_SCALE
#undef FT_START_RANK
#undef FT_DIRECTION_HEADING
