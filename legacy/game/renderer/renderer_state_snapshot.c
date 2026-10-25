#include "base_types.h"

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;


extern int16_t g_menu_player_mode;
extern int32_t g_menu_selection_by_slot[79];
extern int32_t g_menu_active_entry_index;
extern FtAddress32 g_menu_entry_by_slot[16];
extern FtAddress32 g_menu_active_page;
extern int32_t g_menu_active_slot;
extern FtAddress32 g_menu_snapshot_entry_by_slot[16];
extern int32_t g_menu_snapshot_selection_by_slot[16];
extern FtAddress32 g_menu_snapshot_page;
extern FtAddress32 g_menu_snapshot_resource_value;
extern int32_t g_menu_snapshot_slot;
extern int32_t g_menu_snapshot_entry_index;
extern int32_t g_menu_snapshot_selection_index;
extern int16_t g_menu_snapshot_player_mode;
#define FT_RENDERER_RESOURCE_VALUE (*(FtAddress32 *)g_menu_resource_pairs_end)
#define FT_RENDERER_RESOURCE_SECOND (*(int32_t *)((unsigned char *)g_menu_resource_pairs_end + 0x4))
#define FT_RENDERER_MODE g_menu_player_mode
#define FT_RENDERER_SELECTION_BY_SLOT g_menu_selection_by_slot
#define FT_RENDERER_CURRENT_ENTRY_INDEX g_menu_active_entry_index
#define FT_RENDERER_ENTRY_BY_SLOT g_menu_entry_by_slot
#define FT_RENDERER_CURRENT_OBJECT g_menu_active_page
#define FT_RENDERER_CURRENT_SLOT g_menu_active_slot
#define FT_RENDERER_SAVED_ENTRY_BY_SLOT g_menu_snapshot_entry_by_slot
#define FT_RENDERER_SAVED_SELECTION_BY_SLOT \
    g_menu_snapshot_selection_by_slot
#define FT_RENDERER_SAVED_CURRENT_OBJECT g_menu_snapshot_page
#define FT_RENDERER_SAVED_RESOURCE_VALUE g_menu_snapshot_resource_value
#define FT_RENDERER_SAVED_CURRENT_SLOT g_menu_snapshot_slot
#define FT_RENDERER_SAVED_CURRENT_ENTRY_INDEX \
    g_menu_snapshot_entry_index
#define FT_RENDERER_SAVED_SELECTION_INDEX \
    g_menu_snapshot_selection_index
#define FT_RENDERER_SAVED_MODE g_menu_snapshot_player_mode


/* Origine : 0x004C4E58 g_FtRendererMode4C4E58. */
int16_t g_menu_player_mode;
/* Origine : 0x004C4E88 g_FtRendererSelectionBySlot4C4E88. */
int32_t g_menu_selection_by_slot[79];
/* Origine : 0x004C50CC g_FtRendererCurrentEntryIndex4C50CC. */
int32_t g_menu_active_entry_index;
/* Origine : 0x004C5140 g_FtRendererEntryBySlot4C5140. */
FtAddress32 g_menu_entry_by_slot[16];
/* Origine : 0x004C5298 g_FtRendererCurrentObject4C5298. */
FtAddress32 g_menu_active_page;
/* Origine : 0x004C529C g_FtRendererCurrentSlot4C529C. */
int32_t g_menu_active_slot;
/* Origine : 0x004C52A0 g_FtRendererSavedEntryBySlot4C52A0. */
FtAddress32 g_menu_snapshot_entry_by_slot[16];
/* Origine : 0x004C52E0 g_FtRendererSavedSelectionBySlot4C52E0. */
int32_t g_menu_snapshot_selection_by_slot[16];
/* Origine : 0x004C5320 g_FtRendererSavedCurrentObject4C5320. */
FtAddress32 g_menu_snapshot_page;
/* Origine : 0x004C5324 g_FtRendererSavedResourceValue4C5324. */
FtAddress32 g_menu_snapshot_resource_value;
/* Origine : 0x004C5328 g_FtRendererSavedCurrentSlot4C5328. */
int32_t g_menu_snapshot_slot;
/* Origine : 0x004C532C g_FtRendererSavedCurrentEntryIndex4C532C. */
int32_t g_menu_snapshot_entry_index;
/* Origine : 0x004C5330 g_FtRendererSavedSelectionIndex4C5330. */
int32_t g_menu_snapshot_selection_index;
/* Origine : 0x004C5334 g_FtRendererSavedMode4C5334. */
int16_t g_menu_snapshot_player_mode;
