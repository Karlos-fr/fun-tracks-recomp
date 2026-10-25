#ifndef FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
#define FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
/* Shared renderer declarations live in race_render_runtime.h. */
#include "renderer/race_render_runtime.h"

extern double g_FtRaceViewScalePairs[8];
extern uint8_t g_FtObservedAbsoluteData_00498458[8];

void __cdecl ConfigureRaceViewportsAndRasterizer(void);
int32_t InitializeSoftwareRasterizerForFrame(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);
long PresentFrame(void);
void SubmitEmptySoftwareRenderCommandStream(void);

#endif
