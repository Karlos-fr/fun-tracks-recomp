/*
 * Timed text drawing and animated menu framebuffer ripple (0x00404360-0x00404588).
 *
 * Original file proven by its constant pool, 0x00479140-0x00479177
 * (0.0, 4.0, -100.0, 300.0, 2.0, 0.5, 0.75): 0.0 is also kept by the preceding
 * file.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "game/renderer/apply_animated_menu_framebuffer_ripple.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/renderer/store_timed_text_message.h"
#include <string.h>

/* Timed text overlay. */
#define FT_TIMED_TEXT_COUNTDOWNS g_app_timed_text_slot_countdowns
#define FT_TIMED_TEXT_BUFFERS g_gfx_timed_text_slot_buffers
#define FT_FRAME_DELTA_TIME g_frame_delta_time
#define FT_RED_DARK_FONT_HANDLE g_app_system_font_handles[0]
#define FT_TIMED_TEXT_END ((const char *)(FT_TIMED_TEXT_COUNTDOWNS + 10))

/* Ripple effect dependencies, declared where the effect routine uses them.
 * The names are the evidence aliases of the display mode, the display
 * dimension table, the framebuffer and the colour lookup (see the unit
 * manifest targets). */
extern uint32_t g_gfx_display_mode_index;
extern uint8_t *g_gfx_software_framebuffer;
extern uint8_t *g_gfx_byte_band_lookup_base;
extern uint8_t *g_gfx_active_level_shadow_data;

/* Origine : 0x00404360 DrawTimedTextMessages. */
/*
 * Decrement active message countdowns and draw their text on 16-pixel rows.
 * Parameters: none. Returns: nothing.
 */
void ft_gfx_draw_timed_text_messages(void)
{
    /* This declaration order preserves MSVC 4.2's ESI/EDI/EBX allocation. */
    double *countdown;
    int32_t y;
    char *text;

    text = FT_TIMED_TEXT_BUFFERS;
    y = 0;
    countdown = FT_TIMED_TEXT_COUNTDOWNS;
    do {
        if (*countdown > 0.0) {
            *countdown -= FT_FRAME_DELTA_TIME;
            if (*countdown < 0.0) {
                *countdown = 0.0;
            }
            ft_render_lft_text(text, FT_RED_DARK_FONT_HANDLE, 0, y);
        }
        text += 256;
        y += 16;
        ++countdown;
    } while ((const char *)countdown < FT_TIMED_TEXT_END);
}

/* Origine : 0x004043D0 ApplyAnimatedMenuFramebufferRipple. */
/* Remap framebuffer pixels through an animated elliptical lookup band.
 * radius: effect radius before display-width scaling. Returns nothing. */
void ft_gfx_apply_animated_menu_framebuffer_ripple(double radius)
{
    int32_t row;
    int32_t height;
    int32_t width;
    /* Keep the converted center: MSVC 4.2 must load it before adding radius. */
    double half_height;
    int32_t span;
    int32_t half_width;
    int32_t mode;
    int32_t scale;
    double end_row;

    ft_gfx_process_sound_queue_if_enabled();
    mode = (*(int32_t *)&g_gfx_display_mode_index);
    width = ((int32_t (*)[2])g_display_dimensions)[mode][0];
    scale = width / 320;
    radius = ((double)scale * radius) * 4.0;
    row = (int32_t)((double)scale * -100.0);
    end_row = (double)scale * 300.0;

    while ((double)row < end_row) {
        mode = (*(int32_t *)&g_gfx_display_mode_index);
        height = ((int32_t (*)[2])g_display_dimensions)[mode][1];
        half_height = (double)(height / 2);
        if ((double)row > (double)half_height - radius &&
            (double)row < (double)half_height + radius) {
            {
                double angle;
                double span_width;
                angle = asin(((((double)row - ((double)half_height - radius)) /
                              (radius * 2.0)) - 0.5) * 2.0);
                span_width = (double)((int32_t (*)[2])g_display_dimensions)[mode][0];
                angle = cos(angle);
                span = (int32_t)((span_width * angle / (double)height) *
                              radius * 0.75);
            }
        } else {
            span = 0;
        }
        if (span < 0) span = 0;

        width = ((int32_t (*)[2])g_display_dimensions)[mode][0];
        half_width = width / 2;
        if (span <= half_width + 4 && row >= 0 && row < height) {
            height = 0;
            if (width > 0) {
                width = span * 800;
                do {
                    int32_t iter_width = ((int32_t (*)[2])g_display_dimensions)[(*(int32_t *)&g_gfx_display_mode_index)][0];
                    unsigned char pixel;
                    unsigned char *destination;
                    const uint8_t *band_row;
                    int32_t lookup_index;

                    destination = (*(unsigned char * *)&g_gfx_software_framebuffer) + iter_width * row + height;
                    band_row = g_gfx_byte_band_lookup_base - iter_width / 2 + height;
                    pixel = *destination;
                    lookup_index = band_row[width + 0x190];
                    ++height;
                    /* Indice de la table de combinaison : [bande * 256 + pixel courant]. */
                    lookup_index <<= 8;
                    lookup_index += pixel;
                    *destination = (*(unsigned char * *)&g_gfx_active_level_shadow_data)[lookup_index];
                } while (height < ((int32_t (*)[2])g_display_dimensions)[(*(int32_t *)&g_gfx_display_mode_index)][0]);
            }
        }
        ++row;
    }
}
