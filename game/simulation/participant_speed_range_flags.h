/**
 * @file participant_speed_range_flags.h
 * @brief Règles de vitesse des circuits.
 */
/**
 * @file participant_speed_range_flags.h
 * @brief Données globales définies par participant_speed_range_flags.c.
 */
#ifndef FT_GAME_SIMULATION_PARTICIPANT_SPEED_RANGE_FLAGS_H
#define FT_GAME_SIMULATION_PARTICIPANT_SPEED_RANGE_FLAGS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Règle de vitesse en vigueur (1 : zones de ralentissement du circuit 0). */
extern int32_t g_race_speed_range_rule_mode;
/** 1 quand le premier joueur est dans une zone de vitesse. */
extern int32_t g_sim_participant0_speed_range_flag;
/** 1 quand le second joueur est dans une zone de vitesse. */
extern int32_t g_sim_participant1_speed_range_flag;

#ifdef __cplusplus
}
#endif

#endif
