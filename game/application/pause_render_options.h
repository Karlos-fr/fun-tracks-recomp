/**
 * @file pause_render_options.h
 * @brief Recomp : page OPTIONS du menu pause, la page de réglages commune aux menus
 *        (settings_pages.h), pour changer l'affichage sans quitter la course.
 *
 * Origine : aucune ; ajout de la recomp. La ligne OPTIONS s'ajoute aux quatre lignes du menu pause
 * (race_presentation.c) ; elle ouvre la page OPTIONS D'AFFICHAGE des menus, avec ses sous-pages
 * ATMOSPHÈRE et 3DFX, dans un panneau au milieu de l'image. Un réglage changé s'applique tout de
 * suite et reste celui des menus ; les lignes du jeu (moteur, résolution, format…) sont grisées en
 * course.
 */
#ifndef FUNTRACKS_PAUSE_RENDER_OPTIONS_H
#define FUNTRACKS_PAUSE_RENDER_OPTIONS_H

#include <stdint.h>

/** Ligne OPTIONS du menu pause (g_race_pause_menu_selection), après la piste du CD. */
#define FT_PAUSE_MENU_OPTIONS_LINE 4
/** Ligne JOUEURS du menu pause, après OPTIONS : réglages du joueur qui a mis en pause
 *  (docs/MULTIPLAYER_PLAN.md), quand ils tiennent dans l'image (ft_players_menu_settings_fit). */
#define FT_PAUSE_MENU_PLAYERS_LINE 5

/**
 * @brief Dit si la page OPTIONS est ouverte.
 * @return Non nul si elle l'est.
 */
int ft_pause_render_options_is_open(void);

/** @brief Ouvre la page OPTIONS sur sa première ligne. */
void ft_pause_render_options_open(void);

/** @brief Ferme la page OPTIONS (retour au menu pause). */
void ft_pause_render_options_close(void);

/**
 * @brief Touche appuyée dans la page ouverte (settings_pages.h) : Échap sur la première page revient
 *        au menu pause.
 * @param key Un FtKeyCode.
 */
void ft_pause_render_options_press(int key);

/**
 * @brief Dessine la page dans son panneau (pris comme cible logicielle ; l'appelant rend la sienne),
 *        au milieu de l'image du jeu.
 * @param image Image du jeu.
 * @param width Largeur de l'image (octets d'une ligne).
 * @param height Hauteur de l'image.
 */
void ft_pause_render_options_draw(uint8_t *image, int width, int height);

#endif
