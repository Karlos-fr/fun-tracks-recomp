/**
 * @file multiplayer_notifications.h
 * @brief Événements réseau en attente (hôte parti, course relancée, joueur parti).
 */
/**
 * @file multiplayer_notifications.h
 * @brief Données globales définies par multiplayer_notifications.c.
 */
#ifndef FT_GAME_APPLICATION_MULTIPLAYER_NOTIFICATIONS_H
#define FT_GAME_APPLICATION_MULTIPLAYER_NOTIFICATIONS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Âge du message « l'hôte est parti » (0 : pas de message). */
extern int32_t g_app_host_quit_notification_age;
/** Âge du message « l'hôte relance la course » (0 : pas de message). */
extern int32_t g_app_host_restart_notification_age;
/** Événement réseau en attente (100 hôte parti, 101 course relancée,
 *  102 joueur parti ; 0 aucun). */
extern int32_t g_app_pending_multiplayer_event_code;
/** Participant concerné par l'événement en attente. */
extern int32_t g_app_pending_multiplayer_participant_index;
/** 1 pour chaque participant dont le départ a déjà été traité. */
extern int32_t g_participant_quit_handled[8];

#ifdef __cplusplus
}
#endif

#endif
