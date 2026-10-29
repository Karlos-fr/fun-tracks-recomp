/**
 * @file network_lobby.h
 * @brief Recomp (docs/NETWORK_PLAN.md, étape 2) : salon du jeu en réseau, une page en capsules qui
 *        remplace le dialogue DirectPlay de 1997.
 *
 * Origine : aucune ; ajout de la recomp. Ouvert par l'entrée JEU EN RÉSEAU du menu multijoueur :
 * - NOM : nom du joueur 1 (celui des menus du jeu), montré aux autres postes ;
 * - CRÉER UNE PARTIE : ce poste devient l'hôte ;
 * - ADRESSE, puis REJOINDRE CETTE ADRESSE : partie d'un hôte par Internet (adresse IP ou nom) ;
 * - les parties du réseau local, trouvées sans rien saisir (ft_net_discovery_*), à rejoindre.
 * Le nom et l'adresse se tapent au clavier (clavier de l'écran sous Android), ou se composent à la
 * manette : haut et bas changent la dernière lettre, droite en ajoute une, gauche l'efface. Le choix
 * fait, la page de session d'origine prend la suite ; Échap (ou B) revient au menu.
 */
#ifndef FUNTRACKS_APPLICATION_NETWORK_LOBBY_H
#define FUNTRACKS_APPLICATION_NETWORK_LOBBY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Dit si le salon est ouvert (il prend les touches des menus et remplace la page).
 * @return 1 si oui, 0 sinon.
 */
int ft_network_lobby_is_open(void);

/**
 * @brief Rappel de l'entrée JEU EN RÉSEAU (table des rappels des entrées des menus) : ouvre le
 *        salon. Une session déjà demandée (commandes « host » et « join » du harnais) est ouverte
 *        tout de suite, comme le faisait le dialogue de 1997.
 * @param argument Argument de l'entrée, transmis au rappel d'origine.
 * @param code 6 à la validation de l'entrée.
 */
void __cdecl ft_network_lobby_callback(int32_t argument, unsigned char code);

/**
 * @brief Ferme la session et rouvre le salon avec un message (l'hôte est parti pendant l'attente).
 * @param text_id Message (FT_TEXT_*).
 */
void ft_network_lobby_show_error(int text_id);

/** @brief Avance et dessine le salon ouvert sur l'image des menus (après la page). */
void ft_network_lobby_update(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_NETWORK_LOBBY_H */
