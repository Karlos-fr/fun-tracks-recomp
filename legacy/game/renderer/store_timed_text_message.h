#ifndef FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H
#define FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H

#include "renderer/display_menu_runtime.h"

extern double g_FtTimedTextSlotCountdowns[10];
extern char g_FtTimedTextSlotBuffers[2560];

void ft_gfx_store_timed_text_message(const char *text, double countdown);

#endif /* FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H */
