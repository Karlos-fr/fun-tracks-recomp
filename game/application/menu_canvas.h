/**
 * @file menu_canvas.h
 * @brief Recomp (docs/MENU_PLAN.md) : image des menus plus haute en 3D.
 *
 * Origine : aucune ; ajout de la recomp. Le jeu dessine ses menus en 320 × 200. En 3D, l'image des
 * menus devient 320 × 480, à la même échelle à l'écran (toute la hauteur d'un jeu en 640 × 480) : la
 * bande de 200 lignes du jeu est au milieu, avec une marge de 140 lignes au-dessus et au-dessous. Les
 * images des menus sont allouées à la taille haute ; leurs pointeurs, ceux que le jeu connaît, visent
 * le début de la bande : tout ce que le jeu trace à des places fixes tombe au même endroit qu'avant.
 * Seules les listes d'entrées des pages (menu_scroll.h) descendent dans la marge du bas. Le moteur
 * logiciel garde 320 × 200 (marge nulle).
 */
#ifndef FUNTRACKS_MENU_CANVAS_H
#define FUNTRACKS_MENU_CANVAS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Largeur des images des menus. */
#define FT_MENU_CANVAS_WIDTH 320
/** Hauteur de la bande du jeu. */
#define FT_MENU_CANVAS_BAND_HEIGHT 200
/** Marge au-dessus et au-dessous de la bande, en 3D. */
#define FT_MENU_CANVAS_MARGIN 140

/**
 * @brief Alloue une image des menus à la taille haute, effacée.
 * @return Le début de sa bande (pointeur à donner au jeu), ou NULL faute de mémoire.
 */
uint8_t *ft_menu_canvas_allocate(void);

/**
 * @brief Libère une image allouée par ft_menu_canvas_allocate.
 * @param band Début de sa bande, ou NULL.
 */
void ft_menu_canvas_free(uint8_t *band);

/**
 * @brief Choisit la taille de l'image affichée : haute dans les pages des menus avec un moteur 3D,
 *        celle du jeu sinon (logiciel, vidéo d'introduction, chargements). Un changement recrée les
 *        surfaces d'affichage à la nouvelle hauteur.
 * @param is_tall Non nul pour l'image haute.
 */
void ft_menu_canvas_set_tall(int is_tall);

/**
 * @brief Revient à l'image du jeu sans recréer l'affichage : le réglage du mode d'affichage
 *        (configure_current_display_mode.c) le recrée lui-même à la taille du jeu.
 */
void ft_menu_canvas_reset(void);

/**
 * @brief Marge en service au-dessus et au-dessous de la bande.
 * @return FT_MENU_CANVAS_MARGIN avec l'image haute, 0 sinon.
 */
int32_t ft_menu_canvas_margin(void);

/**
 * @brief Hauteur de l'image affichée.
 * @return 200 plus deux marges.
 */
int32_t ft_menu_canvas_height(void);

/**
 * @brief Efface une image des menus dans toute sa hauteur (bande et marges).
 * @param band Début de sa bande.
 */
void ft_menu_canvas_clear(uint8_t *band);

/**
 * @brief Début de l'image affichée (marge du haut comprise).
 * @param band Début de la bande.
 * @return Première ligne de l'image affichée.
 */
uint8_t *ft_menu_canvas_top(uint8_t *band);

/**
 * @brief Ordonnée d'une ligne de la bande dans l'image affichée.
 * @param band_y Ligne dans la bande.
 * @return Ligne dans l'image affichée.
 */
int32_t ft_menu_canvas_image_y(int32_t band_y);

#ifdef __cplusplus
}
#endif

#endif
