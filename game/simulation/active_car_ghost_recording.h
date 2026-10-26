/**
 * @file active_car_ghost_recording.h
 * @brief Données globales définies par active_car_ghost_recording.c.
 */
#ifndef FT_GAME_SIMULATION_ACTIVE_CAR_GHOST_RECORDING_H
#define FT_GAME_SIMULATION_ACTIVE_CAR_GHOST_RECORDING_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Images du fantôme enregistrées pendant la course. */
extern uint8_t *g_ghost_frame_buffer;
/** Temps écoulé depuis la dernière image du fantôme. */
extern double g_ghost_frame_time;
/** 1 quand la réserve du fantôme est pleine (l'enregistrement s'arrête). */
extern int32_t g_ghost_recording_buffer_full;
/** Nombre de segments de la piste chargée (tableau FtSimTrackSegment), compté au chargement. */
extern int32_t g_sim_track_segment_count;

#ifdef __cplusplus
}
#endif

#endif
