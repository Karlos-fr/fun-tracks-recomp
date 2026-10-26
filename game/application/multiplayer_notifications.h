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

extern int32_t g_app_host_quit_notification_age;
extern int32_t g_app_host_restart_notification_age;
extern int32_t g_app_pending_multiplayer_event_code;
extern int32_t g_app_pending_multiplayer_participant_index;
extern int32_t g_participant_quit_handled[8];

#ifdef __cplusplus
}
#endif

#endif
