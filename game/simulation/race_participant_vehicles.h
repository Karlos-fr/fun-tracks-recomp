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

extern int32_t g_sim_computer_vehicle_assignment_table[40];
extern int32_t g_sim_opponent_configuration_index;
extern double g_sim_player_car_friction_table[];
extern int32_t g_sim_vehicle_setup_lookup_table[];
extern int32_t g_sim_vehicle_setup_value_table[44];

#ifdef __cplusplus
}
#endif

#endif
