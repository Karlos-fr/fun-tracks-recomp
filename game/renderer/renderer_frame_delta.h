/**
 * @file renderer_frame_delta.h
 * @brief Horloge du rendu des menus.
 */
/**
 * @file renderer_frame_delta.h
 * @brief Données globales définies par renderer_frame_delta.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_FRAME_DELTA_H
#define FT_GAME_RENDERER_RENDERER_FRAME_DELTA_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Horloge de l'appel précédent, en unités de jeu. */
extern double g_gfx_previous_scaled_renderer_clock;

#ifdef __cplusplus
}
#endif

#endif
