/**
 * @file settings_menu.h
 * @brief Recomp : pages de réglages dans les menus (settings_pages.h), en 3D.
 *
 * Origine : aucune ; ajout de la recomp. La page OPTIONS D'AFFICHAGE commune s'ouvre à la place de la
 * page d'origine quand celle-ci s'affiche (Échap revient à la page OPTIONS par le moteur des menus) ;
 * les entrées ATMOSPHÈRE et 3DFX de la page OPTIONS ouvrent leur sous-page. Le moteur logiciel garde
 * la page d'origine du jeu.
 */
#ifndef FUNTRACKS_APPLICATION_SETTINGS_MENU_H
#define FUNTRACKS_APPLICATION_SETTINGS_MENU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Dit si une page de réglages est ouverte (elle prend les touches des menus et remplace la
 *        page).
 * @return 1 si oui, 0 sinon.
 */
int ft_settings_menu_is_open(void);

/**
 * @brief Rappel de l'entrée ATMOSPHÈRE de la page OPTIONS (table des rappels des entrées).
 * @param argument Argument de l'entrée, inutilisé.
 * @param code 6 à la validation de l'entrée.
 */
void __cdecl ft_settings_menu_atmosphere_callback(int32_t argument, unsigned char code);

/**
 * @brief Rappel de l'entrée 3DFX de la page OPTIONS (table des rappels des entrées).
 * @param argument Argument de l'entrée, inutilisé.
 * @param code 6 à la validation de l'entrée.
 */
void __cdecl ft_settings_menu_3dfx_callback(int32_t argument, unsigned char code);

/** @brief Avance et dessine la page ouverte sur l'image des menus (ouvre la page OPTIONS D'AFFICHAGE). */
void ft_settings_menu_update(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_SETTINGS_MENU_H */
