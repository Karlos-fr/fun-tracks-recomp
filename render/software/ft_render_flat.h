/**
 * @file ft_render_flat.h
 * @brief Tracés d'une seule couleur dans une image 8 bits : remplissage d'un rectangle (commande
 * de type 0) et triangle (commande de type 15).
 *
 * Origine : FUN_WIN.EXE, noyaux du rastériseur `ft_raster_command_0` (0x00454678, fond d'une vue)
 * et `ft_raster_command_15` (0x004507C3, aiguille de la jauge de vitesse, faces d'une couleur des
 * voitures). La couleur vient de la table d'ombrage de la liste de commandes :
 * table[ligne × 256 + colonne] (ft_render_flat_shade_color).
 */
#ifndef FT_RENDER_FLAT_H
#define FT_RENDER_FLAT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Image où tracer et rectangle de découpe, bornes comprises. */
typedef struct FtRenderFlatTarget {
    uint8_t *pixels;    /**< Premier pixel de l'image. */
    int32_t pitch;      /**< Octets d'une ligne de l'image. */
    int32_t clip_min_x; /**< Première colonne visible. */
    int32_t clip_min_y; /**< Première ligne visible. */
    int32_t clip_max_x; /**< Dernière colonne visible. */
    int32_t clip_max_y; /**< Dernière ligne visible. */
} FtRenderFlatTarget;

/**
 * @brief Couleur d'une commande d'une couleur, lue dans la table d'ombrage.
 * @param shade_table Table d'ombrage de la liste (64 Ko).
 * @param shade_row Octet bas : ligne de la table (la couleur).
 * @param shade_column Octet 1 : colonne de la table (le niveau d'ombre).
 * @return La couleur de palette.
 * @note Origine : 0x00450B14 (type 15) ; le type 0 ajoute aussi l'octet 3 de shade_column à
 * l'adresse (ft_render_fill_shade_color).
 */
uint8_t ft_render_flat_shade_color(const uint8_t *shade_table, uint32_t shade_row, uint32_t shade_column);

/**
 * @brief Couleur d'une commande de remplissage (type 0), lue dans la table d'ombrage.
 * @param shade_table Table d'ombrage de la liste.
 * @param shade_row Octet bas : ligne de la table.
 * @param shade_column_fixed8 Octet 1 : colonne ; l'octet 3 s'ajoute à l'adresse (nul dans le jeu).
 * @return La couleur de palette. Origine : 0x00454678.
 */
uint8_t ft_render_fill_shade_color(const uint8_t *shade_table, uint32_t shade_row, uint32_t shade_column_fixed8);

/**
 * @brief Remplit tout le rectangle de découpe d'une couleur (commande de type 0).
 * @param target Image et rectangle.
 * @param color Couleur de palette.
 * @note Origine : 0x00454678. L'original boucle sans fin sur un rectangle de moins de 16
 * colonnes ; ici il est rempli.
 */
void ft_render_fill_clip_rectangle(const FtRenderFlatTarget *target, uint8_t color);

/**
 * @brief Trace un triangle d'une couleur (commande de type 15), découpé au rectangle.
 * @param target Image et rectangle.
 * @param xy Sommets dans n'importe quel ordre, en 256e de pixel : x0, y0, x1, y1, x2, y2.
 * @param color Couleur de palette.
 * @note Origine : 0x004507C3. Les arêtes avancent en 65536e de pixel ; les pentes viennent de
 * la table des inverses du rastériseur (65536 / (n + 1) - 1). Rien n'est tracé si le triangle
 * fait plus de 15 000 lignes ; les abscisses sont ramenées entre -32 000 et 32 000.
 */
void ft_render_draw_flat_triangle(const FtRenderFlatTarget *target, const int32_t xy[6], uint8_t color);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_FLAT_H */
