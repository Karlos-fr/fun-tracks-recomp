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

typedef char FtSessionRosterPacketSizeCheck[(sizeof(FtSessionRosterPacket) == 244) ? 1 : -1];
typedef char FtNetCarSyncPacketSizeCheck[(sizeof(FtNetCarSyncPacket) == 200) ? 1 : -1];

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

/* Données partagées avec les menus et la boucle de course. */
extern int32_t g_net_session_poll_tick_count[1];
extern int32_t g_net_session_assigned_player_number[1];
extern int32_t g_net_session_host_player_index;
/** Message de l'échange des réglages (types 1 et 7). Origine : 0x004BFB50. */
extern FtNetMessage g_net_session_message;
extern FtNetMessage g_net_stage2_message;
extern FtNetMessage g_net_stage3_message;
extern FtNetMessage g_net_stage4_message;
extern FtNetMessage g_net_sync_message;
extern FtNetMessage *g_net_sync_message_cursor;
/** Paquet de synchronisation de voiture envoyé (type 5). Origine : 0x005C30E0. */
extern FtNetCarSyncPacket g_net_car_sync_packet;
extern int32_t g_app_pending_multiplayer_event_code;
extern int32_t g_app_pending_multiplayer_participant_index;
extern int32_t g_net_active_direct_play_player_count;
extern int32_t g_net_active_direct_play_player_flags[23];
extern int32_t g_net_session_player_ready_flags[237];
extern int32_t g_net_session_ready_resend_tick_count[1];

int32_t ft_app_exchange_direct_play_session(FtMenuNetworkSession *session, FtSettings *settings);
void ft_app_process_multiplayer_sync_stage2(FtMenuNetworkSession *session, FtSettings *settings);
void ft_app_broadcast_multiplayer_session_state(
    FtMenuNetworkSession *session, FtSimCar *cars, FtSimCarBody *bodies);
int32_t ft_app_swap_zero_and_selected_session_entry_index(int32_t player_index);
void ft_app_reset_session_selection_state(void *unused);
void ft_app_process_multiplayer_sync_stage3(FtMenuNetworkSession *session);
void ft_app_process_multiplayer_sync_stage4(FtMenuNetworkSession *session);
void ft_app_update_multiplayer_sync_state_machine(FtMenuNetworkSession *session, FtSimCar *cars,
    FtSimCarBody *bodies, int32_t frame_time_low, int32_t frame_time_high);

#endif
