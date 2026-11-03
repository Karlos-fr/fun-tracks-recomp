/**
 * @file update_car_race_state.h
 * @brief État de course d'une voiture et reconstruction de son maillage.
 */
#ifndef FUNTRACKS_UPDATE_CAR_RACE_STATE_H
#define FUNTRACKS_UPDATE_CAR_RACE_STATE_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Met à jour l'état de course d'une voiture (pas de 0x484C) et lance la longue chaîne de classement
 *        des contacts, chocs et effets.
 * @param car_index Voiture.
 */
void ft_sim_update_car_race_state(int32_t car_index);
/**
 * @brief Recopie et met à l'échelle le maillage de la voiture, reconstruit son objet spatial et joue son son.
 * @param car_index Voiture.
 */
extern void ft_sim_rebuild_car_mesh(int32_t car_index);

#endif
