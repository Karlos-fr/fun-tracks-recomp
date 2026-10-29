/**
 * @file pause_render_options.h
 * @brief Recomp : page OPTIONS du menu pause, pour changer les améliorations du rendu sans quitter la
 *        course.
 *
 * Origine : aucune ; ajout de la recomp. La ligne OPTIONS s'ajoute aux quatre lignes du menu pause
 * (race_presentation.c) ; la page montre les lignes des améliorations du rendu (ft_render_options.h)
 * cinq par cinq, dans le panneau du menu pause. Un réglage changé s'applique tout de suite et reste
 * celui des options graphiques des menus.
 */
#ifndef FUNTRACKS_PAUSE_RENDER_OPTIONS_H
#define FUNTRACKS_PAUSE_RENDER_OPTIONS_H

#include <stdint.h>

/** Ligne OPTIONS du menu pause (g_race_pause_menu_selection), après la piste du CD. */
#define FT_PAUSE_MENU_OPTIONS_LINE 4
/** Ligne JOUEURS du menu pause, après OPTIONS : réglages du joueur qui a mis en pause
 *  (docs/MULTIPLAYER_PLAN.md), quand ils tiennent dans l'image (ft_players_menu_settings_fit). */
#define FT_PAUSE_MENU_PLAYERS_LINE 5
/** Panneau de la page : plus large que celui du menu pause (320), pour les entrées longues et leurs
 *  valeurs ; assez haut pour cinq lignes de 19 pixels et leurs polices de 16. */
#define FT_PAUSE_RENDER_OPTIONS_PANEL_WIDTH 480
#define FT_PAUSE_RENDER_OPTIONS_PANEL_HEIGHT 112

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
 * @brief Touche appuyée dans la page ouverte : haut et bas changent de ligne (sans revenir au début
 *        après la dernière), gauche et droite changent la valeur d'une ligne disponible, Entrée et
 *        Échap ferment la page.
 * @param key Un FtKeyCode.
 */
void ft_pause_render_options_press(int key);

/**
 * @brief Dessine la page dans son panneau (pris comme cible logicielle ; l'appelant rend la sienne),
 *        puis la pose sur l'image du jeu.
 * @param image Image du jeu.
 * @param pitch Octets d'une ligne de l'image.
 * @param x Colonne du coin du panneau.
 * @param y Ligne du coin du panneau.
 */
void ft_pause_render_options_draw(uint8_t *image, int pitch, int x, int y);

#endif
