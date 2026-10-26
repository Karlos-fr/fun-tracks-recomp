#ifndef FUNTRACKS_DIRECTPLAY_H
#define FUNTRACKS_DIRECTPLAY_H

/*
 * Session du jeu en réseau : listes de joueurs et codes de résultat du jeu, sur ft_net.
 * DirectPlay est retiré (étape 5) : ses appels sont passés à platform/ft_net.h, qui les décrit.
 */
#include "game/base_types.h"
#include "platform/ft_net.h"

/** Nombre de places des listes de joueurs (maximum de joueurs d'une session de 1997). */
#define FT_NET_MAX_PLAYERS 23

/** Identifiant de destination qui demande une diffusion à tous les joueurs. */
#define FT_NET_BROADCAST_PLAYER_INDEX 0x01000000L

/**
 * Capacités d'une liaison, recopiées de DPCAPS en 1997 (session par GetCaps, joueur par
 * GetPlayerCaps) : cinq des dix mots de la structure DirectPlay.
 */
typedef struct FtNetConnectionCaps {
    int32_t is_host;                   /**< 1 si DPCAPS_ISHOST (bit 0x2 de dwFlags) est levé. */
    uint32_t max_buffer_size;  /**< dwMaxBufferSize, en octets. */
    uint32_t hundred_baud;     /**< dwHundredBaud : débit en centaines de bauds. */
    uint32_t latency_ms;       /**< dwLatency, en millisecondes. */
    uint32_t timeout_ms;       /**< dwTimeout, en millisecondes. */
} FtNetConnectionCaps;

/** Un joueur dans les listes de 23 places : enregistrement d'origine de 100 octets. */
typedef struct FtNetPlayerRecord {
    char short_name[80];            /**< Nom court du joueur (DPNAME.lpszShortNameA copié). */
    FtNetConnectionCaps caps;       /**< +0x50 : capacités lues par GetPlayerCaps. */
} FtNetPlayerRecord;

/** Mode réseau choisi dans le dialogue de configuration (g_net_session_mode). */
enum FtNetMode {
    FT_NET_MODE_NONE = 0,           /**< Aucun choix, ou session fermée. */
    FT_NET_MODE_BROWSING = 1,       /**< Sessions énumérées (bouton 1008), avant de rejoindre. */
    FT_NET_MODE_LOCAL = 2,          /**< Jeu sans réseau (bouton 1002). */
    FT_NET_MODE_HOST = 3,           /**< Session créée par ce poste (bouton 1009). */
    FT_NET_MODE_JOINED = 4          /**< Session rejointe (bouton 1007). */
};

/** Messages système DirectPlay traités par ft_net_classify_direct_play_receive_result. */
enum FtNetSystemMessage {
    FT_NET_DPSYS_SESSIONLOST = 0x0031,  /**< La session est perdue. */
    FT_NET_DPSYS_HOST = 0x0101          /**< Ce poste devient l'hôte. */
};





/** Mode réseau choisi (FT_NET_MODE_*) ; remis à zéro à la fermeture de la session. Origine : 0x0050F9E4. */

/**
 * Session ouverte : 1 à l'initialisation, 0 à la fermeture ou à la réception de
 * DPSYS_SESSIONLOST ou DPSYS_HOST. Aucune routine ne le lit. Origine : 0x004BAAF8.
 */
extern int32_t g_net_is_session_active;





/** Noms et capacités des joueurs actifs, en face de g_net_active_direct_play_player_ids. Origine : 0x005102F0. */

/** Capacités de la session lues par ft_net_refresh_direct_play_player_list. Origine : 0x0050F860. */
extern FtNetConnectionCaps g_net_session_caps;

/** 1 quand la liste active a atteint ses 23 joueurs lors du dernier rafraîchissement. Origine : 0x0050F80C. */
extern int32_t g_net_is_player_list_full;




/** Mot remis à zéro par ft_net_initialize_direct_play_state_and_open_configuration_dialog ; aucune routine ne le lit. Origine : 0x004BAAF4. */
extern int32_t g_net_unused_state_b;

/** Mot remis à zéro par ft_net_initialize_direct_play_state_and_open_configuration_dialog ; aucune routine ne le lit. Origine : 0x004BAAF0. */
extern int32_t g_net_unused_state_a;

/**
 * Envoie un message au joueur actif d'indice destination_player_index, ou à tous avec
 * FT_NET_BROADCAST_PLAYER_INDEX. Renvoie 1, 3030 (joueur inactif) ou le code du résultat.
 */
int32_t ft_net_send_direct_play_message(
    int32_t destination_player_index,
    const void *message_buffer,
    uint32_t message_size);

/**
 * Reçoit un message ; les messages système sont classés, puis la réception reprend tant que le
 * classement rend 1. receive_mode 1 : tout message ; sinon, messages adressés au joueur local,
 * *player_index désignant un joueur actif. Renvoie le classement, ou 3031 (joueur inactif).
 */
int32_t ft_net_receive_direct_play_message(
    int32_t *player_index,
    void *message_buffer,
    uint32_t *message_size,
    int32_t receive_mode);

/** Quitte une session créée ou rejointe, puis remet le mode à zéro. Renvoie 1. */
int32_t ft_net_shutdown_direct_play_session(void);

/**
 * Vide les listes de joueurs, puis laisse le joueur choisir une session (en 1997, dialogue 102
 * par DialogBoxParamA, dont la procédure fixait g_net_session_mode). Renvoie 1.
 */
int32_t ft_net_initialize_direct_play_state_and_open_configuration_dialog(void);

/**
 * Énumère de nouveau les joueurs, retire de la liste active ceux qui ont disparu, ajoute les
 * nouveaux, puis relit les capacités de la session et de chaque joueur actif.
 * Renvoie 1, ou 3000 (énumération), 3010 (capacités de la session), 3020 (capacités d'un joueur),
 * 3250 (liste active pleine).
 */
int32_t ft_net_refresh_direct_play_player_list(void);

/**
 * Classe une réception de message système (émetteur 0). Renvoie 1 pour reprendre la réception,
 * 3140, 3150 ou 3160 pour un échec, 3210 (session perdue) ou 3200 (ce poste devient l'hôte).
 * Bizarrerie d'origine : unused_message_size reçoit l'adresse de la taille, jamais lue.
 */
int32_t ft_net_classify_direct_play_receive_result(
    const uint32_t *message_type,
    uint32_t unused_message_size,
    FtNetResult receive_result);

/**
 * Classe la réception d'un message de joueur et rend dans *player_index_out l'indice actif de
 * l'émetteur. Renvoie 1, ou 3080 à 3121 pour un échec ou un émetteur inconnu.
 */
int32_t ft_net_classify_direct_play_receive_player_result(
    int32_t *player_index_out,
    const void *message_buffer,
    uint32_t message_size,
    FtNetResult receive_result,
    uint32_t player_id);

#endif
