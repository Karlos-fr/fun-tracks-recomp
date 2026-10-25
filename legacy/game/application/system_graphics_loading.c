/* Existing system graphics storage, retained in its original owner. */
#include "application/game_lifecycle_graphics.h"

/* Origine : 0x0054F998 g_FtSystemGraphicsData. */
FtAddress32 g_app_system_graphics_data;
/* Origine : 0x00552FD0 g_FtSystemFontHandles. */
int32_t g_app_system_font_handles[8];
/* Origine : 0x00553088 g_FtSystemGraphics2Data. */
FtAddress32 g_app_system_graphics2_data;
/* Origine : 0x00563BFC g_FtSystemColorData. */
FtAddress32 g_app_system_color_data;
