/**
 * @file dynamic_world_object_update.c
 * @brief Compteurs des objets du monde, conservés ici après le départ des routines vers
 * dynamic_world_simulation ; la frontière d'objet d'origine n'est pas établie.
 */
#include "game/base_types.h"
#include "game/simulation/dynamic_world_object_update.h"


/* Defined by game_lifecycle_graphics.c (0x00498460). */

/* Origine : 0x00527F24 g_FtRemainingRaceParticipantCountByOffset527F24. */
/** Voitures encore en course (mode élimination) ; à 1, la course se termine. */
int32_t g_sim_remaining_participant_count;

/* Origine : 0x0054F954 g_FtWorldRecordCountByOffset54F954. */
/** Objets de collision (placements 150 à 199), enregistrements de 152 octets. */
int32_t g_sim_collision_object_count;

/* Origine : 0x00563CF0 g_FtWorldRecordCountByOffset563CF0. */
/** Sons d'objets du monde (placements 400 à 499 et feu 357), enregistrements de 8 octets. */
int32_t g_sim_world_object_sound_count;

/* Origine : 0x00563D64 g_FtDynamicWorldFrameAccumulator. */
float g_dynamic_world_frame_accumulator;

/* Origine : 0x00563D78 g_FtWorldRecordCountByOffset563D78. */
/** Objets à comportement (placements 350 à 359 et 304), enregistrements de 12 octets. */
int32_t g_sim_world_object_kind_count;
