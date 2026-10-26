/**
 * @file script_player_memory.h
 * @brief Table des enregistrements LI02 du lecteur de séquences.
 */
/**
 * @file script_player_memory.h
 * @brief Données globales définies par script_player_memory.c.
 */
#ifndef FT_GAME_APPLICATION_SCRIPT_PLAYER_MEMORY_H
#define FT_GAME_APPLICATION_SCRIPT_PLAYER_MEMORY_H

#include "game/base_types.h"
#include "game/application/script_player_runtime.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Table des enregistrements LI02. */
extern FtLi02Record *g_app_li02_record_table;

#ifdef __cplusplus
}
#endif

#endif
