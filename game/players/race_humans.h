/**
 * @file race_humans.h
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 3) : les voitures conduites par les joueurs du poste
 *        dans la course en cours.
 *
 * Origine : aucune ; ajout de la recomp. Le jeu de 1997 écrit « voiture 0, ou voiture 1 en écran
 * partagé » partout où il parle du joueur : ces questions passent par ici, pour 1 à 6 joueurs. Les
 * joueurs conduisent les premiers participants (joueur n : participant n) ; à 1 et 2 joueurs, les
 * réponses sont exactement celles du jeu d'origine.
 */
#ifndef FUNTRACKS_PLAYERS_RACE_HUMANS_H
#define FUNTRACKS_PLAYERS_RACE_HUMANS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Nombre de joueurs du poste dans la course en cours.
 * @return De 1 à FT_LOCAL_PLAYER_MAX.
 */
int32_t ft_race_human_count(void);

/**
 * @brief Dit si une voiture est conduite par un joueur du poste.
 * @param car Rang du participant.
 * @return 1 si oui, 0 sinon.
 */
int32_t ft_race_is_human_car(int32_t car);

/**
 * @brief Cible d'un message minuté pour une voiture d'un joueur : tout l'écran quand il est seul, sa
 *        vue sinon (le message se place dans la fenêtre du participant).
 * @param car Rang du participant.
 * @return -1 pour tout l'écran, sinon le rang du participant.
 */
int32_t ft_race_message_target(int32_t car);

/**
 * @brief Dit si toutes les voitures des joueurs du poste ont franchi l'arrivée (fin de la course pour
 *        le poste).
 * @return 1 si oui, 0 sinon.
 */
int32_t ft_race_humans_finished(void);

/**
 * @brief Phares des voitures des joueurs : un appui sur l'action PHARES d'un joueur les allume ou les
 *        éteint (ft_render_scene_toggle_car_headlights). À appeler à chaque image de course hors pause.
 */
void ft_race_humans_update_headlights(void);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_PLAYERS_RACE_HUMANS_H */
