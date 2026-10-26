/**
 * @file renderer_state_snapshot.c
 * @brief État de navigation des pages du menu et sa copie.
 */
#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "game/renderer/renderer_state_snapshot.h"

/* Origine : 0x004C4E58 g_FtRendererMode4C4E58. */
int16_t g_menu_player_mode;
/* Origine : 0x004C4E88 g_FtRendererSelectionBySlot4C4E88. */
int32_t g_menu_selection_by_slot[79];
/* Origine : 0x004C50CC g_FtRendererCurrentEntryIndex4C50CC. */
int32_t g_menu_active_entry_index;
/* Origine : 0x004C5140 g_FtRendererEntryBySlot4C5140. */
FtMenuObjectRecord *g_menu_entry_by_slot[16];
/* Origine : 0x004C5298 g_FtRendererCurrentObject4C5298. */
FtMenuObjectRecord *g_menu_active_page;
/* Origine : 0x004C529C g_FtRendererCurrentSlot4C529C. */
int32_t g_menu_active_slot;
/* Origine : 0x004C52A0 g_FtRendererSavedEntryBySlot4C52A0. */
FtMenuObjectRecord *g_menu_snapshot_entry_by_slot[16];
/* Origine : 0x004C52E0 g_FtRendererSavedSelectionBySlot4C52E0. */
int32_t g_menu_snapshot_selection_by_slot[16];
/* Origine : 0x004C5320 g_FtRendererSavedCurrentObject4C5320. */
FtMenuObjectRecord *g_menu_snapshot_page;
/* Origine : 0x004C5324 g_FtRendererSavedResourceValue4C5324. */
FtMenuObjectRecord *g_menu_snapshot_previous_page;
/* Origine : 0x004C5328 g_FtRendererSavedCurrentSlot4C5328. */
int32_t g_menu_snapshot_slot;
/* Origine : 0x004C532C g_FtRendererSavedCurrentEntryIndex4C532C. */
int32_t g_menu_snapshot_entry_index;
/* Origine : 0x004C5330 g_FtRendererSavedSelectionIndex4C5330. */
int32_t g_menu_snapshot_selection_index;
/* Origine : 0x004C5334 g_FtRendererSavedMode4C5334. */
int16_t g_menu_snapshot_player_mode;
