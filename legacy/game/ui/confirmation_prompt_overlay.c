/* Storage retained at its existing owner; routines are in race_presentation.c. */
#include "application/race_presentation.h"


// GLOBAL: FUNWIN 0x0058A444
int32_t g_FtConfirmationPromptMode;



/* Defined by game_lifecycle_graphics.c (0x00495228). */
extern char g_FtQuitPromptTextByLanguage[180];

/* Defined by game_lifecycle_graphics.c (0x004952E0). */
extern char g_FtRestartPromptTextByLanguage[180];
