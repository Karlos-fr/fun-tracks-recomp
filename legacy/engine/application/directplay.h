#ifndef FUNTRACKS_DIRECTPLAY_H
#define FUNTRACKS_DIRECTPLAY_H

/*
 * Session du jeu en réseau : listes de joueurs et codes de résultat du jeu, sur ft_net.
 * DirectPlay est retiré (étape 5) : ses appels sont passés à platform/ft_net.h, qui les décrit.
 */
#include "base_types.h"
#include "platform/ft_net.h"

/** GUID au format de Windows (16 octets). */
typedef struct FtGuid {
    unsigned long data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
} FtGuid;

/** Nombre de places des listes de joueurs (maximum de joueurs d'une session de 1997). */
#define FT_NET_MAX_PLAYERS 23

/** Identifiant de destination qui demande une diffusion à tous les joueurs. */
#define FT_NET_BROADCAST_PLAYER_INDEX 0x01000000L

/**
 * Capacités d'une liaison, recopiées de DPCAPS en 1997 (session par GetCaps, joueur par
 * GetPlayerCaps) : cinq des dix mots de la structure DirectPlay.
 */
typedef struct FtNetConnectionCaps {
    long is_host;                   /**< 1 si DPCAPS_ISHOST (bit 0x2 de dwFlags) est levé. */
    unsigned long max_buffer_size;  /**< dwMaxBufferSize, en octets. */
    unsigned long hundred_baud;     /**< dwHundredBaud : débit en centaines de bauds. */
    unsigned long latency_ms;       /**< dwLatency, en millisecondes. */
    unsigned long timeout_ms;       /**< dwTimeout, en millisecondes. */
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

extern long g_net_active_direct_play_player_flags[FT_NET_MAX_PLAYERS];

extern unsigned long g_direct_play_local_player_id;

extern unsigned long g_net_active_direct_play_player_ids[FT_NET_MAX_PLAYERS];

extern long g_diag_last_diagnostic_line;

/** Mode réseau choisi (FT_NET_MODE_*) ; remis à zéro à la fermeture de la session. Origine : 0x0050F9E4. */
extern int32_t g_net_session_mode;

/**
 * Session ouverte : 1 à l'initialisation, 0 à la fermeture ou à la réception de
 * DPSYS_SESSIONLOST ou DPSYS_HOST. Aucune routine ne le lit. Origine : 0x004BAAF8.
 */
extern long g_net_is_session_active;

extern long g_app_enumerated_direct_play_player_count;

extern unsigned char g_app_enumerated_direct_play_player_names[FT_NET_MAX_PLAYERS * 100];

extern long g_app_enumerated_direct_play_player_active[FT_NET_MAX_PLAYERS];

extern unsigned long g_app_enumerated_direct_play_player_ids[FT_NET_MAX_PLAYERS];

/** Noms et capacités des joueurs actifs, en face de g_net_active_direct_play_player_ids. Origine : 0x005102F0. */
extern FtNetPlayerRecord g_net_active_direct_play_player_records[FT_NET_MAX_PLAYERS];

/** Capacités de la session lues par ft_net_refresh_direct_play_player_list. Origine : 0x0050F860. */
extern FtNetConnectionCaps g_net_session_caps;

/** 1 quand la liste active a atteint ses 23 joueurs lors du dernier rafraîchissement. Origine : 0x0050F80C. */
extern long g_net_is_player_list_full;

extern long g_net_active_direct_play_player_count;

extern const FtGuid *g_direct_play_application_guid_pointer;

extern FtAddress32 g_application_instance_handle;

/** Mot remis à zéro par ft_net_initialize_direct_play_state_and_open_configuration_dialog ; aucune routine ne le lit. Origine : 0x004BAAF4. */
extern long g_net_unused_state_b;

/** Mot remis à zéro par ft_net_initialize_direct_play_state_and_open_configuration_dialog ; aucune routine ne le lit. Origine : 0x004BAAF0. */
extern long g_net_unused_state_a;

/** Nom du joueur local, saisi en rejoignant une session. Origine : 0x0050F810. */
extern char g_direct_play_player_name_buffer[];

long ft_net_send_direct_play_message(
    long destination_player_index,
    const void *message_buffer,
    unsigned long message_size);

long ft_net_receive_direct_play_message(
    long *player_index,
    void *message_buffer,
    unsigned long *message_size,
    long receive_mode);

long ft_net_shutdown_direct_play_session(void);

long ft_net_initialize_direct_play_state_and_open_configuration_dialog(void);

long ft_net_refresh_direct_play_player_list(void);

/** Renvoie 2. Aucun appelant connu ; rôle inconnu. Origine : 0x0045A260. */
long ft_net_return_two(void);

long ft_net_classify_direct_play_receive_result(
    const unsigned long *message_type,
    unsigned long unused_message_size,
    FtNetResult receive_result);

long ft_net_classify_direct_play_receive_player_result(
    long *player_index_out,
    const void *message_buffer,
    unsigned long message_size,
    FtNetResult receive_result,
    unsigned long player_id);

#endif
