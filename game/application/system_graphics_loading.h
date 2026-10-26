/**
 * @file system_graphics_loading.h
 * @brief Données globales définies par system_graphics_loading.c.
 */
#ifndef FT_GAME_APPLICATION_SYSTEM_GRAPHICS_LOADING_H
#define FT_GAME_APPLICATION_SYSTEM_GRAPHICS_LOADING_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t *g_app_system_color_data;
extern int32_t g_app_system_font_handles[8];
extern uint8_t *g_app_system_graphics2_data;
extern uint8_t *g_app_system_graphics_data;

#ifdef __cplusplus
}
#endif

#endif
