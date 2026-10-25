/*
 * Timed text drawing and animated menu framebuffer ripple (0x00404360-0x00404588).
 *
 * Original file proven by its constant pool, 0x00479140-0x00479177
 * (0.0, 4.0, -100.0, 300.0, 2.0, 0.5, 0.75): 0.0 is also kept by the preceding
 * file.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include <stdlib.h>
#include "renderer/apply_animated_menu_framebuffer_ripple.h"
#include "renderer/update_frontend_sequence_frame.h"
#include "renderer/store_timed_text_message.h"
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
extern long ProcessSoundQueueIfFlag4BE874Set(void);
extern uint32_t g_FtDisplayModeIndexByOffset4BE730;
extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern FtAddress32 g_gfx_active_level_shadow_data;

/* Origine : 0x00404360 DrawTimedTextMessages. */
/*
 * Decrement active message countdowns and draw their text on 16-pixel rows.
 * Parameters: none. Returns: nothing.
 */
void ft_gfx_draw_timed_text_messages(void)
{
    /* This declaration order preserves MSVC 4.2's ESI/EDI/EBX allocation. */
    double *countdown;
    long y;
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
    long row;
    long height;
    long width;
    /* Keep the converted center: MSVC 4.2 must load it before adding radius. */
    double half_height;
    long span;
    long half_width;
    long mode;
    long scale;
    double end_row;

    ProcessSoundQueueIfFlag4BE874Set();
    mode = (*(long *)&g_FtDisplayModeIndexByOffset4BE730);
    width = ((long (*)[2])g_display_dimensions)[mode][0];
    scale = width / 320;
    radius = ((double)scale * radius) * 4.0;
    row = (long)((double)scale * -100.0);
    end_row = (double)scale * 300.0;

    while ((double)row < end_row) {
        mode = (*(long *)&g_FtDisplayModeIndexByOffset4BE730);
        height = ((long (*)[2])g_display_dimensions)[mode][1];
        half_height = (double)(height / 2);
        if ((double)row > (double)half_height - radius &&
            (double)row < (double)half_height + radius) {
            {
                double angle;
                double span_width;
                angle = asin(((((double)row - ((double)half_height - radius)) /
                              (radius * 2.0)) - 0.5) * 2.0);
                span_width = (double)((long (*)[2])g_display_dimensions)[mode][0];
                angle = cos(angle);
                span = (long)((span_width * angle / (double)height) *
                              radius * 0.75);
            }
        } else {
            span = 0;
        }
        if (span < 0) span = 0;

        width = ((long (*)[2])g_display_dimensions)[mode][0];
        half_width = width / 2;
        if (span <= half_width + 4 && row >= 0 && row < height) {
            height = 0;
            if (width > 0) {
                width = span * 800;
                do {
                    long iter_width = ((long (*)[2])g_display_dimensions)[(*(long *)&g_FtDisplayModeIndexByOffset4BE730)][0];
                    /* Keep this byte in a local aggregate: a scalar changes CU codegen. */
                    struct { unsigned char low; } pixel;
                    struct { unsigned char *destination; long lookup_index; } addresses;
                    addresses.destination = (*(unsigned char * *)&g_FtSoftwareFramebufferByOffset4BE840) + iter_width * row + height;
                    addresses.lookup_index = (*(long *)&g_gfx_byte_band_lookup_base) - iter_width / 2 + height;
                    pixel.low = *addresses.destination;
                    addresses.lookup_index = ((unsigned char *)(unsigned long)addresses.lookup_index)[width + 0x190];
                    ++height;
                    /* The source address is dead after the read. Reusing its slot
                     * with compound operations preserves the original DL/AL loads. */
                    addresses.lookup_index <<= 8;
                    addresses.lookup_index += pixel.low;
                    *addresses.destination = (*(unsigned char * *)&g_gfx_active_level_shadow_data)[addresses.lookup_index];
                } while (height < ((long (*)[2])g_display_dimensions)[(*(long *)&g_FtDisplayModeIndexByOffset4BE730)][0]);
            }
        }
        ++row;
    }
}
