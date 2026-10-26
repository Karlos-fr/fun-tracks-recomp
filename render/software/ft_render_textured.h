/**
 * @file ft_render_textured.h
 * @brief Triangles texturés sans perspective dans une image 8 bits : opaque (commande de type 17)
 * et translucide (type 18).
 *
 * Origine : FUN_WIN.EXE, `ft_raster_draw_command_17` (0x00452930) et ses noyaux : préparation des
 * gradients de texture (0x005D7000), parcours des bords avec et sans découpe (0x005D7210 à
 * 0x005D7A7D) et lignes texturées (0x00455AD8).
 */
#ifndef FT_RENDER_TEXTURED_H
#define FT_RENDER_TEXTURED_H

#include <stdint.h>

#include "render/software/ft_render_flat.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Trace un triangle texturé opaque (commande de type 17).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets, en 256e de texel : u0, v0, u1, v1, u2, v2.
 * @param texture_page Page de texture de 256 × 256 octets ; seuls les 16 bits hauts de l'adresse
 * comptent (pages alignées sur 64 Ko).
 * @note Origine : 0x00452930. La texture s'applique linéairement à l'écran ; chaque ligne est
 * tracée de droite à gauche depuis le bord droit, la colonne de celui-ci exclue.
 */
void ft_render_draw_textured_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const int32_t uv[6],
                                      const uint8_t *texture_page);

/**
 * @brief Trace un triangle texturé translucide (commande de type 18).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets, en 256e de texel : u0, v0, u1, v1, u2, v2.
 * @param texture_page Page de texture (seuls les 16 bits hauts de l'adresse comptent).
 * @param blend_table Table de mélange de 64 Ko (seuls les 16 bits hauts de l'adresse comptent) :
 * l'écran prend blend_table[texel × 256 + couleur à l'écran].
 * @note Origine : 0x00450090. Mêmes bords et mêmes pixels que le type 17.
 */
void ft_render_draw_blended_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], const int32_t uv[6],
                                     const uint8_t *texture_page, const uint8_t *blend_table);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURED_H */
