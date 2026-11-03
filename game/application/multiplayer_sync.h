/**
 * @file multiplayer_sync.h
 * @brief Partie en réseau par DirectPlay : échange des réglages avant la course, étapes de
 *        synchronisation du départ, puis état des voitures à chaque image.
 *
 * Origine : FUN_WIN.EXE 0x0040CDD0-0x0040E5EA (multiplayer_sync.c du decomp).
 */
#ifndef FUNTRACKS_MULTIPLAYER_SYNC_H
#define FUNTRACKS_MULTIPLAYER_SYNC_H

#include "game/base_types.h"
#include "game/data/global_data_links.h"
#include "platform/engine/directplay.h"
#include "game/application/menu_network_session.h"
#include "game/settings/game_settings.h"
#include "game/simulation/car.h"

/** Types de message échangés entre l'hôte et les invités (premier mot de chaque message). */
enum FtNetMessageType {
    FT_NET_MESSAGE_PLAYER_NUMBER = 1,  /**< Hôte vers invité : numéro de joueur attribué. */
    FT_NET_MESSAGE_START_ACK = 3,      /**< Invité vers hôte, étape 4 : prêt à partir. */
    FT_NET_MESSAGE_START = 4,          /**< Hôte vers invités, étape 4 : départ. */
    FT_NET_MESSAGE_CAR_SYNC = 5,       /**< État d'une voiture, pendant la course. */
    FT_NET_MESSAGE_ROSTER = 6,         /**< Hôte vers invités : réglages de la course et participants. */
    FT_NET_MESSAGE_SELECTION = 7,      /**< Invité vers hôte : voiture et nom du joueur. */
    FT_NET_MESSAGE_ROSTER_DONE = 8,    /**< Hôte vers invités, étape 2 : fin de l'échange. */
    FT_NET_MESSAGE_READY = 9,          /**< Invité vers hôte, étape 3 : chargement fini. */
    FT_NET_MESSAGE_ALL_READY = 10      /**< Hôte vers invités, étape 3 : tous prêts. */
};

/** Rôle tenu dans la session (FtMenuNetworkSession.role, g_race_network_mode). */
enum FtNetSessionRole {
    FT_NET_ROLE_HOST = 3,
    FT_NET_ROLE_GUEST = 4
};

#pragma pack(push, 1)

/** Message de type 1 : numéro de joueur attribué par l'hôte à un invité. */
typedef struct FtNetPlayerNumberMessage {
    int32_t message_type;
    int32_t player_number;
} FtNetPlayerNumberMessage;

/** Message de type 6 (244 octets) : réglages de la course de l'hôte et ses participants. */
typedef struct FtSessionRosterPacket {
    int32_t message_type;
    int32_t track_index;
    int32_t difficulty;
    int32_t has_obstacles;
    int32_t game_mode;
    int32_t participant_count;
    int32_t active_player_count;
    int32_t participant_controls[8];
    int32_t participant_cars[8];
    int32_t participant_order[8];
    char participant_names[8][15];
} FtSessionRosterPacket;

/** Message de type 7 (27 octets envoyés) : voiture et nom d'un invité. */
typedef struct FtSessionSelectionPacket {
    int32_t message_type;
    int32_t participant_car;
    int32_t participant_control; /**< Toujours 2 : joueur distant. */
    char player_name[16];
} FtSessionSelectionPacket;

/**
 * Message de type 5 (198 octets envoyés) : état d'une voiture et de son corps physique, et
 * l'événement réseau en cours. Les octets 192 à 197 portent des états tronqués à un octet signé.
 */
typedef struct FtNetCarSyncPacket {
    int32_t message_type;
    short entry_index;            /**< Index de la voiture dans la session. */
    short network_event;          /**< FtSimCar.network_event ; 0 : rien. */
    short pending_event_code;     /**< g_app_pending_multiplayer_event_code ; 0 : rien. */
    short pending_event_participant;
    double position_y;
    double roll_rad;
    double pitch_rad;
    double body_heading_rad;
    double body_yaw_rate_rad;
    double body_position_x_m;
    double body_position_z_m;
    double body_velocity_x_mps;
    double body_velocity_z_mps;
    double body_forward_speed_mps;
    double body_lateral_speed_mps;
    double body_steering_rad;
    double body_grip_coefficient;
    double body_drive_force;
    double body_impact_speed;
    double body_impact_x_m;
    double body_impact_z_m;
    double rear_slip_angle_rad;
    double front_slip_angle_rad;
    double race_time_s;
    int32_t is_full_throttle;
    double body_roll_tilt_deg;
    double body_pitch_tilt_deg;
    signed char body_is_sliding;
    signed char turbo_mode;
    signed char finish_position;
    signed char has_finished;
    signed char is_flattening_locked;
    signed char body_is_drive_limited;
    uint8_t unsent_tail[2];      /**< Hors des 198 octets envoyés. */
} FtNetCarSyncPacket;

#pragma pack(pop)

FT_LAYOUT32_CHECK(FtSessionRosterPacketSizeCheck, (sizeof(FtSessionRosterPacket) == 244));
FT_LAYOUT32_CHECK(FtNetCarSyncPacketSizeCheck, (sizeof(FtNetCarSyncPacket) == 200));

/** Tampon d'un message DirectPlay (4 096 octets, 1 024 lus au plus), vu selon son type. */
typedef union FtNetMessage {
    int32_t message_type;
    FtNetPlayerNumberMessage player_number;
    FtSessionRosterPacket roster;
    FtSessionSelectionPacket selection;
    FtNetCarSyncPacket car_sync;
    uint8_t bytes[4096];
} FtNetMessage;

/** Taille lue au plus pour un message. */
#define FT_NET_MESSAGE_READ_SIZE 1024u
/** Tailles envoyées des messages (le premier mot seul pour les messages d'étape). */
#define FT_NET_TYPE_ONLY_MESSAGE_SIZE 4u
#define FT_NET_PLAYER_NUMBER_MESSAGE_SIZE 8u
#define FT_NET_SELECTION_PACKET_SIZE 27u
#define FT_NET_CAR_SYNC_PACKET_SIZE 198u

/** Message de l'échange des réglages (types 1 et 7). Origine : 0x004BFB50. */
extern FtNetMessage g_net_session_message;
/** Message DirectPlay de l'étape 2 de la synchronisation (reçu, puis réponse de type 8). */
extern FtNetMessage g_net_stage2_message;
/** Message DirectPlay de l'étape 3 de la synchronisation (types 9 et 10). */
extern FtNetMessage g_net_stage3_message;
/** Message DirectPlay de l'étape 4 de la synchronisation (types 3 et 4). */
extern FtNetMessage g_net_stage4_message;
/** Message DirectPlay reçu pendant la course (état des voitures, type 5). */
extern FtNetMessage g_net_sync_message;
/** Message reçu en cours de lecture (pointe sur g_net_sync_message). */
extern FtNetMessage *g_net_sync_message_cursor;
/** Paquet de synchronisation de voiture envoyé (type 5). Origine : 0x005C30E0. */
extern FtNetCarSyncPacket g_net_car_sync_packet;

/**
 * @brief Échange des réglages, toutes les six images. Hôte : compte les joueurs actifs, leur envoie leur
 *        numéro (message 1) puis les réglages de la course (message 6), et recopie la voiture et le nom reçus
 *        d'un invité (message 7). Invité : attend son numéro, puis envoie sa voiture et son nom à l'hôte.
 * @param session Session réseau des menus.
 * @param settings Réglages de la course.
 * @return Hôte : 1 si le nombre de joueurs actifs a changé ; invité : 0 ; sinon le rôle reçu.
 */
int32_t ft_app_exchange_direct_play_session(FtMenuNetworkSession *session, FtSettings *settings);
/**
 * @brief Étape 2. Hôte : vide un message reçu, envoie la fin de l'échange (message 8) à tous et passe à
 *        l'étape 2. Invité : recopie dans ses réglages ceux de l'hôte (message 6), avec les index des
 *        participants échangés ; passe à l'étape 2 au message 8.
 * @param session Session réseau, dont l'étape avance.
 * @param settings Réglages de la course.
 */
void ft_app_process_multiplayer_sync_stage2(FtMenuNetworkSession *session, FtSettings *settings);
/**
 * @brief Envoie l'état des voitures (paquet de type 5). Hôte : toutes les voitures de la session à chaque
 *        joueur actif. Invité : sa voiture (0), à l'hôte, avec son numéro de joueur. Puis efface l'événement
 *        réseau de chaque voiture.
 * @param session Session réseau.
 * @param cars Voitures de la course.
 * @param bodies Corps physiques des voitures.
 */
void ft_app_broadcast_multiplayer_session_state(
    FtMenuNetworkSession *session, FtSimCar *cars, FtSimCarBody *bodies);
/**
 * @brief Échange l'index 0 (la voiture locale) et le numéro de joueur attribué par l'hôte.
 * @param player_index Index d'une voiture.
 * @return L'index échangé (inchangé s'il n'est ni 0 ni le numéro attribué).
 */
int32_t ft_app_swap_zero_and_selected_session_entry_index(int32_t player_index);
/**
 * @brief Remet à zéro les marques « prêt » des joueurs et les compteurs de l'échange.
 * @param unused Ignoré, comme dans la routine d'origine.
 */
void ft_app_reset_session_selection_state(void *unused);
/**
 * @brief Étape 3, attente des chargements. Hôte : quand tous les joueurs ont envoyé le message 9, leur envoie
 *        le message 10, passe à l'étape 3 et efface les marques « prêt ». Invité : envoie le message 9 toutes
 *        les six images et passe à l'étape 3 au message 10 de l'hôte.
 * @param session Session réseau, dont l'étape avance.
 */
void ft_app_process_multiplayer_sync_stage3(FtMenuNetworkSession *session);
/**
 * @brief Étape 4, départ. Hôte : quand tous les joueurs ont envoyé le message 3, leur envoie le message 4 et
 *        passe à l'étape 4. Invité : envoie le message 3 toutes les onze images et passe à l'étape 4 au
 *        message 4 de l'hôte. Bizarrerie d'origine : contrairement à l'étape 3, les marques « prêt » ne sont
 *        pas effacées.
 * @param session Session réseau, dont l'étape avance.
 */
void ft_app_process_multiplayer_sync_stage4(FtMenuNetworkSession *session);
/**
 * @brief Lit les paquets de type 5 reçus et les recopie dans les voitures distantes. Hôte : lit tous les
 *        joueurs actifs ; l'index du paquet est celui de la voiture. Invité : lit l'hôte seul ; l'index est
 *        échangé avec 0 et la voiture locale (0) n'est jamais écrasée.
 * @param session Session réseau.
 * @param cars Voitures de la course.
 * @param bodies Corps physiques des voitures.
 * @param frame_time_low Mot bas du temps de course (g_ghost_frame_time).
 * @param frame_time_high Mot haut du temps de course.
 */
void ft_app_update_multiplayer_sync_state_machine(FtMenuNetworkSession *session, FtSimCar *cars,
    FtSimCarBody *bodies, int32_t frame_time_low, int32_t frame_time_high);

/** Nombre de participants de la session réseau (réglage participant_count de l'hôte). */
extern int32_t g_net_session_participant_count;

#endif
