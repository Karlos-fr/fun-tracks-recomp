/* Existing track-name storage; routine body belongs to race_loading.c. */
#include "application/race_loading.h"

// GLOBAL: FUNWIN 0x00552F40
char g_FtTrackRegionName[128];
/* Graphics mode chosen with the race keys (0 to 2). */
// GLOBAL: FUNWIN 0x00552FC0
long g_FtGraphicsModeSelection;
// GLOBAL: FUNWIN 0x00552FC4
int32_t g_FtSelectedTrackIndex;
// GLOBAL: FUNWIN 0x005532A0
char g_FtTrackLevelName[12];
// GLOBAL: FUNWIN 0x00553790
char g_FtTrackDirectoryPrefix[64];

