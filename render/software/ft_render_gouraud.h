/**
 * @file ft_render_gouraud.h
 * @brief Triangle dégradé (commande de type 16), en C, à l'identique du noyau d'origine.
 *
 * Origine : FUN_WIN.EXE, noyau du rastériseur `ft_raster_command_16` (bloc 0x00452930-0x0045390C).
 */
#ifndef FT_RENDER_GOURAUD_H
#define FT_RENDER_GOURAUD_H

#include <stdint.h>

#include "render/ft_render_primitives.h"
#include "render/software/ft_render_flat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Trace un triangle dégradé (commande de type 16).
 * @param target Image et rectangle de découpe.
 * @param command Commande.
 * @param shade_table Table d'ombrage de la liste.
 */
void ft_render_draw_shaded_triangle(const FtRenderFlatTarget *target, const FtRenderCommandShadedTriangle *command,
                                    const uint8_t *shade_table);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_GOURAUD_H */
