/**
 * @file ft_net.h
 * @brief Réseau du jeu : choix de la session, liste des joueurs, envoi et réception de messages.
 *
 * Remplace DirectPlay (dplayx.dll, interface IDirectPlay2A) de la couche Windows de 1997
 * (directplay.c du decomp, 0x00459E70-0x0045AE7C) par UDP, avec ENet (docs/NETWORK_PLAN.md). Même
 * code sous Windows et Android. L'interface suit ce que le jeu demandait à DirectPlay : le code de
 * partie de l'original l'utilise sans changement ; chaque fonction note dans ft_net.c la routine
 * d'origine. Le dialogue de DirectPlay est remplacé par une demande de session posée à l'avance
 * (ft_net_set_session_request : salon des menus, harnais), exécutée au choix de la session.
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

/** Port UDP par défaut d'une session. */
#define FT_NET_DEFAULT_PORT 17970
/** Longueur d'un nom de joueur, zéro compris. */
#define FT_NET_NAME_CAPACITY 32
/** Longueur d'une adresse d'hôte, zéro compris. */
#define FT_NET_ADDRESS_CAPACITY 128

/** Genres de session demandés. */
typedef enum FtNetRequestKind {
    FT_NET_REQUEST_NONE = 0, /**< Aucune : le choix de la session ne trouve rien. */
    FT_NET_REQUEST_HOST,     /**< Créer une session, dont ce poste est l'hôte. */
    FT_NET_REQUEST_JOIN      /**< Rejoindre la session d'un hôte. */
} FtNetRequestKind;

/** Version du protocole de la recomp : une partie ne trouve et n'accepte que la même. */
#define FT_NET_PROTOCOL_VERSION 1

/** Une partie trouvée sur le réseau local. */
typedef struct FtNetFoundGame {
    char address[FT_NET_ADDRESS_CAPACITY];  /**< Adresse de l'hôte. */
    unsigned short port;                    /**< Port de la partie. */
    char host_name[FT_NET_NAME_CAPACITY];   /**< Nom du joueur hôte. */
    int player_count;                       /**< Joueurs connectés, hôte compris. */
} FtNetFoundGame;

/**
 * @brief Commence à chercher les parties du réseau local (salon) : une question par seconde,
 *        diffusée sur le port de la découverte (celui de la partie + 1), à laquelle chaque hôte
 *        répond.
 * @param port Port des parties cherchées, 0 pour FT_NET_DEFAULT_PORT.
 */
void ft_net_discovery_start(unsigned short port);

/**
 * @brief Avance la recherche et donne les parties qui répondent.
 * @param games Reçoit les parties.
 * @param capacity Places de games.
 * @return Nombre de parties rendues.
 */
int ft_net_discovery_poll(FtNetFoundGame *games, int capacity);

/** @brief Arrête la recherche et oublie les parties trouvées. */
void ft_net_discovery_stop(void);

/** Raison de l'échec du dernier choix de session (ft_net_last_failure). */
typedef enum FtNetFailure {
    FT_NET_FAILURE_NONE = 0,  /**< Pas d'échec. */
    FT_NET_FAILURE_NOT_FOUND, /**< Aucun hôte n'a répondu : adresse, port, ou box qui ne le laisse pas passer. */
    FT_NET_FAILURE_CLOSED,    /**< L'hôte refuse : course lancée, ou partie pleine. */
    FT_NET_FAILURE_VERSION,   /**< L'hôte a une autre version de la recomp. */
    FT_NET_FAILURE_PORT_BUSY  /**< Créer : le port est déjà pris sur ce poste. */
} FtNetFailure;

/**
 * @brief Raison de l'échec du dernier choix de session (ft_net_choose_session), pour les messages
 *        du salon.
 * @return FT_NET_FAILURE_NONE si la session s'est ouverte, ou si rien n'était demandé.
 */
FtNetFailure ft_net_last_failure(void);

/** Session à ouvrir au prochain choix du jeu (remplace le dialogue de DirectPlay). */
typedef struct FtNetSessionRequest {
    FtNetRequestKind kind;                   /**< Genre. */
    char address[FT_NET_ADDRESS_CAPACITY];   /**< Adresse ou nom de l'hôte (FT_NET_REQUEST_JOIN). */
    unsigned short port;                     /**< Port, 0 pour FT_NET_DEFAULT_PORT. */
    char player_name[FT_NET_NAME_CAPACITY];  /**< Nom du joueur local. */
} FtNetSessionRequest;

/**
 * @brief Pose la session à ouvrir au prochain choix du jeu (salon des menus, ou commandes « host »
 *        et « join » du harnais) ; sans demande, ce choix ne trouve rien.
 * @param request Demande, recopiée ; NULL l'efface.
 */
void ft_net_set_session_request(const FtNetSessionRequest *request);

/**
 * @brief Hôte : ouvre ou ferme la partie aux nouveaux joueurs. Fermée, elle ne répond plus à la
 *        découverte et refuse les connexions, comme une session DirectPlay marquée
 *        DPSESSION_JOINDISABLED (le jeu de 1997 ne le faisait pas : un joueur arrivé après le
 *        départ restait en attente). Une partie créée est ouverte.
 * @param is_open Non nul pour l'ouvrir.
 */
void ft_net_set_session_open(int is_open);

/**
 * @brief Simulateur de liaison, pour les essais d'une partie par Internet sur un seul PC : chaque
 *        paquet envoyé attend delay_ms avant de partir, et un paquet sans garantie se perd une fois
 *        sur cent fois loss_percent. Réglé des deux côtés, l'aller-retour gagne deux fois le retard.
 * @param delay_ms Retard en millisecondes, 0 pour aucun.
 * @param loss_percent Pertes en pour cent, 0 pour aucune.
 */
void ft_net_set_link_simulation(int delay_ms, int loss_percent);

/**
 * @brief Qualité de la liaison la plus faible de la session (pour l'hôte, celle du plus lent de ses
 *        invités), mesurée par ENet : temps d'un aller-retour et part des paquets perdus.
 * @param round_trip_ms Reçoit l'aller-retour en millisecondes.
 * @param loss_percent Reçoit les pertes en pour cent.
 * @return 1 si un autre joueur est relié, 0 sinon.
 */
int ft_net_get_link_quality(int *round_trip_ms, int *loss_percent);

/**
 * @brief Dit si une session est demandée (ft_net_set_session_request) et pas encore ouverte.
 * @return 1 si oui, 0 sinon.
 */
int ft_net_has_session_request(void);

/**
 * @brief Fait tourner le réseau sans attendre : connexions, départs et messages arrivés (rangés
 *        pour ft_net_receive). Appelée à chaque image par la plateforme (ft_window_poll_event) :
 *        DirectPlay le faisait de lui-même, sur ses propres fils.
 */
void ft_net_service(void);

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
 * @return Le choix fait : hôte, invité, ou FT_NET_CHOICE_NONE sans demande ou en cas d'échec.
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
 * @return FT_NET_OK si l'énumération s'est faite.
 */
FtNetResult ft_net_enumerate_players(FtNetPlayerFn callback, void *context);

/**
 * @brief Capacités de la session.
 * @param caps Reçoit les capacités.
 * @return FT_NET_OK si les capacités sont lues.
 */
FtNetResult ft_net_get_session_caps(FtNetCaps *caps);

/**
 * @brief Capacités de la liaison vers un joueur.
 * @param player_id Joueur visé.
 * @param caps Reçoit les capacités.
 * @return FT_NET_OK si les capacités sont lues.
 */
FtNetResult ft_net_get_player_caps(FtNetPlayerId player_id, FtNetCaps *caps);

/**
 * @brief Envoie un message à un joueur ou à tous.
 * @param source_player_id Joueur local qui envoie.
 * @param destination_player_id Joueur visé, ou FT_NET_ALL_PLAYERS.
 * @param message Octets du message, recopiés avant le retour.
 * @param message_size Taille du message en octets.
 * @return FT_NET_OK si le message est parti.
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
 * @return FT_NET_OK si un message est reçu, FT_NET_ERROR_NO_MESSAGES sinon.
 */
FtNetResult ft_net_receive(FtNetPlayerId *source_player_id, FtNetPlayerId *destination_player_id,
                           bool is_any_message, void *message, size_t *message_size);

#ifdef __cplusplus
}
#endif

#endif /* FT_NET_H */
