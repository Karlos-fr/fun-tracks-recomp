/* Existing data storage retained after the routine bodies moved to
 * dynamic_world_simulation. Original object layout is not established. */
#include "base_types.h"


/* Defined by game_lifecycle_graphics.c (0x00498460). */
extern int32_t g_track_world_frame_intervals[7];

// GLOBAL: FUNWIN 0x00527F24
int32_t g_FtRemainingRaceParticipantCountByOffset527F24;

// GLOBAL: FUNWIN 0x0054F954
int32_t g_FtWorldRecordCountByOffset54F954;

// GLOBAL: FUNWIN 0x00563CF0
int32_t g_FtWorldRecordCountByOffset563CF0;

/* Origine : 0x00563D64 g_FtDynamicWorldFrameAccumulator. */
float g_dynamic_world_frame_accumulator;

// GLOBAL: FUNWIN 0x00563D78
int32_t g_FtWorldRecordCountByOffset563D78;
