/**
 * @file session_selection_state.c
 * @brief État de la négociation d'une partie en réseau (DirectPlay) : hôte, compteurs, joueurs prêts.
 *
 * Lu et écrit par les étapes de synchronisation de multiplayer_sync.c (0x0040CDD0-0x0040E5EA).
 * Dans ces étapes, l'état 3 est celui de l'hôte, l'état 4 celui d'un client.
 */
#include "game/base_types.h"
#include "game/simulation/session_selection_state.h"

/** Côté client : joueur DirectPlay de l'hôte, le premier à envoyer le message 1 ; -1 avant. */
/* Origine : 0x005C31AC g_FtSessionSelectedEntry5C31AC. */
int32_t g_net_session_host_player_index;
/** Appels de l'échange de session depuis le dernier envoi ; envoi tous les six appels. */
/* Origine : 0x005C3228 g_FtSessionCounter5C3228. */
int32_t g_net_session_poll_tick_count[1];
/** Côté client : numéro de joueur (1 à n) attribué par l'hôte dans son message 1. */
/* Origine : 0x005C322C g_FtSessionValue5C322C. */
int32_t g_net_session_assigned_player_number[1];
/** Côté client : appels depuis le dernier envoi du message « prêt » à l'hôte. */
/* Origine : 0x005C3234 g_FtSessionCounter5C3234. */
int32_t g_net_session_ready_resend_tick_count[1];
/**
 * Côté hôte : 1 pour chaque joueur DirectPlay dont le message « prêt » de l'étape courante est
 * arrivé. Seuls les 23 premiers mots servent (remis à zéro par la réinitialisation de session).
 */
/* Origine : 0x005C3240 g_FtSessionEntryFlags5C3240. */
int32_t g_net_session_player_ready_flags[237];
