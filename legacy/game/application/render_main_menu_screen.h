#ifndef FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H
#define FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H

#include "application/main_menu_runtime.h"

void RenderMainMenuScreen(void);
void RenderRaceResults(void);
char *FormatDurationForRaceResults(double elapsed_seconds);
void RenderMenuWorldObjectPreview(
    long object_key,
    long angle_delta,
    double preview_scale,
    long x_offset,
    long y_offset);
int SubmitSoftwareRenderState40C5F0(FtAddress32 *state);
void AdvanceAndSubmitSoftwareRenderFrame(void);
void InitializeInputDefaults(void);

#endif /* FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H */
