/**
 * @file directplay_state_initialization.h
 * @brief Joueurs actifs de la session réseau et instance de l'application.
 */
/**
 * @file directplay_state_initialization.h
 * @brief Données globales définies par directplay_state_initialization.c.
 */
#ifndef FT_PLATFORM_ENGINE_DIRECTPLAY_STATE_INITIALIZATION_H
#define FT_PLATFORM_ENGINE_DIRECTPLAY_STATE_INITIALIZATION_H

#include "game/base_types.h"
#include "platform/engine/directplay.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Instance de l'application (WinMain). */
extern void *g_application_instance_handle;
/** Nombre de joueurs actifs de la session. */
extern int32_t g_net_active_direct_play_player_count;
/** 1 pour chaque joueur actif. */
extern int32_t g_net_active_direct_play_player_flags[23];
/** Identifiants des joueurs actifs (23 au plus). */
extern uint32_t g_net_active_direct_play_player_ids[23];
/** Noms et capacités des joueurs actifs, en face de g_net_active_direct_play_player_ids. Origine : 0x005102F0. */
extern FtNetPlayerRecord g_net_active_direct_play_player_records[];

#ifdef __cplusplus
}
#endif

#endif
