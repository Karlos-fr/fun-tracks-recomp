/**
 * @file race_participant_vehicles.h
 * @brief Tables des voitures des participants.
 */
/**
 * @file race_participant_vehicles.h
 * @brief Données globales définies par race_participant_vehicles.c.
 */
#ifndef FT_GAME_SIMULATION_RACE_PARTICIPANT_VEHICLES_H
#define FT_GAME_SIMULATION_RACE_PARTICIPANT_VEHICLES_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Ordre des voitures données à l'ordinateur, quatre suites de dix. */
extern int32_t g_sim_computer_vehicle_assignment_table[40];
/** Configuration des adversaires (0 à 3), ligne de
 *  g_sim_player_car_friction_table. */
extern int32_t g_sim_opponent_configuration_index;
/** Coefficient de frottement de la voiture du joueur, une ligne par configuration
 *  des adversaires, une colonne par emplacement de réglage. */
extern double g_sim_player_car_friction_table[];
/** Emplacement de réglage de chaque modèle de voiture. */
extern int32_t g_sim_vehicle_setup_lookup_table[];
/** Valeurs de réglage des voitures, par configuration. */
extern int32_t g_sim_vehicle_setup_value_table[44];

#ifdef __cplusplus
}
#endif

#endif
