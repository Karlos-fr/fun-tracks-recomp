/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "game/simulation/car_simulation_runtime.h"
#include "game/world/world.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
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

/* Origine : 0x00525E40 g_FtGhostObjectTransforms. */
FtAnimatedObjectTransform *g_ghost_object_transforms;
/* Origine : 0x00552E60 g_FtGhostWheelMeshTableAnchor. */
FtWorldMesh *g_ghost_wheel_mesh_table_anchor[44];
/* Origine : 0x00563D30 g_FtGhostPlaybackCarIndex. */
int32_t g_ghost_playback_car_index;
/* Ghost body mesh copy: vertex count, polygon count, then the mesh data
 * (shades from word 6). The block keeps the name of its first word. */
/* Origine : 0x0058A470 g_FtGhostBodyMeshVertexCount. */
int32_t g_ghost_body_mesh_vertex_count[2000];
