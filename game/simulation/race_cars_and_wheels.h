/**
 * @file race_cars_and_wheels.h
 * @brief Préparation des voitures et des roues de la course.
 */
#ifndef FT_RACE_CARS_AND_WHEELS_H
#define FT_RACE_CARS_AND_WHEELS_H

#include "game/simulation/race_world_initialization.h"

/** Alloue les voitures de la course, prépare les onze modèles et leurs
 *  roues, puis les maillages, positions, physiques et limites des
 *  participants. */
void ft_sim_initialize_race_cars_and_wheels(void);

#endif /* FT_RACE_CARS_AND_WHEELS_H */
