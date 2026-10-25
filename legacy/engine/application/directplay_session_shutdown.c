/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "application/directplay.h"

/* Origine : 0x0050F9E4 g_FtNetworkModeByOffset50F9E4. */
long g_net_session_mode;

/* Origine : 0x0050F874 g_FtDirectPlayLocalPlayerId. */
unsigned long g_direct_play_local_player_id;

/* Defined by directplay.c (0x004BAAFC). */
extern FtDirectPlayPartial *g_direct_play_interface;

/* Defined by directplay.c (0x004BAAF8). */
extern long g_net_is_session_active;
