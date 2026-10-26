/**
 * @file track_collision_geometry.c
 * @brief Bords de piste proches d'un point, pour les chocs (0x00428B90).
 *
 * Fichier d'origine établi par sa réserve 0x00479E28-0x00479E37 : son 0,0 répète celui du
 * fichier précédent (0x00479E20).
 */
#include "game/simulation/track_collision_geometry.h"
#include "game/application/track_asset_names.h"




/* Origine : 0x00428B90 CollectNearbyTrackCollisionGeometry. */
/** Range dans output les bords de triangles proches du point
 *  (x, y, z), sans les paires inversées ; mode choisit la distance
 *  et les faces. Rend le nombre de bords gardés. */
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
    FtSpatialObject **record_cursor;
    const FtSpatialObject *record;
    const FtWorldMesh *mesh;
    const int32_t *face;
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
        record_cursor = g_world_dword_pool1500;
        do {
            record = *record_cursor;
            if (labs(x - record->coord_0c) < horizontal_threshold &&
                labs(record->coord_10 + y) < vertical_threshold) {
                if (labs(z - record->coord_14) < horizontal_threshold &&
                    record->object_tag < 100) {
                    mesh = (const FtWorldMesh *)(const void *)record->mesh_04;
                    origin_x = record->coord_0c;
                    origin_z = record->coord_14;
                    face_index = 0;
                    /* Les commandes (11 mots : type dans le mot haut, trois sommets, ...) suivent les sommets. */
                    face = &mesh->vertices[mesh->vertex_count][0];
                    if (mesh->command_count > 0) {
                        do {
                            face_code = (uint32_t)face[0] >> 16;
                            if (face_code < 40 || face_code == 100 || face_code == 101 ||
                                (face_code >= 110 && face_code <= 131 && mode == 1)) {
                                vertex_a = face[1];
                                vertex_b = face[2];
                                vertex_c = face[3];
                                work_index++; work_index++; work_index++; work_index++;
                                work_index++; work_index++; work_index++; work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index] = 0.0;
                                work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index] = (double)(mesh->vertices[vertex_a][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 1] = (double)(mesh->vertices[vertex_a][2] + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 2] = (double)(mesh->vertices[vertex_b][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 3] = (double)(mesh->vertices[vertex_b][2] + origin_z);
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[0] = 0;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[1] = 0;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 5] = (double)(mesh->vertices[vertex_b][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 6] = (double)(mesh->vertices[vertex_b][2] + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 7] = (double)(mesh->vertices[vertex_c][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 8] = (double)(mesh->vertices[vertex_c][2] + origin_z);
                                work_index++; work_index++; work_index++; work_index++; work_index++;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[0] = 0;
                                ((int32_t *)&FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4])[1] = 0;
                                work_index++;
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 4] = (double)(mesh->vertices[vertex_c][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 5] = (double)(mesh->vertices[vertex_c][2] + origin_z);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 6] = (double)(mesh->vertices[vertex_a][0] + origin_x);
                                FT_COLLECT_NEARBY_TRACK_COLLISION_GEOMETRY_WORK[work_index + 7] = (double)(mesh->vertices[vertex_a][2] + origin_z);
                                edge_count += 3;
                            }
                            face += 11;
                            face_index++;
                        } while (mesh->command_count > face_index);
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
