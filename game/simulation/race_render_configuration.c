/**
 * @file race_render_configuration.c
 * @brief Configuration de rendu de la course.
 */
#include "game/base_types.h"
#include "game/simulation/race_render_configuration.h"

/* Origine : 0x00527F28 g_FtRaceRenderConfigurationGroup. */
int32_t g_race_render_configuration_group;
/* Origine : 0x00527F2C g_FtRaceDisplayModeCode. */
int32_t g_race_display_mode_code;
/* Origine : 0x0054F9D4 g_FtRaceRenderConfigurationIndex. */
int32_t g_race_render_configuration_index;
/* Origine : 0x00553770 g_FtActiveRaceRenderConfiguration. */
const int32_t *g_sim_active_race_render_configuration;
/* Origine : 0x00563C80 g_FtRaceRenderConfigurationIndexTable. */
int32_t g_race_render_configuration_index_table[25];
