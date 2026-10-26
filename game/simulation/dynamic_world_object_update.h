/**
 * @file dynamic_world_object_update.h
 * @brief Données globales définies par dynamic_world_object_update.c.
 */
#ifndef FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_UPDATE_H
#define FT_GAME_SIMULATION_DYNAMIC_WORLD_OBJECT_UPDATE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern float g_dynamic_world_frame_accumulator;
extern int32_t g_sim_collision_object_count;
extern int32_t g_sim_remaining_participant_count;
extern int32_t g_sim_world_object_kind_count;
extern int32_t g_sim_world_object_sound_count;

#ifdef __cplusplus
}
#endif

#endif
