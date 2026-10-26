/* Original source file proven by its compiler constant pool (MSVC 4.2 keeps one
 * copy of a constant per object): pool 0x0047A848-0x0047A85F (0.5,
 * 204.796875, 327.675); 0.5 is also at 0x0047A838 in the previous file.
 * The rasterizer, presentation and empty-stream helpers that follow have no
 * constant: they stay with it (physically contiguous, 0x0043E7C0-0x0043E82C). */
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "game/data/global_data_links.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/empty_render_submission.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Defined by game_lifecycle_graphics.c (0x004949D0). */

/* Defined by game_lifecycle_graphics.c (0x00498458). */


/* Origine : 0x0043E3C0 ConfigureRaceViewportsAndRasterizer. */
/* Configure participant view rectangles and the software rasterizer.
 * Parameters: none. Returns: nothing. */
void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void)
{
    int32_t i;
    int32_t scale_index;
    if (g_race_is_two_players && g_race_is_single_view != 1) {
        g_race_split_view_width = (int32_t)((*(int32_t *)&g_frame_width) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + (scale_index = g_race_render_configuration_group * 16)) * 0.5);
    } else {
        g_race_split_view_width = (int32_t)((*(int32_t *)&g_frame_width) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + (scale_index = g_race_render_configuration_group * 16)));
    }
    g_race_view_height = (int32_t)((*(int32_t *)&g_frame_height) * *(double *)((uint8_t *)((double (*)[2])g_race_view_scale_pairs) + scale_index + 8));
    g_race_view_width_scale = (int32_t)((*(int32_t *)&g_frame_width) * 204.796875);
    g_race_view_height_scale = (int32_t)((*(int32_t *)&g_frame_height) * 327.675);

    if (g_race_is_two_players && g_race_is_single_view != 1) {
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtViewRecord * *)&g_race_participant_base)[i].left = ((*(int32_t *)&g_frame_width) / 4) * 3 - g_race_split_view_width / 2 + 1;
            (*(FtViewRecord * *)&g_race_participant_base)[i].top = (*(int32_t *)&g_frame_height) / 2 - g_race_view_height / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].right = ((*(int32_t *)&g_frame_width) / 4) * 3 + g_race_split_view_width / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].bottom = g_race_view_height / 2 + (*(int32_t *)&g_frame_height) / 2;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_x = (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[0].projection_scale_x;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].projection_scale_y = (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[0].projection_scale_y;
            (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[i].combined_scale = (*(FtRenderAuxRecord * *)&g_sim_car_camera_base)[0].combined_scale;
        }
        (*(FtViewRecord * *)&g_race_participant_base)[1].left = (*(int32_t *)&g_frame_width) / 4 - g_race_split_view_width / 2;
        (*(FtViewRecord * *)&g_race_participant_base)[1].top = (*(int32_t *)&g_frame_height) / 2 - g_race_view_height / 2;
        (*(FtViewRecord * *)&g_race_participant_base)[1].right = g_race_split_view_width / 2 + (*(int32_t *)&g_frame_width) / 4 - 1;
        (*(FtViewRecord * *)&g_race_participant_base)[1].bottom = g_race_view_height / 2 + (*(int32_t *)&g_frame_height) / 2;
    } else {
        for (i = 0; g_sim_active_car_count > i; ++i) {
            (*(FtViewRecord * *)&g_race_participant_base)[i].left = (*(int32_t *)&g_frame_width) / 2 - g_race_split_view_width / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].top = (*(int32_t *)&g_frame_height) / 2 - g_race_view_height / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].right = g_race_split_view_width / 2 + (*(int32_t *)&g_frame_width) / 2;
            (*(FtViewRecord * *)&g_race_participant_base)[i].bottom = g_race_view_height / 2 + (*(int32_t *)&g_frame_height) / 2;
        }
    }
    if (g_race_is_two_players && g_race_is_single_view != 1) {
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
    g_software_render_parameters.command_list = g_world_record_pool_base;
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    {
        uint8_t *buffer = g_frame_buffer;
        g_software_render_parameters.workspace_a = buffer;
        g_software_render_parameters.workspace_b = buffer;
    }
    ft_gfx_submit_empty_software_render_command_stream();
    if (ft_gfx_initialize_software_rasterizer_for_frame((*(int32_t *)&g_frame_width), (*(int32_t *)&g_frame_height), 0) < 0) {
        ft_diag_debug_log("Error while initializing lisaGM\n");
        exit(1);
    }
    g_race_unread_viewport_extents[0] = g_race_view_width_scale * 500;
    g_race_unread_viewport_extents[1] = g_race_view_height_scale * 500;
}

/*
 * ABI bridge contract:
 *   EAX = width, EBX = height, ESI = context. The caller cleans the stack;
 *   EBX and ESI are preserved. The wrapper ignores the kernel result and
 *   returns 1.
 */
/* Origine : 0x0043E7C0 InitializeSoftwareRasterizerForFrame. */
int32_t ft_gfx_initialize_software_rasterizer_for_frame(
    uint32_t width,
    uint32_t height,
    uint8_t *context)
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
        call ft_raster_initialize_kernels
        mov edi, edi
    }
#else
    ft_raster_initialize_kernels(width, height, context);
#endif
    return 1;
}

/* Frame presentation through the active graphics backend. */
/* Origine : 0x0043E7E0 PresentFrame. */
/* Parameters: none. Returns: the backend presentation result. */
int32_t ft_gfx_present_frame(void)
{
    return ft_gfx_present_frame_impl();
}

/* Origine : 0x0043E7F0 SubmitEmptySoftwareRenderCommandStream. */
/* Submit an empty stream through the current renderer state.
 * Parameters: none. Returns: nothing. */
void ft_gfx_submit_empty_software_render_command_stream(void)
{
    /* Une seule commande, vide (trois mots nuls). */
    g_world_record_pool_base[0] = g_render_command_write_cursor;
    g_world_record_pool_base[1] = 0;

    ((uint32_t *)g_render_command_write_cursor)[0] = 0;
    ((uint32_t *)g_render_command_write_cursor)[1] = 0;
    ((uint32_t *)g_render_command_write_cursor)[2] = 0;

    ft_app_process_software_render_command_stream(&g_software_render_parameters);
}
