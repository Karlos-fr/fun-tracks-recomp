/**
 * @file directplay_session_shutdown.c
 * @brief Mode de la session réseau et joueur local.
 */
#include "platform/engine/directplay.h"
#include "platform/engine/directplay_session_shutdown.h"

/* Origine : 0x0050F9E4 g_FtNetworkModeByOffset50F9E4. */
int32_t g_net_session_mode;

/* Origine : 0x0050F874 g_FtDirectPlayLocalPlayerId. */
uint32_t g_direct_play_local_player_id;

