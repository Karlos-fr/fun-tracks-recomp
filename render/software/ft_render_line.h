/**
 * @file ft_render_line.h
 * @brief Pixel d'une couleur (commande de type 1) et traits (types 11, 12 et 13), en C, à l'identique
 * des noyaux d'origine.
 *
 * Origine : FUN_WIN.EXE, noyaux du rastériseur `ft_raster_command_1`, `ft_raster_command_11`,
 * `ft_raster_command_12` et `ft_raster_command_13`. Les trois traits ont le même tracé ; seule la
 * couleur d'un pixel change (voir FtRenderCommandLine).
 */
#ifndef FT_RENDER_LINE_H
#define FT_RENDER_LINE_H

#include <stdint.h>

#include "render/ft_render_primitives.h"
#include "render/software/ft_render_flat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Trace un pixel d'une couleur de la table d'ombrage (commande de type 1).
 * @param target Image et rectangle de découpe.
 * @param command Commande.
 * @param shade_table Table d'ombrage de la liste.
 */
void ft_render_draw_shade_pixel(const FtRenderFlatTarget *target, const FtRenderCommandShadePixel *command,
                                const uint8_t *shade_table);

/**
 * @brief Trace un trait (commande de type 11, 12 ou 13).
 * @param target Image et rectangle de découpe.
 * @param command Commande.
 * @param shade_table Table d'ombrage de la liste (types 11 et 12).
 * @param blend_table Table de mélange désignée par la commande (type 13) ; NULL : rien n'est tracé.
 */
void ft_render_draw_line(const FtRenderFlatTarget *target, const FtRenderCommandLine *command,
                         const uint8_t *shade_table, const uint8_t *blend_table);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_LINE_H */
