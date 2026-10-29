/**
 * @file players_menu.h
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 5) : écrans des joueurs dans les menus : rejoindre
 *        la partie, choisir sa voiture, régler ses commandes.
 *
 * Origine : aucune ; ajout de la recomp. Des panneaux posés sur les pages d'origine, avec le moteur 3D
 * (le moteur logiciel garde les deux joueurs d'origine) :
 * - page MULTIJOUEUR, entrée ÉCRAN PARTAGÉ : le panneau des joueurs. J1 joue au clavier (moitié
 *   droite) ; une manette rejoint ou quitte avec Y, la moitié gauche du clavier rejoint avec une de ses
 *   touches ; sans autre joueur, J2 prend la moitié gauche comme dans l'original. Select (ou F1 à F6
 *   au clavier) ouvre les réglages du joueur ;
 * - pages de voiture : un cadre par joueur, à sa couleur ; chacun choisit en même temps avec son
 *   appareil (gauche, droite, A : prêt, B : annuler) ; la course part quand tous sont prêts ;
 * - réglages d'un joueur : appareil, une ligne par action (saisie de la touche ou du bouton sur son
 *   appareil ; une commande déjà prise par un autre joueur est refusée), commandes par défaut, boîte,
 *   accélération automatique. Seul l'appareil du joueur règle ses commandes.
 * Pendant un panneau, les touches des menus sont tenues (verrou des menus) ; il rend la main par des
 * appuis simulés sur Entrée ou Échap.
 */
#ifndef FUNTRACKS_PLAYERS_PLAYERS_MENU_H
#define FUNTRACKS_PLAYERS_PLAYERS_MENU_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Dit si les pages de voiture montrent le choix à plusieurs (un cadre par joueur) : la carrousel
 *        et l'image de la voiture d'origine ne sont alors pas dessinés.
 * @return 1 si oui, 0 sinon.
 */
int ft_players_menu_is_car_choice(void);

/**
 * @brief Avance et dessine les panneaux des joueurs de la page de menu en cours, sur l'image des menus
 *        (après la page, avant les coins de l'écran).
 */
void ft_players_menu_update(void);

/**
 * @brief Dit si les réglages d'un joueur sont ouverts (ils prennent les touches de tous les menus).
 * @return 1 si oui, 0 sinon.
 */
int ft_players_menu_is_settings_open(void);

/**
 * @brief Ouvre les réglages d'un joueur (page MULTIJOUEUR, menu de pause).
 * @param player Rang du joueur.
 */
void ft_players_menu_open_settings(int player);

/**
 * @brief Avance et dessine les réglages ouverts dans une image donnée (menu de pause).
 * @param image Image où dessiner (pixels d'une couleur chacun).
 * @param pitch Octets d'une ligne de l'image.
 * @param x Colonne du coin du panneau.
 * @param y Ligne du coin du panneau.
 */
void ft_players_menu_update_settings(unsigned char *image, int pitch, int x, int y);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_PLAYERS_PLAYERS_MENU_H */
