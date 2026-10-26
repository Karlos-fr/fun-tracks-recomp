/**
 * @file race_render_configuration.h
 * @brief Configuration de rendu de la course.
 */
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

/** Code du mode d'affichage de la course. */
extern int32_t g_race_display_mode_code;
/** Groupe de configuration de rendu (0 : une vue, sinon écran partagé). */
extern int32_t g_race_render_configuration_group;
/** Configuration de rendu choisie (0, 1 ou 2). */
extern int32_t g_race_render_configuration_index;
/** Configuration de rendu de chaque mode (25 entrées). */
extern int32_t g_race_render_configuration_index_table[25];
/** Tableau de la configuration de rendu active
 *  (g_race_render_configuration_preset0 à 2). */
extern const int32_t *g_sim_active_race_render_configuration;

#ifdef __cplusplus
}
#endif

#endif
