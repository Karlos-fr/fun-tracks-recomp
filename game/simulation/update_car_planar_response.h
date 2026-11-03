/**
 * @file update_car_planar_response.h
 * @brief Transition verticale, position dans le plan et réponse d'une voiture.
 */
#ifndef FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H
#define FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Libère l'état de transition verticale de la voiture quand elle passe sa marge.
 * @param car_index Voiture.
 */
void ft_sim_update_car_vertical_transition(int32_t car_index);
/**
 * @brief Avance la position de la voiture dans le plan (hors voiture pilotée par le réseau).
 * @param car_index Voiture.
 */
void ft_sim_integrate_car_planar_position(int32_t car_index);
/**
 * @brief Borne l'écart de la voiture à son point de référence, le tourne en deux composantes de réponse et
 *        met à jour les valeurs projetées des participants de genre 7.
 * @param car_index Voiture.
 */
void ft_sim_update_car_planar_response(int car_index);

#endif
