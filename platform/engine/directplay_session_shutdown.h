/**
 * @file directplay_session_shutdown.h
 * @brief Mode de la session réseau et joueur local.
 */
/**
 * @file directplay_session_shutdown.h
 * @brief Données globales définies par directplay_session_shutdown.c.
 */
#ifndef FT_PLATFORM_ENGINE_DIRECTPLAY_SESSION_SHUTDOWN_H
#define FT_PLATFORM_ENGINE_DIRECTPLAY_SESSION_SHUTDOWN_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Identifiant du joueur local dans la session réseau. */
extern uint32_t g_direct_play_local_player_id;
/** Mode réseau choisi (FT_NET_MODE_*) ; remis à zéro à la fermeture de la session. Origine : 0x0050F9E4. */
extern int32_t g_net_session_mode;

#ifdef __cplusplus
}
#endif

#endif
