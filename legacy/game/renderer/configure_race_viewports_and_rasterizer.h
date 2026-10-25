#ifndef FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
#define FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
/* Shared renderer declarations live in race_render_runtime.h. */
#include "renderer/race_render_runtime.h"

extern double g_race_view_scale_pairs[8];
extern uint8_t g_FtObservedAbsoluteData_00498458[8];

void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void);
int32_t ft_gfx_initialize_software_rasterizer_for_frame(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);
long ft_gfx_present_frame(void);
void ft_gfx_submit_empty_software_render_command_stream(void);

#endif
