/**
 * @file world_object_slot_pool.h
 * @brief Données globales définies par world_object_slot_pool.c.
 */
#ifndef FT_GAME_SIMULATION_WORLD_OBJECT_SLOT_POOL_H
#define FT_GAME_SIMULATION_WORLD_OBJECT_SLOT_POOL_H

#include "game/base_types.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Géométries des traces de pneus, 700 × 196 octets. */
extern uint8_t g_sim_skid_mark_geometry[];

/** Géométrie d'une trace de pneu (196 octets) : 8 sommets et 4 triangles. Chaque commande :
 *  type 20 (triangle), trois indices de sommet, matière. */
typedef struct FtSimSkidMarkMesh {
    int32_t vertex_count;
    int32_t command_count;
    int32_t vertices[8][3];
    int32_t commands[4][5];
    int32_t unused[3];
} FtSimSkidMarkMesh;
/** Prochain emplacement de l'anneau des traces de pneus (0 à 699). */
extern int32_t g_sim_skid_mark_next_index;
/** Objets spatiaux des traces de pneus. */
extern FtAnimatedObjectTransform *g_sim_skid_mark_spatial_slots;

#ifdef __cplusplus
}
#endif

#endif
