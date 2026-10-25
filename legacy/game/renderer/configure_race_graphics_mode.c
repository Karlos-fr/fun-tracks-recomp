/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x0047A828-0x0047A847 (25.0, 0.02,
 * 0.5, 10.0); the next file stores its own 0.5 at 0x0047A848. */
#include "renderer/configure_race_graphics_mode.h"
/* Recomp (étape 3) : les quatre réglages du mode (0x004BA6D8-0x004BA6E7) sont écrits par leur nom,
 * et non plus à travers une structure posée sur g_graphics_width. */
extern long g_graphics_mode_selection;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern int32_t g_graphics_color_depth;
extern int32_t g_graphics_height;

/* Origine : 0x0043DFB0 ConfigureRaceGraphicsMode. */
/* Configure the selected graphics mode, palette and frame buffer.
 * Parameters: none. Returns: 0, including after recording a backend error. */
int32_t __cdecl ft_gfx_configure_race_graphics_mode(void)
{
    int32_t i;
    if (g_graphics_mode_selection == 0) {
        int32_t i;
        g_graphics_width = 320;
        g_graphics_height = 200;
        g_graphics_color_depth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_frame_width = 320;
        (*(int32_t *)&g_frame_height) = 200;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_x = 200;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_y = 164;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].combined_scale = 25.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_graphics_mode_selection == 1) {
        g_graphics_width = 640;
        g_graphics_height = 480;
        g_graphics_color_depth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_frame_width = 640;
        (*(int32_t *)&g_frame_height) = 480;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_x = 425;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_y = 425;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].combined_scale = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    if (g_graphics_mode_selection == 2) {
        g_graphics_width = 800;
        g_graphics_height = 600;
        g_graphics_color_depth = 8;
        g_FtGraphicsOptionByOffset4BA6E4 = 1;
        if (!ft_render_graphics_backend_dispatch08()) {
            sprintf(((char *)g_graphics_error_buffer_anchor),"Cannot use this graphics mode.\n");
            g_FtInitializationStatusByOffset54F970 = 1;
            return 0;
        }
        g_frame_width = 800;
        (*(int32_t *)&g_frame_height) = 600;
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_x = 550;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_y = 550;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].combined_scale = 10.0;
        }
        ft_gfx_upload_level_palette_and_sync_render_state();
        if (g_sim_participant0_speed_range_flag == 1 && !g_FtRaceModeByOffset55306C && (*(int32_t *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) == 1 && g_race_speed_range_rule_mode == 1) {
            int32_t value = (*(FtLevelInfo * *)(g_FtObservedAbsoluteData_00563C30 + 0x4))->palette_factor / 2;
            ft_render_graphics_backend_dispatch30(ft_gfx_blend_rgb_palette_toward_color((*(uint8_t * *)&g_level_color_file_buffer) + 8,34,34,49,
                (value * 0.02) * 0.5,0));
        }
    }
    ft_render_configure_software_render_target((uint32_t)(*(uint8_t * *)&g_frame_buffer),g_frame_width,g_frame_width,(*(int32_t *)&g_frame_height),8);
    for (i = 0; (*(int32_t *)&g_frame_width) * (*(int32_t *)&g_frame_height) > i; ++i) {
        (*(uint8_t * *)&g_frame_buffer)[i] = 0;
    }
    ft_gfx_configure_race_viewports_and_rasterizer();
    ft_app_compute_frame_delta();
    return 0;
}

