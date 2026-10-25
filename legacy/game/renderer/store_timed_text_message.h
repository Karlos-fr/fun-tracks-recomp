#ifndef FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H
#define FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H

#include "renderer/display_menu_runtime.h"

extern double g_app_timed_text_slot_countdowns[10];
extern char g_gfx_timed_text_slot_buffers[2560];

void ft_gfx_store_timed_text_message(const char *text, double countdown);

#endif /* FUNTRACKS_RENDERER_STORE_TIMED_TEXT_MESSAGE_H */
