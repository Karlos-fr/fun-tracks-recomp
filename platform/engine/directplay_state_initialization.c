/**
 * @file directplay_state_initialization.c
 * @brief Joueurs actifs de la session réseau et instance de l'application.
 */
#include "platform/engine/directplay.h"
#include "platform/engine/directplay_state_initialization.h"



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
