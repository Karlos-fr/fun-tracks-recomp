/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "platform/engine/directplay.h"

/* Origine : 0x0050F9E4 g_FtNetworkModeByOffset50F9E4. */
int32_t g_net_session_mode;

/* Origine : 0x0050F874 g_FtDirectPlayLocalPlayerId. */
uint32_t g_direct_play_local_player_id;

/* Defined by directplay.c (0x004BAAF8). */
extern int32_t g_net_is_session_active;
