/**
 * @file world_asset_loading.h
 * @brief Bases des tables des voitures (état, caisse et objets du monde).
 */
/**
 * @file world_asset_loading.h
 * @brief Données globales définies par world_asset_loading.c.
 */
#ifndef FT_GAME_APPLICATION_WORLD_ASSET_LOADING_H
#define FT_GAME_APPLICATION_WORLD_ASSET_LOADING_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Caisses des voitures (FtSimCarBody, une par voiture). */
extern FtSimCarBody *g_car_motion_base;
/** États des voitures (FtSimCar, une par voiture). */
extern FtSimCar *g_car_state_base;
/** Objets du monde des voitures et de leurs roues. */
extern FtAnimatedObjectTransform *g_car_world_object_base;

#ifdef __cplusplus
}
#endif

#endif
