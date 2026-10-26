/**
 * @file active_car_sound_response.c
 * @brief Choix de la caméra du bord de piste après l'arrivée (l'auditeur des sons la suit).
 */
#include "game/simulation/car_simulation_runtime.h"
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

/* Defined by game_lifecycle_graphics.c (0x004974B0). */

/* Defined by game_lifecycle_graphics.c (0x00498518). */

/**
 * Caméra suivie après l'arrivée : 0 à 2 caméras fixes du circuit (FtSimTrackCamera, index
 * circuit x 3 + valeur), 3 caméra de la voiture observée. Changée par le joueur.
 */
/* Origine : 0x00563D20 g_FtCarSoundReferenceVariant. */
int32_t g_sim_trackside_camera_index;
