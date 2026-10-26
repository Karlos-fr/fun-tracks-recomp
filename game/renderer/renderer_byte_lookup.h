/**
 * @file renderer_byte_lookup.h
 * @brief Données globales définies par renderer_byte_lookup.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_BYTE_LOOKUP_H
#define FT_GAME_RENDERER_RENDERER_BYTE_LOOKUP_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t *g_race_color_blend_table;
extern int32_t g_race_memory_arena;
extern uint8_t *g_race_transparent_overlay_table;
extern uint8_t *g_world_color_blend_table;
extern uint8_t *g_world_transparent_overlay_table;

#ifdef __cplusplus
}
#endif

#endif
