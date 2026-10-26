/**
 * @file active_car_surface_effect.h
 * @brief Données globales définies par active_car_surface_effect.c.
 */
#ifndef FT_GAME_SIMULATION_ACTIVE_CAR_SURFACE_EFFECT_H
#define FT_GAME_SIMULATION_ACTIVE_CAR_SURFACE_EFFECT_H

#include "game/base_types.h"
#include "game/simulation/dynamic_world_object.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Objet dynamique en préparation : rempli par les effets puis inséré parmi les
 *  objets du monde. */
extern FtDynamicWorldObject g_sim_dynamic_effect_request;

#ifdef __cplusplus
}
#endif

#endif
