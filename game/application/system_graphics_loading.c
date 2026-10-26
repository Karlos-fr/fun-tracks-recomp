/**
 * @file system_graphics_loading.c
 * @brief Graphismes, couleurs et polices du système.
 */
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/system_graphics_loading.h"

/* Origine : 0x0054F998 g_FtSystemGraphicsData. */
uint8_t *g_app_system_graphics_data;
/* Origine : 0x00552FD0 g_FtSystemFontHandles. */
int32_t g_app_system_font_handles[8];
/* Origine : 0x00553088 g_FtSystemGraphics2Data. */
uint8_t *g_app_system_graphics2_data;
/* Origine : 0x00563BFC g_FtSystemColorData. */
uint8_t *g_app_system_color_data;
