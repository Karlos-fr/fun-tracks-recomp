/*
 * Display mode, menu sound, framebuffer present and application clock (0x00403AE0-0x00403E4F).
 *
 * Original file proven by its constant pool, 0x00479108-0x0047912F
 * (1.0, 0.036, 0.0, 0.01, 10.8): 1.0 is also kept by the preceding file and 0.0
 * by the next one. 00403E40 uses no constant and stays with the preceding routines.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "game/renderer/configure_current_display_mode.h"
#include "render/software/graphics_dispatch.h"
#include "game/audio/sound_runtime.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include <string.h>
#include "game/application/application_main_window.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/menu_text_tables.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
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

/* Display and sound state. */
#define FT_DISPLAY_DIMENSIONS g_display_dimensions
#define FT_GRAPHICS_WIDTH g_graphics_width
#define FT_GRAPHICS_HEIGHT g_graphics_height
#define FT_GRAPHICS_DEPTH g_graphics_color_depth
#define FT_GRAPHICS_OPTION g_graphics_back_buffer_count
#define FT_SKIP_DISPLAY_MODE_PREPASS g_game_skip_display_mode_prepass_once
#define FT_MAIN_RENDER_STATE_ADDRESS g_game_main_render_state_address
#define FT_ACTIVE_PALETTE_BUFFER_ADDRESS g_game_active_palette_buffer_address
#define FT_DISPLAY_MODE_INDEX g_gfx_display_mode_index
#define FT_SOFTWARE_FRAMEBUFFER g_gfx_software_framebuffer
#define FT_GRAPHICS_SURFACE_STATE_ADDRESS \
    (g_graphics_surface_records.back_buffers)
#define FT_SOUND_WARNING_ACKNOWLEDGED g_sound_card_warning_acknowledged
#define FT_MINI_FONT_ALIGNMENT \
    (*(int32_t *)((unsigned char *)&(*(uint32_t *)((unsigned char *)g_render_lft_font_slots + 0x4)) + \
        (uint32_t)g_app_system_font_handles[6] * FT_LFT_FONT_SLOT_STRIDE))
#define FT_SOUND_QUEUE_ENABLED g_gfx_is_sound_queue_enabled
#define FT_NON_POSITIONAL_SOUND_REQUEST g_gfx_non_positional_sound_request

/* Owned data, in original address order. */

/* Origine : 0x004BE638 g_FtNonPositionalSoundRequest. */
FtAudioSoundRequest g_gfx_non_positional_sound_request;

/* Sound configuration passed to ft_audio_initialize_sound_system by the menu; the
 * block keeps the name of its first word. */
/* Origine : 0x004BE808 g_FtMenuSoundInitializationField00. */
FtAudioSystemConfig g_menu_sound_system_config;

/* Origine : 0x004BF568 g_FtPreviousScaledApplicationClock. */
double g_gfx_previous_scaled_application_clock;

/* Origine : 0x00403AE0 ConfigureCurrentDisplayMode. */
void ft_gfx_configure_current_display_mode(void)
{
    uint32_t mode_index;
    int32_t skip_prepass;
    FtDisplayMenuRenderStatePartial *render_state;

    skip_prepass = FT_SKIP_DISPLAY_MODE_PREPASS;
    if (skip_prepass == 0) {
        (void)ft_render_upload_graphics_palette(FT_ACTIVE_PALETTE_BUFFER_ADDRESS);
        (void)ft_gfx_process_sound_queue_if_enabled();
        (void)ft_render_clear_graphics_surface(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
        (void)ft_render_flip_graphics_surface(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
    }

    FT_GRAPHICS_DEPTH = 8;
    mode_index = FT_DISPLAY_MODE_INDEX;
    FT_GRAPHICS_OPTION = 1;
    FT_GRAPHICS_WIDTH = FT_DISPLAY_DIMENSIONS[mode_index].width;
    FT_GRAPHICS_HEIGHT = FT_DISPLAY_DIMENSIONS[mode_index].height;
    (void)ft_render_reinitialize_graphics_backend();

    mode_index = FT_DISPLAY_MODE_INDEX;
    render_state = (FtDisplayMenuRenderStatePartial *)
        FT_MAIN_RENDER_STATE_ADDRESS;
    render_state->viewport_center_x_9c =
        ((int32_t)FT_DISPLAY_DIMENSIONS[mode_index].width) / 2;
    render_state = (FtDisplayMenuRenderStatePartial *)
        FT_MAIN_RENDER_STATE_ADDRESS;
    render_state->projection_scale_30 = 1.0;
    FT_SKIP_DISPLAY_MODE_PREPASS = 0;
}

/* Origine : 0x00403B90 InitializeMenuSoundAndWarnIfUnavailable. */
void ft_gfx_initialize_menu_sound_and_warn_if_unavailable(void)
{
    char warning_line[100];
    int32_t initialization_result;
    int32_t warning_acknowledged;

    g_menu_sound_system_config.output_lead_frame_count = 5;
    g_menu_sound_system_config.unread_setting = 100;
    g_menu_sound_system_config.mixed_voice_count = 2;

    initialization_result = ft_audio_initialize_sound_system((&g_menu_sound_system_config));
    if (initialization_result == 2) {
        warning_acknowledged = FT_SOUND_WARNING_ACKNOWLEDGED;
        if (warning_acknowledged == 0) {
            memset(
                (void *)g_gfx_software_framebuffer,
                0,
                FT_MENU_FRAMEBUFFER_BYTE_COUNT);

            FT_MINI_FONT_ALIGNMENT = 1;
            sprintf(warning_line, "CARTE SON NON TROUVgE. CONSULTEZ VOTRE MANUEL SVP.");
            ft_render_lft_text(warning_line, g_app_system_font_handles[6], 160, 90);
            sprintf(warning_line, "APPUYEZ SUR ENTRgE POUR CONTINUER.");
            ft_render_lft_text(warning_line, g_app_system_font_handles[6], 160, 110);
            FT_MINI_FONT_ALIGNMENT = 0;

            (void)ft_gfx_present_software_framebuffer();
            ft_platform_poll_direct_input_events();
            ft_platform_poll_direct_input_events();
            ft_platform_poll_direct_input_events();
            if (ft_platform_get_keyboard_key_state(FT_ENTER_KEY_CODE) != 1) {
                do {
                    ft_platform_poll_direct_input_events();
                } while (ft_platform_get_keyboard_key_state(FT_ENTER_KEY_CODE) != 1);
            }
            FT_SOUND_WARNING_ACKNOWLEDGED = 1;
            return;
        }
    }

    if (initialization_result == 0) {
        g_menu_sound_available = 0;
        g_gfx_is_sound_queue_enabled = 0;
        return;
    }

    if (initialization_result == 1) {
        g_menu_sound_available = 1;
        g_gfx_is_sound_queue_enabled = 1;
        (void)ft_audio_load_sound_resource_bank_directory("baltazar\\data\\sound\\", 0);
        g_menu_sound_output_level = 0xffff;
        (void)ft_audio_set_sound_output_level(0xffff);
    }
}

/* Origine : 0x00403D10 StartNonPositionalSound. */
int32_t ft_gfx_start_non_positional_sound(
    uint32_t block_index,
    uint32_t resource_index,
    uint32_t volume,
    uint32_t playback_rate_hz)
{
    if (FT_SOUND_QUEUE_ENABLED == 0) {
        return -1;
    }

    FT_NON_POSITIONAL_SOUND_REQUEST.bank_index = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.block_index = block_index;
    FT_NON_POSITIONAL_SOUND_REQUEST.resource_index = resource_index;
    FT_NON_POSITIONAL_SOUND_REQUEST.loop_count = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.volume = volume;
    FT_NON_POSITIONAL_SOUND_REQUEST.playback_rate_hz = playback_rate_hz;
    FT_NON_POSITIONAL_SOUND_REQUEST.priority_bias = 0;
    FT_NON_POSITIONAL_SOUND_REQUEST.is_kept_when_finished = 0;

    return ft_audio_start_sound_voice(&FT_NON_POSITIONAL_SOUND_REQUEST);
}

/* Origine : 0x00403D70 PresentSoftwareFramebuffer. */
int32_t ft_gfx_present_software_framebuffer(void)
{
    uint32_t mode_index;
    uint32_t width;
    uint32_t height;

    (void)ft_gfx_process_sound_queue_if_enabled();
    mode_index = FT_DISPLAY_MODE_INDEX;
    width = FT_DISPLAY_DIMENSIONS[mode_index].width;
    height = FT_DISPLAY_DIMENSIONS[mode_index].height;
    (void)ft_render_copy_pixels_to_graphics_surface(
        FT_SOFTWARE_FRAMEBUFFER,
        width,
        0,
        0,
        width,
        height,
        FT_GRAPHICS_SURFACE_STATE_ADDRESS,
        0,
        0);
    return ft_render_flip_graphics_surface(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
}

/* Origine : 0x00403DC0 UpdateAndReadClampedApplicationTimeDelta. */
/*
 * Parameters: none.
 * Returns: elapsed scaled clock units, with zero replaced by 0.01 and
 * values above the original maximum limited to that maximum.
 */
double ft_gfx_update_and_read_clamped_application_time_delta(void)
{
    double scaled_clock;
    double delta;

    scaled_clock = (double)g_application_clock_milliseconds * 0.036;
    delta = scaled_clock - g_gfx_previous_scaled_application_clock;
    g_gfx_previous_scaled_application_clock = scaled_clock;

    if (delta == 0.0) {
        delta = 0.01;
    } else if (delta > 10.799999999999999) {
        delta = 10.799999999999999;
    }
    return delta;
}

/* Origine : 0x00403E40 ProcessSoundQueueIfFlag4BE874Set. */
int32_t ft_gfx_process_sound_queue_if_enabled(void)
{
    int32_t enabled;

    enabled = FT_SOUND_QUEUE_ENABLED;
    if (enabled != 0) {
        return ft_audio_process_sound_queue();
    }
    return enabled;
}
