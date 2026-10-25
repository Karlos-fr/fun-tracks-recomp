/*
 * ft_sim_update_car_pair_averages, ft_sim_update_car_track_collision_state, ft_sim_find_track_surface_near_car,
 * ft_sim_collect_nearby_track_collision_geometry: one original source file (0x00427D70, 0x00427DC0,
 * 0x00428730, 0x00428B90).
 * Boundary with the previous file (change_car_mesh_for_state): 0.5 at 0x00479E08 and
 * 0x00479DF0.
 * No duplicated constant between ft_sim_update_car_pair_averages (0.5) and ft_sim_find_track_surface_near_car
 * (500.0); ft_sim_update_car_track_collision_state and ft_sim_collect_nearby_track_collision_geometry read no
 * constant: kept together. Their .bss follows the code order and 0x004C5AE0 is shared
 * by ft_sim_find_track_surface_near_car and ft_sim_collect_nearby_track_collision_geometry.
 * Routines of other units follow (0x004290A0...).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_car_track_collision_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Origine : 0x00427D70 UpdateCarPairAverages. */
/*
 * Store the two pair averages at +0x640 and +0x648 in the car state.
 * Parameters: car_index selects a 18508-byte car record.
 * Returns: nothing.
 */
void __cdecl ft_sim_update_car_pair_averages(long car_index)
{
    ((FtCarPairView *)g_car_state_base)[car_index].average_640 =
        (((FtCarPairView *)g_car_state_base)[car_index].field_058 +
         ((FtCarPairView *)g_car_state_base)[car_index].field_078) *
        0.5;
    ((FtCarPairView *)g_car_state_base)[car_index].average_648 =
        (((FtCarPairView *)g_car_state_base)[car_index].field_080 +
         ((FtCarPairView *)g_car_state_base)[car_index].field_060) *
        0.5;
}

/* Keep checks after the bodies: declaration context affects MSVC 4.2. */
typedef char FtCarMotionStrideCheck[(sizeof(FtCarMotionView) == 0x1D0) ? 1 : -1];

typedef char FtCarStateStrideCheck[(sizeof(FtCarStateView) == 0x484C) ? 1 : -1];

FT_CAR_STATE_MOTION_MOTION_ASSERT(sizeof(FtPlanarResponseCar) == 0x484c, "car stride");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, position_18) == 0x18, "position 18");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, position_28) == 0x28, "position 28");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, reference_30) == 0x30, "reference 30");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, reference_40) == 0x40, "reference 40");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, response_b8) == 0xb8, "response b8");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, response_c0) == 0xc0, "response c0");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, damping_c8) == 0xc8, "damping c8");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, damping_d0) == 0xd0, "damping d0");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, limit_d8) == 0xd8, "limit d8");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, limit_e0) == 0xe0, "limit e0");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseCar, heading_f8) == 0xf8, "heading f8");

FT_CAR_STATE_MOTION_MOTION_ASSERT(sizeof(FtPlanarResponseParticipant) == 0x4c, "participant stride");

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtPlanarResponseParticipant, type_00) == 0, "participant type");

typedef char FtCarPairStrideCheck[(sizeof(FtCarPairView) == 0x484C) ? 1 : -1];

FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarMotionView, planar_position_68) == 0x68, "motion position 68");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarMotionView, planar_position_70) == 0x70, "motion position 70");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarMotionView, planar_velocity_78) == 0x78, "motion velocity 78");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarMotionView, planar_velocity_80) == 0x80, "motion velocity 80");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarStateView, state_4848) == 0x4848, "motion state 4848");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, field_058) == 0x58, "pair 58");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, field_060) == 0x60, "pair 60");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, field_078) == 0x78, "pair 78");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, field_080) == 0x80, "pair 80");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, average_640) == 0x640, "pair average 640");
FT_CAR_STATE_MOTION_MOTION_ASSERT(offsetof(FtCarPairView, average_648) == 0x648, "pair average 648");

/* update car track collision state */
/* Integer track-face scan, polygon parity and shared collision result.
 */

/* Narrow source views of existing owners and interior aliases. */

/* Indexing beyond the first record is observed, without proving a larger owner. */

/* Origine : 0x00427DC0 UpdateCarTrackCollisionState. */
/* Scan regular and special track faces, then return the shared 16-DWORD result.
 * Parameters: x,y,z tested integer coordinates; pointer_slot positive enables
 * car pointer lists at slot*10; height_bias enters the signed candidate metric.
 * Returns: shared result; its first word is -1 when no usable face is found.
 */
FtSpatialResult412F00Partial *ft_sim_update_car_track_collision_state(long x, long y, long z,
                                         long pointer_slot, long height_bias)
{
    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen;
     * scan and product_a/product_b are unused but their removal shifts the
     * compiler's hidden numbering for the whole unit. */
    int cb_x;
    int *face;
    long *mesh;
    long *candidate;
    long record_index;
    long vertex_a;
    long candidate_count;
    long threshold;
    long special_found;
    long vertex_c;
    unsigned long surface_bits;
    long face_index;
    long center_x;
    int center_z;
    long ab_z;
    int center_y;
    long point;
    long previous;
    long z_current;
    long ax;
    long intersection;
    long best_metric;
    long selected_index;
    long metric;
    long inside;
    int ay;
    long az;
    int by;
    long bx;
    long bz;
    long cx;
    long cy;
    long cz;
    long ab_x;
    int ab_y;
    long vertex_b;
    long cb_z;
    unsigned char *record;
    long cb_y;
    candidate_count = 0;
    special_found = 0;

    if (FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 + g_app_active_race_participant_index * FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0, 0x274)) threshold = 900;
    else threshold = 600;
    /* The record counter is cleared before the count test, as in a for loop. */
    record_index = 0;
    if (FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CONTEXT_27DC0, 0x60) > 0) {
        do {

            record = FT_UPDATE_CAR_TRACK_COLLISION_STATE_RECORD_TABLE_27DC0[record_index];
            center_x = FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 0x0c);
            center_y = FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 0x10);
            center_z = FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 0x14);
            mesh = (long *)FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 4);
            if (FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e) < 100) {
                face = mesh + 2 + mesh[0] * 3;
                x = x - (center_x);
                y -= center_y;
                z -= center_z;
                if (labs(x) < threshold && labs(z) < threshold) {
                    face_index = 0;
                    if (mesh[1] > 0) {
                        candidate = FT_UPDATE_CAR_TRACK_COLLISION_STATE_CANDIDATES_27DC0 + candidate_count * 16;
                        do {
                            vertex_a = face[1] * 3;
                            vertex_b = face[2] * 3;
                            vertex_c = 3 * face[3];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[0] = mesh[2 + vertex_a];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[1] = mesh[2 + vertex_b];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[2] = mesh[2 + vertex_c];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[0] = mesh[4 + vertex_a];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[1] = mesh[4 + vertex_b];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[2] = mesh[4 + vertex_c];
                            if (labs((FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[1] + FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[2] + FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[0]) / 3 - x) < 200 &&
                                labs((FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[1] + FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[2] + FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[0]) / 3 - z) < 200) {
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[0] = mesh[3 + vertex_a];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[1] = mesh[3 + vertex_b];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[2] = mesh[3 + vertex_c];
                                inside = 0;
                                point = 0;
                                previous = 2;
                                do {
                                    z_current = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[point];
                                    if ((z_current <= z && z < FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous]) ||
                                        (FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous] <= z && z_current > z)) {
                                        intersection = (FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[previous] - FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[point]) *
                                                       (z - z_current) /
                                                       (FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous] - z_current) + FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[point];
                                        if (x < intersection) inside = !inside;
                                    }
                                    previous = point;
                                    ++point;
                                } while (point < 3);
                                if (inside) {
                                    surface_bits = (unsigned long)face[0] & 0xffff0000;
                                    if (surface_bits < 0x00280000 || 0x004f0000 < surface_bits) {
                                        if (pointer_slot > 0) {
                                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 + g_app_active_race_participant_index * FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0,
                                                 0x3dc + (candidate_count + pointer_slot * 10) * 4) = (long)record;
                                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 + g_app_active_race_participant_index * FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0,
                                                 0x47c + (candidate_count + pointer_slot * 10) * 4) = (long)face;
                                        }
                                        candidate[0] = (unsigned long)face[0] >> 16;
                                        candidate[1] = center_x;
                                        candidate[2] = center_y;
                                        candidate[3] = center_z;
                                        candidate[4] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[0];
                                        candidate[5] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[0];
                                        candidate[6] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[0];
                                        candidate[7] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[1];
                                        candidate[8] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[1];
                                        candidate[9] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[1];
                                        candidate[10] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[2];
                                        candidate[11] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[2];
                                        candidate[12] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[2];
                                        candidate[13] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 0);
                                        candidate[14] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x20);
                                        /* The cursor advances before the last field, then the count. */
                                        candidate += 16;
                                        candidate[-1] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e);
                                        candidate_count++;
                                        if ((unsigned char *)candidate > g_FtObservedAbsoluteData_004C5528 + 512)
                                            ft_diag_debug_log("N\344, nu g\345r det f\366rl\345ngt\012");
                                    }
                                }
                            }
                            face += 11;
                            face_index++;
                        } while (face_index < mesh[1]);
                    }
                }
                x += center_x;
                y += center_y;
                z = z + (center_z);
            } else if (FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e) >= 300 && FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e) < 350 &&
                       FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] < 350 && FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] >= 0) {
                face = mesh + 2 + mesh[0] * 3;
                x -= (center_x);
                y = y - (center_y);
                z -= center_z;
                if (labs(x) < threshold && labs(z) < threshold && labs(y) < 190) {
                    face_index = 0;
                    if (mesh[1] > 0) {
                        do {
                            vertex_a = face[1] * 3;
                            vertex_b = face[2] * 3;
                            vertex_c = face[3] * 3;
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[0] = mesh[2 + vertex_a];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[1] = mesh[2 + vertex_b];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[2] = mesh[2 + vertex_c];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[0] = mesh[4 + vertex_a];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[1] = mesh[4 + vertex_b];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[2] = mesh[4 + vertex_c];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[0] = mesh[3 + vertex_a];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[1] = mesh[3 + vertex_b];
                            FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[2] = mesh[3 + vertex_c];
                            inside = 0;
                            point = 0;
                            previous = 2;
                            do {
                                z_current = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[point];
                                if ((z_current <= z && FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous] > z) ||
                                    (FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous] <= z && z_current > z)) {
                                    intersection = (FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[previous] - FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[point]) *
                                                   (z - z_current) /
                                                   (FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[previous] - z_current) + FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[point];
                                    if (intersection > x) inside = !inside;
                                }
                                previous = point;
                                point++;
                            } while (point < 3);
                            if (inside) {
                                special_found = 1;
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e);
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[1] = center_x;
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[2] = center_y;
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[3] = center_z;
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[4] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[0];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[5] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[0];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[6] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[0];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[7] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[1];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[8] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[1];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[9] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[1];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[10] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_X_27DC0[2];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[11] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Y_27DC0[2];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[12] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_Z_27DC0[2];
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[13] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(record, 0);
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[14] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x20);
                                FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[15] = FT_UPDATE_CAR_TRACK_COLLISION_STATE_W(record, 0x1e);
                                break;
                            }
                            face += 11;
                            face_index++;
                        } while (face_index < mesh[1]);
                    }
                }
                x += center_x;
                y += center_y;
                z += center_z;
            }
            record_index++;
        } while (record_index < FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CONTEXT_27DC0, 0x60));
    }
    if (pointer_slot > 0) {
        FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 + g_app_active_race_participant_index * FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0,
             0x3dc + (candidate_count + pointer_slot * 10) * 4) = 0;
        FT_UPDATE_CAR_TRACK_COLLISION_STATE_L(FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_BASE_27DC0 + g_app_active_race_participant_index * FT_UPDATE_CAR_TRACK_COLLISION_STATE_CAR_STRIDE_27DC0,
             0x47c + (candidate_count + pointer_slot * 10) * 4) = 0;
    }
    if (candidate_count > 0 && special_found == 0) {
        selected_index = 0;
        record_index = 0;
        best_metric = 1000000;
        for (record_index = 0; record_index < candidate_count; record_index++) {
            ab_x = FT_TRACK_CANDIDATE_FIELD(record_index, 4) - FT_TRACK_CANDIDATE_FIELD(record_index, 7);
            ab_z = FT_TRACK_CANDIDATE_FIELD(record_index, 6) - FT_TRACK_CANDIDATE_FIELD(record_index, 9);
            cb_x = FT_TRACK_CANDIDATE_FIELD(record_index, 10) - FT_TRACK_CANDIDATE_FIELD(record_index, 7);
            cb_z = FT_TRACK_CANDIDATE_FIELD(record_index, 12) - FT_TRACK_CANDIDATE_FIELD(record_index, 9);
            /* Keep integer differences and division in observed order. */
            metric = (FT_TRACK_CANDIDATE_FIELD(record_index, 8) - FT_TRACK_CANDIDATE_FIELD(record_index, 2) * 3 + FT_TRACK_CANDIDATE_FIELD(record_index, 5) + FT_TRACK_CANDIDATE_FIELD(record_index, 11)) / 3 + height_bias + y;
            if (metric < best_metric && metric >= 0 && cb_z * ab_x != ab_z * cb_x) {
                best_metric = metric;
                selected_index = record_index;
            }
        }
        /* The original indexes the candidate table directly by selection. */
        ax = FT_TRACK_CANDIDATE_FIELD(selected_index, 4);
        bx = FT_TRACK_CANDIDATE_FIELD(selected_index, 7);
        by = FT_TRACK_CANDIDATE_FIELD(selected_index, 8);
        ab_x = ax - bx;
        ay = FT_TRACK_CANDIDATE_FIELD(selected_index, 5);
        ab_y = ay - by;
        bz = FT_TRACK_CANDIDATE_FIELD(selected_index, 9);
        az = FT_TRACK_CANDIDATE_FIELD(selected_index, 6);
        ab_z = az - bz;
        cx = FT_TRACK_CANDIDATE_FIELD(selected_index, 10);
        cb_x = cx - bx;
        cy = FT_TRACK_CANDIDATE_FIELD(selected_index, 11);
        cb_y = cy - by;
        cz = FT_TRACK_CANDIDATE_FIELD(selected_index, 12);
        cb_z = cz - bz;
        if (cb_z * ab_x != ab_z * cb_x && best_metric < 1000000) {
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[2] = ab_z * cb_x - cb_z * ab_x;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] = FT_TRACK_CANDIDATE_FIELD(selected_index, 0);
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[1] = cb_z * ab_y - cb_y * ab_z;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[3] = cb_y * ab_x - ab_y * cb_x;
            center_x = FT_TRACK_CANDIDATE_FIELD(selected_index, 1);
            center_y = FT_TRACK_CANDIDATE_FIELD(selected_index, 2);
            center_z = FT_TRACK_CANDIDATE_FIELD(selected_index, 3);
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[4] = ax + center_x;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[5] = ay - center_y;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[6] = az + center_z;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[7] = bx + center_x;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[8] = by - center_y;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[9] = bz + center_z;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[10] = cx + center_x;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[11] = cy - center_y;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[12] = cz + center_z;
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[13] = FT_TRACK_CANDIDATE_FIELD(selected_index, 13);
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[14] = FT_TRACK_CANDIDATE_FIELD(selected_index, 14);
            FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[15] = FT_TRACK_CANDIDATE_FIELD(selected_index, 15);
        } else FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] = -1;
    } else if (special_found == 0) FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0[0] = -1;
    return (FtSpatialResult412F00Partial *)FT_UPDATE_CAR_TRACK_COLLISION_STATE_RESULT_27DC0;
}

/* world surface lookup */
/*
 * Locates a world surface beneath a position and prepares its triangle data.
 */

/* The car records have a proven 0x484C stride, requiring 4-byte packing. */

// SIZE 0x2c

/* Origine : 0x00428730 FindTrackSurfaceNearCar. */
/*
 * Tests nearby world-object triangles against a position and copies a covering
 * triangle from each matching object into the shared surface-result record.
 *
 * Parameters:
 *   position_x: first coordinate, passed from car field 0x00.
 *   position_z: second coordinate, passed from car field 0x08.
 *   position_y: third coordinate, passed from car field 0x10.
 *   car_index: selects the car and auxiliary state for the spatial query.
 * Returns: address of the shared surface-result record; its first field is -1
 *   when no triangle was found.
 */
FtSpatialResult412F00Partial *ft_sim_find_track_surface_near_car(
    long position_x, long position_z, long position_y,
    long car_index)
{

    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen. */    /* Original stack arguments 1..3 are coordinates; argument 4 selects the car. */
    FtSurfaceLookupCarAuxiliary *auxiliary_cars;
    long distance_limit;
    FtSurfaceLookupCar *cars;
    FtSurfaceLookupRenderer *renderer;
    FtSurfaceLookupObject *object;
    FtAddress32 *nearby;
    int object_z;
    FtSurfaceLookupMesh * mesh;
    long edge_other;
    FtSurfaceLookupFace *face;
    long *triangle_x;
    long *triangle_z;
    long vertex_1;
    long object_index;
    long edge_index;
    int crossing_x;
    long *result;
    long found;
    long inside;
    long near_enough;
    long object_x;
    long object_y;
    long *triangle_y;
    long *nearby_count;
    int face_index;
    long vertex_2;
    long vertex_3;

    result = g_FtObservedAbsoluteData_004C57D0;
    triangle_y = (long *)&g_FtObservedAbsoluteData_004C5AC8[3];
    triangle_x = result + 16;
    found = 0;
    triangle_z = 26 + result;
    cars = (FtSurfaceLookupCar *)(unsigned long)g_car_state_base;
    near_enough = 0;
    /* CMP/SBB tests the unsigned value against one: every nonzero value wins. */
    distance_limit = cars[car_index].field_274 != 0 ? 900 : 600;

    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->field_38 = 0;
    cars = (FtSurfaceLookupCar *)(unsigned long)g_car_state_base;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->position_x_high = cars[car_index].position_x_high;
    renderer->position_x = cars[car_index].position_x;
    cars = (FtSurfaceLookupCar *)(unsigned long)g_car_state_base;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->raised_position_y = cars[car_index].position_y + 500.0;
    cars = (FtSurfaceLookupCar *)(unsigned long)g_car_state_base;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->position_z_high = cars[car_index].position_z_high;
    renderer->position_z = cars[car_index].position_z;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    *(double *)&renderer->field_18 = 850.0;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    *(double *)&renderer->field_20 = 0.0;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    *(double *)&renderer->field_28 = 0.0;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->field_7c = 0;
    auxiliary_cars = (FtSurfaceLookupCarAuxiliary *)(unsigned long)
        g_car_auxiliary_state_base;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->field_80 = auxiliary_cars[car_index].field_58;
    auxiliary_cars = (FtSurfaceLookupCarAuxiliary *)(unsigned long)
        g_car_auxiliary_state_base;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->field_84 = auxiliary_cars[car_index].field_5c;
    auxiliary_cars = (FtSurfaceLookupCarAuxiliary *)(unsigned long)
        g_car_auxiliary_state_base;
    edge_other = (long)auxiliary_cars[car_index].field_60;
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    renderer->field_88 = edge_other;

    ft_scene_collect_nearby_world_spatial_objects();
    renderer = (FtSurfaceLookupRenderer *)(unsigned long)g_world_renderer_state;
    /* The pool pointer is read only once the loop is known to run. */
    nearby_count = &renderer->nearby_count;
    object_index = 0;
    if (object_index < *nearby_count) {
        nearby = (FtAddress32 *)(unsigned long)g_world_dword_pool1500;
        for (; object_index < *nearby_count; ++object_index) {
            object = (FtSurfaceLookupObject *)(unsigned long)nearby[object_index];
            if (object->kind < 300 || object->kind >= 350)
                continue;

            object_y = object->position_y;
            object_x = object->position_x;
            object_z = object->position_z;
            mesh = (FtSurfaceLookupMesh *)(unsigned long)object->mesh;
            face = (FtSurfaceLookupFace *)&mesh->vertices[mesh->vertex_count];
            /* The original moves the coordinate arguments into object space in
             * place and restores them after every tested object. */
            position_y -= object_y;
            position_z -= object_z;
            position_x -= object_x;
            if ((position_z < 0 ? -position_z : position_z) < 190)
                near_enough = 1;
            /* Nested tests keep the original jumps to the restore block. */
            if ((position_x < 0 ? -position_x : position_x) < distance_limit)
            if ((position_y < 0 ? -position_y : position_y) < distance_limit)
            if (near_enough == 1) {
                for (face_index = 0; face_index < mesh->face_count; ++face_index, ++face) {
                    vertex_1 = face->vertex_1;
                    vertex_3 = face->vertex_3;
                    vertex_2 = face->vertex_2;
                    triangle_x[0] = mesh->vertices[vertex_1].x;
                    triangle_x[1] = mesh->vertices[vertex_2].x;
                    triangle_x[2] = mesh->vertices[vertex_3].x;
                    triangle_y[0] = mesh->vertices[vertex_1].y;
                    triangle_y[1] = mesh->vertices[vertex_2].y;
                    triangle_z[0] = mesh->vertices[vertex_1].z;
                    triangle_y[2] = mesh->vertices[vertex_3].y;
                    triangle_z[1] = mesh->vertices[vertex_2].z;
                    triangle_z[2] = mesh->vertices[vertex_3].z;
                    inside = 0;
                    /* The previous corner trails the current one, starting at 2. */
                    edge_other = 2;
                    for (edge_index = 0; edge_index < 3; edge_other = edge_index, ++edge_index) {
                        /* The edge crosses the horizontal line through the position. */
                        if ((triangle_y[edge_index] <= position_y &&
                             triangle_y[edge_other] > position_y) ||
                            (triangle_y[edge_other] <= position_y &&
                             triangle_y[edge_index] > position_y)) {
                            crossing_x = triangle_x[edge_other] - triangle_x[edge_index];
                            crossing_x *= position_y - triangle_y[edge_index];
                            crossing_x /= triangle_y[edge_other] - triangle_y[edge_index];
                            crossing_x += triangle_x[edge_index];
                            /* Each crossing toggles parity; a second crossing clears it. */
                            if (crossing_x > position_x)
                                inside = !inside;
                        }
                    }
                    if (inside) {
                        result[0] = object->kind;
                        found = 1;
                        result[1] = object_x;
                        result[2] = object_z;
                        result[3] = object_y;
                        result[4] = triangle_x[0];
                        result[5] = triangle_z[0];
                        result[6] = triangle_y[0];
                        result[7] = triangle_x[1];
                        result[8] = triangle_z[1];
                        result[9] = triangle_y[1];
                        result[10] = triangle_x[2];
                        result[11] = triangle_z[2];
                        result[12] = triangle_y[2];
                        result[13] = object->field_00;
                        result[14] = object->field_20;
                        result[15] = object->kind;
                        break;
                    }
                }
            }
            position_x += object_x;
            position_z += object_z;
            position_y += object_y;
        }
    }

    if (!found)
        result[0] = -1;
    return (FtSpatialResult412F00Partial *)result;
}


// GLOBAL: FUNWIN 0x004C5500
uint8_t g_FtObservedAbsoluteData_004C5500[12];

// GLOBAL: FUNWIN 0x004C5528
uint8_t g_FtObservedAbsoluteData_004C5528[640];

// GLOBAL: FUNWIN 0x004C57A8
uint8_t g_FtObservedAbsoluteData_004C57A8[40];

// GLOBAL: FUNWIN 0x004C57D0
long g_FtObservedAbsoluteData_004C57D0[190];


// GLOBAL: FUNWIN 0x004C5AC8
double g_FtObservedAbsoluteData_004C5AC8[4008];


