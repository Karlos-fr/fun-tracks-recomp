/**
 * @file world_object_pools.h
 * @brief Réserves des objets du monde, météo et caméras.
 */
#ifndef FT_WORLD_OBJECT_POOLS_H
#define FT_WORLD_OBJECT_POOLS_H

#include "game/simulation/race_world_initialization.h"

/** Prépare les emplacements des objets dynamiques, alloue leurs
 *  propriétaires et crée leurs objets spatiaux. */
void ft_sim_initialize_dynamic_world_object_pool(void);
/** Alloue les objets spatiaux de l'anneau des traces de pneus, chacun rattaché à la zone des
 * géométries, puis remet l'anneau à son premier emplacement. */
void ft_sim_initialize_skid_mark_pool(void);
/** Prépare la météo et les caméras du monde. */
void ft_sim_initialize_world_weather_and_cameras(void);

#endif /* FT_WORLD_OBJECT_POOLS_H */
