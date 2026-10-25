/**
 * @file ft_render_sprite.h
 * @brief Copie d'un sprite (rectangle d'une page de texture) dans une image 8 bits.
 *
 * Origine : FUN_WIN.EXE 0x00465CE5 (noyau assembleur de copie, chemin sans transformation),
 * appelé par RasterizeCurrentSoftwareRendererResource 0x004574A0 : polices, compteurs, cadres de
 * l'interface et des menus. Chaque pixel copié passe par la table de mélange active :
 * pixel = table[texel × 256 + pixel à l'écran], ce qui fait la transparence (texel 0 laissé
 * passer) et la translucidité. La source est une page de texture : 256 octets par ligne.
 */
#ifndef FT_RENDER_SPRITE_H
#define FT_RENDER_SPRITE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Image où copier et rectangle de découpe (bornes gauche et haute comprises, droite et basse exclues). */
typedef struct FtRenderSpriteTarget {
    uint8_t *pixels; /**< Premier pixel de l'image. */
    int32_t pitch;   /**< Octets d'une ligne de l'image. */
    int32_t left;    /**< Première colonne visible. */
    int32_t top;     /**< Première ligne visible. */
    int32_t right;   /**< Colonne qui suit la dernière visible. */
    int32_t bottom;  /**< Ligne qui suit la dernière visible. */
} FtRenderSpriteTarget;

/** Sprite : rectangle d'une page, point d'accroche et table de mélange. */
typedef struct FtRenderSpriteSource {
    int32_t hotspot_x_fixed8; /**< Point d'accroche, en 256e de pixel (retiré de la position). */
    int32_t hotspot_y_fixed8; /**< Point d'accroche vertical. */
    int32_t left_fixed8;      /**< Colonne de gauche dans la page, en 256e de texel. */
    int32_t top_fixed8;       /**< Ligne du haut dans la page, en 256e de texel. */
    int32_t right_fixed8;     /**< Colonne de droite (exclue). */
    int32_t bottom_fixed8;    /**< Ligne du bas (exclue). */
    const uint8_t *page;      /**< Page de texture (lignes de 256 octets). */
    const uint8_t *blend_table; /**< Table de mélange de 64 Ko (seuls ses 16 bits hauts comptent). */
} FtRenderSpriteSource;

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
                           const FtRenderSpriteSource *source);

/**
 * @brief Copie un sprite tourné ou mis à l'échelle (deux triangles texturés), découpé à l'image.
 * @param target Image et rectangle de découpe.
 * @param x_fixed8 Position du point d'accroche, en 256e de pixel.
 * @param y_fixed8 Position verticale.
 * @param source Sprite.
 * @param matrix Matrice 2 × 2 en 65536e : x' = x·m0 + y·m2, y' = x·m1 + y·m3 (rotation et
 * échelle du jeu : cosinus, sinus, sinus, cosinus).
 * @note Origine : noyau 0x00468DA0 et tracé des triangles 0x0045CB80 (render/software/
 * ft_render_rotated_sprite.c).
 */
void ft_render_blit_rotated_sprite(const FtRenderSpriteTarget *target, int32_t x_fixed8, int32_t y_fixed8,
                                   const FtRenderSpriteSource *source, const int32_t matrix[4]);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_SPRITE_H */
