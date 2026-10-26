/**
 * @file directplay_session_enumeration.h
 * @brief Identifiant DirectPlay du jeu, pour chercher les parties en réseau.
 */
/**
 * @file directplay_session_enumeration.h
 * @brief Données globales définies par directplay_session_enumeration.c.
 */
#ifndef FT_GAME_APPLICATION_DIRECTPLAY_SESSION_ENUMERATION_H
#define FT_GAME_APPLICATION_DIRECTPLAY_SESSION_ENUMERATION_H

#include "game/base_types.h"
#include "platform/ft_net.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Identifiant DirectPlay du jeu (g_net_direct_play_application_guid),
 *  posé au démarrage. */
extern const FtNetApplicationId *g_direct_play_application_guid_pointer;

#ifdef __cplusplus
}
#endif

#endif
