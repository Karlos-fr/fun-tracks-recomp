/* Storage retained at its existing owner; routines are in race_presentation.c. */
#include "game/application/race_presentation.h"


/* Origine : 0x0058A444 g_FtConfirmationPromptMode. */
int32_t g_ui_confirmation_prompt_mode;



/* Defined by game_lifecycle_graphics.c (0x00495228). */
extern char g_app_quit_prompt_text_by_language[180];

/* Defined by game_lifecycle_graphics.c (0x004952E0). */
extern char g_app_restart_prompt_text_by_language[180];
