/**
 * @file multiplayer_notifications.c
 * @brief Événements réseau en attente (hôte parti, course relancée, joueur parti).
 */
#include "game/base_types.h"
#include "game/application/multiplayer_notifications.h"

/* Origine : 0x0054F97C g_FtPendingMultiplayerEventCode. */
int32_t g_app_pending_multiplayer_event_code;
/* Origine : 0x0054F9A8 g_FtPendingMultiplayerParticipantIndex. */
int32_t g_app_pending_multiplayer_participant_index;
/* Origine : 0x005532AC g_FtHostQuitNotificationAge. */
int32_t g_app_host_quit_notification_age;
/* Origine : 0x00563CE4 g_FtHostRestartNotificationAge. */
int32_t g_app_host_restart_notification_age;
/* Origine : 0x0058C4C0 g_FtParticipantQuitHandled. */
int32_t g_participant_quit_handled[8];


