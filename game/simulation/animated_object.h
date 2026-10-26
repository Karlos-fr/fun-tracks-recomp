/**
 * @file animated_object.h
 * @brief Données globales définies par animated_object.c.
 */
#ifndef FT_GAME_SIMULATION_ANIMATED_OBJECT_H
#define FT_GAME_SIMULATION_ANIMATED_OBJECT_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

extern FtAnimatedObjectTransform *g_sim_level_object_transforms;
extern FtSimPlacementTable *g_sim_level_placements;
extern int32_t *g_sim_level_pos_entries;

#ifdef __cplusplus
}
#endif

#endif
