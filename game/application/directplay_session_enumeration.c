/**
 * @file directplay_session_enumeration.c
 * @brief Identifiant DirectPlay du jeu, pour chercher les parties en réseau.
 */
#include "platform/engine/directplay.h"
#include "game/application/directplay_session_enumeration.h"

/* Origine : 0x004C53A0 g_FtDirectPlayApplicationGuidPointer. */
const FtNetApplicationId *g_direct_play_application_guid_pointer;
