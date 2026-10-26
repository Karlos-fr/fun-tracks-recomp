/**
 * @file menu_network_session.h
 * @brief État de la session réseau tenu par les menus.
 */
#ifndef FUNTRACKS_MENU_NETWORK_SESSION_H
#define FUNTRACKS_MENU_NETWORK_SESSION_H
#include "game/base_types.h"

/* État de la session réseau tenu par les menus ; le code de synchronisation le reçoit par adresse
 * et lit ses mots par position (state[0], state[2], state[3]). */
typedef struct FtMenuNetworkSession {
    int32_t role;                /* 2 : pas de réseau, 3 : hôte, 4 : invité ; copié dans network_mode. */
    int32_t unused_slot;         /* Bizarrerie d'origine : jamais lu ni écrit. */
    int32_t sync_stage;          /* Étape de l'échange avec les autres joueurs (0 à 4). */
    int32_t active_player_count; /* Joueurs actifs annoncés lors du dernier échange. */
} FtMenuNetworkSession;


#endif
