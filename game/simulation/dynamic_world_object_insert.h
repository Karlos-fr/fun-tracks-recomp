/**
 * @file dynamic_world_object_insert.h
 * @brief Données globales définies par dynamic_world_object_insert.c.
 */
#ifndef FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_INSERT_H
#define FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_INSERT_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** À 1, la pause en réseau n'affiche pas son menu. */
extern int32_t g_dynamic_world_object_distance_gate_flag;
/** Temps de fin de course : -1 tant que les joueurs courent,
 *  remis à 0 à leur arrivée. */
extern double g_dynamic_world_object_distance_gate_value;

#ifdef __cplusplus
}
#endif

#endif
