/**
 * @file script_player_initialization.h
 * @brief Données globales définies par script_player_initialization.c.
 */
#ifndef FT_GAME_APPLICATION_SCRIPT_PLAYER_INITIALIZATION_H
#define FT_GAME_APPLICATION_SCRIPT_PLAYER_INITIALIZATION_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern void **g_app_li00_quarter_scratch_buffer;
extern uint32_t *g_app_li00_scratch_buffer;
extern int32_t *g_app_li01_scratch_buffer;
extern uint8_t *g_app_li03_secondary_lookup_table[16];
extern int32_t g_script_player_memory_arena_index;

#ifdef __cplusplus
}
#endif

#endif
