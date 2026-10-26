/**
 * @file renderer_state_initialization.h
 * @brief Données globales définies par renderer_state_initialization.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_STATE_INITIALIZATION_H
#define FT_GAME_RENDERER_RENDERER_STATE_INITIALIZATION_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "render/software/resource_memory.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_menu_is_exit_requested;
extern int32_t g_menu_is_first_navigation_frame;
extern FtMenuObjectRecord *g_menu_root_page;
extern int32_t g_menu_text_input_length;
extern FtHashTableState g_render_unread_hash_table;

#ifdef __cplusplus
}
#endif

#endif
