/**
 * @file change_car_mesh_for_state.h
 * @brief Maillage et état d'une voiture selon le sol sous ses roues.
 */
#ifndef FUNTRACKS_CHANGE_CAR_MESH_FOR_STATE_H
#define FUNTRACKS_CHANGE_CAR_MESH_FOR_STATE_H

#include "game/simulation/car_simulation_runtime.h"

/** Lit le sol sous quatre points de la voiture et met à jour son état de
 *  terrain, de tour et de maillage ; state_value est l'événement en cours. */
void ft_sim_change_car_mesh_for_state(int32_t car_index, int32_t state_value);

#endif
