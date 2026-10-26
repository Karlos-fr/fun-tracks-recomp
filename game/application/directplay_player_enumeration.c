/**
 * @file directplay_player_enumeration.c
 * @brief Joueurs trouvés dans une partie en réseau.
 */
#include "platform/engine/directplay.h"
#include "game/application/directplay_player_enumeration.h"

/* Origine : 0x0050F8D8 g_FtEnumeratedDirectPlayPlayerIds. */
uint32_t g_app_enumerated_direct_play_player_ids[23];

/* Origine : 0x0050F988 g_FtEnumeratedDirectPlayPlayerActive. */
int32_t g_app_enumerated_direct_play_player_active[23];

/* Origine : 0x0050F9F0 g_FtEnumeratedDirectPlayPlayerNames. */
unsigned char g_app_enumerated_direct_play_player_names[23 * 100];

/* Origine : 0x00510BEC g_FtEnumeratedDirectPlayPlayerCount. */
int32_t g_app_enumerated_direct_play_player_count;
