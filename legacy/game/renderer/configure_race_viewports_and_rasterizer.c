/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x0047A848-0x0047A85F (0.5,
 * 204.796875, 327.675); 0.5 is also at 0x0047A838 in the previous file.
 * The rasterizer, presentation and empty-stream helpers that follow have no
 * constant: they stay with it (physically contiguous, 0x0043E7C0-0x0043E82C). */
#include "renderer/configure_race_viewports_and_rasterizer.h"
#include "renderer/software_render_parameters.h"

/* Defined by game_lifecycle_graphics.c (0x004949D0). */
extern double g_race_view_scale_pairs[8];

/* Defined by game_lifecycle_graphics.c (0x00498458). */
extern uint8_t g_FtObservedAbsoluteData_00498458[8];


/* Origine : 0x0043E3C0 ConfigureRaceViewportsAndRasterizer. */
/* Configure participant view rectangles and the software rasterizer.
 * Parameters: none. Returns: nothing. */
void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void)
{
    int32_t i;
    int32_t scale_index;
    if (g_FtRaceModeByOffset55306C && (*(int32_t *)(g_track_region_name + 0x18)) != 1) {
        (*(int32_t *)g_FtObservedAbsoluteData_005285C4) = (int32_t)((*(int32_t *)&g_frame_width) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + (scale_index = g_race_render_configuration_group * 16)) * 0.5);
    } else {
        (*(int32_t *)g_FtObservedAbsoluteData_005285C4) = (int32_t)((*(int32_t *)&g_frame_width) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + (scale_index = g_race_render_configuration_group * 16)));
    }
    (*(int32_t *)(g_track_region_name + 0x10)) = (int32_t)((*(int32_t *)&g_frame_height) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + scale_index + 8));
    g_FtWorldRenderWidthScaleByOffset552D80 = (int32_t)((*(int32_t *)&g_frame_width) * 204.796875);
    (*(int32_t *)(g_track_region_name + 0x1c)) = (int32_t)((*(int32_t *)&g_frame_height) * 327.675);

    if (g_FtRaceModeByOffset55306C && (*(int32_t *)(g_track_region_name + 0x18)) != 1) {
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtViewRecord * *)&g_race_participant_base)[i].left = ((*(int32_t *)&g_frame_width) / 4) * 3 - (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2 + 1;
            (*(FtViewRecord * *)&g_race_participant_base)[i].top = (*(int32_t *)&g_frame_height) / 2 - (*(int32_t *)(g_track_region_name + 0x10)) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].right = ((*(int32_t *)&g_frame_width) / 4) * 3 + (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].bottom = (*(int32_t *)(g_track_region_name + 0x10)) / 2 + (*(int32_t *)&g_frame_height) / 2;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_x = (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[0].projection_scale_x;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].projection_scale_y = (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[0].projection_scale_y;
            (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[i].combined_scale = (*(FtRenderAuxRecord * *)&g_car_auxiliary_state_base)[0].combined_scale;
        }
        (*(FtViewRecord * *)&g_race_participant_base)[1].left = (*(int32_t *)&g_frame_width) / 4 - (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2;
        (*(FtViewRecord * *)&g_race_participant_base)[1].top = (*(int32_t *)&g_frame_height) / 2 - (*(int32_t *)(g_track_region_name + 0x10)) / 2;
        (*(FtViewRecord * *)&g_race_participant_base)[1].right = (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2 + (*(int32_t *)&g_frame_width) / 4 - 1;
        (*(FtViewRecord * *)&g_race_participant_base)[1].bottom = (*(int32_t *)(g_track_region_name + 0x10)) / 2 + (*(int32_t *)&g_frame_height) / 2;
    } else {
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtViewRecord * *)&g_race_participant_base)[i].left = (*(int32_t *)&g_frame_width) / 2 - (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].top = (*(int32_t *)&g_frame_height) / 2 - (*(int32_t *)(g_track_region_name + 0x10)) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].right = (*(int32_t *)g_FtObservedAbsoluteData_005285C4) / 2 + (*(int32_t *)&g_frame_width) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].bottom = (*(int32_t *)(g_track_region_name + 0x10)) / 2 + (*(int32_t *)&g_frame_height) / 2;
        }
    }
    if (g_FtRaceModeByOffset55306C && (*(int32_t *)(g_track_region_name + 0x18)) != 1) {
        ft_scene_configure_world_renderer_dimensions((*(int32_t *)&g_frame_width) / 2, (*(int32_t *)&g_frame_height));
    } else {
        ft_scene_configure_world_renderer_dimensions((*(int32_t *)&g_frame_width), (*(int32_t *)&g_frame_height));
    }
    g_software_render_parameters.viewport_left = 0;
    g_software_render_parameters.viewport_top = 0;
    g_software_render_parameters.viewport_right = (*(int32_t *)&g_frame_width) - 1;
    g_software_render_parameters.viewport_bottom = (*(int32_t *)&g_frame_height) - 1;
    if (ft_gfx_initialize_software_rasterizer_for_frame((*(int32_t *)&g_frame_width), (*(int32_t *)&g_frame_height), 0) < 0) {
        ft_diag_debug_log("Error while initializing lisaGM\n");
        exit(1);
    }
    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    {
        uint32_t buffer = g_frame_buffer;
        g_software_render_parameters.workspace_a = buffer;
        g_software_render_parameters.workspace_b = buffer;
    }
    ft_gfx_submit_empty_software_render_command_stream();
    if (ft_gfx_initialize_software_rasterizer_for_frame((*(int32_t *)&g_frame_width), (*(int32_t *)&g_frame_height), 0) < 0) {
        ft_diag_debug_log("Error while initializing lisaGM\n");
        exit(1);
    }
    (*(int32_t *)g_FtObservedAbsoluteData_00498458) = g_FtWorldRenderWidthScaleByOffset552D80 * 500;
    (*(int32_t *)(g_FtObservedAbsoluteData_00498458 + 0x4)) = (*(int32_t *)(g_track_region_name + 0x1c)) * 500;
}

/*
 * ABI bridge contract:
 *   EAX = width, EBX = height, ESI = context. The caller cleans the stack;
 *   EBX and ESI are preserved. The wrapper ignores the kernel result and
 *   returns 1.
 */
// ABI BRIDGE: FUNWIN 0x0043e7c0
/* Origine : 0x0043E7C0 InitializeSoftwareRasterizerForFrame. */
int32_t ft_gfx_initialize_software_rasterizer_for_frame(
    uint32_t width,
    uint32_t height,
    FtAddress32 context)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, width
        mov ebx, height
        mov esi, context
        call InitializeSoftwareRasterizerRegisterKernel
        mov edi, edi
    }
#else
    InitializeSoftwareRasterizerRegisterKernel(width, height, context);
#endif
    return 1;
}

/* Frame presentation through the active graphics backend. */
/* Origine : 0x0043E7E0 PresentFrame. */
/* Parameters: none. Returns: the backend presentation result. */
long ft_gfx_present_frame(void)
{
    return ft_gfx_present_frame_impl();
}

/* Origine : 0x0043E7F0 SubmitEmptySoftwareRenderCommandStream. */
/* Submit an empty stream through the current renderer state.
 * Parameters: none. Returns: nothing. */
void ft_gfx_submit_empty_software_render_command_stream(void)
{
    *(FtAddress32 *)(uintptr_t)g_world_record_pool_base =
        g_render_command_write_cursor;
    *(FtAddress32 *)(uintptr_t)(g_world_record_pool_base + 4) = 0;

    *(FtAddress32 *)(uintptr_t)g_render_command_write_cursor = 0;
    *(FtAddress32 *)(uintptr_t)(g_render_command_write_cursor + 4) = 0;
    *(FtAddress32 *)(uintptr_t)(g_render_command_write_cursor + 8) = 0;

    ft_app_process_software_render_command_stream(&g_software_render_parameters.world_record_pool_base);
}
