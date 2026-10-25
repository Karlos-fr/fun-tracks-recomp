/*
 * Front-end menu resources and state initialization (0x00403E50-0x004042E2).
 *
 * Original file proven by its constant pool, 0x00479130 (0.0), a value the
 * preceding and the next files keep in their own copies.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include <string.h>

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "renderer/initialize_menu_resources_and_state.h"
#include "renderer/update_frontend_sequence_frame.h"
#include "renderer/configure_current_display_mode.h"

/* Field accessors over the observed data blocks. */
#define FT_LONG_IN(block, offset) (*(long *)(void *)((block) + (offset)))
#define FT_ADDRESS_IN(block, offset) (*(FtAddress32 *)(void *)((block) + (offset)))
#define FT_DOUBLE_IN(block, offset) (*(double *)(void *)((block) + (offset)))


/* Menu resource state. */
#define FT_MENU_RESOURCE_WIDTH FT_LONG_IN((g_menu_resource_descriptor + 4), 0)
#define FT_MENU_RESOURCE_HEIGHT FT_LONG_IN((g_menu_resource_descriptor + 4), 4)
#define FT_MENU_RESOURCE_SOURCE FT_LONG_IN((g_menu_resource_descriptor + 16), 0)
#define FT_MENU_RESOURCE_DEPTH FT_LONG_IN((g_menu_resource_descriptor + 16), 4)
#define FT_MENU_RESOURCE_X FT_LONG_IN((g_menu_resource_descriptor + 16), 8)
#define FT_MENU_RESOURCE_Y FT_LONG_IN((g_menu_resource_descriptor + 16), 12)

/* Origine : 0x00403E50 InitializeMenuResourcesAndState. */
/*
 * Allocates and loads front-end menu resources, seeds the global menu state
 * block and creates the renderer resources used by the opening menu screens.
 *
 * Parameters: none.
 * Returns: 1 after initialization completes.
 */
long ft_gfx_initialize_menu_resources_and_state(void)
{
    long index;
    long row_offset;
    long resource_height;
    long column_offset;
    FtAddress32 *sprite_cursor;
    FtAddress32 allocation;
    uint8_t *parameter_record;

    index = 0;
    g_menu_is_settings_saved = index;
    g_menu_frame_count = index;
    g_menu_ripple_in_time = 0.0;
    (*(FtLongPairPartial *)&g_menu_quit_fade_time).low = index;
    (*(FtLongPairPartial *)&g_menu_quit_fade_time).high = index;
    (*(FtLongPairPartial *)&g_menu_start_race_fade_time).low = index;
    g_menu_pending_network_role_selection = index;
    g_menu_frontend_result = 1;
    (*(FtLongPairPartial *)&g_menu_start_race_fade_time).high = index;

    g_game_active_palette_buffer_address =
        (FtAddress32)(unsigned long)operator new(768);
    g_menu_white_palette =
        (FtAddress32)(unsigned long)operator new(768);
    g_menu_blend_palette =
        (FtAddress32)(unsigned long)operator new(768);
    g_software_render_shared_workspace =
        (FtAddress32)(unsigned long)operator new(64321);
    g_menu_back_buffer =
        (FtAddress32)(unsigned long)operator new(64321);

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)(unsigned long)g_game_active_palette_buffer_address)[index] = 0;
    }

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)(unsigned long)g_menu_white_palette)[index] = 255;
    }

    allocation = (FtAddress32)(unsigned long)operator new(768);
    g_menu_palette_resources.palette = allocation;
    ft_file_read_exact_file_slice_at_offset(g_menu_color_file_path, (void *)(unsigned long)allocation, 768, 8);

    allocation = (FtAddress32)(unsigned long)operator new(124806);
    g_menu_car_pictures = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(79695);
    g_menu_track_sprites = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(9861);
    g_menu_ign_logo_picture = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(18870);
    g_menu_car_select_pictures = allocation;
    allocation = (FtAddress32)(unsigned long)operator new(38796);
    g_menu_flags_picture = allocation;

    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\bilar.pic", (void *)(unsigned long)g_menu_car_pictures, 124806, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\trk_spr.pic", (void *)(unsigned long)g_menu_track_sprites, 79695, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\ign_logo.pic", (void *)(unsigned long)g_menu_ign_logo_picture, 9861, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\car_sel.pic", (void *)(unsigned long)g_menu_car_select_pictures, 18870, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\flaggor.pic", (void *)(unsigned long)g_menu_flags_picture, 38796, 846);

    ft_render_restore_graphics_surfaces();
    ft_app_initialize_track_label_record_banks();

    index = 0;
    (*(long *)&g_menu_voice_timer) = index;
    (*(long *)&g_menu_intro_frame_time) = index;
    ((((long *)&g_menu_voice_timer))[1]) = index;
    ((((long *)&g_menu_intro_frame_time))[1]) = index;
    (*(long *)&g_menu_credits_time) = index;
    ((((long *)&g_menu_credits_time))[1]) = index;
    g_menu_intro_frame_index = index;
    g_menu_cd_check_timer = index;
    g_menu_applied_cd_track_setting = FT_MENU_CD_TRACK_SETTING_NONE;
    g_menu_applied_cd_volume = -99;
    (*(unsigned long *)&g_menu_voice_first_handle) = index;
    (*(unsigned long *)&g_menu_voice_second_handle) = index;
    g_menu_is_key_conflict_shown = index;
    g_menu_car_picture_sprite = index;
    g_menu_is_track_picture_dirty = index;
    g_menu_track_picture_sprite = index;
    g_menu_is_track_picture_refresh_requested = index;
    g_menu_selector_spin_time = index;

    parameter_record = g_menu_resource_descriptor;
    /* This assignment order preserves MSVC 4.2's descriptor scheduling. */
    resource_height = 58;
    g_menu_is_loaded = 1;
    FT_MENU_RESOURCE_WIDTH = 215;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_HEIGHT = resource_height;
    FT_MENU_RESOURCE_X = index;
    FT_MENU_RESOURCE_Y = index;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 34638;
    g_menu_title_sprite = ft_render_software_renderer_dispatch20((FtAddress32)(uintptr_t)parameter_record, 0);

    FT_MENU_RESOURCE_WIDTH = 253;
    FT_MENU_RESOURCE_HEIGHT = 58;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_X = 32384;
    FT_MENU_RESOURCE_Y = 7424;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 64334;
    (*(unsigned long *)&g_menu_credits_first_sprite) = ft_render_software_renderer_dispatch20((FtAddress32)(uintptr_t)parameter_record, 0);

    FT_MENU_RESOURCE_WIDTH = 126;
    FT_MENU_RESOURCE_HEIGHT = 106;
    FT_MENU_RESOURCE_DEPTH = 256;
    FT_MENU_RESOURCE_X = 16128;
    FT_MENU_RESOURCE_Y = 13568;
    FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + 79182;
    (*(unsigned long *)&g_menu_credits_second_sprite) = ft_render_software_renderer_dispatch20((FtAddress32)(uintptr_t)parameter_record, 0);

    /* Twelve handles occupy consecutive DWORD slots, independent of image rows. */
    sprite_cursor = (FtAddress32 *)(void *)g_FtOpaqueZeroFillRegion_004BE7D0;
    row_offset = 0;
    do {
        column_offset = row_offset;
        resource_height = 4;
        do {
            FT_MENU_RESOURCE_SOURCE = (long)g_app_system_graphics_data + column_offset + 846;
            FT_MENU_RESOURCE_WIDTH = 51;
            FT_MENU_RESOURCE_HEIGHT = 44;
            FT_MENU_RESOURCE_DEPTH = 256;
            FT_MENU_RESOURCE_X = 6400;
            FT_MENU_RESOURCE_Y = 5632;
            *sprite_cursor++ = ft_render_software_renderer_dispatch20((FtAddress32)(uintptr_t)parameter_record, 0);
            column_offset += 51;
        } while (--resource_height != 0);
        row_offset += 11264;
    } while (row_offset < 33792);

    FT_MENU_RESOURCE_WIDTH = 255;
    FT_MENU_RESOURCE_DEPTH = 255;
    FT_MENU_RESOURCE_X = 0;
    FT_MENU_RESOURCE_Y = 0;
    FT_MENU_RESOURCE_HEIGHT = 74;
    FT_MENU_RESOURCE_SOURCE = g_menu_car_select_pictures;
    g_menu_car_select_sprite = ft_render_software_renderer_dispatch20((FtAddress32)(uintptr_t)parameter_record, 0);

    /* MSVC 4.2 unrolls this five-handle loop into one absolute store and an
       EAX-based run that the scheduler interleaves with the stores below. */
    for (index = 0; index < 5; ++index) {
        g_menu_palette_resources.sprite_handles[index] = 0;
    }
    g_menu_resource_page_command_seen = 0;
    g_menu_car_spin_time = 0;
    g_menu_car_carousel_direction = 0;
    /* Le decomp passait par des vues volatiles pour garder l'ordre des écritures de MSVC 4.2 ;
       l'ordre est sans effet sur le comportement. */
    (*(long *)&g_menu_needs_redraw) = 1;
    g_menu_pad_axis_latches.is_horizontal_held[0] = 0;
    g_menu_pad_axis_latches.is_horizontal_held[1] = 0;
    g_menu_pad_axis_latches.is_vertical_held[0] = 0;
    g_menu_pad_axis_latches.is_vertical_held[1] = 0;
    g_menu_local_ready_state = -1;
    g_menu_network_ready_state = -1;
    g_menu_pad_button_latches.is_confirm_held[0] = 0;
    g_menu_pad_button_latches.is_confirm_held[1] = 0;
    g_menu_pad_button_latches.is_back_held[0] = 0;
    g_menu_pad_button_latches.is_back_held[1] = 0;

    ft_gfx_update_and_read_clamped_application_time_delta();
    return 1;
}

} /* extern "C" */
