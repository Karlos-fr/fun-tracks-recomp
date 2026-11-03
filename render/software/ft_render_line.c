/**
 * @file ft_render_line.c
 * @brief Pixel d'une couleur et traits, en C, à l'identique des noyaux d'origine (voir ft_render_line.h).
 *
 * Origine : FUN_WIN.EXE `ft_raster_command_1` (bloc 0x00450048), `ft_raster_command_11` (bloc 0x00451860),
 * `ft_raster_command_12` (bloc 0x00454678) et `ft_raster_command_13` (bloc 0x0044F1A0). Vérifié contre
 * l'assembleur d'origine dans le jeu 32 bits (FT_RASTER_VERIFY, software_rasterizer_command_list.c).
 *
 * Un trait va de gauche à droite. Il est d'abord découpé au rectangle : chaque bord dépassé est remplacé
 * par le point du trait sur ce bord, à la règle de trois en virgule fixe (rapport sur 31 bits), et
 * l'ombre suit. Il est ensuite tracé par tranches : un pas sur l'axe court (le plus petit écart, plus
 * un) pour chaque tranche de pixels sur l'axe long, la longueur des tranches étant le quotient des deux
 * écarts ; un accumulateur de 16 bits, parti de 0x7FFF, ajoute un pixel à la tranche quand il déborde.
 */
#include "render/software/ft_render_line.h"

#include <stddef.h>

/** Teinte d'un pixel d'un trait : selon le type de la commande. */
typedef struct LinePen {
    uint32_t type;               /**< FT_RENDER_COMMAND_FLAT_LINE, _SHADED_LINE ou _BLENDED_LINE. */
    uint8_t color;               /**< Type 11 : la couleur. */
    const uint8_t *shade_row;    /**< Type 12 : ligne de la table d'ombrage. */
    const uint8_t *blend_table;  /**< Type 13 : table de mélange, ramenée à son début de 64 Ko. */
} LinePen;

/**
 * @brief Multiplication sur 32 bits qui déborde en boucle (sans comportement indéfini).
 * @param a Premier facteur.
 * @param b Second facteur.
 * @return a × b, modulo 2^32.
 */
static int32_t mul32(int32_t a, int32_t b) { return (int32_t)((uint32_t)a * (uint32_t)b); }

/**
 * @brief Rapport de découpe : part gardée sur la longueur, en virgule fixe à 31 bits (div 32 bits de
 *        part × 2^32 par la longueur, puis décalage d'un bit).
 * @param kept Part gardée, plus petite que length.
 * @param length Longueur totale.
 * @return Le rapport.
 */
static int32_t clip_ratio(int32_t kept, int32_t length)
{
    return (int32_t)((uint32_t)((((uint64_t)(uint32_t)kept) << 32) / (uint32_t)length) >> 1);
}

/**
 * @brief Part d'un écart selon un rapport de découpe : 32 bits hauts du produit signé de 2 × écart par
 *        le rapport (imul).
 * @param delta Écart.
 * @param ratio Rapport de clip_ratio.
 * @return La part.
 */
static int32_t clip_part(int32_t delta, int32_t ratio)
{
    return (int32_t)(((int64_t)mul32(delta, 2) * ratio) >> 32);
}

/**
 * @brief Pose un pixel du trait.
 * @param pen Teinte.
 * @param pixel Pixel de l'image.
 * @param shade Ombre courante (octet 1 : niveau).
 */
static void plot(const LinePen *pen, uint8_t *pixel, uint16_t shade)
{
    unsigned level = (unsigned)(shade >> 8);

    if (pen->type == FT_RENDER_COMMAND_FLAT_LINE) {
        *pixel = pen->color;
    } else if (pen->type == FT_RENDER_COMMAND_SHADED_LINE) {
        *pixel = pen->shade_row[level];
    } else {
        *pixel = pen->blend_table[(level << 8) | *pixel];
    }
}

/** @brief Trace un pixel d'une couleur de la table d'ombrage (voir ft_render_line.h). */
void ft_render_draw_shade_pixel(const FtRenderFlatTarget *target, const FtRenderCommandShadePixel *command,
                                const uint8_t *shade_table)
{
    int32_t x = command->point.x_fixed8;
    int32_t y = command->point.y_fixed8;

    /* Bornes en 256e de pixel : la dernière colonne et la dernière ligne comprises en entier. */
    if (x < target->clip_min_x * 256 || x > (target->clip_max_x + 1) * 256 - 1 || y < target->clip_min_y * 256 ||
        y > (target->clip_max_y + 1) * 256 - 1) {
        return;
    }
    target->pixels[(ptrdiff_t)(y >> 8) * target->pitch + (x >> 8)] =
        shade_table[((command->shade_row & 0xFFu) << 8) | ((command->shade_column >> 8) & 0xFFu)];
}

/** @brief Trace un trait (voir ft_render_line.h). */
void ft_render_draw_line(const FtRenderFlatTarget *target, const FtRenderCommandLine *command,
                         const uint8_t *shade_table, const uint8_t *blend_table)
{
    LinePen pen;
    int32_t x0 = command->ends[0].position.x_fixed8 >> 8;
    int32_t y0 = command->ends[0].position.y_fixed8 >> 8;
    int32_t x1 = command->ends[1].position.x_fixed8 >> 8;
    int32_t y1 = command->ends[1].position.y_fixed8 >> 8;
    int32_t shade_start = command->shade_start;
    int32_t shade_delta;
    int32_t ratio;
    int32_t part;
    int32_t width;
    int32_t height;
    int32_t major;
    int32_t minor;
    ptrdiff_t run_step;
    ptrdiff_t slice_step;
    uint16_t shade_step;
    uint16_t run;
    uint16_t fraction;
    uint16_t accumulator;
    uint16_t slices;
    uint16_t shade;
    uint8_t *pixel;
    int is_y_major;

    pen.type = command->type;
    pen.color = shade_table[((command->value & 0xFFu) << 8) | (((uint32_t)command->shade_start >> 8) & 0xFFu)];
    pen.blend_table = blend_table != NULL ? blend_table - ((uintptr_t)blend_table & 0xFFFFu) : NULL;
    if (pen.type == FT_RENDER_COMMAND_BLENDED_LINE && pen.blend_table == NULL) {
        return;
    }

    /* De gauche à droite : l'ombre suit l'extrémité. */
    if (x0 > x1) {
        int32_t swap = x0;

        x0 = x1;
        x1 = swap;
        swap = y0;
        y0 = y1;
        y1 = swap;
        shade_start = command->shade_end;
        shade_delta = command->shade_start - command->shade_end;
    } else {
        shade_delta = command->shade_end - command->shade_start;
    }

    /* Type 12 : la ligne vient de l'ombre de départ (avant découpe), dont l'octet 1 est remplacé par la
     * ligne de value et l'octet bas par le niveau de chaque pixel. */
    pen.shade_row = shade_table + (((uint32_t)shade_start & 0xFFFF0000u) | ((command->value & 0xFFu) << 8));

    /* Découpe (le trait abandonné dès qu'il est entièrement hors d'un bord). */
    if (x0 < target->clip_min_x) {
        if (x1 < target->clip_min_x) {
            return;
        }
        ratio = clip_ratio(x1 - target->clip_min_x + 1, x1 - x0 + 1);
        y0 += (y1 - y0) - clip_part(y1 - y0, ratio);
        x0 = target->clip_min_x;
        part = clip_part(shade_delta, ratio);
        shade_start = shade_start + shade_delta - part;
        shade_delta = part;
    }
    if (x1 > target->clip_max_x) {
        if (x0 > target->clip_max_x) {
            return;
        }
        ratio = clip_ratio(target->clip_max_x - x0 + 1, x1 - x0 + 1);
        y1 = clip_part(y1 - y0, ratio) + y0;
        x1 = target->clip_max_x;
        shade_delta = clip_part(shade_delta, ratio);
    }
    if (y0 <= y1) {
        if (y1 > target->clip_max_y) {
            if (y0 > target->clip_max_y) {
                return;
            }
            ratio = clip_ratio(target->clip_max_y - y0 + 1, y1 - y0 + 1);
            x1 = clip_part(x1 - x0, ratio) + x0;
            y1 = target->clip_max_y;
            shade_delta = clip_part(shade_delta, ratio);
        }
        if (y0 < target->clip_min_y) {
            if (y1 < target->clip_min_y) {
                return;
            }
            ratio = clip_ratio(y1 - target->clip_min_y + 1, y1 - y0 + 1);
            x0 = x1 - clip_part(x1 - x0, ratio);
            y0 = target->clip_min_y;
            part = clip_part(shade_delta, ratio);
            shade_start = shade_start + shade_delta - part;
            shade_delta = part;
        }
    } else {
        if (y0 > target->clip_max_y) {
            if (y1 > target->clip_max_y) {
                return;
            }
            ratio = clip_ratio(target->clip_max_y - y1 + 1, y0 - y1 + 1);
            x0 = x1 - clip_part(x1 - x0, ratio);
            y0 = target->clip_max_y;
            part = clip_part(shade_delta, ratio);
            shade_start = shade_start + shade_delta - part;
            shade_delta = part;
        }
        if (y1 < target->clip_min_y) {
            if (y0 < target->clip_min_y) {
                return;
            }
            ratio = clip_ratio(y0 - target->clip_min_y + 1, y0 - y1 + 1);
            x1 = x0 + clip_part(x1 - x0, ratio);
            y1 = target->clip_min_y;
            shade_delta = clip_part(shade_delta, ratio);
        }
    }

    /* Tranches : longueur, fraction (16 bits) et nombre, puis pas de l'ombre sur l'axe long. */
    pixel = target->pixels + (ptrdiff_t)y0 * target->pitch + x0;
    width = x1 - x0 + 1;
    height = y1 - y0;
    if (height >= 0) {
        height += 1;
        run_step = target->pitch;
    } else {
        height = -height + 1;
        run_step = -(ptrdiff_t)target->pitch;
    }
    is_y_major = width <= height;
    major = is_y_major ? height : width;
    minor = is_y_major ? width : height;
    shade_step = (uint16_t)(shade_delta / major);
    run = (uint16_t)((uint16_t)major / (uint16_t)minor);
    fraction = (uint16_t)((((uint32_t)((uint16_t)major % (uint16_t)minor)) << 16) / (uint16_t)minor);
    slices = (uint16_t)minor;
    if (is_y_major) {
        slice_step = 1;
    } else {
        slice_step = run_step;
        run_step = 1;
    }
    accumulator = 0x7FFF;
    shade = (uint16_t)shade_start;
    do {
        uint16_t count;

        accumulator = (uint16_t)(accumulator + fraction);
        if (accumulator < fraction) {
            plot(&pen, pixel, shade);
            shade = (uint16_t)(shade + shade_step);
            pixel += run_step;
        }
        for (count = run; count != 0; --count) {
            plot(&pen, pixel, shade);
            shade = (uint16_t)(shade + shade_step);
            pixel += run_step;
        }
        pixel += slice_step;
    } while (--slices != 0);
}
