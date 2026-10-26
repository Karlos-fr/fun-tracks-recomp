/**
 * @file car_simulation_runtime.c
 * @brief Données de la simulation des voitures partagées par plusieurs fichiers d'origine ; aucune
 * routine.
 *
 * Profil du compilateur d'origine : MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/car_simulation_runtime.h"
#include "game/data/global_data_links.h"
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

/**
 * Maillages de voiture modifiables, un par voiture (11 x 8000 octets) : nombre de sommets, nombre
 * de faces, puis les données ; reçoivent la copie aplatie de la voiture écrasée.
 */
/* Origine : 0x0058C8B0 g_FtCarMeshBufferAnchor. */
uint32_t g_sim_car_mesh_buffers[22000];

/** Images à attendre avant de pouvoir rejouer le son de bosse (15 après chaque son). */
/* Origine : 0x005A20D0 g_FtObservedAbsoluteData_005A20D0. */
int32_t g_sim_bump_sound_cooldown;
