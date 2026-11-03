/**
 * @file palette_blend_present.c
 * @brief Présentation de l'image et mélange de palettes (0x00446540-0x0044668C).
 *
 * Hors de race_render_runtime : les fichiers entre 0x004462B0 et 0x00446530 ont chacun leur copie de 0,0.
 */
#include "game/renderer/palette_blend_present.h"
#include "render/software/graphics_dispatch.h"
#include <stdlib.h>
#include "game/application/game_lifecycle_graphics.h"


#define FT_FRAME_PRESENTATION_MODE g_game_frame_presentation_mode
#define FT_PRIMARY_SURFACE_RECORD (&g_graphics_surface_records.primary)
#define FT_SOFTWARE_SURFACE_STATE (g_graphics_surface_records.back_buffers)
#define FT_FRAME_WIDTH g_frame_width
#define FT_FRAME_HEIGHT g_frame_height
#define FT_FRAME_BUFFER g_frame_buffer

/* Origine : 0x00446540 PresentFrameImpl. */
/**
 * @brief Copie l'image sur la surface principale (mode 1) ou sur la surface logicielle, puis la présente
 *        (voir race_render_runtime.h).
 */
int32_t ft_gfx_present_frame_impl(void)
{
    int32_t presentation_mode;

    presentation_mode = FT_FRAME_PRESENTATION_MODE;
    if (presentation_mode == 1) {
        return ft_render_copy_pixels_to_graphics_surface(
            FT_FRAME_BUFFER,
            FT_FRAME_WIDTH,
            0,
            0,
            FT_FRAME_WIDTH,
            FT_FRAME_HEIGHT,
            FT_PRIMARY_SURFACE_RECORD,
            0,
            0);
    }
    (void)ft_render_copy_pixels_to_graphics_surface(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        0,
        0,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        FT_SOFTWARE_SURFACE_STATE,
        0,
        0);
    return ft_render_flip_graphics_surface(FT_SOFTWARE_SURFACE_STATE);
}

/* Origine : 0x00446620 BlendRgbPaletteBytes. */
/** @brief Mélange deux palettes de 768 octets (voir race_render_runtime.h). */
void __cdecl ft_gfx_blend_rgb_palette_bytes(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, int32_t factor)
{
    if (factor >= 256) {
        {
            int32_t i_fast;
            const unsigned char *b = source_b;
            unsigned char *d = destination;
            /* Recomp (étape 3) : copie indexée simple ; le decomp employait un pointeur __based
             * (extension MSVC) pour retrouver les octets d'origine. */
            i_fast = 0;
            do {
                d[i_fast] = b[i_fast];
                ++i_fast;
            } while (i_fast < 768);
        }
        return;
    }
    {
        const unsigned char *a = source_a;
        const unsigned char *b2 = source_b;
        unsigned char *d2 = destination;
        int32_t i_blend;
        i_blend = 0;
        do {
            int32_t delta;
            delta = (int32_t)b2[i_blend] - (int32_t)((const FtByteOne *)a)[i_blend].v;
            d2[i_blend] = (unsigned char)((int32_t)((const FtByteOne *)a)[i_blend].v + (delta * factor) / 256);
            ++i_blend;
        } while (i_blend < 768);
    }
}

