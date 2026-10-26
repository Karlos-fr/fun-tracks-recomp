/**
 * @file ghost_car_playback.h
 * @brief Lecture du fantôme : maillages et objets de la voiture fantôme.
 */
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

/** Copie du maillage de la caisse du fantôme : nombre de sommets, nombre de
 *  faces, puis le maillage. */
extern int32_t g_ghost_body_mesh_vertex_count[2000];
/** Objets du monde de la voiture fantôme (caisse et roues). */
extern FtAnimatedObjectTransform *g_ghost_object_transforms;
/** Voiture du fantôme (lue dans l'en-tête du fichier .GST). */
extern int32_t g_ghost_playback_car_index;
/** Maillages des roues (quatre par modèle). */
extern FtWorldMesh *g_ghost_wheel_mesh_table_anchor[44];

#ifdef __cplusplus
}
#endif

#endif
