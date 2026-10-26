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

/** Images accumulées avant le prochain pas d'animation des objets du monde. */
extern float g_dynamic_world_frame_accumulator;
/** Objets de collision (placements 150 à 199), enregistrements de 152 octets. */
extern int32_t g_sim_collision_object_count;
/** Voitures encore en course (mode élimination) ; à 1, la course se termine. */
extern int32_t g_sim_remaining_participant_count;
/** Objets à comportement (placements 350 à 359 et 304), enregistrements de 12 octets. */
extern int32_t g_sim_world_object_kind_count;
/** Sons d'objets du monde (placements 400 à 499 et feu 357), enregistrements de 8 octets. */
extern int32_t g_sim_world_object_sound_count;

#ifdef __cplusplus
}
#endif

#endif
