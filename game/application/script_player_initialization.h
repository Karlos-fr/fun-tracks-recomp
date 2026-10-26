/**
 * @file script_player_initialization.h
 * @brief Réserves du lecteur de séquences des menus.
 */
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

/** Réserve des adresses des commandes LI00 décodées. */
extern void **g_app_li00_quarter_scratch_buffer;
/** Réserve des commandes LI00 décodées. */
extern uint32_t *g_app_li00_scratch_buffer;
/** Réserve des blocs LI01. */
extern int32_t *g_app_li01_scratch_buffer;
/** Seconde table d'indices des enregistrements LI03 (16 entrées). */
extern uint8_t *g_app_li03_secondary_lookup_table[16];
/** Arène mémoire du lecteur de séquences. */
extern int32_t g_script_player_memory_arena_index;

#ifdef __cplusplus
}
#endif

#endif
