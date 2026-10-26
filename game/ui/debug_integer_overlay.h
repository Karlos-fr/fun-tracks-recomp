/**
 * @file debug_integer_overlay.h
 * @brief Affichage de mise au point d'entiers sur l'image de course.
 */
#ifndef FT_GAME_UI_DEBUG_INTEGER_OVERLAY_H
#define FT_GAME_UI_DEBUG_INTEGER_OVERLAY_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Ligne où s'écrit le prochain entier de mise au point (remise à 0 à chaque image). */
extern int32_t g_ui_debug_integer_overlay_row_y;

#ifdef __cplusplus
}
#endif

#endif
