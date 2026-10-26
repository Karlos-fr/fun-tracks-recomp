/* Nearby track collision geometry collection (0x00428B90). Original file proven by its constant pool 0x00479E28-0x00479E37: its 0.0 repeats the one of the preceding file (0x00479E20). */
#include "game/simulation/track_collision_geometry.h"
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


/* collect nearby track collision geometry */
/* Nearby track collision geometry collection.
 */


/* Origine : 0x00428B90 CollectNearbyTrackCollisionGeometry. */
/* Collects nearby triangle edges, removes reversed pairs, and copies doubles.
 * Parameters: output buffer; x/y/z position; mode selects distance and faces.
 * Returns: number of surviving edges.
 */
int32_t ft_sim_collect_nearby_track_collision_geometry(double *output,
    int32_t x, int32_t y, int32_t z, int32_t mode)
{
    int32_t horizontal_threshold;
    int32_t vertical_threshold;
    int32_t edge_count;

    int32_t record_index;
    int32_t face_index;
    int32_t collected_count;
    int32_t work_index;
    int32_t other_index;
    int32_t edge_index;
    int32_t other_edge;

    int32_t origin_x;
    int32_t origin_z;
    int32_t vertex_a;
    int32_t vertex_b;
    int32_t vertex_c;
    int32_t face_code;
    unsigned char **record_cursor;
    unsigned char *record;
    unsigned char *mesh;
    unsigned char *face;
    int32_t *record_count;

    work_index = 0;
    collected_count = 0;
    edge_count = 0;
    if (mode == 0) {
        horizontal_threshold = 600;
        if (g_app_selected_track_index == 5) vertical_threshold = 350;
        else if (g_app_selected_track_index == 0) vertical_threshold = 350;
        else if (g_app_selected_track_index == 1) vertical_threshold = 350;
        else if (g_app_selected_track_index == 2) vertical_threshold = 200;
        else if (g_app_selected_track_index == 4) vertical_threshold = 350;
        else if (g_app_selected_track_index == 6) vertical_threshold = 125;
        else if (g_app_selected_track_index == 3) vertical_threshold = 450;
    } else {
        horizontal_threshold = 700;
        vertical_threshold = 2500;
    }
    record_index = 0;
    record_count = &g_world_renderer_state->near_object_count;
    if (*record_count > 0) {
        record_cursor = (unsigned char **)g_world_dword_pool1500;
        do {
            record = *record_cursor;
            if (labs(x - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 0x0c)) < horizontal_threshold &&
                labs(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 0x10) + y) < vertical_threshold) {
                if (labs(z - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 0x14)) < horizontal_threshold &&
                    FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_W(record, 0x1e) < 100) {
                    mesh = (unsigned char *)FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 4);
                    origin_x = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 0x0c);
                    origin_z = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(record, 0x14);
                    face_index = 0;
                    face = mesh + FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 0) * 12 + 8;
                    if (FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 4) > 0) {
                        do {
                            face_code = (uint32_t)FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(face, 0) >> 16;
                            if (face_code < 40 || face_code == 100 || face_code == 101 ||
                                (face_code >= 110 && face_code <= 131 && mode == 1)) {
                                vertex_a = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(face, 4) * 3;
                                vertex_b = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(face, 8) * 3;
                                vertex_c = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(face, 12) * 3;
                                /* Preserve the original index advances and five-double records. */
                                work_index++; work_index++; work_index++; work_index++;
                                work_index++; work_index++; work_index++; work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index] = 0.0;
                                work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_a * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 1] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_a * 4) + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 2] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_b * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 3] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_b * 4) + origin_z);
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[0] = 0;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[1] = 0;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 5] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_b * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 6] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_b * 4) + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 7] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_c * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 8] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_c * 4) + origin_z);
                                work_index++; work_index++; work_index++; work_index++; work_index++;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[0] = 0;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[1] = 0;
                                work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_c * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 5] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_c * 4) + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 6] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 8 + vertex_a * 4) + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 7] = (double)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 16 + vertex_a * 4) + origin_z);
                                edge_count += 3;
                            }
                            face += 44;
                            face_index++;
                        } while (FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_L(mesh, 4) > face_index);
                    }
                }
            }
            record_cursor++;
            record_index++;
        } while (*record_count > record_index);
    }
    work_index = 0;
    record_index = 0;
    if (edge_count > 0) {
        do {
            /* Derive the stride from the counter; a separate cursor changes codegen. */
            edge_index = record_index * 5;
            if (FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 8] == 0.0) {
                other_edge = record_index + 1;
                if (edge_count >= other_edge) {
                    do {
                        other_index = other_edge * 5;
                        if (labs((int32_t)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 9] - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[other_index + 11])) < 16 &&
                            labs((int32_t)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 10] - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[other_index + 12])) < 16 &&
                            labs((int32_t)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 11] - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[other_index + 9])) < 16 &&
                            labs((int32_t)(FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 12] - FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[other_index + 10])) < 16) {
                            FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 8] = 1.0;
                            FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[other_index + 8] = 1.0;
                            break;
                        }
                        other_edge++;
                    } while (edge_count >= other_edge);
                }
                if (FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 8] == 0.0) {
                    output[work_index++] = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 9];
                    output[work_index++] = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 10];
                    output[work_index++] = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 11];
                    output[work_index++] = FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[edge_index + 12];
                    collected_count++;
                }
            }
            record_index++;
        } while (edge_count > record_index);
    }
    return collected_count;
}
