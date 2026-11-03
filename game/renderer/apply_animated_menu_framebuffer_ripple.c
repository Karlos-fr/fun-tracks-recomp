/**
 * @file apply_animated_menu_framebuffer_ripple.c
 * @brief Textes temporaires et ondulation animée de l'image des menus
 * (0x00404360-0x00404588).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479140-0x00479177 (0,0, 4,0,
 * -100,0, 300,0, 2,0, 0,5, 0,75) : 0,0 est aussi gardé par le fichier précédent.
 */

#include <stdlib.h>
#include "platform/ft_math.h"
#include "game/renderer/apply_animated_menu_framebuffer_ripple.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/renderer/store_timed_text_message.h"
#include <string.h>
#include "game/application/menu_canvas.h"
#include "game/application/menu_text_tables.h"
#include "game/application/system_graphics_loading.h"
#include "game/renderer/byte_band_lookup.h"
#include "game/renderer/software_render_frame_advance.h"
#include "render/ft_render.h"

/* Timed text overlay. */
#define FT_TIMED_TEXT_COUNTDOWNS g_app_timed_text_slot_countdowns
#define FT_TIMED_TEXT_BUFFERS g_gfx_timed_text_slot_buffers
#define FT_FRAME_DELTA_TIME g_frame_delta_time
#define FT_RED_DARK_FONT_HANDLE g_app_system_font_handles[0]
#define FT_TIMED_TEXT_END ((const char *)(FT_TIMED_TEXT_COUNTDOWNS + 10))


/* Origine : 0x00404360 DrawTimedTextMessages. */
/** Décompte les textes temporaires actifs et les dessine sur des lignes de
 *  16 pixels. */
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

/**
 * @brief Recomp (docs/MENU_PLAN.md) : le cercle des menus sur la grande image des menus en 3D
 *        (menu_canvas.h), au lieu de la bande de 320 × 200 du jeu, qui le laissait dans le coin en
 *        haut à gauche. Même calcul que le jeu dans un mode de cette taille (640 × 480 : échelle 2) ;
 *        le rendu applique l'assombrissement de chaque ligne.
 * @param radius Rayon de l'ellipse, à l'échelle de 320 colonnes.
 */
static void shade_tall_canvas_ripple(double radius)
{
    int32_t width = ft_menu_canvas_pitch();
    int32_t height = ft_menu_canvas_height();
    double half_height = (double)(height / 2);
    int32_t row;

    radius = (double)(width / 320) * radius * 4.0;
    for (row = 0; row < height; ++row) {
        int32_t span = 0;

        if ((double)row > half_height - radius && (double)row < half_height + radius) {
            double angle = ft_asin((((double)row - (half_height - radius)) / (radius * 2.0) - 0.5) * 2.0);

            span = (int32_t)((double)width * ft_cos(angle) / (double)height * radius * 0.75);
        }
        if (span < 0) span = 0;
        if (span <= width / 2 + 4) {
            ft_render_effect_shade_row(row, g_gfx_byte_band_lookup_base + span * 800, 400 - width / 2, 800,
                                       (*(unsigned char * *)&g_gfx_active_level_shadow_data));
        }
    }
}

/* Origine : 0x004043D0 ApplyAnimatedMenuFramebufferRipple. */
/**
 * @brief Fait onduler l'image des menus : les pixels passent par une bande elliptique animée
 *        (voir apply_animated_menu_framebuffer_ripple.h).
 */
void ft_gfx_apply_animated_menu_framebuffer_ripple(double radius)
{
    int32_t row;
    int32_t height;
    int32_t width;
    double half_height;
    int32_t span;
    int32_t half_width;
    int32_t mode;
    int32_t scale;
    double end_row;

    ft_gfx_process_sound_queue_if_enabled();
    if (ft_menu_canvas_margin_x() > 0) {
        shade_tall_canvas_ripple(radius);
        return;
    }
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
                angle = ft_asin(((((double)row - ((double)half_height - radius)) /
                              (radius * 2.0)) - 0.5) * 2.0);
                span_width = (double)((int32_t (*)[2])g_display_dimensions)[mode][0];
                angle = ft_cos(angle);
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
            /* Recomp : en mode 3D, le rendu applique cet assombrissement à toute l'image. */
            if (width > 0 &&
                !ft_render_effect_shade_row(row, g_gfx_byte_band_lookup_base + span * 800, 400 - width / 2, 800,
                                            (*(unsigned char * *)&g_gfx_active_level_shadow_data))) {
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
                    lookup_index = band_row[width + 400];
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
