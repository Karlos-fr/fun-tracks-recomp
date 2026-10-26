/* Storage retained at its existing owner; routines are in race_presentation.c. */
#include "game/application/race_presentation.h"
#include "game/application/race_time_format.h"

/* Origine : 0x004CD888 g_FtRaceTimeTextBuffer. */
char g_race_time_text_buffer[32];

/* Origine : 0x004BFB30 g_FtRaceResultTimeTextBuffer. */
char g_race_result_time_text_buffer[32];
