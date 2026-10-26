#ifndef FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H
#define FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H

#include "game/renderer/display_menu_runtime.h"

extern int32_t g_sound_card_warning_acknowledged;
extern FtAudioSoundRequest g_gfx_non_positional_sound_request;
extern FtAudioSystemConfig g_menu_sound_system_config;
extern double g_gfx_previous_scaled_application_clock;

void ft_gfx_configure_current_display_mode(void);
void ft_gfx_initialize_menu_sound_and_warn_if_unavailable(void);
int32_t ft_gfx_start_non_positional_sound(
    uint32_t block_index,
    uint32_t resource_index,
    uint32_t volume,
    uint32_t playback_rate_hz);
int32_t ft_gfx_present_software_framebuffer(void);
double ft_gfx_update_and_read_clamped_application_time_delta(void);
int32_t ft_gfx_process_sound_queue_if_enabled(void);

#endif /* FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H */
