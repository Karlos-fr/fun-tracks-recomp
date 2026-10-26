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

#include "game/renderer/initialize_menu_resources_and_state.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/software_render_frame_advance.h"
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
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Field accessors over the observed data blocks. */


/* Menu resource state. */

/* Origine : 0x00403E50 InitializeMenuResourcesAndState. */
/*
 * Allocates and loads front-end menu resources, seeds the global menu state
 * block and creates the renderer resources used by the opening menu screens.
 *
 * Parameters: none.
 * Returns: 1 after initialization completes.
 */
int32_t ft_gfx_initialize_menu_resources_and_state(void)
{
    int32_t index;
    int32_t row_offset;
    int32_t resource_height;
    int32_t column_offset;
    FtSoftwareRendererResourceHandle **sprite_cursor;
    uint8_t *allocation;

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
        (uint8_t *)operator new(768);
    g_menu_white_palette =
        (uint8_t *)operator new(768);
    g_menu_blend_palette =
        (uint8_t *)operator new(768);
    g_software_render_shared_workspace =
        (uint8_t *)operator new(64321);
    g_menu_back_buffer =
        (uint8_t *)operator new(64321);

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)g_game_active_palette_buffer_address)[index] = 0;
    }

    for (index = 0; index < 768; ++index) {
        ((unsigned char *)g_menu_white_palette)[index] = 255;
    }

    allocation = (uint8_t *)operator new(768);
    g_menu_palette_resources.palette = allocation;
    ft_file_read_exact_file_slice_at_offset(g_menu_color_file_path, (void *)allocation, 768, 8);

    allocation = (uint8_t *)operator new(124806);
    g_menu_car_pictures = allocation;
    allocation = (uint8_t *)operator new(79695);
    g_menu_track_sprites = allocation;
    allocation = (uint8_t *)operator new(9861);
    g_menu_ign_logo_picture = allocation;
    allocation = (uint8_t *)operator new(18870);
    g_menu_car_select_pictures = allocation;
    allocation = (uint8_t *)operator new(38796);
    g_menu_flags_picture = allocation;

    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\bilar.pic", (void *)g_menu_car_pictures, 124806, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\trk_spr.pic", (void *)g_menu_track_sprites, 79695, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\ign_logo.pic", (void *)g_menu_ign_logo_picture, 9861, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\car_sel.pic", (void *)g_menu_car_select_pictures, 18870, 846);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\flaggor.pic", (void *)g_menu_flags_picture, 38796, 846);

    ft_render_restore_graphics_surfaces();
    ft_app_initialize_track_label_record_banks();

    index = 0;
    (*(int32_t *)&g_menu_voice_timer) = index;
    (*(int32_t *)&g_menu_intro_frame_time) = index;
    ((((int32_t *)&g_menu_voice_timer))[1]) = index;
    ((((int32_t *)&g_menu_intro_frame_time))[1]) = index;
    (*(int32_t *)&g_menu_credits_time) = index;
    ((((int32_t *)&g_menu_credits_time))[1]) = index;
    g_menu_intro_frame_index = index;
    g_menu_cd_check_timer = index;
    g_menu_applied_cd_track_setting = FT_MENU_CD_TRACK_SETTING_NONE;
    g_menu_applied_cd_volume = -99;
    g_menu_voice_first_handle = index;
    g_menu_voice_second_handle = index;
    g_menu_is_key_conflict_shown = index;
    g_menu_car_picture_sprite = 0;
    g_menu_is_track_picture_dirty = index;
    g_menu_track_picture_sprite = 0;
    g_menu_is_track_picture_refresh_requested = index;
    g_menu_selector_spin_time = index;

    /* This assignment order preserves MSVC 4.2's descriptor scheduling. */
    resource_height = 58;
    g_menu_is_loaded = 1;
    g_menu_resource_descriptor.width = 215;
    g_menu_resource_descriptor.pitch = 256;
    g_menu_resource_descriptor.height = resource_height;
    g_menu_resource_descriptor.origin_x = index;
    g_menu_resource_descriptor.origin_y = index;
    g_menu_resource_descriptor.pixels = g_app_system_graphics_data + 34638;
    g_menu_title_sprite = ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, 0);

    g_menu_resource_descriptor.width = 253;
    g_menu_resource_descriptor.height = 58;
    g_menu_resource_descriptor.pitch = 256;
    g_menu_resource_descriptor.origin_x = 32384;
    g_menu_resource_descriptor.origin_y = 7424;
    g_menu_resource_descriptor.pixels = g_app_system_graphics_data + 64334;
    g_menu_credits_first_sprite = ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, 0);

    g_menu_resource_descriptor.width = 126;
    g_menu_resource_descriptor.height = 106;
    g_menu_resource_descriptor.pitch = 256;
    g_menu_resource_descriptor.origin_x = 16128;
    g_menu_resource_descriptor.origin_y = 13568;
    g_menu_resource_descriptor.pixels = g_app_system_graphics_data + 79182;
    g_menu_credits_second_sprite = ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, 0);

    /* Twelve handles occupy consecutive DWORD slots, independent of image rows. */
    sprite_cursor = g_menu_car_icons;
    row_offset = 0;
    do {
        column_offset = row_offset;
        resource_height = 4;
        do {
            g_menu_resource_descriptor.pixels = g_app_system_graphics_data + column_offset + 846;
            g_menu_resource_descriptor.width = 51;
            g_menu_resource_descriptor.height = 44;
            g_menu_resource_descriptor.pitch = 256;
            g_menu_resource_descriptor.origin_x = 6400;
            g_menu_resource_descriptor.origin_y = 5632;
            *sprite_cursor++ = ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, 0);
            column_offset += 51;
        } while (--resource_height != 0);
        row_offset += 11264;
    } while (row_offset < 33792);

    g_menu_resource_descriptor.width = 255;
    g_menu_resource_descriptor.pitch = 255;
    g_menu_resource_descriptor.origin_x = 0;
    g_menu_resource_descriptor.origin_y = 0;
    g_menu_resource_descriptor.height = 74;
    g_menu_resource_descriptor.pixels = g_menu_car_select_pictures;
    g_menu_car_select_sprite = ft_render_manage_software_resource_handle(&g_menu_resource_descriptor, 0);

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
    (*(int32_t *)&g_menu_needs_redraw) = 1;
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
