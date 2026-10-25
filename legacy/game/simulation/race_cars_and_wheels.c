/* Race cars and wheels setup (0x0041D180). Original file proven by its constant pool 0x00479890-0x0047994F: its 0.0 (0x004798A0) and 1.0 (0x00479908) repeat those of the preceding files. */
#include "simulation/race_cars_and_wheels.h"
#include "reconstruction/global_data_links.h"

#define FT_BYTE_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_LONG_PTR(address) ((long *)(uintptr_t)(address))
#define FT_ADDRESS_PTR(address) ((FtAddress32 *)(uintptr_t)(address))
#define FT_PARTICIPANT_RECORD_SIZE 76
#define FT_CAR_STATE_STRIDE 18508
#define FT_CAR_MOTION_STRIDE 464
#define FT_CAR_MESH_ASSET_SLOT_SIZE 4
#define FT_TRACK_PLACEMENT_RECORD_SIZE 20
#define FT_CAR_MESH_RECORD_STRIDE 12
#define FT_WHEEL_RECORD_BASE (*((FtAddress32 *)(uintptr_t)((uint8_t *)&g_sim_car_mesh_point_table)))
#define FT_WHEEL_X(index) (((long *)(uintptr_t)((uint8_t *)&g_race_wheel_offsets_x[0]))[index])
#define FT_WHEEL_Z(index) (((long *)(uintptr_t)((uint8_t *)&g_race_wheel_offsets_z[0]))[index])
#undef FT_PLACEMENT
#define FT_PLACEMENT(offset, field) (*FT_LONG_PTR(g_car_placement_data + (offset) + (field)))
#undef FT_PLACEMENT_COUNT
#define FT_PLACEMENT_COUNT (*FT_LONG_PTR(g_car_placement_data))
#define FT_PARTICIPANT(offset, field) (*FT_LONG_PTR(g_race_participant_base + (offset) + (field)))
#define FT_DOUBLE_PTR(address) ((double *)(uintptr_t)(address))
#define FT_CAR_LONG(offset) (*FT_LONG_PTR(g_car_state_base + car_offset + (offset)))
#define FT_CAR_DOUBLE(offset) (*FT_DOUBLE_PTR(g_car_state_base + car_offset + (offset)))
#define FT_CAR_FLOAT(offset) (*(float *)(uintptr_t)(g_car_state_base + car_offset + (offset)))
#define FT_MOTION_DOUBLE(offset) (*FT_DOUBLE_PTR(g_car_motion_base + motion_offset + (offset)))
#define FT_MOTION_LONG(offset) (*FT_LONG_PTR(g_car_motion_base + motion_offset + (offset)))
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
#define FT_DIRECTION_HEADING (*FT_DOUBLE_PTR((*(FtAddress32 *)(g_track_region_name + 0x20)) + 4))

/* Origine : 0x0041D180 InitializeRaceCarsAndWheels. */
/*
 * Allocates race records, normalizes eleven vehicle models, binds their wheels
 * and builds participant wheel meshes, positions, physics records and bounds.
 * Parameters: none. Returns: nothing.
 */
void ft_sim_initialize_race_cars_and_wheels(void)
{
    long *mesh_cursor;
    long *mesh_values;
    long *control;
    long *fallback;
    short *curve_output;
    unsigned char *wheel_output;
    unsigned char *participant;
    long *body_mesh;
    long *special_bounds;
    long *shadow_bounds;
    long radius_x[11];
    long radius_z[11];
    long active_car_count;
    long allocation_size;
    long model_code;
    long participant_offset;
    int wheel_table_index;
    long body_offset;
    long wheel_record_offset;
    long body_index;
    long found_body;
    long wheel_index;
    long wheel_offset;
    long wheel_placement_index;
    long found_wheel;
    long maximum_value;
    long maximum_wheel_z;
    long mesh_count;
    long scan_count;
    long copy_index;
    long car_index;
    long car_offset;
    int motion_offset;
    long start_offset;
    long rank;
    long half_rank;
    long longitudinal;
    long lateral;
    long maximum_x;
    long maximum_z;
    long minimum_x;
    long minimum_z;
    long motion_cursor;
    double origin_x;
    double origin_y;
    double origin_z;
    double angle;
    active_car_count = g_sim_active_car_count;
    allocation_size = (((active_car_count << 8) + active_car_count) * 9 * 2 +
        active_car_count) * 4;
    g_car_state_base = ft_platform_allocate_from_memory_arena(
        g_FtMainMemoryArenaByOffset55307C, (unsigned long)allocation_size);
    active_car_count = g_sim_active_car_count;
    g_game_arena_allocated_byte_count += (unsigned long)
        ((((active_car_count << 8) + active_car_count) * 9 * 2 + active_car_count) * 4);
    if (g_car_state_base == 0) {
        ft_app_fatal_out_of_memory();
    }

    FT_WHEEL_RECORD_BASE = ft_platform_allocate_from_memory_arena(
        g_FtMainMemoryArenaByOffset55307C, 528);
    g_game_arena_allocated_byte_count +=
        (unsigned long)g_sim_active_car_count * 48;
    if (FT_WHEEL_RECORD_BASE == 0) {
        ft_app_fatal_out_of_memory();
    }

    active_car_count = g_sim_active_car_count;
    allocation_size = ((active_car_count << 3) - active_car_count);
    allocation_size = (active_car_count + allocation_size * 4) << 4;
    g_car_motion_base = ft_platform_allocate_from_memory_arena(
        g_FtMainMemoryArenaByOffset55307C, (unsigned long)allocation_size);
    active_car_count = g_sim_active_car_count;
    g_game_arena_allocated_byte_count += (unsigned long)
        ((active_car_count + ((active_car_count << 3) - active_car_count) * 4) << 4);
    if (g_car_motion_base == 0) {
        ft_app_fatal_out_of_memory();
    }

    /* First control row ends at 0x00492574; its eight LONGs begin at 0x00492558. */
    control = FT_LONG_PTR(g_FtObservedInitializedBlock_004924F8 + 124);
    ft_app_configure_race_participant_vehicles();
    curve_output = (short *)(void *)g_FtOpaqueZeroFillRegion_0054F9F0;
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
                    FT_ADDRESS_PTR(&g_car_mesh_asset_table_anchor)[car_index] =
                        g_car_mesh_data + FT_PLACEMENT(body_offset, 4) * 4;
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
                                    FT_ADDRESS_PTR(&g_ghost_wheel_mesh_table_anchor)[wheel_table_index + wheel_index] =
                                        (FtAddress32)(uintptr_t)mesh_values;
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
                            ft_diag_debug_log("DIDN'T FOUND WHEEL %d ON CAR %d!!\n", wheel_index, FT_PARTICIPANT(participant_offset, 0));
                            exit(1);
                        }
                        wheel_offset += 12;
                        wheel_index += 1;
                    } while (4 > wheel_index);

                    if (FT_PARTICIPANT(participant_offset, 4) != 1) {
                        ft_math_sample_cubic_segments(control[-7], control[-6], control[-5], control[-4],
                            control[-3], control[-2], control[-1], control[0], curve_output);
                        ft_math_sample_cubic_segments(control[1], control[2], control[3], control[4],
                            control[5], control[6], control[7], control[8], curve_output + 200);
                        ft_math_sample_cubic_segments(control[9], control[10], control[11], control[12],
                            control[13], control[14], control[15], control[16], curve_output + 400);
                    } else {
                        fallback = FT_LONG_PTR(g_FtObservedAbsoluteData_00492978);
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
            ft_diag_debug_log("DIDN'T FOUND CAR %d!!\n", FT_PARTICIPANT(participant_offset, 0));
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
        wheel_output = g_FtObservedAbsoluteData_005537D0;
        participant = FT_BYTE_PTR(g_race_participant_base);
        do {
            wheel_index = 0;
            do {
                wheel_placement_index = 0;
                if (FT_PLACEMENT_COUNT > 0) {
                    mesh_cursor = FT_LONG_PTR(g_car_placement_data + 8);
                    do {
                        if (FT_LONG_PTR(participant)[0] * 10 - mesh_cursor[0] + wheel_index == -1) {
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
                                    body_mesh[0] += FT_WHEEL_X(FT_LONG_PTR(participant)[0] * 4 + wheel_index);
                                    body_mesh[2] += FT_WHEEL_Z(FT_LONG_PTR(participant)[0] * 4 + wheel_index);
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
            participant += 76;
            --active_car_count;
        } while (active_car_count != 0);
    }

    motion_offset = 0;
    car_index = 0;
    if (g_sim_active_car_count > 0) {
        special_bounds = FT_LONG_PTR(g_FtObservedAbsoluteData_00527F80);
        car_offset = 0;
        participant_offset = 0;
        shadow_bounds = FT_LONG_PTR(g_FtObservedAbsoluteData_0058C4E0);
        do {
            if (g_sim_active_car_count != 1) {
                start_offset = *FT_LONG_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) * 20;
                origin_x = (double)(*FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 12) + 25600);
                origin_y = (double)(30 - *FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 16));
                origin_z = (double)(*FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 20) + 25600);
                angle = ft_math_wrap_radians(FT_DIRECTION_HEADING - FT_PI_OVER_TWO);
                rank = FT_START_RANK(car_index);
                half_rank = rank / 2;
                lateral = (unsigned long)(half_rank * 2 - rank) < 1 ? 60 : -60;
                longitudinal = -half_rank * 180 - 200;
                origin_x = origin_x + ((double)longitudinal * cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) -
                    (double)lateral * sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO));
                origin_z = origin_z + ((double)longitudinal * sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) +
                    (double)lateral * cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO));
            } else {
                start_offset = *FT_LONG_PTR((*(FtAddress32 *)(g_track_region_name + 0x20))) * 20;
                origin_x = (double)(*FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 12) + 25600);
                origin_y = (double)(40 - *FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 16));
                origin_z = (double)(*FT_LONG_PTR(g_sim_animated_object_count_pointer + start_offset + 20) + 25600);
                angle = ft_math_wrap_radians(FT_DIRECTION_HEADING - FT_PI_OVER_TWO);
                origin_x = origin_x + cos(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) * FT_START_DISTANCE;
                origin_z = origin_z + (sin(FT_DIRECTION_HEADING - FT_PI_OVER_TWO) * FT_START_DISTANCE);
            }
            FT_CAR_LONG(0x568) = 0;
            FT_CAR_DOUBLE(0) = origin_x;
            FT_CAR_DOUBLE(8) = origin_y;
            FT_CAR_DOUBLE(16) = origin_z;
            FT_CAR_DOUBLE(0x108) = 0.0;
            FT_CAR_DOUBLE(0xF8) = angle;
            FT_CAR_DOUBLE(0x100) = 0.0;
            FT_CAR_DOUBLE(0x110) = 0.0;
            /* This first geometry uses car ordinal, not participant model ID. */
            FT_CAR_DOUBLE(0x48) = FT_CAR_DOUBLE(0) - cos(angle) * (double)radius_x[car_index];
            FT_CAR_DOUBLE(0x50) = FT_CAR_DOUBLE(16) - sin(angle) * (double)radius_x[car_index];
            FT_CAR_DOUBLE(0x68) = FT_CAR_DOUBLE(0) + cos(angle) * (double)radius_z[car_index];
            FT_CAR_DOUBLE(0x70) = FT_CAR_DOUBLE(16) + sin(angle) * (double)radius_z[car_index];
            FT_CAR_DOUBLE(0x58) = 0.0;
            FT_CAR_DOUBLE(0x60) = 0.0;
            FT_CAR_DOUBLE(0x78) = 0.0;
            FT_CAR_DOUBLE(0x80) = 0.0;
            FT_CAR_DOUBLE(0xA8) = 10.0;
            FT_CAR_DOUBLE(0xC8) = 0.97;
            FT_CAR_DOUBLE(0xD0) = 0.97;
            FT_CAR_DOUBLE(0xD8) = 35.0;
            FT_CAR_DOUBLE(0xE0) = 20.0;
            FT_CAR_DOUBLE(0xE8) = 50.0;
            FT_CAR_DOUBLE(0xF0) = 80.0;
            FT_CAR_LONG(0x150) = 0;
            FT_CAR_LONG(0x154) = 0;
            FT_CAR_LONG(0x158) = 0;
            FT_CAR_LONG(0x15C) = 0;
            FT_CAR_DOUBLE(0x120) = origin_y;
            FT_CAR_DOUBLE(0x128) = origin_y;
            FT_CAR_DOUBLE(0x148) = 0.4;
            FT_CAR_LONG(0x270) = 0;
            FT_CAR_DOUBLE(0x130) = 0.01;
            FT_CAR_LONG(0x344) = 0;
            FT_CAR_LONG(0x348) = 0;
            FT_CAR_LONG(0x34C) = 0;
            FT_CAR_LONG(0x27C) = 1;
            FT_CAR_DOUBLE(0x290) = 0.0;
            FT_CAR_DOUBLE(0x280) = (double)(FT_CAR_LONG(0x27C) * 5 - 5);
            FT_CAR_LONG(0x350) = 0;
            FT_CAR_LONG(0x364) = FT_CAR_LONG(0x568);
            FT_CAR_LONG(0x368) = FT_CAR_LONG(0x364);
            FT_CAR_LONG(0x36C) = 0;
            FT_CAR_LONG(0x370) = 0;
            FT_CAR_LONG(0x3DC) = 0;
            FT_CAR_LONG(0x404) = 0;
            FT_CAR_LONG(0x42C) = 0;
            FT_CAR_LONG(0x454) = 0;
            FT_CAR_LONG(0x47C) = 0;
            FT_CAR_LONG(0x4A4) = 0;
            FT_CAR_LONG(0x4CC) = 0;
            FT_CAR_LONG(0x4F4) = 0;
            FT_CAR_FLOAT(0x634) = 10.0f;
            FT_CAR_FLOAT(0x638) = 4000.0f;
            FT_CAR_LONG(0x51C) = 0;
            FT_CAR_LONG(0x520) = 0;
            FT_CAR_LONG(0x528) = 0;
            FT_CAR_LONG(0x39C) = FT_START_RANK(car_index);
            FT_CAR_LONG(0x3A0) = 0;
            FT_CAR_DOUBLE(0x534) = 100.0;
            FT_CAR_LONG(0x53C) = 0;
            FT_CAR_LONG(0x540) = 0;
            FT_CAR_LONG(0x544) = 0;
            FT_CAR_LONG(0x548) = 0;
            FT_CAR_LONG(0x54C) = 0;
            FT_CAR_LONG(0x554) = 0;
            FT_CAR_LONG(0x558) = 0;
            FT_CAR_LONG(0x564) = 0;
            FT_CAR_LONG(0x378) = (long)(((double)(FT_CAR_LONG(0x568) + 4) /
                (double)g_FtRaceParticipantCountByOffset5287F8) * FT_FOUR);
            FT_CAR_LONG(0x340) = 0;
            FT_CAR_DOUBLE(0x4834) = 0.0;
            FT_CAR_DOUBLE(0x483C) = 0.0;
            FT_CAR_LONG(0x580) = 0;
            /* B8 and C0 retain the allocation's previous values in the original. */
            FT_CAR_DOUBLE(0x584) = (FT_CAR_DOUBLE(0x108) * FT_DEGREES_PER_RADIAN + FT_CAR_DOUBLE(0xB8)) * FT_TEN;
            FT_CAR_DOUBLE(0x58C) = (FT_CAR_DOUBLE(0x110) * FT_DEGREES_PER_RADIAN + FT_CAR_DOUBLE(0xC0)) * FT_TEN;
            FT_CAR_DOUBLE(0x594) = 1.0;
            FT_CAR_DOUBLE(0x59C) = 0.0;
            FT_CAR_LONG(0x5B0) = radius_x[FT_PARTICIPANT(participant_offset, 0)];
            FT_CAR_LONG(0x5AC) = radius_z[FT_PARTICIPANT(participant_offset, 0)];
            FT_CAR_LONG(0x5C4) = 0;
            FT_CAR_LONG(0x604) = 0;
            FT_CAR_LONG(0x550) = 0;
            FT_CAR_DOUBLE(0x60C) = 0.0;
            FT_CAR_DOUBLE(0x614) = 0.0;
            FT_CAR_DOUBLE(0x61C) = 0.0;
            FT_CAR_DOUBLE(0x624) = 0.0;
            FT_CAR_DOUBLE(0x62C) = 0.0;
            FT_MOTION_DOUBLE(0) = (double)g_app_vehicle_initial_motion_values[FT_PARTICIPANT(participant_offset, 0)];
            FT_MOTION_DOUBLE(8) = 8000.0;
            FT_MOTION_DOUBLE(16) = 0.6;
            FT_MOTION_DOUBLE(24) = fabs((double)FT_WHEEL_X(FT_PARTICIPANT(participant_offset, 0) * 4) * FT_MOTION_SCALE) * FT_ONE_AND_HALF;
            FT_MOTION_DOUBLE(32) = fabs((double)FT_WHEEL_X(FT_PARTICIPANT(participant_offset, 0) * 4 + 2) * FT_MOTION_SCALE) * FT_TWO;
            FT_MOTION_DOUBLE(40) = FT_CAR_DOUBLE(0xF8);
            scan_count = 3;
            FT_MOTION_DOUBLE(48) = 0.0;
            motion_cursor = motion_offset;
            do {
                motion_cursor += 8;
                --scan_count;
                *FT_DOUBLE_PTR(g_car_motion_base + motion_cursor + 48) = FT_CAR_DOUBLE(0) * FT_MOTION_SCALE;
                *FT_DOUBLE_PTR(g_car_motion_base + motion_cursor + 72) = FT_CAR_DOUBLE(16) * FT_MOTION_SCALE;
            } while (scan_count != 0);
            FT_MOTION_DOUBLE(0x68) = FT_CAR_DOUBLE(0) * FT_MOTION_SCALE;
            FT_MOTION_DOUBLE(0x70) = FT_CAR_DOUBLE(16) * FT_MOTION_SCALE;
            FT_MOTION_DOUBLE(0x78) = 0.0;
            FT_MOTION_DOUBLE(0x80) = 0.0;
            FT_MOTION_DOUBLE(0x88) = 0.0;
            FT_MOTION_DOUBLE(0x90) = 0.0;
            FT_MOTION_DOUBLE(0x98) = 0.0;
            FT_MOTION_DOUBLE(0xB4) = 0.0;
            FT_MOTION_DOUBLE(0xBC) = 0.0;
            FT_MOTION_DOUBLE(0xC4) = 4.2;
            FT_MOTION_DOUBLE(0xCC) = 4.2;
            FT_MOTION_LONG(0xD4) = 0;
            FT_MOTION_DOUBLE(0xAC) = 0.0;
            FT_MOTION_DOUBLE(0xD8) = 0.0;
            participant = FT_BYTE_PTR(participant_offset + g_race_participant_base);
            if (*FT_LONG_PTR(participant) == 7) {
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
                special_bounds[33] = g_FtWorldRenderWidthScaleByOffset552D80 * 50;
                special_bounds[34] = (*(long *)(g_track_region_name + 0x1c)) * 50;
            }
            if (car_offset == 0) {
                FT_LONG_PTR(g_FtObservedAbsoluteData_005530BC)[0] = (long)*FT_DOUBLE_PTR(g_car_state_base);
                FT_LONG_PTR(g_FtObservedAbsoluteData_005530BC)[1] = (long)*FT_DOUBLE_PTR(g_car_state_base + 8);
                FT_LONG_PTR(g_FtObservedAbsoluteData_005530BC)[2] = (long)*FT_DOUBLE_PTR(g_car_state_base + 16);
            }
            maximum_x = -1000;
            minimum_x = 1000;
            maximum_z = -1000;
            minimum_z = 1000;
            mesh_values = FT_LONG_PTR(FT_ADDRESS_PTR(&g_car_mesh_asset_table_anchor)[*FT_LONG_PTR(participant)]);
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
            FT_CAR_DOUBLE(0x2FC) = (double)minimum_x * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x31C) = (double)minimum_z * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x304) = (double)minimum_x * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x324) = (double)maximum_z * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x30C) = (double)maximum_x * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x32C) = (double)maximum_z * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x314) = (double)maximum_x * FT_BOUND_SCALE;
            FT_CAR_DOUBLE(0x334) = (double)minimum_z * FT_BOUND_SCALE;
            FT_MOTION_DOUBLE(0xF0) = (double)minimum_x * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x110) = (double)minimum_z * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0xF8) = (double)minimum_x * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x118) = (double)maximum_z * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x100) = (double)maximum_x * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x120) = (double)maximum_z * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x108) = (double)maximum_x * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x128) = (double)minimum_z * FT_MOTION_BOUND_SCALE;
            FT_MOTION_DOUBLE(0x130) = 4.0;
            FT_CAR_LONG(0x5B4) = maximum_x;
            FT_CAR_LONG(0x5B8) = minimum_x;
            FT_CAR_LONG(0x5BC) = maximum_z;
            FT_CAR_LONG(0x5C0) = minimum_z;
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
#undef FT_PARTICIPANT
#undef FT_DOUBLE_PTR
#undef FT_CAR_LONG
#undef FT_CAR_DOUBLE
#undef FT_CAR_FLOAT
#undef FT_MOTION_DOUBLE
#undef FT_MOTION_LONG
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
