/**
 * @file multiplayer_sync.c
 * @brief Partie en réseau par DirectPlay : échange des réglages avant la course (hôte et
 *        invités), trois étapes d'attente avant le départ, puis état des voitures à chaque image.
 *
 * L'hôte (rôle 3) envoie les réglages de sa course (message 6) ; chaque invité (rôle 4) répond
 * avec sa voiture et son nom (message 7). Pendant la course, chaque poste envoie l'état de ses
 * voitures (message 5) et recopie celui des voitures des autres postes. L'index 0 désigne
 * toujours la voiture locale : ft_app_swap_zero_and_selected_session_entry_index échange
 * l'index 0 et le numéro de joueur attribué par l'hôte.
 *
 * Origine : FUN_WIN.EXE 0x0040CDD0-0x0040E5EA (multiplayer_sync.c du decomp).
 */
#include "game/application/multiplayer_sync.h"
#include "game/data/global_data_links.h"
#include <stdio.h>
#include <string.h>
#include "game/application/multiplayer_notifications.h"
#include "game/simulation/session_selection_state.h"
#include "platform/engine/directplay_state_initialization.h"
#include "platform/ft_net.h"
#include "game/application/game_lifecycle_graphics.h"

/* Origine : 0x0040CDD0 ResetSessionSelectionState. */
/* Remet à zéro les marques « prêt » des joueurs et les compteurs de l'échange.
 * Le paramètre est ignoré par la routine d'origine. */
/**
 * @brief Remet à zéro les marques « prêt » des joueurs et les compteurs de l'échange
 *        (voir multiplayer_sync.h).
 */
void ft_app_reset_session_selection_state(void *unused)
{
    (void)unused;
    memset(g_net_session_player_ready_flags, 0, 23 * sizeof(int32_t));
    g_net_session_poll_tick_count[0] = 0;
    g_net_session_ready_resend_tick_count[0] = 0;
    g_net_session_host_player_index = -1;
    g_net_session_assigned_player_number[0] = 0;
}

/* Origine : 0x0040CE00 ExchangeDirectPlaySession. */
/*
 * Échange des réglages, toutes les six images. Hôte : compte les joueurs actifs, leur envoie
 * leur numéro (message 1) puis les réglages de la course (message 6), et recopie la voiture et
 * le nom reçus d'un invité (message 7). Invité : attend son numéro, puis envoie sa voiture et son
 * nom à l'hôte.
 * Retour : hôte, 1 si le nombre de joueurs actifs a changé ; invité, 0 ; sinon le rôle reçu.
 */
/** @brief Échange des réglages, toutes les six images (voir multiplayer_sync.h). */
int32_t ft_app_exchange_direct_play_session(FtMenuNetworkSession *session, FtSettings *settings)
{
    int32_t role;
    int32_t player_index;
    int32_t received_player_index;
    int32_t active_flag_count;
    int32_t has_changed;
    int32_t receive_result;
    int32_t participant;
    uint32_t message_size;
    FtSessionSelectionPacket selection_packet;
    FtSessionRosterPacket roster_packet;

    role = session->role;
    if (role == FT_NET_ROLE_HOST) {
        has_changed = 0;
        g_net_session_poll_tick_count[0]++;
        if (g_net_session_poll_tick_count[0] <= 5) {
            return has_changed;
        }

        g_net_session_poll_tick_count[0] = 0;
        /* Recomp : la page de session accueille les nouveaux joueurs (voir l'étape 2). */
        ft_net_set_session_open(1);
        ft_net_refresh_direct_play_player_list();
        active_flag_count = 0;
        for (player_index = 0; player_index < g_net_active_direct_play_player_count; player_index++) {
            if (g_net_active_direct_play_player_flags[player_index] == 1) {
                active_flag_count++;
            }
        }

        if (session->active_player_count != active_flag_count) {
            has_changed = 1;
        }
        session->active_player_count = active_flag_count;
        /* Chaque joueur reçoit son numéro : son rang + 1. */
        for (player_index = 0; player_index < g_net_active_direct_play_player_count; player_index++) {
            g_net_session_message.player_number.message_type = FT_NET_MESSAGE_PLAYER_NUMBER;
            g_net_session_message.player_number.player_number = player_index + 1;
            ft_net_send_direct_play_message(player_index, &g_net_session_message,
                FT_NET_PLAYER_NUMBER_MESSAGE_SIZE);
        }

        roster_packet.message_type = FT_NET_MESSAGE_ROSTER;
        roster_packet.participant_count = settings->participant_count;
        g_net_session_participant_count = roster_packet.participant_count;
        roster_packet.has_obstacles = settings->has_obstacles;
        roster_packet.track_index = settings->track_index;
        roster_packet.difficulty = settings->difficulty;
        roster_packet.active_player_count = session->active_player_count;
        roster_packet.game_mode = settings->game_mode;
        for (participant = 0; participant < 8; participant++) {
            roster_packet.participant_order[participant] = settings->participant_order[participant];
            roster_packet.participant_cars[participant] = settings->participant_cars[participant];
            roster_packet.participant_controls[participant] =
                settings->participant_controls[participant];
            sprintf(roster_packet.participant_names[participant], "%s",
                settings->participant_names[participant]);
        }

        for (player_index = 0; player_index < g_net_active_direct_play_player_count; player_index++) {
            if (g_net_active_direct_play_player_flags[player_index] == 1) {
                ft_net_send_direct_play_message(player_index, &roster_packet,
                    sizeof(FtSessionRosterPacket));
            }
        }

        message_size = FT_NET_MESSAGE_READ_SIZE;
        receive_result = ft_net_receive_direct_play_message(&received_player_index,
            &g_net_session_message, &message_size, 1);
        /* L'hôte est le joueur 0 : son poste est commandé à distance pour les autres (2). */
        settings->participant_controls[0] = 2;
        if (receive_result == 1 &&
            g_net_session_message.message_type == FT_NET_MESSAGE_SELECTION) {
            /* Bizarrerie d'origine : le joueur DirectPlay n devient le participant n + 1. */
            settings->participant_cars[received_player_index + 1] =
                g_net_session_message.selection.participant_car;
            settings->participant_controls[received_player_index + 1] =
                g_net_session_message.selection.participant_control;
            sprintf(settings->participant_names[received_player_index + 1], "%s",
                g_net_session_message.selection.player_name);
        }
        return has_changed;
    }

    if (role == FT_NET_ROLE_GUEST) {
        g_net_session_poll_tick_count[0]++;
        ft_net_refresh_direct_play_player_list();
        g_net_session_assigned_player_number[0] = 0;
        if (g_net_session_poll_tick_count[0] > 5) {
            g_net_session_poll_tick_count[0] = 0;
            for (player_index = 0; player_index < g_net_active_direct_play_player_count;
                 player_index++) {
                /* Joueur lu par défaut : le rang courant. */
                received_player_index = player_index;
                message_size = FT_NET_MESSAGE_READ_SIZE;
                receive_result = ft_net_receive_direct_play_message(&received_player_index,
                    &g_net_session_message, &message_size, 1);
                if (receive_result == 1 &&
                    g_net_session_message.message_type == FT_NET_MESSAGE_PLAYER_NUMBER &&
                    g_net_session_host_player_index == -1) {
                    g_net_session_host_player_index = received_player_index;
                    g_net_session_assigned_player_number[0] =
                        g_net_session_message.player_number.player_number;
                    session->sync_stage = 1;
                }

                selection_packet.participant_car = settings->participant_cars[0];
                selection_packet.message_type = FT_NET_MESSAGE_SELECTION;
                selection_packet.participant_control = 2;
                sprintf(selection_packet.player_name, "%s", settings->participant_names[0]);
                ft_net_send_direct_play_message(g_net_session_host_player_index,
                    &selection_packet, FT_NET_SELECTION_PACKET_SIZE);
            }
        }
        return 0;
    }
    return role;
}

/* Origine : 0x0040D140 ProcessMultiplayerSyncStage2. */
/*
 * Étape 2. Hôte : vide un message reçu, envoie la fin de l'échange (message 8) à tous et passe à
 * l'étape 2. Invité : recopie dans ses réglages ceux de l'hôte (message 6), avec les index des
 * participants échangés ; passe à l'étape 2 au message 8.
 */
/** @brief Étape 2 (voir multiplayer_sync.h). */
void ft_app_process_multiplayer_sync_stage2(FtMenuNetworkSession *session, FtSettings *settings)
{
    uint32_t message_size;
    int32_t player_index;
    int32_t i;
    int32_t entry;
    FtSessionRosterPacket *roster;

    if (session->role == FT_NET_ROLE_HOST) {
        message_size = FT_NET_MESSAGE_READ_SIZE;
        ft_net_receive_direct_play_message(&player_index, &g_net_stage2_message, &message_size, 1);
        g_net_stage2_message.message_type = FT_NET_MESSAGE_ROSTER_DONE;
        for (i = 0; i < g_net_active_direct_play_player_count; ++i) {
            ft_net_send_direct_play_message(i, &g_net_stage2_message,
                FT_NET_TYPE_ONLY_MESSAGE_SIZE);
        }
        /* Recomp : les joueurs sont fixés ; un retardataire est refusé au lieu d'attendre une
         * course déjà partie (ft_net_set_session_open). */
        ft_net_set_session_open(0);
        session->sync_stage = 2;
    }

    if (session->role == FT_NET_ROLE_GUEST) {
        ft_net_refresh_direct_play_player_list();
        player_index = g_net_session_host_player_index;
        message_size = FT_NET_MESSAGE_READ_SIZE;
        if (ft_net_receive_direct_play_message(&player_index, &g_net_stage2_message,
                &message_size, 0) == 1) {
            if (g_net_stage2_message.message_type == FT_NET_MESSAGE_ROSTER) {
                roster = &g_net_stage2_message.roster;
                g_net_session_participant_count = roster->participant_count;
                session->active_player_count = roster->active_player_count;
                for (i = 0; i < g_net_session_participant_count; ++i) {
                    entry = ft_app_swap_zero_and_selected_session_entry_index(i);
                    /* La voiture locale (index 0) garde son pilote, sa voiture et son nom. */
                    if (entry != 0) {
                        settings->participant_controls[entry] = roster->participant_controls[i];
                        settings->participant_cars[entry] = roster->participant_cars[i];
                        sprintf(settings->participant_names[entry], "%s",
                            roster->participant_names[i]);
                    }
                    settings->participant_order[entry] = roster->participant_order[i];
                }

                settings->participant_count = g_net_session_participant_count;
                settings->game_mode = roster->game_mode;
                settings->track_index = roster->track_index;
                settings->difficulty = roster->difficulty;
                settings->has_obstacles = roster->has_obstacles;
            }

            if (g_net_stage2_message.message_type == FT_NET_MESSAGE_ROSTER_DONE) {
                session->sync_stage = 2;
            }
        }
    }
}

/**
 * @brief Lit tous les messages en attente d'un joueur dans un tampon d'étape et marque ce joueur prêt à
 *        chaque message du type attendu.
 * @param message Tampon d'étape qui reçoit les messages.
 * @param player Joueur DirectPlay lu.
 * @param ready_type Type de message qui marque le joueur prêt.
 */
static void collect_ready_messages(FtNetMessage *message, int32_t player, int32_t ready_type)
{
    int32_t player_index;
    uint32_t message_size;

    player_index = player;
    message_size = FT_NET_MESSAGE_READ_SIZE;
    while (ft_net_receive_direct_play_message(&player_index, message, &message_size, 0) == 1) {
        if (message->message_type == ready_type) {
            g_net_session_player_ready_flags[player_index] = 1;
        }
        message->message_type = 0;
        player_index = player;
        message_size = FT_NET_MESSAGE_READ_SIZE;
    }
}

/**
 * @brief Nombre de joueurs DirectPlay marqués prêts.
 * @return Le nombre de joueurs prêts.
 */
static int32_t count_ready_players(void)
{
    int32_t player;
    int32_t ready_count;

    ready_count = 0;
    for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
        if (g_net_session_player_ready_flags[player] == 1) {
            ++ready_count;
        }
    }
    return ready_count;
}

/**
 * @brief Invité : renvoie son message de type ready_type à l'hôte toutes les resend_ticks + 1 images, et
 *        passe à next_stage quand l'hôte répond par go_type.
 * @param session Session réseau, dont l'étape avance.
 * @param message Tampon d'étape.
 * @param ready_type Type du message envoyé à l'hôte.
 * @param resend_ticks Images entre deux envois, moins une.
 * @param go_type Type de la réponse de l'hôte.
 * @param next_stage Étape suivante.
 */
static void wait_for_host(FtMenuNetworkSession *session, FtNetMessage *message, int32_t ready_type,
    int32_t resend_ticks, int32_t go_type, int32_t next_stage)
{
    int32_t player_index;
    uint32_t message_size;

    ++g_net_session_ready_resend_tick_count[0];
    if (g_net_session_ready_resend_tick_count[0] > resend_ticks) {
        g_net_session_ready_resend_tick_count[0] = 0;
        message->message_type = ready_type;
        ft_net_send_direct_play_message(g_net_session_host_player_index, message,
            FT_NET_TYPE_ONLY_MESSAGE_SIZE);
    }

    player_index = g_net_session_host_player_index;
    message_size = FT_NET_MESSAGE_READ_SIZE;
    if (ft_net_receive_direct_play_message(&player_index, message, &message_size, 0) == 1) {
        if (message->message_type == go_type && player_index == g_net_session_host_player_index) {
            session->sync_stage = next_stage;
        }
    }
}

/* Origine : 0x0040D310 ProcessMultiplayerSyncStage3. */
/*
 * Étape 3, attente des chargements. Hôte : quand tous les joueurs ont envoyé le message 9, leur
 * envoie le message 10, passe à l'étape 3 et efface les marques « prêt ». Invité : envoie le
 * message 9 toutes les six images et passe à l'étape 3 au message 10 de l'hôte.
 */
/** @brief Étape 3, attente des chargements (voir multiplayer_sync.h). */
void ft_app_process_multiplayer_sync_stage3(FtMenuNetworkSession *session)
{
    int32_t player;

    if (session->role == FT_NET_ROLE_HOST) {
        g_net_stage3_message.message_type = 0;
        for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
            if (g_net_active_direct_play_player_flags[player] != 0) {
                collect_ready_messages(&g_net_stage3_message, player, FT_NET_MESSAGE_READY);
            }
        }

        if (g_net_active_direct_play_player_count == count_ready_players()) {
            g_net_stage3_message.message_type = FT_NET_MESSAGE_ALL_READY;
            for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
                ft_net_send_direct_play_message(player, &g_net_stage3_message,
                    FT_NET_TYPE_ONLY_MESSAGE_SIZE);
            }
            session->sync_stage = 3;
            for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
                g_net_session_player_ready_flags[player] = 0;
            }
        }
    } else if (session->role == FT_NET_ROLE_GUEST) {
        wait_for_host(session, &g_net_stage3_message, FT_NET_MESSAGE_READY, 5,
            FT_NET_MESSAGE_ALL_READY, 3);
    }
}

/* Origine : 0x0040D500 ProcessMultiplayerSyncStage4. */
/*
 * Étape 4, départ. Hôte : quand tous les joueurs ont envoyé le message 3, leur envoie le message
 * 4 et passe à l'étape 4. Invité : envoie le message 3 toutes les onze images et passe à l'étape 4
 * au message 4 de l'hôte.
 * Bizarrerie d'origine : contrairement à l'étape 3, les marques « prêt » ne sont pas effacées.
 */
/** @brief Étape 4, départ (voir multiplayer_sync.h). */
void ft_app_process_multiplayer_sync_stage4(FtMenuNetworkSession *session)
{
    int32_t player;

    if (session->role == FT_NET_ROLE_HOST) {
        g_net_stage4_message.message_type = 0;
        for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
            if (g_net_active_direct_play_player_flags[player] != 0) {
                collect_ready_messages(&g_net_stage4_message, player, FT_NET_MESSAGE_START_ACK);
            }
        }

        if (g_net_active_direct_play_player_count == count_ready_players()) {
            g_net_stage4_message.message_type = FT_NET_MESSAGE_START;
            for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
                ft_net_send_direct_play_message(player, &g_net_stage4_message,
                    FT_NET_TYPE_ONLY_MESSAGE_SIZE);
            }
            session->sync_stage = 4;
        }
    } else if (session->role == FT_NET_ROLE_GUEST) {
        wait_for_host(session, &g_net_stage4_message, FT_NET_MESSAGE_START_ACK, 10,
            FT_NET_MESSAGE_START, 4);
    }
}

/**
 * @brief Recopie un paquet de type 5 dans la voiture et le corps physique d'une voiture distante.
 * @param car Voiture distante.
 * @param body Son corps physique.
 * @param packet Paquet reçu.
 */
static void apply_car_sync_packet(FtSimCar *car, FtSimCarBody *body,
    const FtNetCarSyncPacket *packet)
{
    car->position_y = packet->position_y;
    car->roll_rad = packet->roll_rad;
    car->pitch_rad = packet->pitch_rad;
    /* Un événement nul laisse l'événement de la voiture en place. */
    if (packet->network_event != 0) {
        car->network_event = packet->network_event;
    }
    if (packet->pending_event_code != 0) {
        g_app_pending_multiplayer_event_code = packet->pending_event_code;
        g_app_pending_multiplayer_participant_index =
            (short)ft_app_swap_zero_and_selected_session_entry_index(
                packet->pending_event_participant);
    }
    body->heading_rad = packet->body_heading_rad;
    body->yaw_rate_rad = packet->body_yaw_rate_rad;
    /* Les deux dernières positions reçues sont gardées dans start_position_*_m[0] et [1]. */
    body->start_position_x_m[1] = body->start_position_x_m[0];
    body->start_position_z_m[1] = body->start_position_z_m[0];
    body->start_position_x_m[0] = packet->body_position_x_m;
    body->start_position_z_m[0] = packet->body_position_z_m;
    body->position_x_m = packet->body_position_x_m;
    body->position_z_m = packet->body_position_z_m;
    body->velocity_x_mps = packet->body_velocity_x_mps;
    body->velocity_z_mps = packet->body_velocity_z_mps;
    body->forward_speed_mps = packet->body_forward_speed_mps;
    body->lateral_speed_mps = packet->body_lateral_speed_mps;
    body->is_drive_limited = packet->body_is_drive_limited;
    body->steering_rad = packet->body_steering_rad;
    body->grip_coefficient = packet->body_grip_coefficient;
    body->is_sliding = packet->body_is_sliding;
    body->drive_force = packet->body_drive_force;
    body->impact_speed = packet->body_impact_speed;
    body->impact_x_m = packet->body_impact_x_m;
    body->impact_z_m = packet->body_impact_z_m;
    car->front_slip_angle_rad = packet->front_slip_angle_rad;
    car->rear_slip_angle_rad = packet->rear_slip_angle_rad;
    car->race_time_s = packet->race_time_s;
    car->finish_position = packet->finish_position;
    car->has_finished = packet->has_finished;
    car->is_full_throttle = packet->is_full_throttle;
    car->body_roll_tilt_deg = packet->body_roll_tilt_deg;
    car->body_pitch_tilt_deg = packet->body_pitch_tilt_deg;
    car->is_flattening_locked = packet->is_flattening_locked;
}

/**
 * @brief Fin de la recopie d'un paquet : un changement de turbo_mode vers une valeur non nulle demande un
 *        départ de turbo ; la voiture est marquée commandée par le réseau.
 * @param car Voiture distante.
 * @param packet Paquet reçu.
 */
static void apply_car_sync_turbo(FtSimCar *car, const FtNetCarSyncPacket *packet)
{
    if (packet->turbo_mode != car->turbo_mode) {
        if (packet->turbo_mode != 0) {
            car->turbo_burst_request = 1;
        }
        car->turbo_mode = packet->turbo_mode;
    } else {
        car->turbo_burst_request = 0;
    }
    car->is_network_driven = 1;
}

/* Origine : 0x0040D6E0 UpdateMultiplayerSyncStateMachine. */
/*
 * Lit les paquets de type 5 reçus et les recopie dans les voitures distantes. Hôte : lit tous les
 * joueurs actifs ; l'index du paquet est celui de la voiture. Invité : lit l'hôte seul ; l'index
 * est échangé avec 0 et la voiture locale (0) n'est jamais écrasée.
 * frame_time_low et frame_time_high : les deux mots du temps de course (g_ghost_frame_time).
 */
/**
 * @brief Lit les paquets de type 5 reçus et les recopie dans les voitures distantes
 *        (voir multiplayer_sync.h).
 */
void ft_app_update_multiplayer_sync_state_machine(FtMenuNetworkSession *session, FtSimCar *cars,
    FtSimCarBody *bodies, int32_t frame_time_low, int32_t frame_time_high)
{
    uint32_t message_size;
    int32_t player;
    int32_t player_index;
    int32_t entry_index;
    FtSimCar *car;
    const FtNetCarSyncPacket *packet;

    if (session->role == FT_NET_ROLE_HOST) {
        g_net_sync_message.message_type = 0;
        for (player = 0; player < g_net_active_direct_play_player_count; ++player) {
            if (g_net_active_direct_play_player_flags[player] == 0) {
                continue;
            }
            message_size = FT_NET_MESSAGE_READ_SIZE;
            player_index = player;
            while (ft_net_receive_direct_play_message(&player_index, &g_net_sync_message,
                       &message_size, 0) == 1) {
                g_net_sync_message_cursor = &g_net_sync_message;
                packet = &g_net_sync_message_cursor->car_sync;
                if (g_net_sync_message.message_type == FT_NET_MESSAGE_CAR_SYNC) {
                    entry_index = packet->entry_index;
                    if (entry_index >= 0 && g_net_session_participant_count > entry_index) {
                        car = &cars[entry_index];
                        apply_car_sync_packet(car, &bodies[entry_index], packet);
                        /* weather_values[1..4] : temps des deux derniers paquets ; [3] reçoit
                         * le temps de course local, mot par mot. */
                        car->weather_values[2] = car->weather_values[1];
                        car->weather_values[4] = car->weather_values[3];
                        ((int32_t *)(void *)&car->weather_values[3])[1] = frame_time_high;
                        ((int32_t *)(void *)&car->weather_values[3])[0] = frame_time_low;
                        apply_car_sync_turbo(car, packet);
                    }
                }
                player_index = player;
                message_size = FT_NET_MESSAGE_READ_SIZE;
            }
        }
        return;
    }

    if (session->role == FT_NET_ROLE_GUEST) {
        player_index = g_net_session_host_player_index;
        g_net_sync_message.message_type = 0;
        message_size = FT_NET_MESSAGE_READ_SIZE;
        while (ft_net_receive_direct_play_message(&player_index, &g_net_sync_message,
                   &message_size, 0) == 1) {
            if (g_net_session_host_player_index != player_index) {
                return;
            }
            g_net_sync_message_cursor = &g_net_sync_message;
            packet = &g_net_sync_message_cursor->car_sync;
            if (g_net_sync_message.message_type == FT_NET_MESSAGE_CAR_SYNC) {
                entry_index = ft_app_swap_zero_and_selected_session_entry_index(
                    packet->entry_index);
                if (entry_index > 0 && entry_index < g_net_session_participant_count) {
                    car = &cars[entry_index];
                    /* Bizarrerie d'origine : l'invité ne garde pas l'historique des temps. */
                    apply_car_sync_packet(car, &bodies[entry_index], packet);
                    apply_car_sync_turbo(car, packet);
                }
            }
            player_index = g_net_session_host_player_index;
            message_size = FT_NET_MESSAGE_READ_SIZE;
        }
        /* Recomp : l'hôte disparu sans prévenir (liaison perdue) compte comme un hôte qui quitte la
         * partie (événement 100) : message, puis retour au menu. En 1997, la course continuait
         * avec des voitures figées. */
        if (g_net_is_session_active == 0 && g_app_pending_multiplayer_event_code == 0) {
            g_app_pending_multiplayer_event_code = FT_MULTIPLAYER_EVENT_HOST_QUIT;
        }
    }
}

/**
 * @brief Remplit le paquet de type 5 avec l'état d'une voiture et de son corps physique.
 * @param packet Paquet à remplir.
 * @param entry_index Index de la voiture dans le paquet.
 * @param car Voiture.
 * @param body Son corps physique.
 */
static void fill_car_sync_packet(FtNetCarSyncPacket *packet, short entry_index,
    const FtSimCar *car, const FtSimCarBody *body)
{
    packet->message_type = FT_NET_MESSAGE_CAR_SYNC;
    packet->entry_index = entry_index;
    packet->position_y = car->position_y;
    packet->roll_rad = car->roll_rad;
    packet->pitch_rad = car->pitch_rad;
    packet->network_event = (short)car->network_event;
    if (g_app_pending_multiplayer_event_code != 0) {
        packet->pending_event_code = (short)g_app_pending_multiplayer_event_code;
        packet->pending_event_participant = (short)ft_app_swap_zero_and_selected_session_entry_index(
            g_app_pending_multiplayer_participant_index);
    } else {
        packet->pending_event_code = 0;
    }
    packet->body_heading_rad = body->heading_rad;
    packet->body_yaw_rate_rad = body->yaw_rate_rad;
    packet->body_position_x_m = body->position_x_m;
    packet->body_position_z_m = body->position_z_m;
    packet->body_velocity_x_mps = body->velocity_x_mps;
    packet->body_velocity_z_mps = body->velocity_z_mps;
    packet->body_forward_speed_mps = body->forward_speed_mps;
    packet->body_lateral_speed_mps = body->lateral_speed_mps;
    packet->body_is_drive_limited = (signed char)body->is_drive_limited;
    packet->body_steering_rad = body->steering_rad;
    packet->body_grip_coefficient = body->grip_coefficient;
    packet->body_is_sliding = (signed char)body->is_sliding;
    packet->body_drive_force = body->drive_force;
    packet->body_impact_speed = body->impact_speed;
    packet->body_impact_x_m = body->impact_x_m;
    packet->body_impact_z_m = body->impact_z_m;
    packet->front_slip_angle_rad = car->front_slip_angle_rad;
    packet->rear_slip_angle_rad = car->rear_slip_angle_rad;
    packet->race_time_s = car->race_time_s;
    packet->finish_position = (signed char)car->finish_position;
    packet->has_finished = (signed char)car->has_finished;
    packet->is_full_throttle = car->is_full_throttle;
    packet->body_roll_tilt_deg = car->body_roll_tilt_deg;
    packet->body_pitch_tilt_deg = car->body_pitch_tilt_deg;
    packet->is_flattening_locked = (signed char)car->is_flattening_locked;
    packet->turbo_mode = (signed char)car->turbo_mode;
}

/* Origine : 0x0040DFE0 BroadcastMultiplayerSessionState. */
/*
 * Envoie l'état des voitures (paquet de type 5). Hôte : toutes les voitures de la session à
 * chaque joueur actif. Invité : sa voiture (0), à l'hôte, avec son numéro de joueur. Puis
 * efface l'événement réseau de chaque voiture.
 */
/** @brief Envoie l'état des voitures (paquet de type 5) (voir multiplayer_sync.h). */
void ft_app_broadcast_multiplayer_session_state(
    FtMenuNetworkSession *session, FtSimCar *cars, FtSimCarBody *bodies)
{
    int32_t entry_index;
    int32_t player_index;

    if (session->role == FT_NET_ROLE_HOST) {
        for (player_index = 0; player_index < g_net_active_direct_play_player_count;
             player_index++) {
            if (g_net_active_direct_play_player_flags[player_index] == 0) {
                continue;
            }
            for (entry_index = 0; entry_index < g_net_session_participant_count; ++entry_index) {
                fill_car_sync_packet(&g_net_car_sync_packet, (short)entry_index,
                    &cars[entry_index], &bodies[entry_index]);
                ft_net_send_direct_play_message(player_index, &g_net_car_sync_packet,
                    FT_NET_CAR_SYNC_PACKET_SIZE);
            }
        }
        g_app_pending_multiplayer_event_code = 0;
    } else if (session->role == FT_NET_ROLE_GUEST) {
        fill_car_sync_packet(&g_net_car_sync_packet,
            (short)g_net_session_assigned_player_number[0], &cars[0], &bodies[0]);
        ft_net_send_direct_play_message(g_net_session_host_player_index, &g_net_car_sync_packet,
            FT_NET_CAR_SYNC_PACKET_SIZE);
        g_app_pending_multiplayer_event_code = 0;
    }

    for (entry_index = 0; entry_index < g_net_session_participant_count; entry_index++) {
        cars[entry_index].network_event = 0;
    }
}

/* Origine : 0x0040E5D0 SwapZeroAndSelectedSessionEntryIndex. */
/* Échange l'index 0 (la voiture locale) et le numéro de joueur attribué par l'hôte. */
/**
 * @brief Échange l'index 0 (la voiture locale) et le numéro de joueur attribué par l'hôte
 *        (voir multiplayer_sync.h).
 */
int32_t ft_app_swap_zero_and_selected_session_entry_index(int32_t entry_index)
{
    if (entry_index == 0) {
        entry_index = g_net_session_assigned_player_number[0];
    } else if (g_net_session_assigned_player_number[0] == entry_index) {
        entry_index = 0;
    }
    return entry_index;
}

/* Origine : 0x004BFB50 g_FtObservedAbsoluteData_004BFB50. */
/** Message de l'échange des réglages : numéro de joueur (type 1) et choix d'un invité (type 7). */
FtNetMessage g_net_session_message;

/* Origine : 0x004C0B50 g_FtObservedAbsoluteData_004C0B50. */
/** Message DirectPlay de l'étape 2 de la synchronisation (reçu, puis réponse de type 8). */
FtNetMessage g_net_stage2_message;

/* Origine : 0x004C1B50 g_FtObservedAbsoluteData_004C1B50. */
/** Message DirectPlay de l'étape 3 de la synchronisation (types 9 et 10). */
FtNetMessage g_net_stage3_message;

/* Origine : 0x004C2B50 g_FtObservedAbsoluteData_004C2B50. */
/** Message DirectPlay de l'étape 4 de la synchronisation (types 3 et 4). */
FtNetMessage g_net_stage4_message;

/* Origine : 0x004C3B50 g_FtObservedAbsoluteData_004C3B50. */
/** Message DirectPlay reçu pendant la course (état des voitures, type 5). */
FtNetMessage g_net_sync_message;

/* Origine : 0x005C30E0 g_FtSessionRuntimeStatePartial5C30E0. */
/** Paquet de synchronisation d'une voiture envoyé (type 5). */
FtNetCarSyncPacket g_net_car_sync_packet;
/* Origine : 0x005C31A8 g_FtSessionRuntimeStatePartial5C30E0. */
int32_t g_net_session_participant_count;

/* Origine : 0x005C3230 g_FtObservedAbsoluteData_005C3230. */
/** Message reçu en cours de lecture (pointe sur g_net_sync_message). */
FtNetMessage *g_net_sync_message_cursor;
