/**
 * @file menu_demo.h
 * @brief Recomp (docs/MENU_DEMO_PLAN.md) : course de démo en fond des menus.
 *
 * En 1997, le fond des menus rejoue un enregistrement (baltazar\data\test.pfm : triangles déjà
 * projetés). Avec un moteur 3D, la recomp le remplace par une vraie course sur le circuit Canada
 * (Moosejaw Falls), chargée par le code des courses et conduite par l'IA du jeu ; un réalisateur
 * (menu_demo_director.h) la filme par plans successifs. Elle vit dans son propre monde de dessin
 * (render/world/world_context.h) : le menu garde le sien, pour l'aperçu des voitures. Le moteur
 * logiciel et le harnais gardent le fond d'origine.
 */
#ifndef FUNTRACKS_MENU_DEMO_H
#define FUNTRACKS_MENU_DEMO_H

#include "game/base_types.h"
#include "game/settings/settings_file.h"

/**
 * 1 pendant le chargement et la simulation de la course de démo : le code des courses s'y passe de
 * ce qui ne sert qu'au joueur (écran de chargement, son, HUD, fantôme, affichage de la course).
 */
extern int32_t g_race_is_demo;

/**
 * @brief Propriétaire (FtRenderResourceOwner) des zones que la course en chargement déclare au rendu :
 *        la course de démo des menus, ou la course.
 */
int ft_menu_demo_race_owner(void);

/**
 * @brief Réglages de la course de démo, appliqués aux réglages lus de fun_win.btz au chargement :
 *        course unique sur le Canada, six voitures de l'IA, sans son ni fantôme.
 * @param settings Réglages de la course (g_settings_race).
 */
void ft_menu_demo_configure_settings(FtSettings *settings);

/**
 * @brief Dit si le fond des menus doit être la course de démo : moteur 3D en service et ligne
 *        DEMO EN FOND des options graphiques à OUI.
 * @return Non nul si la course de démo est voulue.
 */
int ft_menu_demo_is_wanted(void);

/** @brief Réglage « demo » (oui par défaut), lu au premier appel : ligne DEMO EN FOND des menus. */
int ft_menu_demo_is_enabled(void);

/**
 * @brief Change le réglage « demo » et l'écrit dans le fichier de réglages (hors harnais).
 * @param is_enabled Non nul : la course de démo en fond des menus (en 3D).
 */
void ft_menu_demo_set_enabled(int is_enabled);

/** @brief Non nul quand la course de démo est chargée. */
int ft_menu_demo_is_running(void);

/**
 * @brief Charge la course de démo (une ou deux secondes), dans son propre monde ; le monde, la
 *        cible de dessin et les tables des menus sont gardés.
 */
void ft_menu_demo_start(void);

/** @brief Libère la course de démo, si elle est chargée. */
void ft_menu_demo_stop(void);

/**
 * @brief Fond des menus : avance la course de démo, donne sa vue au moteur 3D, puis remplit
 *        l'image des menus de la couleur du ciel, marquée comme décor (le menu dessiné ensuite
 *        devient le calque posé sur la scène).
 * @param framebuffer Image des menus.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 */
void ft_menu_demo_draw_background(uint8_t *framebuffer, int32_t width, int32_t height);

#endif
