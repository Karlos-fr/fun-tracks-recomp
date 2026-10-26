/**
 * @file pause_menu_overlay.h
 * @brief Données globales définies par pause_menu_overlay.c.
 */
#ifndef FT_GAME_UI_PAUSE_MENU_OVERLAY_H
#define FT_GAME_UI_PAUSE_MENU_OVERLAY_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_race_cd_track_number;
extern int32_t g_race_championship_retries_left;
extern int32_t g_race_game_mode;
extern int32_t g_race_is_results_retry_taken;
extern int32_t g_race_network_mode;
extern int32_t g_race_pause_menu_selection;
extern int32_t g_race_pause_restart_ticks;
extern int32_t g_race_results_screen_step;

#ifdef __cplusplus
}
#endif

#endif
