/* Existing track-name storage; routine body belongs to race_loading.c. */
#include "application/race_loading.h"

/* Origine : 0x00552F40 g_FtTrackRegionName. */
char g_track_region_name[128];
/* Graphics mode chosen with the race keys (0 to 2). */
/* Origine : 0x00552FC0 g_FtGraphicsModeSelection. */
long g_graphics_mode_selection;
/* Origine : 0x00552FC4 g_FtSelectedTrackIndex. */
int32_t g_app_selected_track_index;
/* Origine : 0x005532A0 g_FtTrackLevelName. */
char g_track_level_name[12];
/* Origine : 0x00553790 g_FtTrackDirectoryPrefix. */
char g_track_directory_prefix[64];

