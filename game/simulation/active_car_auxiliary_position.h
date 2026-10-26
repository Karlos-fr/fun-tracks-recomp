/**
 * @file active_car_auxiliary_position.h
 * @brief Données globales définies par active_car_auxiliary_position.c.
 */
#ifndef FT_GAME_SIMULATION_ACTIVE_CAR_AUXILIARY_POSITION_H
#define FT_GAME_SIMULATION_ACTIVE_CAR_AUXILIARY_POSITION_H

#include "game/base_types.h"
#include "game/simulation/car.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Caméras des voitures (FtSimCarCamera, une par voiture). */
extern FtSimCarCamera *g_sim_car_camera_base;

#ifdef __cplusplus
}
#endif

#endif
