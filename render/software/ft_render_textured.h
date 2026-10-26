/**
 * @file ft_render_textured.h
 * @brief Triangles texturés sans perspective dans une image 8 bits : opaque (commande de type 17),
 * translucide (type 18) et sprite tourné (type 7, deux triangles de type 18).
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

/**
 * @brief Trace un triangle texturé opaque à coordonnées sur 14 bits (commande de type 22).
 * @param target Image et rectangle de découpe.
 * @param xy Sommets en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param uv Coordonnées de texture des sommets ; seuls leurs 14 bits bas comptent, en 64e de texel.
 * @param texture_page Page de texture (seuls les 16 bits hauts de l'adresse comptent).
 * @note Origine : 0x00452180. Comme le type 17 avec (uv & 0x3FFF) << 2.
 */
void ft_render_draw_masked_textured_triangle(const FtRenderFlatTarget *target, const int32_t xy[6],
                                             const int32_t uv[6], const uint8_t *texture_page);

/**
 * @brief Trace un sprite tourné et mis à l'échelle (commande de type 7) : deux triangles de type 18.
 * @param target Image et rectangle de découpe.
 * @param half_delta Demi-largeur et demi-hauteur du sprite, avant la matrice.
 * @param texture_rectangle Bords du sprite dans la page : gauche, haut, droite, bas (256e de texel).
 * @param matrix Matrice 2 × 2 en virgule fixe 16 bits (m0, m1, m2, m3).
 * @param center_x_fixed8 Centre à l'écran, abscisse en 256e de pixel.
 * @param center_y_fixed8 Centre à l'écran, ordonnée en 256e de pixel.
 * @param texture_page Page de texture.
 * @param blend_table Table de mélange.
 * @note Origine : 0x00455778. Coin haut gauche : centre − demi-tailles × matrice ; les autres coins
 * ajoutent la largeur (u) et la hauteur (v) de la texture passées par la matrice.
 */
void ft_render_draw_sprite_quad(const FtRenderFlatTarget *target, const int32_t half_delta[2],
                                const int32_t texture_rectangle[4], const int32_t matrix[4], int32_t center_x_fixed8,
                                int32_t center_y_fixed8, const uint8_t *texture_page, const uint8_t *blend_table);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_TEXTURED_H */
