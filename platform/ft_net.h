/**
 * @file ft_net.h
 * @brief Réseau du jeu : choix de la session, liste des joueurs, envoi et réception de messages.
 *
 * Remplace DirectPlay (dplayx.dll, interface IDirectPlay2A) de la couche Windows de 1997
 * (directplay.c du decomp, 0x00459E70-0x0045AE7C). Cette version est un bouchon : aucune session
 * n'est trouvée, aucun joueur n'est vu, un envoi est sans effet et aucun message n'arrive. Le jeu
 * reste jouable seul et à deux sur un poste ; les menus du réseau s'ouvrent et ne trouvent rien.
 *
 * L'interface suit ce que le jeu demandait à DirectPlay, pour qu'un vrai réseau puisse la remplir
 * plus tard sans toucher au jeu : chaque fonction note dans ft_net.c la routine d'origine.
 */
#ifndef FT_NET_H
#define FT_NET_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Identifiant d'un joueur dans la session (DPID de DirectPlay, 32 bits). Sans <stdint.h> : cet
 * en-tête est inclus par le code importé, dont base_types.h définit lui-même uint32_t.
 */
typedef unsigned int FtNetPlayerId;

/** Identifiant de joueur qui désigne tous les joueurs de la session (diffusion). */
#define FT_NET_ALL_PLAYERS 0u

/** Résultat d'une opération du réseau ; les équivalents DirectPlay sont notés. */
typedef enum FtNetResult {
    FT_NET_OK = 0,                 /**< Réussite (DP_OK). */
    FT_NET_ERROR_GENERIC,          /**< Autre échec (tout autre HRESULT). */
    FT_NET_ERROR_NO_SESSION,       /**< Aucune session ouverte. */
    FT_NET_ERROR_NO_MESSAGES,      /**< Aucun message en attente (DPERR_NOMESSAGES). */
    FT_NET_ERROR_BUFFER_TOO_SMALL, /**< Message plus grand que la mémoire fournie (DPERR_BUFFERTOOSMALL). */
    FT_NET_ERROR_INVALID_PARAMS,   /**< Paramètre refusé (DPERR_INVALIDPARAMS). */
    FT_NET_ERROR_INVALID_PLAYER,   /**< Joueur inconnu (DPERR_INVALIDPLAYER). */
    FT_NET_ERROR_INVALID_OBJECT,   /**< Session ou interface invalide (DPERR_INVALIDOBJECT). */
    FT_NET_ERROR_SEND_TOO_BIG,     /**< Message trop grand pour la liaison (DPERR_SENDTOOBIG). */
    FT_NET_ERROR_BUSY              /**< Liaison occupée (DPERR_BUSY). */
} FtNetResult;

/** Choix fait à l'ouverture du réseau (dialogue de configuration de 1997). */
typedef enum FtNetSessionChoice {
    FT_NET_CHOICE_NONE = 0, /**< Rien de choisi : fenêtre fermée, ou aucune session trouvée. */
    FT_NET_CHOICE_LOCAL,    /**< Jeu sans réseau. */
    FT_NET_CHOICE_HOST,     /**< Session créée par ce poste, qui en est l'hôte. */
    FT_NET_CHOICE_JOIN      /**< Session d'un autre poste rejointe. */
} FtNetSessionChoice;

/** Identifiant de l'application, qui distingue les sessions de Fun Tracks (GUID DirectPlay). */
typedef struct FtNetApplicationId {
    unsigned char bytes[16]; /**< Les 16 octets du GUID, dans l'ordre de la mémoire. */
} FtNetApplicationId;

/** Capacités d'une liaison : de la session, ou d'un joueur (DPCAPS de DirectPlay). */
typedef struct FtNetCaps {
    bool is_host;             /**< Vrai si ce poste, ou ce joueur, est l'hôte (DPCAPS_ISHOST). */
    unsigned int max_buffer_size; /**< Plus grand message, en octets (dwMaxBufferSize). */
    unsigned int hundred_baud;    /**< Débit, en centaines de bauds (dwHundredBaud). */
    unsigned int latency_ms;      /**< Latence, en millisecondes (dwLatency). */
    unsigned int timeout_ms;      /**< Délai d'attente, en millisecondes (dwTimeout). */
} FtNetCaps;

/**
 * Reçoit un joueur de la session pendant ft_net_enumerate_players().
 * @param player_id Identifiant du joueur.
 * @param short_name Nom court du joueur.
 * @param context Contexte passé à ft_net_enumerate_players().
 * @return true pour continuer l'énumération.
 */
typedef bool (*FtNetPlayerFn)(FtNetPlayerId player_id, const char *short_name, void *context);

/**
 * @brief Laisse le joueur créer, chercher ou rejoindre une session.
 * @param application_id Identifiant de Fun Tracks : seules ses sessions sont proposées.
 * @param local_player_id Reçoit l'identifiant du joueur local quand une session est créée ou
 *        rejointe ; inchangé sinon.
 * @return Le choix fait ; le bouchon rend toujours FT_NET_CHOICE_NONE (aucune session trouvée).
 */
FtNetSessionChoice ft_net_choose_session(const FtNetApplicationId *application_id,
                                         FtNetPlayerId *local_player_id);

/**
 * @brief Quitte la session ouverte : retire le joueur local, ferme et libère la liaison.
 * @param local_player_id Joueur local rendu par ft_net_choose_session().
 * @note Sans effet si aucune session n'est ouverte.
 */
void ft_net_close_session(FtNetPlayerId local_player_id);

/**
 * @brief Énumère les joueurs de la session.
 * @param callback Appelée une fois par joueur.
 * @param context Passé tel quel à callback.
 * @return FT_NET_OK si l'énumération s'est faite ; le bouchon n'a aucun joueur.
 */
FtNetResult ft_net_enumerate_players(FtNetPlayerFn callback, void *context);

/**
 * @brief Capacités de la session.
 * @param caps Reçoit les capacités ; le bouchon les met à zéro.
 * @return FT_NET_OK si les capacités sont lues.
 */
FtNetResult ft_net_get_session_caps(FtNetCaps *caps);

/**
 * @brief Capacités de la liaison vers un joueur.
 * @param player_id Joueur visé.
 * @param caps Reçoit les capacités ; le bouchon les met à zéro.
 * @return FT_NET_OK si les capacités sont lues.
 */
FtNetResult ft_net_get_player_caps(FtNetPlayerId player_id, FtNetCaps *caps);

/**
 * @brief Envoie un message à un joueur ou à tous.
 * @param source_player_id Joueur local qui envoie.
 * @param destination_player_id Joueur visé, ou FT_NET_ALL_PLAYERS.
 * @param message Octets du message, recopiés avant le retour.
 * @param message_size Taille du message en octets.
 * @return FT_NET_OK si le message est parti ; le bouchon réussit sans rien envoyer.
 */
FtNetResult ft_net_send(FtNetPlayerId source_player_id, FtNetPlayerId destination_player_id,
                        const void *message, size_t message_size);

/**
 * @brief Prend le premier message en attente.
 * @param source_player_id Reçoit l'émetteur, ou 0 pour un message système (session perdue,
 *        changement d'hôte).
 * @param destination_player_id Sans is_any_message : joueur local dont on veut les messages.
 *        Reçoit le destinataire du message.
 * @param is_any_message Vrai pour le premier message, quel que soit son destinataire
 *        (DPRECEIVE_ALL) ; faux pour un message adressé à destination_player_id
 *        (DPRECEIVE_TOPLAYER).
 * @param message Mémoire qui reçoit le message ; un message système commence par son type sur
 *        32 bits.
 * @param message_size Capacité de message en entrée, taille du message reçu en sortie.
 * @return FT_NET_OK si un message est reçu ; le bouchon rend FT_NET_ERROR_NO_MESSAGES sans rien
 *         modifier.
 */
FtNetResult ft_net_receive(FtNetPlayerId *source_player_id, FtNetPlayerId *destination_player_id,
                           bool is_any_message, void *message, size_t *message_size);

#ifdef __cplusplus
}
#endif

#endif /* FT_NET_H */
