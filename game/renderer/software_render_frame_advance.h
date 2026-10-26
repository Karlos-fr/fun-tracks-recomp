/**
 * @file software_render_frame_advance.h
 * @brief Données globales définies par software_render_frame_advance.c.
 */
#ifndef FT_GAME_RENDERER_SOFTWARE_RENDER_FRAME_ADVANCE_H
#define FT_GAME_RENDERER_SOFTWARE_RENDER_FRAME_ADVANCE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t *g_gfx_active_level_shadow_data;
extern int32_t g_render_sequence_frame_index;
extern int32_t g_render_sequence_record_index;
extern int32_t *g_render_sequence_record_table;
extern int32_t g_render_sequence_record_table_byte_size;
extern uint8_t *g_software_render_shared_workspace;

#ifdef __cplusplus
}
#endif

#endif
