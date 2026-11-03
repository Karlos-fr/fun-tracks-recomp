/**
 * @file integrate_active_car_dynamics.h
 * @brief Commandes appliquées au mouvement de la voiture active.
 */
#ifndef FUNTRACKS_INTEGRATE_ACTIVE_CAR_DYNAMICS_H
#define FUNTRACKS_INTEGRATE_ACTIVE_CAR_DYNAMICS_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Applique une commande au mouvement de la voiture active.
 * @param command_value Commande.
 * @param mode_flag Mode de conduite de l'appelant.
 */
extern void ft_sim_integrate_active_car_dynamics(int32_t command_value, int32_t mode_flag);

#endif
