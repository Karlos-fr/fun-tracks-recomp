/**
 * @file ft_render_sprite.c
 * @brief Copie d'un sprite en C, à l'identique du noyau assembleur d'origine.
 *
 * Origine : FUN_WIN.EXE 0x00465CE5-0x00465EBF (software_renderer_blit_runtime_asm.asm du decomp,
 * chemin sans transformation). Vérifié contre l'assembleur d'origine par
 * tests/units/sprite_blit_test.c.
 */
#include "render/software/ft_render_sprite.h"

/**
 * @brief Copie un sprite dans l'image, découpé au rectangle de l'image.
 * @param target Image et rectangle de découpe.
 * @param x_fixed8 Position du point d'accroche, en 256e de pixel.
 * @param y_fixed8 Position verticale.
 * @param source Sprite.
 * @note Hauteur nulle ou négative sans découpe : l'original bouclait sans fin ; ici, rien n'est
 * copié. Origine : 0x00465CE5.
 */
void ft_render_blit_sprite(const FtRenderSpriteTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                           const FtRenderSpriteSource *source)
{
    /* Départ dans la page : ligne du haut (octet 1 de top_fixed8) et colonne (octet 1 de left). */
    uint32_t offset = ((uint32_t)source->top_fixed8 & ~0xFFu) | (((uint32_t)source->left_fixed8 >> 8) & 0xFFu);
    const uint8_t *from = source->page + offset;
    const uint8_t *table = (const uint8_t *)((uintptr_t)source->blend_table & ~(uintptr_t)0xFFFF);
    int32_t width = (source->right_fixed8 >> 8) - (source->left_fixed8 >> 8);
    int32_t height = (source->bottom_fixed8 >> 8) - (source->top_fixed8 >> 8);
    int32_t x = (int32_t)((uint32_t)x_fixed8 - (uint32_t)source->hotspot_x_fixed8) >> 8;
    int32_t y = (int32_t)((uint32_t)y_fixed8 - (uint32_t)source->hotspot_y_fixed8) >> 8;
    uint8_t *to;
    int32_t row;
    int32_t column;

    /* Découpe en haut, en bas, à gauche, à droite, dans cet ordre. */
    if (y < target->top) {
        int32_t cut = target->top - y;

        height -= cut;
        if (height <= 0) {
            return;
        }
        from += (uint32_t)cut << 8;
        y = target->top;
    }
    if (y + height - target->bottom > 0) {
        height -= y + height - target->bottom;
        if (height <= 0) {
            return;
        }
    }
    if (x < target->left) {
        int32_t cut = target->left - x;

        width -= cut;
        if (width <= 0) {
            return;
        }
        from += cut;
        x = target->left;
    }
    if (x + width - target->right > 0) {
        width -= x + width - target->right;
        if (width <= 0) {
            return;
        }
    }
    to = target->pixels + y * target->pitch + x;
    for (row = 0; row < height; ++row) {
        for (column = 0; column < width; ++column) {
            to[column] = table[((uint32_t)from[column] << 8) | to[column]];
        }
        from += 256;
        to += target->pitch;
    }
}
