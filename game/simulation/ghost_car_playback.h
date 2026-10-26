/**
 * @file ghost_car_playback.h
 * @brief Données globales définies par ghost_car_playback.c.
 */
#ifndef FT_GAME_SIMULATION_GHOST_CAR_PLAYBACK_H
#define FT_GAME_SIMULATION_GHOST_CAR_PLAYBACK_H

#include "game/base_types.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_ghost_body_mesh_vertex_count[2000];
extern FtAnimatedObjectTransform *g_ghost_object_transforms;
extern int32_t g_ghost_playback_car_index;
/** Maillages des roues (quatre par modèle). */
extern FtWorldMesh *g_ghost_wheel_mesh_table_anchor[44];

#ifdef __cplusplus
}
#endif

#endif
