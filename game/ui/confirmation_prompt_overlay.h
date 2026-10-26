/**
 * @file confirmation_prompt_overlay.h
 * @brief Question oui/non affichée par-dessus la course.
 */
#ifndef FT_GAME_UI_CONFIRMATION_PROMPT_OVERLAY_H
#define FT_GAME_UI_CONFIRMATION_PROMPT_OVERLAY_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Ce que montre l'arrêt de la course : 0 le menu pause, 1 une question oui/non (rejouer,
 *  quitter). */
extern int32_t g_ui_confirmation_prompt_mode;

#ifdef __cplusplus
}
#endif

#endif
