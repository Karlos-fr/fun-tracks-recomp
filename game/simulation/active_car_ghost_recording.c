/**
 * @file active_car_ghost_recording.c
 * @brief Enregistrement du fantôme : images, temps et remplissage ; la routine est dans
 * record_active_car_ghost_frame.c.
 */
#include "game/application/race_session.h"
#include "game/simulation/active_car_ghost_recording.h"

/* Origine : 0x005285D8 g_FtGhostFrameTime. */
double g_ghost_frame_time;
/* Origine : 0x005287F8 g_FtRaceParticipantCountByOffset5287F8. */
/** Nombre de segments de la piste chargée (tableau FtSimTrackSegment), compté au chargement. */
int32_t g_sim_track_segment_count;
/* Origine : 0x005530B8 g_FtGhostRecordingBufferFull. */
int32_t g_ghost_recording_buffer_full;
/* Origine : 0x00563D7C g_FtGhostFrameBuffer. */
uint8_t *g_ghost_frame_buffer;
