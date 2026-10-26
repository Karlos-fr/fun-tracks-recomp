/* Ghost storage; routine and partial views are in race_session.c/.h. */
#include "game/application/race_session.h"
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

/* Origine : 0x005285D8 g_FtGhostFrameTime. */
double g_ghost_frame_time;
/* Origine : 0x005287F8 g_FtRaceParticipantCountByOffset5287F8. */
/** Nombre de segments de la piste chargée (tableau FtSimTrackSegment), compté au chargement. */
int32_t g_sim_track_segment_count;
/* Origine : 0x005530B8 g_FtGhostRecordingBufferFull. */
int32_t g_ghost_recording_buffer_full;
/* Origine : 0x00563D7C g_FtGhostFrameBuffer. */
uint8_t *g_ghost_frame_buffer;
