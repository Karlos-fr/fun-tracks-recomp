/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "application/directplay.h"

/* Defined by directplay.c (0x004BAAF0). */
extern long g_FtDirectPlayStateByOffset4BAAF0;

/* Defined by directplay.c (0x004BAAF4). */
extern long g_FtDirectPlayStateByOffset4BAAF4;

/* Origine : 0x004C5398 g_FtApplicationInstanceHandle. */
FtAddress32 g_application_instance_handle;

/* Origine : 0x0050F7A8 g_FtActiveDirectPlayPlayerCount. */
long g_net_active_direct_play_player_count;

/* Origine : 0x0050F7B0 g_FtActiveDirectPlayPlayerIds. */
unsigned long g_net_active_direct_play_player_ids[23];

/* Origine : 0x0050F878 g_FtActiveDirectPlayPlayerFlags. */
long g_net_active_direct_play_player_flags[23];

/* Origine : 0x005102F0 g_FtActiveDirectPlayPlayerRecords. */
unsigned char g_net_active_direct_play_player_records[23 * 100];
