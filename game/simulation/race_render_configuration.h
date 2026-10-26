/**
 * @file race_render_configuration.h
 * @brief Données globales définies par race_render_configuration.c.
 */
#ifndef FT_GAME_SIMULATION_RACE_RENDER_CONFIGURATION_H
#define FT_GAME_SIMULATION_RACE_RENDER_CONFIGURATION_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_race_display_mode_code;
extern int32_t g_race_render_configuration_group;
extern int32_t g_race_render_configuration_index;
extern int32_t g_race_render_configuration_index_table[25];
extern const int32_t *g_sim_active_race_render_configuration;

#ifdef __cplusplus
}
#endif

#endif
