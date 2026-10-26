/**
 * @file renderer_state_snapshot.h
 * @brief Données globales définies par renderer_state_snapshot.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_STATE_SNAPSHOT_H
#define FT_GAME_RENDERER_RENDERER_STATE_SNAPSHOT_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_menu_active_entry_index;
extern FtMenuObjectRecord *g_menu_active_page;
extern int32_t g_menu_active_slot;
extern FtMenuObjectRecord *g_menu_entry_by_slot[16];
extern int16_t g_menu_player_mode;
extern int32_t g_menu_selection_by_slot[79];
extern FtMenuObjectRecord *g_menu_snapshot_entry_by_slot[16];
extern int32_t g_menu_snapshot_entry_index;
extern FtMenuObjectRecord *g_menu_snapshot_page;
extern int16_t g_menu_snapshot_player_mode;
extern FtMenuObjectRecord *g_menu_snapshot_previous_page;
extern int32_t g_menu_snapshot_selection_by_slot[16];
extern int32_t g_menu_snapshot_selection_index;
extern int32_t g_menu_snapshot_slot;

#ifdef __cplusplus
}
#endif

#endif
