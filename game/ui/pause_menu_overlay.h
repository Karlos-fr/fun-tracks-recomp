/**
 * @file pause_menu_overlay.h
 * @brief Données globales définies par pause_menu_overlay.c.
 */
#ifndef FT_GAME_UI_PAUSE_MENU_OVERLAY_H
#define FT_GAME_UI_PAUSE_MENU_OVERLAY_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Piste du CD jouée pendant la course (1 à n), tirée au chargement de g_settings_race.cd_track. */
extern int32_t g_race_cd_track_number;
/** Essais restants en championnat (3 au départ) : un essai est consommé pour recommencer une
 *  course, depuis le menu pause ou après une place au-delà de la troisième. */
extern int32_t g_race_championship_retries_left;
/** Mode de jeu de la course, copié de g_settings_race.game_mode au chargement : 0 championnat,
 *  1 course unique, 2 temps limite, 3 poursuite. */
extern int32_t g_race_game_mode;
/** 1 quand le joueur a choisi « réessayer » sur l'écran des résultats du championnat ; les
 *  commandes ne sont plus lues jusqu'à la course suivante. */
extern int32_t g_race_is_results_retry_taken;
/** Mode de connexion, copié de g_settings_race.network_mode : 2 seul, 3 hôte d'une partie en
 *  réseau, 4 invité. Son adresse sert aussi de début du bloc d'état transmis en réseau. */
extern int32_t g_race_network_mode;
/** Ligne choisie dans le menu pause : 0 continuer, 1 recommencer, 2 quitter, 3 piste du CD. */
extern int32_t g_race_pause_menu_selection;
/** Recommencement demandé depuis le menu pause en championnat : 0 aucun, sinon temps écoulé
 *  depuis la confirmation (unités d'horloge du jeu) ; au-delà de 20, la course se termine. */
extern int32_t g_race_pause_restart_ticks;
/** Étape de l'écran des résultats en fin de course : 0 course en cours, 1 à 5 pages des
 *  classements, 6 et 7 qualification du championnat, 8 total des points. */
extern int32_t g_race_results_screen_step;

#ifdef __cplusplus
}
#endif

#endif
