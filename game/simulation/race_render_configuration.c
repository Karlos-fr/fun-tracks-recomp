/* Race render configuration storage; ownership and definitions preserved. */
#include "game/base_types.h"

/* Defined by game_lifecycle_graphics.c (0x00497BA8). */
extern int32_t g_race_render_configuration_preset0[8];
/* Defined by game_lifecycle_graphics.c (0x00497BC8). */
extern int32_t g_race_render_configuration_preset1[8];
/* Defined by game_lifecycle_graphics.c (0x00497BE8). */
extern int32_t g_race_render_configuration_preset2[8];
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
