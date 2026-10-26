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

/* Origine : 0x00427D70 UpdateCarPairAverages. */
/*
 * Store the two pair averages at +0x640 and +0x648 in the car state.
 * Parameters: car_index selects a 18508-byte car record.
 * Returns: nothing.
 */
void __cdecl ft_sim_update_car_pair_averages(int32_t car_index)
{
    ((FtSimCar *)g_car_state_base)[car_index].mean_axle_velocity_x =
        (((FtSimCar *)g_car_state_base)[car_index].rear_axle_velocity_x +
         ((FtSimCar *)g_car_state_base)[car_index].front_axle_velocity_x) *
        0.5;
    ((FtSimCar *)g_car_state_base)[car_index].mean_axle_velocity_z =
        (((FtSimCar *)g_car_state_base)[car_index].front_axle_velocity_z +
         ((FtSimCar *)g_car_state_base)[car_index].rear_axle_velocity_z) *
        0.5;
}

/* Keep checks after the bodies: declaration context affects MSVC 4.2. */


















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
FtSimTrackContact *ft_sim_update_car_track_collision_state(int32_t x, int32_t y, int32_t z,
                                         int32_t pointer_slot, int32_t height_bias)
{
    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen;
     * scan and product_a/product_b are unused but their removal shifts the
     * compiler's hidden numbering for the whole unit. */
    int cb_x;
    int *face;
    int32_t *mesh;
    FtSimTrackContact *candidate;
    int32_t record_index;
    int32_t vertex_a;
    int32_t candidate_count;
    int32_t threshold;
    int32_t special_found;
    int32_t vertex_c;
    uint32_t surface_bits;
    int32_t face_index;
    int32_t center_x;
    int center_z;
    int32_t ab_z;
    int center_y;
    int32_t point;
    int32_t previous;
    int32_t z_current;
    int32_t ax;
    int32_t intersection;
    int32_t best_metric;
    int32_t selected_index;
    int32_t metric;
    int32_t inside;
    int ay;
    int32_t az;
    int by;
    int32_t bx;
    int32_t bz;
    int32_t cx;
    int32_t cy;
    int32_t cz;
    int32_t ab_x;
    int ab_y;
    int32_t vertex_b;
    int32_t cb_z;
    const FtSpatialObject *record;
    int32_t cb_y;
    candidate_count = 0;
    special_found = 0;

    if (FT_SIM_ACTIVE_CAR->is_on_upper_level) threshold = 900;
    else threshold = 600;
    /* The record counter is cleared before the count test, as in a for loop. */
    record_index = 0;
    if (FT_SIM_NEARBY_OBJECT_COUNT > 0) {
        do {

            record = g_world_dword_pool1500[record_index];
            center_x = record->coord_0c;
            center_y = record->coord_10;
            center_z = record->coord_14;
            mesh = (int32_t *)record->mesh_04;
            if (record->object_tag < 100) {
                face = mesh + 2 + mesh[0] * 3;
                x = x - (center_x);
                y -= center_y;
                z -= center_z;
                if (labs(x) < threshold && labs(z) < threshold) {
                    face_index = 0;
                    if (mesh[1] > 0) {
                        candidate = &g_sim_track_probe_candidates[candidate_count];
                        do {
                            vertex_a = face[1] * 3;
                            vertex_b = face[2] * 3;
                            vertex_c = 3 * face[3];
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[0] = mesh[2 + vertex_a];
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[1] = mesh[2 + vertex_b];
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[2] = mesh[2 + vertex_c];
                            g_sim_track_probe_triangle_z[0] = mesh[4 + vertex_a];
                            g_sim_track_probe_triangle_z[1] = mesh[4 + vertex_b];
                            g_sim_track_probe_triangle_z[2] = mesh[4 + vertex_c];
                            if (labs((FT_SIM_TRACK_PROBE_TRIANGLE_X[1] + FT_SIM_TRACK_PROBE_TRIANGLE_X[2] + FT_SIM_TRACK_PROBE_TRIANGLE_X[0]) / 3 - x) < 200 &&
                                labs((g_sim_track_probe_triangle_z[1] + g_sim_track_probe_triangle_z[2] + g_sim_track_probe_triangle_z[0]) / 3 - z) < 200) {
                                g_sim_track_probe_triangle_y[0] = mesh[3 + vertex_a];
                                g_sim_track_probe_triangle_y[1] = mesh[3 + vertex_b];
                                g_sim_track_probe_triangle_y[2] = mesh[3 + vertex_c];
                                inside = 0;
                                point = 0;
                                previous = 2;
                                do {
                                    z_current = g_sim_track_probe_triangle_z[point];
                                    if ((z_current <= z && z < g_sim_track_probe_triangle_z[previous]) ||
                                        (g_sim_track_probe_triangle_z[previous] <= z && z_current > z)) {
                                        intersection = (FT_SIM_TRACK_PROBE_TRIANGLE_X[previous] - FT_SIM_TRACK_PROBE_TRIANGLE_X[point]) *
                                                       (z - z_current) /
                                                       (g_sim_track_probe_triangle_z[previous] - z_current) + FT_SIM_TRACK_PROBE_TRIANGLE_X[point];
                                        if (x < intersection) inside = !inside;
                                    }
                                    previous = point;
                                    ++point;
                                } while (point < 3);
                                if (inside) {
                                    surface_bits = (uint32_t)face[0] & 0xffff0000;
                                    if (surface_bits < 0x00280000 || 0x004f0000 < surface_bits) {
                                        if (pointer_slot > 0) {
                                            (&FT_SIM_ACTIVE_CAR->probe_contact_objects[0][0])[candidate_count + pointer_slot * 10] =
                                                record->link_or_self_00;
                                            (&FT_SIM_ACTIVE_CAR->probe_contact_faces[0][0])[candidate_count + pointer_slot * 10] =
                                                face;
                                        }
                                        candidate->surface_code = (uint32_t)face[0] >> 16;
                                        candidate->normal[0] = center_x;
                                        candidate->normal[1] = center_y;
                                        candidate->normal[2] = center_z;
                                        candidate->vertices[0][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[0];
                                        candidate->vertices[0][1] = g_sim_track_probe_triangle_y[0];
                                        candidate->vertices[0][2] = g_sim_track_probe_triangle_z[0];
                                        candidate->vertices[1][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[1];
                                        candidate->vertices[1][1] = g_sim_track_probe_triangle_y[1];
                                        candidate->vertices[1][2] = g_sim_track_probe_triangle_z[1];
                                        candidate->vertices[2][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[2];
                                        candidate->vertices[2][1] = g_sim_track_probe_triangle_y[2];
                                        candidate->vertices[2][2] = g_sim_track_probe_triangle_z[2];
                                        candidate->object = record->link_or_self_00;
                                        candidate->track_segment = record->placement_component;
                                        /* The cursor advances before the last field, then the count. */
                                        candidate++;
                                        candidate[-1].object_kind = record->object_tag;
                                        candidate_count++;
                                        if ((unsigned char *)candidate > (unsigned char *)g_sim_track_probe_candidates + 512)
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
            } else if (record->object_tag >= 300 && record->object_tag < 350 &&
                       FT_SIM_TRACK_PROBE_RESULT->surface_code < 350 && FT_SIM_TRACK_PROBE_RESULT->surface_code >= 0) {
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
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[0] = mesh[2 + vertex_a];
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[1] = mesh[2 + vertex_b];
                            FT_SIM_TRACK_PROBE_TRIANGLE_X[2] = mesh[2 + vertex_c];
                            g_sim_track_probe_triangle_z[0] = mesh[4 + vertex_a];
                            g_sim_track_probe_triangle_z[1] = mesh[4 + vertex_b];
                            g_sim_track_probe_triangle_z[2] = mesh[4 + vertex_c];
                            g_sim_track_probe_triangle_y[0] = mesh[3 + vertex_a];
                            g_sim_track_probe_triangle_y[1] = mesh[3 + vertex_b];
                            g_sim_track_probe_triangle_y[2] = mesh[3 + vertex_c];
                            inside = 0;
                            point = 0;
                            previous = 2;
                            do {
                                z_current = g_sim_track_probe_triangle_z[point];
                                if ((z_current <= z && g_sim_track_probe_triangle_z[previous] > z) ||
                                    (g_sim_track_probe_triangle_z[previous] <= z && z_current > z)) {
                                    intersection = (FT_SIM_TRACK_PROBE_TRIANGLE_X[previous] - FT_SIM_TRACK_PROBE_TRIANGLE_X[point]) *
                                                   (z - z_current) /
                                                   (g_sim_track_probe_triangle_z[previous] - z_current) + FT_SIM_TRACK_PROBE_TRIANGLE_X[point];
                                    if (intersection > x) inside = !inside;
                                }
                                previous = point;
                                point++;
                            } while (point < 3);
                            if (inside) {
                                special_found = 1;
                                FT_SIM_TRACK_PROBE_RESULT->surface_code = record->object_tag;
                                FT_SIM_TRACK_PROBE_RESULT->normal[0] = center_x;
                                FT_SIM_TRACK_PROBE_RESULT->normal[1] = center_y;
                                FT_SIM_TRACK_PROBE_RESULT->normal[2] = center_z;
                                FT_SIM_TRACK_PROBE_RESULT->vertices[0][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[0];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[0][1] = g_sim_track_probe_triangle_y[0];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[0][2] = g_sim_track_probe_triangle_z[0];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[1][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[1];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[1][1] = g_sim_track_probe_triangle_y[1];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[1][2] = g_sim_track_probe_triangle_z[1];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[2][0] = FT_SIM_TRACK_PROBE_TRIANGLE_X[2];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[2][1] = g_sim_track_probe_triangle_y[2];
                                FT_SIM_TRACK_PROBE_RESULT->vertices[2][2] = g_sim_track_probe_triangle_z[2];
                                FT_SIM_TRACK_PROBE_RESULT->object = record->link_or_self_00;
                                FT_SIM_TRACK_PROBE_RESULT->track_segment = record->placement_component;
                                FT_SIM_TRACK_PROBE_RESULT->object_kind = record->object_tag;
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
        } while (record_index < FT_SIM_NEARBY_OBJECT_COUNT);
    }
    if (pointer_slot > 0) {
        (&FT_SIM_ACTIVE_CAR->probe_contact_objects[0][0])[candidate_count + pointer_slot * 10] = 0;
        (&FT_SIM_ACTIVE_CAR->probe_contact_faces[0][0])[candidate_count + pointer_slot * 10] = 0;
    }
    if (candidate_count > 0 && special_found == 0) {
        selected_index = 0;
        record_index = 0;
        best_metric = 1000000;
        for (record_index = 0; record_index < candidate_count; record_index++) {
            ab_x = g_sim_track_probe_candidates[record_index].vertices[0][0] - g_sim_track_probe_candidates[record_index].vertices[1][0];
            ab_z = g_sim_track_probe_candidates[record_index].vertices[0][2] - g_sim_track_probe_candidates[record_index].vertices[1][2];
            cb_x = g_sim_track_probe_candidates[record_index].vertices[2][0] - g_sim_track_probe_candidates[record_index].vertices[1][0];
            cb_z = g_sim_track_probe_candidates[record_index].vertices[2][2] - g_sim_track_probe_candidates[record_index].vertices[1][2];
            /* Keep integer differences and division in observed order. */
            metric = (g_sim_track_probe_candidates[record_index].vertices[1][1] - g_sim_track_probe_candidates[record_index].normal[1] * 3 + g_sim_track_probe_candidates[record_index].vertices[0][1] + g_sim_track_probe_candidates[record_index].vertices[2][1]) / 3 + height_bias + y;
            if (metric < best_metric && metric >= 0 && cb_z * ab_x != ab_z * cb_x) {
                best_metric = metric;
                selected_index = record_index;
            }
        }
        /* The original indexes the candidate table directly by selection. */
        ax = g_sim_track_probe_candidates[selected_index].vertices[0][0];
        bx = g_sim_track_probe_candidates[selected_index].vertices[1][0];
        by = g_sim_track_probe_candidates[selected_index].vertices[1][1];
        ab_x = ax - bx;
        ay = g_sim_track_probe_candidates[selected_index].vertices[0][1];
        ab_y = ay - by;
        bz = g_sim_track_probe_candidates[selected_index].vertices[1][2];
        az = g_sim_track_probe_candidates[selected_index].vertices[0][2];
        ab_z = az - bz;
        cx = g_sim_track_probe_candidates[selected_index].vertices[2][0];
        cb_x = cx - bx;
        cy = g_sim_track_probe_candidates[selected_index].vertices[2][1];
        cb_y = cy - by;
        cz = g_sim_track_probe_candidates[selected_index].vertices[2][2];
        cb_z = cz - bz;
        if (cb_z * ab_x != ab_z * cb_x && best_metric < 1000000) {
            FT_SIM_TRACK_PROBE_RESULT->normal[1] = ab_z * cb_x - cb_z * ab_x;
            FT_SIM_TRACK_PROBE_RESULT->surface_code = g_sim_track_probe_candidates[selected_index].surface_code;
            FT_SIM_TRACK_PROBE_RESULT->normal[0] = cb_z * ab_y - cb_y * ab_z;
            FT_SIM_TRACK_PROBE_RESULT->normal[2] = cb_y * ab_x - ab_y * cb_x;
            center_x = g_sim_track_probe_candidates[selected_index].normal[0];
            center_y = g_sim_track_probe_candidates[selected_index].normal[1];
            center_z = g_sim_track_probe_candidates[selected_index].normal[2];
            FT_SIM_TRACK_PROBE_RESULT->vertices[0][0] = ax + center_x;
            FT_SIM_TRACK_PROBE_RESULT->vertices[0][1] = ay - center_y;
            FT_SIM_TRACK_PROBE_RESULT->vertices[0][2] = az + center_z;
            FT_SIM_TRACK_PROBE_RESULT->vertices[1][0] = bx + center_x;
            FT_SIM_TRACK_PROBE_RESULT->vertices[1][1] = by - center_y;
            FT_SIM_TRACK_PROBE_RESULT->vertices[1][2] = bz + center_z;
            FT_SIM_TRACK_PROBE_RESULT->vertices[2][0] = cx + center_x;
            FT_SIM_TRACK_PROBE_RESULT->vertices[2][1] = cy - center_y;
            FT_SIM_TRACK_PROBE_RESULT->vertices[2][2] = cz + center_z;
            FT_SIM_TRACK_PROBE_RESULT->object = g_sim_track_probe_candidates[selected_index].object;
            FT_SIM_TRACK_PROBE_RESULT->track_segment = g_sim_track_probe_candidates[selected_index].track_segment;
            FT_SIM_TRACK_PROBE_RESULT->object_kind = g_sim_track_probe_candidates[selected_index].object_kind;
        } else FT_SIM_TRACK_PROBE_RESULT->surface_code = -1;
    } else if (special_found == 0) FT_SIM_TRACK_PROBE_RESULT->surface_code = -1;
    return FT_SIM_TRACK_PROBE_RESULT;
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
 *   position_y: second coordinate, passed from car field 0x08.
 *   position_z: third coordinate, passed from car field 0x10.
 *   car_index: selects the car and auxiliary state for the spatial query.
 * Returns: address of the shared surface-result record; its first field is -1
 *   when no triangle was found.
 */
FtSimTrackContact *ft_sim_find_track_surface_near_car(
    int32_t position_x, int32_t position_y, int32_t position_z,
    int32_t car_index)
{

    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen. */    /* Original stack arguments 1..3 are coordinates; argument 4 selects the car. */
    FtSimCarCamera *auxiliary_cars;
    int32_t distance_limit;
    FtSimCar *cars;
    FtSimWorldViewState *renderer;
    const FtSpatialObject *object;
    FtSpatialObject **nearby;
    int object_y;
    const FtSurfaceLookupMesh *mesh;
    int32_t edge_other;
    const FtSurfaceLookupFace *face;
    int32_t *triangle_x;
    int32_t *triangle_y;
    int32_t vertex_1;
    int32_t object_index;
    int32_t edge_index;
    int crossing_x;
    FtSimTrackSurfaceResult *result;
    int32_t found;
    int32_t inside;
    int32_t near_enough;
    int32_t object_x;
    int32_t object_z;
    int32_t *triangle_z;
    int32_t *nearby_count;
    int face_index;
    int32_t vertex_2;
    int32_t vertex_3;

    result = &g_sim_track_surface_result;
    triangle_z = (int32_t *)&g_sim_track_edge_work[3];
    triangle_x = result->triangle_x;
    found = 0;
    triangle_y = result->triangle_y;
    cars = (FtSimCar *)g_car_state_base;
    near_enough = 0;
    /* CMP/SBB tests the unsigned value against one: every nonzero value wins. */
    distance_limit = cars[car_index].is_on_upper_level != 0 ? 900 : 600;

    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->is_look_at_target = 0;
    cars = (FtSimCar *)g_car_state_base;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    /* L'original copie le double de la voiture mot à mot. */
    renderer->position_x = cars[car_index].position_x;
    cars = (FtSimCar *)g_car_state_base;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->position_y = cars[car_index].position_y + 500.0;
    cars = (FtSimCar *)g_car_state_base;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    /* L'original copie le double de la voiture mot à mot. */
    renderer->position_z = cars[car_index].position_z;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->pitch_tenth_deg = 850.0;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->heading_tenth_deg = 0.0;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->roll_tenth_deg = 0.0;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->target_roll = 0;
    auxiliary_cars = (FtSimCarCamera *)
        g_sim_car_camera_base;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->projection_scale_x = auxiliary_cars[car_index].projection_scale_x;
    auxiliary_cars = (FtSimCarCamera *)
        g_sim_car_camera_base;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->projection_scale_y = auxiliary_cars[car_index].projection_scale_y;
    auxiliary_cars = (FtSimCarCamera *)
        g_sim_car_camera_base;
    edge_other = (int32_t)auxiliary_cars[car_index].depth_bias;
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    renderer->depth_bias = edge_other;

    ft_scene_collect_nearby_world_spatial_objects();
    renderer = (FtSimWorldViewState *)g_world_renderer_state;
    /* The pool pointer is read only once the loop is known to run. */
    nearby_count = &renderer->nearby_count;
    object_index = 0;
    if (object_index < *nearby_count) {
        nearby = g_world_dword_pool1500;
        for (; object_index < *nearby_count; ++object_index) {
            object = nearby[object_index];
            if (object->object_tag < 300 || object->object_tag >= 350)
                continue;

            object_z = object->coord_14;
            object_x = object->coord_0c;
            object_y = object->coord_10;
            mesh = (const FtSurfaceLookupMesh *)object->mesh_04;
            face = (const FtSurfaceLookupFace *)&mesh->vertices[mesh->vertex_count];
            /* The original moves the coordinate arguments into object space in
             * place and restores them after every tested object. */
            position_z -= object_z;
            position_y -= object_y;
            position_x -= object_x;
            if ((position_y < 0 ? -position_y : position_y) < 190)
                near_enough = 1;
            /* Nested tests keep the original jumps to the restore block. */
            if ((position_x < 0 ? -position_x : position_x) < distance_limit)
            if ((position_z < 0 ? -position_z : position_z) < distance_limit)
            if (near_enough == 1) {
                for (face_index = 0; face_index < mesh->face_count; ++face_index, ++face) {
                    vertex_1 = face->vertex_1;
                    vertex_3 = face->vertex_3;
                    vertex_2 = face->vertex_2;
                    triangle_x[0] = mesh->vertices[vertex_1].x;
                    triangle_x[1] = mesh->vertices[vertex_2].x;
                    triangle_x[2] = mesh->vertices[vertex_3].x;
                    triangle_z[0] = mesh->vertices[vertex_1].z;
                    triangle_z[1] = mesh->vertices[vertex_2].z;
                    triangle_y[0] = mesh->vertices[vertex_1].y;
                    triangle_z[2] = mesh->vertices[vertex_3].z;
                    triangle_y[1] = mesh->vertices[vertex_2].y;
                    triangle_y[2] = mesh->vertices[vertex_3].y;
                    inside = 0;
                    /* The previous corner trails the current one, starting at 2. */
                    edge_other = 2;
                    for (edge_index = 0; edge_index < 3; edge_other = edge_index, ++edge_index) {
                        /* The edge crosses the horizontal line through the position. */
                        if ((triangle_z[edge_index] <= position_z &&
                             triangle_z[edge_other] > position_z) ||
                            (triangle_z[edge_other] <= position_z &&
                             triangle_z[edge_index] > position_z)) {
                            crossing_x = triangle_x[edge_other] - triangle_x[edge_index];
                            crossing_x *= position_z - triangle_z[edge_index];
                            crossing_x /= triangle_z[edge_other] - triangle_z[edge_index];
                            crossing_x += triangle_x[edge_index];
                            /* Each crossing toggles parity; a second crossing clears it. */
                            if (crossing_x > position_x)
                                inside = !inside;
                        }
                    }
                    if (inside) {
                        result->contact.surface_code = object->object_tag;
                        found = 1;
                        result->contact.normal[0] = object_x;
                        result->contact.normal[1] = object_y;
                        result->contact.normal[2] = object_z;
                        result->contact.vertices[0][0] = triangle_x[0];
                        result->contact.vertices[0][1] = triangle_y[0];
                        result->contact.vertices[0][2] = triangle_z[0];
                        result->contact.vertices[1][0] = triangle_x[1];
                        result->contact.vertices[1][1] = triangle_y[1];
                        result->contact.vertices[1][2] = triangle_z[1];
                        result->contact.vertices[2][0] = triangle_x[2];
                        result->contact.vertices[2][1] = triangle_y[2];
                        result->contact.vertices[2][2] = triangle_z[2];
                        result->contact.object = object->link_or_self_00;
                        result->contact.track_segment = object->placement_component;
                        result->contact.object_kind = object->object_tag;
                        break;
                    }
                }
            }
            position_x += object_x;
            position_y += object_y;
            position_z += object_z;
        }
    }

    if (!found)
        result->contact.surface_code = -1;
    return &result->contact;
}


/** Y des trois sommets du triangle essayé par ft_sim_update_car_track_collision_state. */
/* Origine : 0x004C5500 g_FtObservedAbsoluteData_004C5500. */
int32_t g_sim_track_probe_triangle_y[3];

/**
 * Triangles retenus par ft_sim_update_car_track_collision_state avant le choix du plus proche ;
 * normal[] y porte la position de l'objet, pas encore la normale. Au plus 9 (message au-delà).
 */
/* Origine : 0x004C5528 g_FtObservedAbsoluteData_004C5528. */
FtSimTrackContact g_sim_track_probe_candidates[10];

/** Z des trois sommets du triangle essayé ; 40 octets réservés, 3 mots servent. */
/* Origine : 0x004C57A8 g_FtObservedAbsoluteData_004C57A8. */
int32_t g_sim_track_probe_triangle_z[10];

/**
 * Résultat de ft_sim_find_track_surface_near_car : un FtSimTrackContact (16 mots), puis les
 * X (mot 16) et Z (mot 26) des sommets du triangle essayé.
 */
/* Origine : 0x004C57D0 g_FtObservedAbsoluteData_004C57D0. */
FtSimTrackSurfaceResult g_sim_track_surface_result;

/**
 * Travail de ft_sim_collect_nearby_track_collision_geometry : arêtes de cinq doubles (marque de
 * doublon, x0, z0, x1, z1) à partir du double 8. Les mots 6 à 8 servent aussi de Y du triangle
 * essayé par ft_sim_find_track_surface_near_car.
 */
/* Origine : 0x004C5AC8 g_FtObservedAbsoluteData_004C5AC8. */
double g_sim_track_edge_work[4008];
