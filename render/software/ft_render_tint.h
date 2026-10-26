/**
 * @file ft_render_tint.h
 * @brief Tracés qui teintent l'image 8 bits : un pixel (commande de type 2) et un triangle (commande
 * de type 19, ombre portée).
 *
 * Origine : FUN_WIN.EXE, noyaux du rastériseur `ft_raster_command_2` (0x004538C0) et
 * `ft_raster_draw_command_19` (0x00454730). Chaque pixel touché prend
 * tint_table[ligne × 256 + couleur à l'écran].
 */
#ifndef FT_RENDER_TINT_H
#define FT_RENDER_TINT_H

#include <stdint.h>

#include "render/software/ft_render_flat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Teinte un pixel (commande de type 2).
 * @param target Image et rectangle de découpe.
 * @param x_fixed8 Abscisse en 256e de pixel.
 * @param y_fixed8 Ordonnée en 256e de pixel.
 * @param tint_table Table de teinte (64 Ko ; seuls ses 16 bits hauts d'adresse comptent).
 * @param tint_row Octet bas : ligne de la table.
 * @note Origine : 0x004538C0. Rien n'est tracé hors du rectangle de découpe.
 */
void ft_render_tint_pixel(const FtRenderFlatTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                          const uint8_t *tint_table, uint32_t tint_row);

/**
 * @brief Teinte un triangle (commande de type 19).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets dans n'importe quel ordre, en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param tint_table Table de teinte (64 Ko ; seuls ses 16 bits hauts d'adresse comptent).
 * @param tint_row Octet bas : ligne de la table.
 * @note Origine : 0x00454730. Les bords avancent en 65536e de pixel ; la dernière ligne et la
 * dernière colonne d'un triangle ne sont pas tracées. Rien n'est tracé si une abscisse sort de
 * ±0x7D0000 ou si l'ordonnée du bas dépasse 0x7D0000.
 */
void ft_render_tint_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const uint8_t *tint_table,
                             uint32_t tint_row);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TINT_H */
