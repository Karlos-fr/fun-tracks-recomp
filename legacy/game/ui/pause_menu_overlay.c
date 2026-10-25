/* Storage retained at its existing owner; routines are in race_presentation.c. */
#include "application/race_presentation.h"


/* Pause menu texts: per language, CONTINUE, RESTART, QUIT, CD TRACK,
 * RETRY, DEFAULT and RANDOM in 30-byte cells; the code indexes the language
 * row (210 bytes) from each column name. The column names are interior
 * names of this table (resolved at link time). */
/* Defined by game_lifecycle_graphics.c (0x00494D38). */
extern char g_app_localized_pause_menu_texts[6][7][30];


// GLOBAL: FUNWIN 0x00527F6C
long g_FtCdTrackSelectionByOffset527F6C;


// GLOBAL: FUNWIN 0x00552E54
long g_FtSelectedCdTrackNumberByOffset552E54;

// GLOBAL: FUNWIN 0x00552F10
long g_FtRaceModeByOffset552F10;

// GLOBAL: FUNWIN 0x00552F28
long g_FtRaceParticipantCountByOffset552F28;

// GLOBAL: FUNWIN 0x005530A8
long g_FtRaceSetupStateByOffset5530A8;

// GLOBAL: FUNWIN 0x00563C04
long g_FtPauseMenuSelectionByOffset563C04;

// GLOBAL: FUNWIN 0x00563DA8
long g_FtRaceStateFlagByOffset563DA8;

// GLOBAL: FUNWIN 0x00563DB4
long g_FtRaceStateFlagByOffset563DB4;

