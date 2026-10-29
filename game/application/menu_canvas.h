/**
 * @file menu_canvas.h
 * @brief Recomp (docs/MENU_PLAN.md) : image des menus plus grande en 3D.
 *
 * Origine : aucune ; ajout de la recomp. Le jeu dessine ses menus en 320 × 200. En 3D, l'image des
 * menus devient 640 × 480, à la même échelle à l'écran (toute la zone 4:3 d'un jeu en 640 × 480) : la
 * bande de 320 × 200 du jeu est au milieu, avec une marge de 160 colonnes à gauche et à droite et de
 * 140 lignes en haut et en bas. Les images des menus sont allouées à la grande taille ; les pointeurs
 * que le jeu connaît visent le début de leur bande, et ses lignes ont la longueur de l'image
 * (ft_menu_canvas_pitch) : tout ce que le jeu trace à des places fixes tombe au même endroit qu'avant.
 * Seules les pages (leurs listes, en bas ; les lignes longues des options graphiques, sur les côtés) et
 * la course de démo en fond prennent les marges. Le moteur logiciel garde 320 × 200 (marges nulles).
 */
#ifndef FUNTRACKS_MENU_CANVAS_H
#define FUNTRACKS_MENU_CANVAS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Largeur de la bande du jeu. */
#define FT_MENU_CANVAS_BAND_WIDTH 320
/** Hauteur de la bande du jeu. */
#define FT_MENU_CANVAS_BAND_HEIGHT 200
/** Marges en 3D : à gauche et à droite, en haut et en bas. */
#define FT_MENU_CANVAS_MARGIN_X 160
#define FT_MENU_CANVAS_MARGIN 140

/**
 * @brief Alloue une image des menus à la grande taille, effacée, et la confie à owner, qui reçoit le
 *        début de sa bande ; owner suit ensuite les changements de taille (ft_menu_canvas_set_tall).
 * @param owner Pointeur du jeu sur l'image (au plus deux images).
 */
void ft_menu_canvas_allocate(uint8_t **owner);

/**
 * @brief Libère une image allouée par ft_menu_canvas_allocate.
 * @param owner Pointeur du jeu sur l'image ; remis à NULL.
 */
void ft_menu_canvas_free(uint8_t **owner);

/**
 * @brief Choisit la taille de l'image affichée : grande dans les pages des menus avec un moteur 3D,
 *        celle du jeu sinon (logiciel, vidéo d'introduction, chargements). Un changement replace les
 *        bandes des images (pointeurs du jeu mis à jour), les efface, demande de redessiner la page et
 *        recrée les surfaces d'affichage à la nouvelle taille.
 * @param is_tall Non nul pour la grande image.
 */
void ft_menu_canvas_set_tall(int is_tall);

/**
 * @brief Revient à l'image du jeu sans recréer l'affichage : le réglage du mode d'affichage
 *        (configure_current_display_mode.c) le recrée lui-même à la taille du jeu.
 */
void ft_menu_canvas_reset(void);

/**
 * @brief Marge en service en haut et en bas de la bande.
 * @return FT_MENU_CANVAS_MARGIN avec la grande image, 0 sinon.
 */
int32_t ft_menu_canvas_margin(void);

/**
 * @brief Marge en service à gauche et à droite de la bande.
 * @return FT_MENU_CANVAS_MARGIN_X avec la grande image, 0 sinon.
 */
int32_t ft_menu_canvas_margin_x(void);

/**
 * @brief Octets d'une ligne des images des menus (largeur de l'image affichée).
 * @return 640 avec la grande image, 320 sinon.
 */
int32_t ft_menu_canvas_pitch(void);

/**
 * @brief Hauteur de l'image affichée.
 * @return 200 plus deux marges.
 */
int32_t ft_menu_canvas_height(void);

/**
 * @brief Efface une image des menus en entier (bande et marges).
 * @param band Début de sa bande.
 */
void ft_menu_canvas_clear(uint8_t *band);

/**
 * @brief Coin haut gauche de l'image affichée (marges comprises).
 * @param band Début de la bande.
 * @return Premier pixel de l'image affichée.
 */
uint8_t *ft_menu_canvas_top(uint8_t *band);

/**
 * @brief Ordonnée d'une ligne de la bande dans l'image affichée.
 * @param band_y Ligne dans la bande.
 * @return Ligne dans l'image affichée.
 */
int32_t ft_menu_canvas_image_y(int32_t band_y);

/**
 * @brief Recopie une image de 320 × 200 (lignes de 320 octets) dans la bande d'une image des menus.
 * @param band Début de la bande.
 * @param source Image du jeu.
 */
void ft_menu_canvas_copy_band(uint8_t *band, const uint8_t *source);

#ifdef __cplusplus
}
#endif

#endif
