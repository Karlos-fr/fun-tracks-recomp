/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x0047A828-0x0047A847 (25.0, 0.02,
 * 0.5, 10.0); the next file stores its own 0.5 at 0x0047A848. */
#include "renderer/configure_race_graphics_mode.h"
/* Recomp (étape 3) : les quatre réglages du mode (0x004BA6D8-0x004BA6E7) sont écrits par leur nom,
 * et non plus à travers une structure posée sur g_FtGraphicsWidth. */
extern long g_FtGraphicsModeSelection;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern int32_t g_FtGraphicsColorDepth;
extern int32_t g_FtGraphicsHeight;

/* Origine : 0x0043DFB0 ConfigureRaceGraphicsMode. */
/* Configure the selected graphics mode, palette and frame buffer.
 * Parameters: none. Returns: 0, including after recording a backend error. */
int32_t __cdecl ft_gfx_configure_race_graphics_mode(void)
{
    int32_t i;
    if (g_FtGraphicsModeSelection == 0) {
        int32_t i;
        g_FtGraphicsWidth = 320;
        g_FtGraphicsHeight = 200;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_FtGraphicsErrorBufferAnchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_FtFrameWidth = 320;
        (*(int32_t *)&g_FtFrameHeight) = 200;
        for (i = 0; g_FtActiveCarCount > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field58 = 200;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field5c = 164;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field60 = 25.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_FtParticipant0SpeedRangeFlag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_FtRaceSpeedRangeRuleMode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_FtLevelColorFileBuffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_FtGraphicsModeSelection == 1) {
        g_FtGraphicsWidth = 640;
        g_FtGraphicsHeight = 480;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_FtGraphicsErrorBufferAnchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_FtFrameWidth = 640;
        (*(int32_t *)&g_FtFrameHeight) = 480;
        for (i = 0; g_FtActiveCarCount > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field58 = 425;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field5c = 425;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field60 = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_FtParticipant0SpeedRangeFlag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_FtRaceSpeedRangeRuleMode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_FtLevelColorFileBuffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_FtGraphicsModeSelection == 2) {
        g_FtGraphicsWidth = 800;
        g_FtGraphicsHeight = 600;
        g_FtGraphicsColorDepth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_FtGraphicsErrorBufferAnchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_FtFrameWidth = 800;
        (*(int32_t *)&g_FtFrameHeight) = 600;
        for (i = 0; g_FtActiveCarCount > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field58 = 550;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field5c = 550;
            (*(FtRenderAuxRecord * *)&g_FtCarAuxiliaryStateBase)[i].field60 = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_FtParticipant0SpeedRangeFlag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_FtRaceSpeedRangeRuleMode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_FtLevelColorFileBuffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    ft_render_configure_software_render_target((uint32_t)(*(uint8_t * *)&g_FtFrameBuffer),g_FtFrameWidth,g_FtFrameWidth,(*(int32_t *)&g_FtFrameHeight),8);
    for (i = 0; (*(int32_t *)&g_FtFrameWidth) * (*(int32_t *)&g_FtFrameHeight) > i; ++i) {
        (*(uint8_t * *)&g_FtFrameBuffer)[i] = 0;
    }
    ft_gfx_configure_race_viewports_and_rasterizer();
    ft_app_compute_frame_delta();
    return 0;
}

