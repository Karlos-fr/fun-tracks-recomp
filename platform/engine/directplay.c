/**
 * @file directplay.c
 * @brief Session du jeu en réseau : listes de joueurs, envoi et réception de messages, et traduction des
 * résultats en codes du jeu (3000 à 3250, notés dans g_diag_last_diagnostic_line).
 *
 * Origine : FUN_WIN.EXE 0x00459E70-0x0045AE7C. DirectPlay est retiré (étape 5) : ses appels
 * passent par platform/ft_net.h, qui décrit ce que faisaient le dialogue de configuration et les
 * routines retirées d'ici (0x0045A4F0 à 0x0045AD70 : dialogue, fournisseurs, sessions, création
 * de l'interface, rejoindre, créer). Le bouchon ne trouve aucune session : le jeu reste en solo.
 */
#include "platform/engine/directplay.h"
#include "game/application/directplay_player_enumeration.h"
#include "game/application/directplay_session_enumeration.h"
#include "platform/engine/application_diagnostics.h"
#include "platform/engine/directplay_session_shutdown.h"
#include "platform/engine/directplay_state_initialization.h"

#include <string.h>

/* Origine : 0x004BAAF0 g_FtDirectPlayStateByOffset4BAAF0. */
int32_t g_net_unused_state_a = 0;
/* Origine : 0x004BAAF4 g_FtDirectPlayStateByOffset4BAAF4. */
int32_t g_net_unused_state_b = 0;
/* Origine : 0x004BAAF8 g_FtDirectPlayStateByOffset4BAAF8. */
int32_t g_net_is_session_active = 0;

/* Origine : 0x0050F80C g_FtObservedAbsoluteData_0050F80C. */
int32_t g_net_is_player_list_full;

/* Origine : 0x0050F860 g_FtObservedAbsoluteData_0050F860. */
FtNetConnectionCaps g_net_session_caps;

/**
 * @brief Recopie des capacités de ft_net dans l'enregistrement du jeu.
 * @param destination Enregistrement du jeu.
 * @param source Capacités lues par ft_net.
 */
static void store_connection_caps(FtNetConnectionCaps *destination, const FtNetCaps *source)
{
    destination->is_host = source->is_host ? 1 : 0;
    destination->max_buffer_size = source->max_buffer_size;
    destination->hundred_baud = source->hundred_baud;
    destination->latency_ms = source->latency_ms;
    destination->timeout_ms = source->timeout_ms;
}

/* Origine : 0x0045AE00 EnumerateDirectPlayPlayerCallback. */
/**
 * @brief Ajoute l'identifiant et le nom d'un joueur à la liste énumérée ; continue toujours, même quand les
 *        23 places sont prises (le joueur est alors ignoré).
 * @param player_id Identifiant du joueur.
 * @param short_name Nom du joueur.
 * @param context Ignoré.
 * @return true, pour continuer l'énumération.
 */
static bool add_enumerated_player(FtNetPlayerId player_id, const char *short_name, void *context)
{
    (void)context;

    if (g_app_enumerated_direct_play_player_count == FT_NET_MAX_PLAYERS) {
        return true;
    }

    g_app_enumerated_direct_play_player_ids[g_app_enumerated_direct_play_player_count] = player_id;
    /* Bizarrerie d'origine : le nom est copié sans borne dans ses 80 octets. */
    strcpy(
        ((FtNetPlayerRecord *)(void *)g_app_enumerated_direct_play_player_names)
            [g_app_enumerated_direct_play_player_count].short_name,
        short_name);
    g_app_enumerated_direct_play_player_active[g_app_enumerated_direct_play_player_count++] = 1;
    return true;
}

/* Origine : 0x00459E70 InitializeDirectPlayStateAndOpenConfigurationDialog. */
/*
 * Vide les listes de joueurs, puis laisse le joueur choisir une session (en 1997, dialogue 102
 * par DialogBoxParamA, dont la procédure fixait g_net_session_mode). Renvoie 1.
 */
/**
 * @brief Vide les listes de joueurs, puis laisse le joueur choisir une session (en 1997, dialogue 102 par
 *        DialogBoxParamA, dont la procédure fixait g_net_session_mode) (voir directplay.h).
 */
int32_t ft_net_initialize_direct_play_state_and_open_configuration_dialog(void)
{
    FtNetPlayerRecord *enumerated_players;
    int32_t player_index;
    FtNetPlayerId local_player_id;

    g_net_session_mode = FT_NET_MODE_NONE;
    g_net_unused_state_a = 0;
    g_net_unused_state_b = 0;
    g_net_active_direct_play_player_count = 0;
    g_app_enumerated_direct_play_player_count = 0;
    g_net_is_session_active = 1;

    memset(g_net_active_direct_play_player_flags, 0, FT_NET_MAX_PLAYERS * sizeof(int32_t));
    memset(g_net_active_direct_play_player_ids, 0, FT_NET_MAX_PLAYERS * sizeof(uint32_t));
    memset(g_app_enumerated_direct_play_player_active, 0, FT_NET_MAX_PLAYERS * sizeof(int32_t));
    memset(g_app_enumerated_direct_play_player_ids, 0, FT_NET_MAX_PLAYERS * sizeof(uint32_t));

    /* La liste énumérée est définie hors de ce module en octets : mêmes enregistrements de 100 octets. */
    enumerated_players = (FtNetPlayerRecord *)(void *)g_app_enumerated_direct_play_player_names;
    player_index = 0;
    do {
        enumerated_players[player_index].short_name[0] = 0;
        g_net_active_direct_play_player_records[player_index].short_name[0] = 0;
        enumerated_players[player_index].caps.is_host = 0;
        g_net_active_direct_play_player_records[player_index].caps.is_host = 0;
        enumerated_players[player_index].caps.max_buffer_size = 0;
        g_net_active_direct_play_player_records[player_index].caps.max_buffer_size = 0;
        enumerated_players[player_index].caps.hundred_baud = 0;
        g_net_active_direct_play_player_records[player_index].caps.hundred_baud = 0;
        enumerated_players[player_index].caps.latency_ms = 0;
        g_net_active_direct_play_player_records[player_index].caps.latency_ms = 0;
        enumerated_players[player_index].caps.timeout_ms = 0;
        g_net_active_direct_play_player_records[player_index].caps.timeout_ms = 0;
        ++player_index;
    } while (player_index < FT_NET_MAX_PLAYERS);

    local_player_id = (FtNetPlayerId)g_direct_play_local_player_id;
    switch (ft_net_choose_session(
        g_direct_play_application_guid_pointer,
        &local_player_id)) {
    case FT_NET_CHOICE_LOCAL:
        g_net_session_mode = FT_NET_MODE_LOCAL;
        break;
    case FT_NET_CHOICE_HOST:
        g_net_session_mode = FT_NET_MODE_HOST;
        g_direct_play_local_player_id = local_player_id;
        break;
    case FT_NET_CHOICE_JOIN:
        g_net_session_mode = FT_NET_MODE_JOINED;
        g_direct_play_local_player_id = local_player_id;
        break;
    case FT_NET_CHOICE_NONE:
    default:
        break;
    }
    return 1;
}

/* Origine : 0x00459F40 ShutdownDirectPlaySession. */
/* Quitte une session créée ou rejointe, puis remet le mode à zéro. Renvoie 1. */
/** @brief Quitte une session créée ou rejointe, puis remet le mode à zéro (voir directplay.h). */
int32_t ft_net_shutdown_direct_play_session(void)
{
    if (g_net_session_mode == FT_NET_MODE_HOST || g_net_session_mode == FT_NET_MODE_JOINED) {
        ft_net_close_session((FtNetPlayerId)g_direct_play_local_player_id);
    }

    g_net_session_mode = FT_NET_MODE_NONE;
    g_net_is_session_active = 0;
    return 1;
}


/* Origine : 0x00459FB0 RefreshDirectPlayPlayerList. */
/*
 * Énumère de nouveau les joueurs, retire de la liste active ceux qui ont disparu, ajoute les
 * nouveaux, puis relit les capacités de la session et de chaque joueur actif.
 * Renvoie 1, ou 3000 (énumération), 3010 (capacités de la session), 3020 (capacités d'un joueur),
 * 3250 (liste active pleine).
 */
/**
 * @brief Énumère de nouveau les joueurs, retire de la liste active ceux qui ont disparu, ajoute les
 *        nouveaux, puis relit les capacités de la session et de chaque joueur actif (voir directplay.h).
 */
int32_t ft_net_refresh_direct_play_player_list(void)
{
    FtNetPlayerRecord *enumerated_player;
    FtNetPlayerRecord *enumerated_players;
    FtNetCaps caps;
    int32_t active_index;
    uint32_t player_id;
    int32_t enumerated_index;
    int32_t active_count;

    enumerated_players = (FtNetPlayerRecord *)(void *)g_app_enumerated_direct_play_player_names;
    enumerated_player = enumerated_players;
    g_app_enumerated_direct_play_player_count = 0;
    for (enumerated_index = 0; enumerated_index < FT_NET_MAX_PLAYERS; ++enumerated_index) {
        g_app_enumerated_direct_play_player_active[enumerated_index] = 0;
    }
    for (enumerated_index = 0; enumerated_index < FT_NET_MAX_PLAYERS; ++enumerated_index) {
        g_app_enumerated_direct_play_player_ids[enumerated_index] = 0;
    }

    do {
        enumerated_player->short_name[0] = 0;
        enumerated_player->caps.is_host = 0;
        enumerated_player->caps.max_buffer_size = 0;
        enumerated_player->caps.hundred_baud = 0;
        enumerated_player->caps.latency_ms = 0;
        enumerated_player->caps.timeout_ms = 0;
        ++enumerated_player;
    } while (enumerated_player < enumerated_players + FT_NET_MAX_PLAYERS);

    (g_net_is_player_list_full) = 0;
    if (ft_net_enumerate_players(add_enumerated_player, NULL) != FT_NET_OK) {
        return 3000;
    }

    if (ft_net_get_session_caps(&caps) != FT_NET_OK) {
        return 3010;
    }
    store_connection_caps(&g_net_session_caps, &caps);

    /* Retire de la liste active les joueurs qui ne sont plus énumérés. */
    for (active_index = 0; active_index < g_net_active_direct_play_player_count; ++active_index) {
        if (g_net_active_direct_play_player_flags[active_index] == 1) {
            player_id = g_net_active_direct_play_player_ids[active_index];
            for (enumerated_index = 0; enumerated_index < g_app_enumerated_direct_play_player_count;
                 ++enumerated_index) {
                if (g_app_enumerated_direct_play_player_ids[enumerated_index] == player_id) {
                    break;
                }
            }
            if (enumerated_index == g_app_enumerated_direct_play_player_count) {
                g_net_active_direct_play_player_flags[active_index] = 0;
            }
        }
    }

    if (g_net_active_direct_play_player_count == FT_NET_MAX_PLAYERS) {
        (g_net_is_player_list_full) = 1;
        return 3250;
    }

    /* Ajoute à la liste active les joueurs nouvellement énumérés. */
    for (enumerated_index = 0; enumerated_index < g_app_enumerated_direct_play_player_count;
         ++enumerated_index) {
        if (g_app_enumerated_direct_play_player_active[enumerated_index] == 1) {
            active_count = g_net_active_direct_play_player_count;
            player_id = g_app_enumerated_direct_play_player_ids[enumerated_index];
            for (active_index = 0; active_index < active_count; ++active_index) {
                if (g_net_active_direct_play_player_ids[active_index] == player_id) {
                    break;
                }
            }
            if (active_index == active_count) {
                g_net_active_direct_play_player_ids[active_count] = player_id;
                g_net_active_direct_play_player_flags[active_count] = 1;
                g_net_active_direct_play_player_records[active_count] = enumerated_players[enumerated_index];
                ++g_net_active_direct_play_player_count;
            }
        }
    }

    for (active_index = 0; active_index < g_net_active_direct_play_player_count; ++active_index) {
        if (ft_net_get_player_caps((FtNetPlayerId)g_net_active_direct_play_player_ids[active_index],
                                   &caps) != FT_NET_OK) {
            return 3020;
        }
        store_connection_caps(&g_net_active_direct_play_player_records[active_index].caps, &caps);
    }

    return 1;
}


/* Origine : 0x0045A270 SendDirectPlayMessage. */
/*
 * Envoie un message au joueur actif d'indice destination_player_index, ou à tous avec
 * FT_NET_BROADCAST_PLAYER_INDEX. Renvoie 1, 3030 (joueur inactif) ou le code du résultat.
 */
/** @brief Envoie un message à un joueur actif, ou à tous (voir directplay.h). */
int32_t ft_net_send_direct_play_message(
    int32_t destination_player_index,
    const void *message_buffer,
    uint32_t message_size)
{
    uint32_t destination_player_id;

    if (destination_player_index == FT_NET_BROADCAST_PLAYER_INDEX) {
        destination_player_id = FT_NET_ALL_PLAYERS;
    } else {
        if (destination_player_index < 0 ||
            destination_player_index >= FT_NET_MAX_PLAYERS ||
            g_net_active_direct_play_player_flags[destination_player_index] != 1) {
            return 3030;
        }
        destination_player_id =
            g_net_active_direct_play_player_ids[destination_player_index];
    }

    switch (ft_net_send((FtNetPlayerId)g_direct_play_local_player_id, (FtNetPlayerId)destination_player_id,
                        message_buffer, message_size)) {
    case FT_NET_OK:
        return 1;
    case FT_NET_ERROR_BUSY:
        return 3040;
    case FT_NET_ERROR_SEND_TOO_BIG:
        return 3050;
    case FT_NET_ERROR_INVALID_OBJECT:
        return 3051;
    case FT_NET_ERROR_INVALID_PARAMS:
        return 3052;
    case FT_NET_ERROR_INVALID_PLAYER:
        return 3053;
    default:
        return 3060;
    }
}


/* Origine : 0x0045A320 ReceiveDirectPlayMessage. */
/*
 * Reçoit un message ; les messages système sont classés, puis la réception reprend tant que le
 * classement rend 1. receive_mode 1 : tout message ; sinon, messages adressés au joueur local,
 * *player_index désignant un joueur actif. Renvoie le classement, ou 3031 (joueur inactif).
 */
/** @brief Reçoit un message (voir directplay.h). */
int32_t ft_net_receive_direct_play_message(
    int32_t *player_index,
    void *message_buffer,
    uint32_t *message_size,
    int32_t receive_mode)
{
    FtNetPlayerId source_player_id;
    FtNetPlayerId local_player_id;
    size_t received_size;
    FtNetResult receive_result;
    int32_t classification;
    int32_t selected_player_index;

    if (receive_mode == 1) {
        /* DirectPlay ignorait l'émetteur en entrée : 0 ici plutôt qu'une valeur indéterminée. */
        source_player_id = 0;
    } else {
        selected_player_index = *player_index;
        if (selected_player_index < 0 ||
            selected_player_index >= FT_NET_MAX_PLAYERS ||
            g_net_active_direct_play_player_flags[selected_player_index] != 1) {
            return 3031;
        }
        source_player_id = (FtNetPlayerId)g_net_active_direct_play_player_ids[selected_player_index];
    }

    for (;;) {
        local_player_id = (FtNetPlayerId)g_direct_play_local_player_id;
        received_size = *message_size;
        receive_result = ft_net_receive(&source_player_id, &local_player_id, receive_mode == 1,
                                        message_buffer, &received_size);
        g_direct_play_local_player_id = local_player_id;
        *message_size = (uint32_t)received_size;
        if (source_player_id == 0) {
            classification = ft_net_classify_direct_play_receive_result(
                (const uint32_t *)message_buffer,
                *message_size,
                receive_result);
            g_diag_last_diagnostic_line = classification;
            if (classification == 1) {
                continue;
            }
            return classification;
        }

        classification = ft_net_classify_direct_play_receive_player_result(
            player_index,
            message_buffer,
            *message_size,
            receive_result,
            source_player_id);
        g_diag_last_diagnostic_line = classification;
        return classification;
    }
}


/* Origine : 0x0045A3E0 ClassifyDirectPlayReceiveResult. */
/*
 * Classe une réception de message système (émetteur 0). Renvoie 1 pour reprendre la réception,
 * 3140, 3150 ou 3160 pour un échec, 3210 (session perdue) ou 3200 (ce poste devient l'hôte).
 * Bizarrerie d'origine : unused_message_size reçoit l'adresse de la taille, jamais lue.
 */
/** @brief Classe une réception de message système (émetteur 0) (voir directplay.h). */
int32_t ft_net_classify_direct_play_receive_result(
    const uint32_t *message_type,
    uint32_t unused_message_size,
    FtNetResult receive_result)
{
    (void)unused_message_size;

    if (receive_result == FT_NET_ERROR_BUFFER_TOO_SMALL) {
        return 3140;
    }
    if (receive_result == FT_NET_ERROR_INVALID_PARAMS) {
        return 3150;
    }
    if (receive_result != FT_NET_OK) {
        return 3160;
    }
    switch (*message_type) {
    case FT_NET_DPSYS_SESSIONLOST:
        g_net_is_session_active = 0;
        return 3210;
    case FT_NET_DPSYS_HOST:
        g_net_is_session_active = 0;
        return 3200;
    default:
        return 1;
    }
}


/* Origine : 0x0045A440 ClassifyDirectPlayReceivePlayerResult. */
/*
 * Classe la réception d'un message de joueur et rend dans *player_index_out l'indice actif de
 * l'émetteur. Renvoie 1, ou 3080 à 3121 pour un échec ou un émetteur inconnu.
 */
/** @brief Classe la réception d'un message de joueur (voir directplay.h). */
int32_t ft_net_classify_direct_play_receive_player_result(
    int32_t *player_index_out,
    const void *message_buffer,
    uint32_t message_size,
    FtNetResult receive_result,
    uint32_t player_id)
{
    int32_t player_index;

    (void)message_buffer;
    (void)message_size;

    if (receive_result == FT_NET_ERROR_BUFFER_TOO_SMALL) {
        return 3080;
    }
    if (receive_result == FT_NET_ERROR_INVALID_PARAMS) {
        return 3090;
    }
    if (receive_result == FT_NET_ERROR_INVALID_PLAYER) {
        return 3100;
    }
    if (receive_result == FT_NET_ERROR_NO_MESSAGES) {
        return 3110;
    }
    if (receive_result != FT_NET_OK) {
        return 3120;
    }

    player_index = 0;
    while (player_index < g_net_active_direct_play_player_count) {
        if (g_net_active_direct_play_player_ids[player_index] == player_id &&
            g_net_active_direct_play_player_flags[player_index] == 1) {
            break;
        }
        ++player_index;
    }

    /* Bizarrerie d'origine : drapeau lu à l'indice qui suit la liste quand l'émetteur est absent. */
    if (g_net_active_direct_play_player_flags[player_index] == 0) {
        return 3100;
    }
    if (player_index < g_net_active_direct_play_player_count) {
        *player_index_out = player_index;
        return 1;
    }
    return 3121;
}
