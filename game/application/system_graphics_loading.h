/**
 * @file system_graphics_loading.h
 * @brief Graphismes, couleurs et polices du système.
 */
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

/** Couleurs des graphismes du système. */
extern uint8_t *g_app_system_color_data;
/** Polices du système chargées au démarrage. */
extern int32_t g_app_system_font_handles[8];
/** Seconde image des graphismes du système. */
extern uint8_t *g_app_system_graphics2_data;
/** Graphismes du système (n_Sysgfx.pic). */
extern uint8_t *g_app_system_graphics_data;

#ifdef __cplusplus
}
#endif

#endif
