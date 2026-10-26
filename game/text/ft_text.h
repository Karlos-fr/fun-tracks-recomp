/**
 * @file ft_text.h
 * @brief Textes du jeu dans ses six langues, compilés dans l'exécutable.
 *
 * Chaque texte a un identifiant (FtTextId) et ses six traductions, écrites en clair (UTF-8, avec
 * leurs accents) dans ft_text.c. ft_text rend un texte dans le codage des polices du jeu, où
 * des minuscules tiennent lieu de lettres accentuées (Ä s'écrit b, Å a, Ö c, Ü h, Ó e, Ñ f,
 * ¿ i, ¡ j) : les polices n'ont que des majuscules.
 *
 * Origine : textes des tables de 1997 (game_lifecycle_graphics.c, menu_text_tables.c), réunis
 * par la recomp (docs/LANGUAGES_PLAN.md, étape 3).
 */
#ifndef FT_TEXT_H
#define FT_TEXT_H

#include "game/text/ft_language.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Identifiants des textes. */
typedef enum FtTextId {
    FT_TEXT_TRACK_MOOSEJAW_FALLS = 0, /**< Nom du circuit 1 (fin de course, chargement). */
    FT_TEXT_TRACK_GOLD_RUSH, /**< Nom du circuit 2 (fin de course, chargement). */
    FT_TEXT_TRACK_SNAKE_ISLAND, /**< Nom du circuit 3 (fin de course, chargement). */
    FT_TEXT_TRACK_LOST_RUINS, /**< Nom du circuit 4 (fin de course, chargement). */
    FT_TEXT_TRACK_YODEL_PEAKS, /**< Nom du circuit 5 (fin de course, chargement). */
    FT_TEXT_TRACK_CAPE_THOR, /**< Nom du circuit 6 (fin de course, chargement). */
    FT_TEXT_TRACK_TOKYO_BULLET, /**< Nom du circuit 7 (fin de course, chargement). */
    FT_TEXT_PAUSE_CONTINUE, /**< Menu de pause : continuer. */
    FT_TEXT_PAUSE_RESTART, /**< Menu de pause : recommencer. */
    FT_TEXT_PAUSE_QUIT, /**< Menu de pause : quitter. */
    FT_TEXT_PAUSE_CD_TRACK, /**< Menu de pause : piste du CD. */
    FT_TEXT_PAUSE_RETRY, /**< Résultats : réessayer. */
    FT_TEXT_PAUSE_DEFAULT, /**< Menu de pause : piste par défaut. */
    FT_TEXT_PAUSE_RANDOM, /**< Menu de pause : piste au hasard. */
    FT_TEXT_QUIT_PROMPT, /**< Question « quitter ? » en course (touche oui de la langue). */
    FT_TEXT_RESTART_PROMPT, /**< Question « recommencer ? » en course. */
    FT_TEXT_LOADING, /**< Écran de chargement d'une course. */
    FT_TEXT_TRACK_RESULTS, /**< Titre des résultats du circuit. */
    FT_TEXT_TRACK_SCORE, /**< Titre du score du circuit (championnat). */
    FT_TEXT_TOTAL_SCORE, /**< Titre du score total (championnat). */
    FT_TEXT_PLAY_TRACK_AGAIN, /**< Question « rejouer le circuit ? ». */
    FT_TEXT_WAITING_FOR_HOST, /**< Partie en réseau : attente de l'hôte. */
    FT_TEXT_PRESS_RETURN_TO_CONTINUE, /**< « Entrée pour continuer » (résultats). */
    FT_TEXT_INSERT_CD_LINE1, /**< « Insérez le CD », première ligne. */
    FT_TEXT_INSERT_CD_LINE2, /**< « Insérez le CD », seconde ligne. */
    FT_TEXT_PLAYER_QUIT, /**< Réseau : un joueur (%s) a quitté. */
    FT_TEXT_HOST_QUIT, /**< Réseau : l'hôte a quitté. */
    FT_TEXT_HOST_RESTARTING, /**< Réseau : l'hôte recommence la partie. */
    FT_TEXT_DIFFICULTY_COMPLETED, /**< Championnat : niveau de difficulté terminé. */
    FT_TEXT_NEXT_TRACK, /**< Championnat : « entrée pour le circuit suivant ». */
    FT_TEXT_PLACE_REQUIRED_LINE1, /**< Championnat : il faut finir troisième, première ligne. */
    FT_TEXT_PLACE_REQUIRED_LINE2, /**< Championnat : il faut finir troisième, seconde ligne. */
    FT_TEXT_DIFFICULTY_NOVICE, /**< Nom du niveau de difficulté 1 (championnat). */
    FT_TEXT_DIFFICULTY_AMATEUR, /**< Nom du niveau de difficulté 2 (championnat). */
    FT_TEXT_DIFFICULTY_PRO, /**< Nom du niveau de difficulté 3 (championnat). */
    FT_TEXT_DIFFICULTY_MIRROR, /**< Nom du niveau de difficulté 4 (championnat). */
    FT_TEXT_POINTS_FORMAT, /**< Format des points (« %d PTS »). */
    FT_TEXT_CHAMPIONSHIP_CONGRATULATIONS, /**< Fin de championnat, ligne 1. */
    FT_TEXT_CHAMPIONSHIP_COMPLETED_THE, /**< Fin de championnat, ligne 2. */
    FT_TEXT_CHAMPIONSHIP_CHAMPIONSHIP_NAME, /**< Fin de championnat, ligne 3. */
    FT_TEXT_CHAMPIONSHIP_FIRST_PLACE, /**< Fin de championnat, ligne 4. */
    FT_TEXT_CHAMPIONSHIP_SECOND_PLACE, /**< Fin de championnat, ligne 5. */
    FT_TEXT_CHAMPIONSHIP_THIRD_PLACE, /**< Fin de championnat, ligne 6. */
    FT_TEXT_CHAMPIONSHIP_SCORE, /**< Fin de championnat, ligne 7. */
    FT_TEXT_TRY_LEAGUE, /**< Championnat : « essayez maintenant le niveau %s ». */
    FT_TEXT_GOLD_STATUE_LINE1, /**< Championnat : il faut la statuette d'or, première ligne. */
    FT_TEXT_GOLD_STATUE_LINE2, /**< Championnat : il faut la statuette d'or, seconde ligne. */
    FT_TEXT_PLAYER_ELIMINATED, /**< Course à élimination : un concurrent (%s) est éliminé. */
    FT_TEXT_WAITING_FOR_PLAYERS, /**< Partie en réseau : attente des autres joueurs. */
    FT_TEXT_MENU_00_KEY_ALREADY_ASSIGNED, /**< Texte 0 des menus. */
    FT_TEXT_MENU_01_PRESS_ANY_KEY, /**< Texte 1 des menus. */
    FT_TEXT_MENU_02_EMPTY_2, /**< Texte 2 des menus. */
    FT_TEXT_MENU_03_EMPTY_3, /**< Texte 3 des menus. */
    FT_TEXT_MENU_04_EMPTY_4, /**< Texte 4 des menus. */
    FT_TEXT_MENU_05_PLAYER_1_SELECT_YOUR_CAR, /**< Texte 5 des menus. */
    FT_TEXT_MENU_06_PLAYER_2_SELECT_YOUR_CAR, /**< Texte 6 des menus. */
    FT_TEXT_MENU_07_NETWORK_GAME, /**< Texte 7 des menus. */
    FT_TEXT_MENU_08_TRACK, /**< Texte 8 des menus. */
    FT_TEXT_MENU_09_PLAYERS, /**< Texte 9 des menus. */
    FT_TEXT_MENU_10_PRESS_RETURN_TO_START, /**< Texte 10 des menus. */
    FT_TEXT_MENU_11_CONNECTING_TO_HOST, /**< Texte 11 des menus. */
    FT_TEXT_MENU_12_WAITING_FOR_PLAYERS, /**< Texte 12 des menus. */
    FT_TEXT_MENU_13_GAME_DESIGN, /**< Texte 13 des menus. */
    FT_TEXT_MENU_14_INTRO_ANIMATION, /**< Texte 14 des menus. */
    FT_TEXT_MENU_15_PRODUCER, /**< Texte 15 des menus. */
    FT_TEXT_MENU_16_INTERNAL_PRODUCER, /**< Texte 16 des menus. */
    FT_TEXT_MENU_17_TEAM_LEADER, /**< Texte 17 des menus. */
    FT_TEXT_MENU_18_GRAPHICS, /**< Texte 18 des menus. */
    FT_TEXT_MENU_19_ADDITIONAL_PROGRAMMING, /**< Texte 19 des menus. */
    FT_TEXT_MENU_20_MUSIC_AND_SOUND_FX, /**< Texte 20 des menus. */
    FT_TEXT_MENU_21_LISA_TEAM, /**< Texte 21 des menus. */
    FT_TEXT_MENU_22_PRODUCTION_ASSISTANT, /**< Texte 22 des menus. */
    FT_TEXT_MENU_23_ADDITIONAL_GRAPHICS, /**< Texte 23 des menus. */
    FT_TEXT_MENU_24_ASSISTANT_PRODUCER, /**< Texte 24 des menus. */
    FT_TEXT_MENU_25_PUSH_THE_JOYSTICK, /**< Texte 25 des menus. */
    FT_TEXT_MENU_26_TO_ALL_ITS_MAXIMUM, /**< Texte 26 des menus. */
    FT_TEXT_MENU_27_POSITIONS_THEN_CENTER, /**< Texte 27 des menus. */
    FT_TEXT_MENU_28_AND_PRESS_A_BUTTON, /**< Texte 28 des menus. */
    FT_TEXT_MENU_29_EMPTY_29, /**< Texte 29 des menus. */
    FT_TEXT_MENU_30_PLEASE_CALIBRATE, /**< Texte 30 des menus. */
    FT_TEXT_MENU_31_THE_JOYSTICK_IN, /**< Texte 31 des menus. */
    FT_TEXT_MENU_32_THE_WINDOWS_95, /**< Texte 32 des menus. */
    FT_TEXT_MENU_33_CONTROL_PANEL, /**< Texte 33 des menus. */
    FT_TEXT_MENU_34_EMPTY_34, /**< Texte 34 des menus. */
    FT_TEXT_MENU_35_TURN_THE_WHEEL_TO_ITS, /**< Texte 35 des menus. */
    FT_TEXT_MENU_36_MAXIMUM_LEFT_AND_RIGHT, /**< Texte 36 des menus. */
    FT_TEXT_MENU_37_AND_PUSH_BOTH_PEDALS, /**< Texte 37 des menus. */
    FT_TEXT_MENU_38_TO_THE_FLOOR_THEN_CENTER, /**< Texte 38 des menus. */
    FT_TEXT_MENU_39_AND_PRESS_A_BUTTON, /**< Texte 39 des menus. */
    FT_TEXT_MENU_40_PLEASE_CALIBRATE, /**< Texte 40 des menus. */
    FT_TEXT_MENU_41_THE_STEERING_WHEEL, /**< Texte 41 des menus. */
    FT_TEXT_MENU_42_AND_PEDALS_IN, /**< Texte 42 des menus. */
    FT_TEXT_MENU_43_THE_WINDOWS_95, /**< Texte 43 des menus. */
    FT_TEXT_MENU_44_CONTROL_PANEL, /**< Texte 44 des menus. */
    FT_TEXT_MENU_45_PLEASE_WAIT, /**< Texte 45 des menus. */
    FT_TEXT_MENU_46_LOADING, /**< Texte 46 des menus. */
    FT_TEXT_MENU_47_QUIT, /**< Texte 47 des menus. */
    FT_TEXT_MENU_48_RESTORE_SETTINGS, /**< Texte 48 des menus. */
    FT_TEXT_MENU_49_RESET_GHOST_CAR, /**< Texte 49 des menus. */
    FT_TEXT_COUNT
} FtTextId;

/** Premier des 50 textes des menus, lus par leur rang (FT_TEXT_MENU_FIRST + rang). */
#define FT_TEXT_MENU_FIRST FT_TEXT_MENU_00_KEY_ALREADY_ASSIGNED

/**
 * @brief Texte dans une langue, dans le codage des polices du jeu.
 * @param id Texte.
 * @param language Langue (FtLanguage) ; hors limites : anglais.
 * @return Le texte, valable jusqu'à la fin du programme ; "" si id est hors limites.
 */
const char *ft_text(int id, int language);

/**
 * @brief Convertit un texte UTF-8 dans le codage des polices du jeu (lettres accentuées en
 *        minuscules, autres lettres Latin-1 telles quelles, le reste en « ? »).
 * @param utf8 Texte UTF-8.
 * @param font_text Reçoit le texte converti (zéro final compris).
 * @param capacity Taille de font_text.
 */
void ft_text_encode_for_font(const char *utf8, char *font_text, int capacity);

#ifdef __cplusplus
}
#endif

#endif /* FT_TEXT_H */
