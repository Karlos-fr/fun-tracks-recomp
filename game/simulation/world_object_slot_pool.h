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
/** Prochain emplacement de l'anneau des traces de pneus (0 à 699). */
extern int32_t g_sim_skid_mark_next_index;
/** Objets spatiaux des traces de pneus. */
extern FtAnimatedObjectTransform *g_sim_skid_mark_spatial_slots;

#ifdef __cplusplus
}
#endif

#endif
