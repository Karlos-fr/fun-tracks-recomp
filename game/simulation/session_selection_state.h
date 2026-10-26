/**
 * @file session_selection_state.h
 * @brief Données globales définies par session_selection_state.c.
 */
#ifndef FT_GAME_SIMULATION_SESSION_SELECTION_STATE_H
#define FT_GAME_SIMULATION_SESSION_SELECTION_STATE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_net_session_assigned_player_number[1];
extern int32_t g_net_session_host_player_index;
extern int32_t g_net_session_player_ready_flags[237];
extern int32_t g_net_session_poll_tick_count[1];
extern int32_t g_net_session_ready_resend_tick_count[1];

#ifdef __cplusplus
}
#endif

#endif
