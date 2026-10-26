#include "game/data/absolute_symbols.h"
#include "game/application/script_player_runtime.h"
#include "platform/engine/memory_resource_management.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/script_player_initialization.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu





/* Defined by update_script_player_object_transforms.c (0x00492AE0). */
/* Origine : 0x004C4C5C g_FtLi00QuarterScratchBuffer. */
void **g_app_li00_quarter_scratch_buffer;
/* Origine : 0x004C4C60 g_FtLi01ScratchBuffer. */
int32_t *g_app_li01_scratch_buffer;
/* Origine : 0x004C4C68 g_FtLi03SecondaryLookupTable. */
uint8_t *g_app_li03_secondary_lookup_table[16];
/* Origine : 0x004C4CAC g_FtLi00ScratchBuffer. */
uint32_t *g_app_li00_scratch_buffer;


/* Origine : 0x005C30D0 g_FtScriptPlayerMemoryArenaIndex. */
int32_t g_script_player_memory_arena_index;
