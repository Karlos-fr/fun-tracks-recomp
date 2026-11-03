/**
 * @file update_car_and_wheel_objects.h
 * @brief Caméra de la voiture active et objets de la voiture et de ses roues.
 */
#ifndef FUNTRACKS_UPDATE_CAR_AND_WHEEL_OBJECTS_H
#define FUNTRACKS_UPDATE_CAR_AND_WHEEL_OBJECTS_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Place la caisse, les quatre roues, l'ombre et le nom d'une voiture dans le monde.
 * @param car_index Voiture.
 */
extern void ft_sim_update_car_and_wheel_objects(int32_t car_index);

#endif
