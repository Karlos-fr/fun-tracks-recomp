/**
 * @file world_object_slot_pool.c
 * @brief Stockage de l'anneau des traces de pneus : objets spatiaux et géométries.
 *
 * Les traces de pneus (écrites par process_active_car_effect_set0.c) occupent un anneau de
 * FT_SIM_SKID_MARK_COUNT emplacements : chacun a un objet spatial de 32 octets
 * (g_sim_skid_mark_spatial_slots, alloué dans l'arène par ft_sim_initialize_skid_mark_pool) et une
 * géométrie de 196 octets (g_sim_skid_mark_geometry). g_sim_skid_mark_next_index désigne
 * l'emplacement réécrit par la prochaine trace.
 */
#include "game/simulation/world_object_pools.h"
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
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Prochain emplacement de l'anneau des traces de pneus (0 à 699, revient à 0).
 * Origine : 0x005532F0 g_FtWorldObjectSlotCountByOffset5532F0. */
int32_t g_sim_skid_mark_next_index;
/* Objets spatiaux des traces de pneus, 700 × 32 octets pris dans l'arène de course.
 * Origine : 0x00563CEC g_FtWorldObjectSlotRecordsByOffset563CEC. */
FtAnimatedObjectTransform *g_sim_skid_mark_spatial_slots;
/* Géométries des traces de pneus, 700 × 196 octets (sommets et faces lus par le rendu du monde).
 * Origine : 0x00568C40 g_FtWorldObjectSharedBoundsByOffset568C40. */
uint8_t g_sim_skid_mark_geometry[FT_SIM_SKID_MARK_GEOMETRY_STORAGE_SIZE];
