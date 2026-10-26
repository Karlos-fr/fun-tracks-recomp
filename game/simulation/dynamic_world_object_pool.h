/**
 * @file dynamic_world_object_pool.h
 * @brief Données globales définies par dynamic_world_object_pool.c.
 */
#ifndef FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_POOL_H
#define FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_POOL_H

#include "game/base_types.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Existing storage owner; initialization bodies live in race_world_initialization.c. */
extern unsigned char g_dynamic_world_object_bounds_storage[];
/** Les 200 emplacements d'objets dynamiques du monde. */
extern FtDynamicWorldObject g_dynamic_world_objects[];
/** Adresse des emplacements de propriétaire spatial des objets dynamiques (32 octets chacun). */
extern FtAnimatedObjectTransform *g_sim_dynamic_world_owner_slots;

#ifdef __cplusplus
}
#endif

#endif
