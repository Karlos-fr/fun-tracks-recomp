#ifndef FUNTRACKS_UPDATE_CAR_RACE_STATE_H
#define FUNTRACKS_UPDATE_CAR_RACE_STATE_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * Met a jour l'etat de course d'une voiture et lance une longue chaine de
 * classification contact/collision/effets.
 *
 * Parameters:
 *   car_index: index de voiture, utilise pour le stride 0x484C.
 * Returns: nothing.
 */
void ft_sim_update_car_race_state(int32_t car_index);
extern void ft_sim_rebuild_car_mesh(int32_t car_index);

#endif
