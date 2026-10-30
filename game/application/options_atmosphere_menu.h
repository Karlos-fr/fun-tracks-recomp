/**
 * @file options_atmosphere_menu.h
 * @brief Recomp : sous-menu ATMOSPHÈRE de la page OPTIONS (docs/SKY_PLAN.md, étape 4) : météo ajoutée,
 *        météo sur la caméra, impacts de pluie, moment de la journée et ciel du rendu 3D.
 *
 * Origine : aucune ; ajout de la recomp. Page en capsules comme le sous-menu 3DFX : haut et bas
 * choisissent la ligne, gauche et droite (ou Entrée) changent sa valeur, Échap revient aux options.
 * Une ligne sans effet avec les autres réglages (le ciel sans l'éclairage dynamique...) est grisée.
 */
#ifndef FUNTRACKS_APPLICATION_OPTIONS_ATMOSPHERE_MENU_H
#define FUNTRACKS_APPLICATION_OPTIONS_ATMOSPHERE_MENU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Dit si la page ATMOSPHÈRE est ouverte (elle prend les touches des menus et remplace la page).
 * @return 1 si oui, 0 sinon.
 */
int ft_options_atmosphere_menu_is_open(void);

/**
 * @brief Rappel de l'entrée ATMOSPHÈRE de la page OPTIONS (table des rappels des entrées) : ouvre la
 *        page.
 * @param argument Argument de l'entrée, inutilisé.
 * @param code 6 à la validation de l'entrée.
 */
void __cdecl ft_options_atmosphere_menu_callback(int32_t argument, unsigned char code);

/** @brief Avance et dessine la page ouverte sur l'image des menus. */
void ft_options_atmosphere_menu_update(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_OPTIONS_ATMOSPHERE_MENU_H */
