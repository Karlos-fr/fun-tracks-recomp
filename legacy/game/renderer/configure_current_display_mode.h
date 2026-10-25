#ifndef FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H
#define FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H

#include "renderer/display_menu_runtime.h"

extern long g_sound_card_warning_acknowledged;
extern FtSoundRequestPartial g_gfx_non_positional_sound_request;
extern FtSoundInitializationConfigPartial g_menu_sound_initialization_field00;
extern double g_gfx_previous_scaled_application_clock;

void ft_gfx_configure_current_display_mode(void);
void ft_gfx_initialize_menu_sound_and_warn_if_unavailable(void);
long ft_gfx_start_non_positional_sound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
long ft_gfx_present_software_framebuffer(void);
double ft_gfx_update_and_read_clamped_application_time_delta(void);
long ProcessSoundQueueIfFlag4BE874Set(void);

#endif /* FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H */
