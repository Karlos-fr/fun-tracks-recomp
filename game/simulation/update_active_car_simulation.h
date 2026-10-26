/**
 * @file update_active_car_simulation.h
 * @brief Simulation de la voiture active à partir de ses commandes.
 */
#ifndef FUNTRACKS_UPDATE_ACTIVE_CAR_SIMULATION_H
#define FUNTRACKS_UPDATE_ACTIVE_CAR_SIMULATION_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * Met a jour la simulation de la voiture active depuis quatre valeurs de
 * controle. Les commandes sont parfois restaurees depuis une table de secours
 * quand la premiere vaut 0x1F02.
 *
 * Parameters:
 *   control_a: premiere commande, stockee globalement et testee contre 0x1F02.
 *   control_b: deuxieme commande, utilisee pour l'intensite et des seuils.
 *   control_c: troisieme commande, transmise a ft_sim_update_active_car_drive_response.
 *   control_d: mode de transition final, compare a 1 puis 2.
 * Returns: nothing.
 */
extern void ft_sim_update_active_car_simulation(int32_t brake, int32_t throttle, int32_t steer, int32_t action);


#endif
