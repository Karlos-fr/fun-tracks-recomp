/**
 * @file configure_current_display_mode.c
 * @brief Mode d'affichage, son des menus, présentation de l'image et horloge
 * (0x00403AE0-0x00403E4F).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479108-0x0047912F (1,0, 0,036,
 * 0,0, 0,01, 10,8) : 1,0 est aussi gardé par le fichier précédent et 0,0 par le suivant.
 */

#include <stdlib.h>
#include "game/renderer/configure_current_display_mode.h"
#include "platform/ft_input.h"
#include "render/software/graphics_dispatch.h"
#include "game/audio/sound_runtime.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include <string.h>
#include "game/application/application_main_window.h"
#include "game/application/menu_text_tables.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/menu_canvas.h"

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
    (g_render_lft_font_slots[g_app_system_font_handles[6]].horizontal_alignment)
#define FT_SOUND_QUEUE_ENABLED g_gfx_is_sound_queue_enabled
#define FT_NON_POSITIONAL_SOUND_REQUEST g_gfx_non_positional_sound_request


/* Origine : 0x004BE638 g_FtNonPositionalSoundRequest. */
FtAudioSoundRequest g_gfx_non_positional_sound_request;

/* Configuration du son passée à ft_audio_initialize_sound_system par les menus. */
/* Origine : 0x004BE808 g_FtMenuSoundInitializationField00. */
FtAudioSystemConfig g_menu_sound_system_config;

/* Origine : 0x004BF568 g_FtPreviousScaledApplicationClock. */
double g_gfx_previous_scaled_application_clock;

/* Origine : 0x00403AE0 ConfigureCurrentDisplayMode. */
/** Applique le mode d'affichage choisi dans les menus. */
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
    /* Recomp (docs/MENU_PLAN.md) : l'affichage reprend la taille du jeu ; les pages des menus en 3D
     * repassent à l'image haute (ft_menu_canvas_set_tall). */
    ft_menu_canvas_reset();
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
/** Prépare le son des menus et avertit s'il n'y a pas de
 *  carte son. */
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
            if (ft_platform_get_keyboard_key_state(FT_KEY_RETURN) != 1) {
                do {
                    ft_platform_poll_direct_input_events();
                } while (ft_platform_get_keyboard_key_state(FT_KEY_RETURN) != 1);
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
/** @brief Joue un son sans position (voir configure_current_display_mode.h). */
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
/** @brief Présente l'image logicielle des menus (voir configure_current_display_mode.h). */
int32_t ft_gfx_present_software_framebuffer(void)
{
    uint32_t mode_index;
    uint32_t width;
    uint32_t height;

    (void)ft_gfx_process_sound_queue_if_enabled();
    mode_index = FT_DISPLAY_MODE_INDEX;
    width = FT_DISPLAY_DIMENSIONS[mode_index].width;
    height = FT_DISPLAY_DIMENSIONS[mode_index].height;
    /* Recomp (docs/MENU_PLAN.md) : la grande image des menus en 3D, marges comprises. */
    (void)ft_render_copy_pixels_to_graphics_surface(
        ft_menu_canvas_top(FT_SOFTWARE_FRAMEBUFFER),
        ft_menu_canvas_pitch(),
        0,
        0,
        ft_menu_canvas_pitch(),
        height + 2 * (uint32_t)ft_menu_canvas_margin(),
        FT_GRAPHICS_SURFACE_STATE_ADDRESS,
        0,
        0);
    return ft_render_flip_graphics_surface(FT_GRAPHICS_SURFACE_STATE_ADDRESS);
}

/* Origine : 0x00403DC0 UpdateAndReadClampedApplicationTimeDelta. */
/**
 * @brief Temps écoulé depuis l'appel précédent en unités de jeu, 0,01 au lieu de 0 et plafonné à 10,8
 *        (voir configure_current_display_mode.h).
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
/** @brief Traite la file des sons si elle est active (voir configure_current_display_mode.h). */
int32_t ft_gfx_process_sound_queue_if_enabled(void)
{
    int32_t enabled;

    enabled = FT_SOUND_QUEUE_ENABLED;
    if (enabled != 0) {
        return ft_audio_process_sound_queue();
    }
    return enabled;
}
