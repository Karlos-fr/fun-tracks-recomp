#include "base_types.h"

// GLOBAL: FUNWIN 0x0054F97C
int32_t g_FtPendingMultiplayerEventCode;
// GLOBAL: FUNWIN 0x0054F9A8
int32_t g_FtPendingMultiplayerParticipantIndex;
// GLOBAL: FUNWIN 0x005532AC
int32_t g_FtHostQuitNotificationAge;
// GLOBAL: FUNWIN 0x00563CE4
int32_t g_FtHostRestartNotificationAge;
// GLOBAL: FUNWIN 0x0058C4C0
int32_t g_FtParticipantQuitHandled[8];


/* Defined by game_lifecycle_graphics.c (0x00495BC8). */
extern char g_FtParticipantQuitTextsByLanguage[900];
