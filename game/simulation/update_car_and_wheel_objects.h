/**
 * @file update_car_and_wheel_objects.h
 * @brief Caméra de la voiture active et objets de la voiture et de ses roues.
 */
#ifndef FUNTRACKS_UPDATE_CAR_AND_WHEEL_OBJECTS_H
#define FUNTRACKS_UPDATE_CAR_AND_WHEEL_OBJECTS_H

#include "game/simulation/car_simulation_runtime.h"

/** Met à jour les objets de la voiture car_index : caisse, quatre roues,
 *  ombre et nom. */
extern void ft_sim_update_car_and_wheel_objects(int32_t car_index);

#endif
