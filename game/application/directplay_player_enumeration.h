/**
 * @file directplay_player_enumeration.h
 * @brief Joueurs trouvés dans une partie en réseau.
 */
/**
 * @file directplay_player_enumeration.h
 * @brief Données globales définies par directplay_player_enumeration.c.
 */
#ifndef FT_GAME_APPLICATION_DIRECTPLAY_PLAYER_ENUMERATION_H
#define FT_GAME_APPLICATION_DIRECTPLAY_PLAYER_ENUMERATION_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 1 pour chaque joueur trouvé encore présent. */
extern int32_t g_app_enumerated_direct_play_player_active[23];
/** Nombre de joueurs trouvés. */
extern int32_t g_app_enumerated_direct_play_player_count;
/** Identifiants DirectPlay des joueurs trouvés (23 au plus). */
extern uint32_t g_app_enumerated_direct_play_player_ids[23];
/** Noms des joueurs trouvés, 100 octets chacun. */
extern unsigned char g_app_enumerated_direct_play_player_names[23 * 100];

#ifdef __cplusplus
}
#endif

#endif
