/**
 * @file update_active_car_simulation.h
 * @brief Simulation de la voiture active à partir de ses commandes.
 */
#ifndef FUNTRACKS_UPDATE_ACTIVE_CAR_SIMULATION_H
#define FUNTRACKS_UPDATE_ACTIVE_CAR_SIMULATION_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Met à jour la simulation de la voiture active depuis ses quatre commandes ; elles sont reprises
 *        d'une table de secours quand la première vaut 0x1F02.
 * @param brake Première commande, gardée et comparée à 0x1F02.
 * @param throttle Deuxième commande : intensité et seuils.
 * @param steer Troisième commande, transmise à ft_sim_update_active_car_drive_response.
 * @param action Mode de transition final, comparé à 1 puis 2.
 */
extern void ft_sim_update_active_car_simulation(int32_t brake, int32_t throttle, int32_t steer, int32_t action);


#endif
