/* Ghost storage; routine and partial views are in race_session.c/.h. */
#include "application/race_session.h"

/* Origine : 0x005285D8 g_FtGhostFrameTime. */
double g_ghost_frame_time;
// GLOBAL: FUNWIN 0x005287f8
int32_t g_FtRaceParticipantCountByOffset5287F8;
/* Origine : 0x005530B8 g_FtGhostRecordingBufferFull. */
int32_t g_ghost_recording_buffer_full;
/* Origine : 0x00563D7C g_FtGhostFrameBuffer. */
FtAddress32 g_ghost_frame_buffer;
