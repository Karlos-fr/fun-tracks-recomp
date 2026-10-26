/**
 * @file update_car_heading_alignment_counter.h
 * @brief Compteur d'alignement du cap d'une voiture.
 */
#ifndef FUNTRACKS_UPDATE_CAR_HEADING_ALIGNMENT_COUNTER_H
#define FUNTRACKS_UPDATE_CAR_HEADING_ALIGNMENT_COUNTER_H

#include "game/simulation/car_simulation_runtime.h"

/** Avance le compteur d'alignement du cap de la voiture car_index de adjustment. */
void ft_sim_update_car_heading_alignment_counter(
    int32_t car_index,
    double adjustment);

#endif
