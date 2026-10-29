/**
 * @file options_3dfx_menu.h
 * @brief Recomp (docs/3DFX_PLAN.md, étape 8) : sous-menu 3DFX, une page en capsules qui règle les
 *        différences de l'édition 3dfx de 1997, une par ligne, et un préréglage pour toutes.
 *
 * Origine : aucune ; ajout de la recomp. Ouvert par l'entrée 3DFX de la page OPTIONS (en 3D) :
 * - PRÉRÉGLAGE : ORIGINAL (toutes les lignes du jeu) ou 3DFX (toutes celles du 3dfx, plus le filtrage
 *   lissé sans mipmaps de la carte Voodoo) ; il montre PERSONNALISÉ quand les lignes diffèrent ;
 * - EFFETS, DÉCOR, PLUIE, OMBRES, COULEURS : un réglage chacune (ft_render_options.h).
 * Haut et bas changent de ligne, gauche et droite la valeur, Échap (ou B) ferme la page. Les
 * réglages s'appliquent au prochain chargement d'une course pour EFFETS et DÉCOR, tout de suite pour
 * les autres.
 */
#ifndef FUNTRACKS_APPLICATION_OPTIONS_3DFX_MENU_H
#define FUNTRACKS_APPLICATION_OPTIONS_3DFX_MENU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Dit si la page 3DFX est ouverte (elle prend les touches des menus).
 * @return 1 si oui, 0 sinon.
 */
int ft_options_3dfx_menu_is_open(void);

/** @brief Ouvre la page 3DFX sur sa première ligne. */
void ft_options_3dfx_menu_open(void);

/**
 * @brief Rappel de l'entrée 3DFX de la page OPTIONS (table des rappels des entrées des menus).
 * @param argument Argument de l'entrée (inutilisé).
 * @param code 6 à la validation de l'entrée.
 */
void __cdecl ft_options_3dfx_menu_callback(int32_t argument, unsigned char code);

/**
 * @brief Avance et dessine la page ouverte sur l'image des menus (après la page, comme les panneaux
 *        des joueurs).
 */
void ft_options_3dfx_menu_update(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_OPTIONS_3DFX_MENU_H */
