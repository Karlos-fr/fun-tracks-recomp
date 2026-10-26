/**
 * @file car_physics_initialization.h
 * @brief Physique initiale des voitures, caméras et position de la caméra de la course.
 */
#ifndef FT_CAR_PHYSICS_INITIALIZATION_H
#define FT_CAR_PHYSICS_INITIALIZATION_H

#include "game/simulation/race_world_initialization.h"

/** Place la caméra de chaque voiture au départ de la course. */
void ft_sim_initialize_car_cameras(void);
/** Crée les images du tableau de bord, des voyants, des voitures, des pilotes et des coupes. */
void ft_sim_initialize_race_renderer_resources(void);

/** Tangage de la caméra libre (radians). */
extern double g_car_physics_accumulator0;
/** Lacet de la caméra libre (radians). */
extern double g_car_physics_accumulator2;
/** Position z de la caméra libre. */
extern double g_dynamic_world_reference_position0;
/** Position y de la caméra libre. */
extern double g_dynamic_world_reference_position1;
/** Position x de la caméra libre. */
extern double g_dynamic_world_reference_position2;

#endif /* FT_CAR_PHYSICS_INITIALIZATION_H */
