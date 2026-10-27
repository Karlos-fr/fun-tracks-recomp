/**
 * @file menu_scroll.h
 * @brief Défilement des pages du menu trop hautes pour l'écran de 200 lignes (ajout de la recomp,
 * docs/WIDESCREEN_PLAN.md, étape 1).
 *
 * Les menus sont toujours en 320 × 200. Une page dont les lignes (19 pixels chacune, sous la
 * première) dépassent le bas de l'écran n'en montre qu'une partie, qui suit l'entrée choisie ; une
 * flèche au-dessus et une au-dessous signalent les lignes cachées. Une page qui tient garde
 * exactement son affichage d'origine.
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
 * @brief Nombre d'entrées de la page qui tiennent à l'écran (toutes si la page tient).
 * @param page Page du menu.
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
 */
int ft_menu_scroll_is_visible(const FtMenuObjectRecord *page, int32_t index);

/**
 * @brief Décalage vertical des entrées de la page, en pixels (0 sans défilement).
 * @param page Page du menu.
 */
int32_t ft_menu_scroll_offset(const FtMenuObjectRecord *page);

/**
 * @brief Dessine les flèches des lignes cachées (au-dessus, au-dessous) dans l'image du menu.
 * @param page Page affichée.
 * @param framebuffer Image du menu, une couleur de palette par octet.
 * @param width Largeur de l'image (pitch) en pixels.
 * @param height Hauteur de l'image en pixels.
 * @param lookup Table de couleurs des textes (table[texel × 256 + pixel à l'écran]).
 */
void ft_menu_scroll_draw_arrows(const FtMenuObjectRecord *page, uint8_t *framebuffer, int32_t width,
                                int32_t height, const uint8_t *lookup);

#ifdef __cplusplus
}
#endif

#endif
