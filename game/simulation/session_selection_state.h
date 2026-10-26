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

/** Côté client : numéro de joueur (1 à n) attribué par l'hôte dans son message 1. */
extern int32_t g_net_session_assigned_player_number[1];
/** Côté client : joueur DirectPlay de l'hôte, le premier à envoyer le message 1 ; -1 avant. */
extern int32_t g_net_session_host_player_index;
/**
 * Côté hôte : 1 pour chaque joueur DirectPlay dont le message « prêt » de l'étape courante est
 * arrivé. Seuls les 23 premiers mots servent (remis à zéro par la réinitialisation de session).
 */
extern int32_t g_net_session_player_ready_flags[237];
/** Appels de l'échange de session depuis le dernier envoi ; envoi tous les six appels. */
extern int32_t g_net_session_poll_tick_count[1];
/** Côté client : appels depuis le dernier envoi du message « prêt » à l'hôte. */
extern int32_t g_net_session_ready_resend_tick_count[1];

#ifdef __cplusplus
}
#endif

#endif
