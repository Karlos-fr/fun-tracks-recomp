/**
 * @file menu_scroll.h
 * @brief Défilement des pages du menu trop hautes pour l'écran de 200 lignes (ajout de la recomp,
 * docs/WIDESCREEN_PLAN.md, étape 1).
 *
 * Les menus sont dessinés en 320 × 200 ; en 3D, leur image est plus haute (menu_canvas.h) et les
 * lignes d'une page descendent jusqu'au bas de l'écran. Une page dont les lignes (19 pixels chacune,
 * sous la première) dépassent la place n'en montre qu'une partie, qui suit l'entrée choisie. S'il
 * reste des lignes cachées au-dessus, la première case de la place montre une flèche vers le haut et
 * les lignes descendent d'une case ; s'il en reste au-dessous, la dernière case montre une flèche vers
 * le bas (docs/MENU_PLAN.md, étape 2) : les flèches ne débordent ni sur le titre ni sur les lignes. Une
 * page qui tient garde exactement son affichage d'origine.
 */
#ifndef FUNTRACKS_MENU_SCROLL_H
#define FUNTRACKS_MENU_SCROLL_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Hauteur d'une ligne de page, en pixels. */
#define FT_MENU_SCROLL_ROW_HEIGHT 19

/**
 * @brief Nombre de cases de la place des lignes de la page (toutes ses entrées si elle tient) : entrées
 *        affichées et flèches.
 * @param page Page du menu.
 * @return Le nombre de cases.
 */
int32_t ft_menu_scroll_visible_count(const FtMenuObjectRecord *page);

/**
 * @brief Fait suivre l'entrée choisie de la page (page->selected_item) par la partie affichée.
 * @param page Page affichée.
 * @return Non nul si la partie affichée a changé (la page est à redessiner).
 */
int ft_menu_scroll_update(const FtMenuObjectRecord *page);

/**
 * @brief Indique si une entrée est dans la partie affichée de la page.
 * @param page Page du menu.
 * @param index Rang de l'entrée.
 * @return Non nul si l'entrée est affichée.
 */
int ft_menu_scroll_is_visible(const FtMenuObjectRecord *page, int32_t index);

/**
 * @brief Décalage vertical des entrées de la page, en pixels : la première affichée prend la première case,
 *        ou la deuxième sous la flèche du haut.
 * @param page Page du menu.
 * @return Le décalage (0 sans défilement).
 */
int32_t ft_menu_scroll_offset(const FtMenuObjectRecord *page);

/**
 * @brief Dessine les flèches des lignes cachées (au-dessus, au-dessous) dans l'image du menu.
 * @param page Page affichée.
 * @param framebuffer Bande du jeu dans l'image du menu, une couleur de palette par octet.
 * @param width Octets d'une ligne de l'image (menu_canvas.h).
 * @param height Hauteur de l'image en pixels.
 * @param lookup Table de couleurs des textes (table[texel × 256 + pixel à l'écran]).
 */
void ft_menu_scroll_draw_arrows(const FtMenuObjectRecord *page, uint8_t *framebuffer, int32_t width,
                                int32_t height, const uint8_t *lookup);

/**
 * @brief Pose la flèche des menus dans une image à part (pages de réglages, settings_pages.h), dans
 *        ses propres couleurs, et marque ses pixels.
 * @param pixels Image, une couleur de palette par octet.
 * @param mask Reçoit 1 sous chaque pixel posé (même taille que l'image).
 * @param pitch Octets d'une ligne de l'image.
 * @param height Hauteur de l'image en pixels.
 * @param center_x Colonne du milieu de la flèche.
 * @param center_y Ligne du milieu de la flèche.
 * @param is_down Non nul pour la flèche vers le bas.
 */
void ft_menu_scroll_draw_arrow_at(uint8_t *pixels, uint8_t *mask, int32_t pitch, int32_t height, int32_t center_x,
                                  int32_t center_y, int is_down);

#ifdef __cplusplus
}
#endif

#endif
