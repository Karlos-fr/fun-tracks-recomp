/**
 * @file race_time_format.c
 * @brief Tampons des temps écrits ; les routines sont dans race_presentation.c et
 * format_race_time.c.
 */
#include "game/application/race_presentation.h"
#include "game/application/race_time_format.h"

/* Origine : 0x004CD888 g_FtRaceTimeTextBuffer. */
char g_race_time_text_buffer[32];

/* Origine : 0x004BFB30 g_FtRaceResultTimeTextBuffer. */
char g_race_result_time_text_buffer[32];
