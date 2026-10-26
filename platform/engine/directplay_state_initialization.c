/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "platform/engine/directplay.h"
#include "platform/engine/directplay_state_initialization.h"

/* Defined by directplay.c (0x004BAAF0). */

/* Defined by directplay.c (0x004BAAF4). */

/* Origine : 0x004C5398 g_FtApplicationInstanceHandle. */
void *g_application_instance_handle;

/* Origine : 0x0050F7A8 g_FtActiveDirectPlayPlayerCount. */
int32_t g_net_active_direct_play_player_count;

/* Origine : 0x0050F7B0 g_FtActiveDirectPlayPlayerIds. */
uint32_t g_net_active_direct_play_player_ids[23];

/* Origine : 0x0050F878 g_FtActiveDirectPlayPlayerFlags. */
int32_t g_net_active_direct_play_player_flags[23];

/* Origine : 0x005102F0 g_FtActiveDirectPlayPlayerRecords. */
FtNetPlayerRecord g_net_active_direct_play_player_records[FT_NET_MAX_PLAYERS];
