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
    FT_TEXT_MENU_YES, /**< Libellé des menus « YES ». */
    FT_TEXT_MENU_NO, /**< Libellé des menus « NO ». */
    FT_TEXT_MENU_TURN_LEFT, /**< Libellé des menus « TURN LEFT ». */
    FT_TEXT_MENU_TURN_RIGHT, /**< Libellé des menus « TURN RIGHT ». */
    FT_TEXT_MENU_ACC, /**< Libellé des menus « ACC. ». */
    FT_TEXT_MENU_BRAKE, /**< Libellé des menus « BRAKE ». */
    FT_TEXT_MENU_GEAR_UP, /**< Libellé des menus « GEAR UP ». */
    FT_TEXT_MENU_GEAR_DOWN, /**< Libellé des menus « GEAR DOWN ». */
    FT_TEXT_MENU_BOOST, /**< Libellé des menus « BOOST ». */
    FT_TEXT_MENU_REAR_VIEW, /**< Libellé des menus « REAR VIEW ». */
    FT_TEXT_MENU_DIFFICULTY, /**< Libellé des menus « DIFFICULTY ». */
    FT_TEXT_MENU_NOVICE, /**< Libellé des menus « NOVICE ». */
    FT_TEXT_MENU_AMATEUR, /**< Libellé des menus « AMATEUR ». */
    FT_TEXT_MENU_PRO, /**< Libellé des menus « PRO ». */
    FT_TEXT_MENU_MIRROR, /**< Libellé des menus « MIRROR ». */
    FT_TEXT_MENU_GHOST_CAR, /**< Libellé des menus « GHOST CAR ». */
    FT_TEXT_MENU_OFF, /**< Libellé des menus « OFF ». */
    FT_TEXT_MENU_ON, /**< Libellé des menus « ON ». */
    FT_TEXT_MENU_OBSTACLES, /**< Libellé des menus « OBSTACLES ». */
    FT_TEXT_MENU_RESOLUTION, /**< Libellé des menus « RESOLUTION ». */
    FT_TEXT_MENU_320X200, /**< Libellé des menus « 320X200 ». */
    FT_TEXT_MENU_640X480, /**< Libellé des menus « 640X480 ». */
    FT_TEXT_MENU_800X600, /**< Libellé des menus « 800X600 ». */
    FT_TEXT_MENU_SCREEN_SIZE, /**< Libellé des menus « SCREEN SIZE ». */
    FT_TEXT_MENU_TINY, /**< Libellé des menus « TINY ». */
    FT_TEXT_MENU_SMALL, /**< Libellé des menus « SMALL ». */
    FT_TEXT_MENU_MEDIUM, /**< Libellé des menus « MEDIUM ». */
    FT_TEXT_MENU_FULL, /**< Libellé des menus « FULL ». */
    FT_TEXT_MENU_MIP_MAPPING, /**< Libellé des menus « MIP MAPPING ». */
    FT_TEXT_MENU_OFF_2, /**< Libellé des menus « OFF ». */
    FT_TEXT_MENU_ON_2, /**< Libellé des menus « ON ». */
    FT_TEXT_MENU_PERSP_POLY, /**< Libellé des menus « PERSP. POLY ». */
    FT_TEXT_MENU_SKID_MARKS, /**< Libellé des menus « SKID MARKS ». */
    FT_TEXT_MENU_SMOKE, /**< Libellé des menus « SMOKE ». */
    FT_TEXT_MENU_CD_MUSIC, /**< Libellé des menus « CD MUSIC ». */
    FT_TEXT_MENU_SFX_VOLUME, /**< Libellé des menus « SFX VOLUME ». */
    FT_TEXT_MENU_0, /**< Libellé des menus « 0 ». */
    FT_TEXT_MENU_1, /**< Libellé des menus « 1 ». */
    FT_TEXT_MENU_2, /**< Libellé des menus « 2 ». */
    FT_TEXT_MENU_3, /**< Libellé des menus « 3 ». */
    FT_TEXT_MENU_4, /**< Libellé des menus « 4 ». */
    FT_TEXT_MENU_5, /**< Libellé des menus « 5 ». */
    FT_TEXT_MENU_6, /**< Libellé des menus « 6 ». */
    FT_TEXT_MENU_7, /**< Libellé des menus « 7 ». */
    FT_TEXT_MENU_8, /**< Libellé des menus « 8 ». */
    FT_TEXT_MENU_9, /**< Libellé des menus « 9 ». */
    FT_TEXT_MENU_10, /**< Libellé des menus « 10 ». */
    FT_TEXT_MENU_CD_TRACK, /**< Libellé des menus « CD TRACK ». */
    FT_TEXT_MENU_RANDOM, /**< Libellé des menus « RANDOM ». */
    FT_TEXT_MENU_DEFAULT, /**< Libellé des menus « DEFAULT ». */
    FT_TEXT_MENU_11, /**< Libellé des menus « 11 ». */
    FT_TEXT_MENU_12, /**< Libellé des menus « 12 ». */
    FT_TEXT_MENU_13, /**< Libellé des menus « 13 ». */
    FT_TEXT_MENU_14, /**< Libellé des menus « 14 ». */
    FT_TEXT_MENU_15, /**< Libellé des menus « 15 ». */
    FT_TEXT_MENU_16, /**< Libellé des menus « 16 ». */
    FT_TEXT_MENU_17, /**< Libellé des menus « 17 ». */
    FT_TEXT_MENU_18, /**< Libellé des menus « 18 ». */
    FT_TEXT_MENU_19, /**< Libellé des menus « 19 ». */
    FT_TEXT_MENU_20, /**< Libellé des menus « 20 ». */
    FT_TEXT_MENU_21, /**< Libellé des menus « 21 ». */
    FT_TEXT_MENU_22, /**< Libellé des menus « 22 ». */
    FT_TEXT_MENU_23, /**< Libellé des menus « 23 ». */
    FT_TEXT_MENU_24, /**< Libellé des menus « 24 ». */
    FT_TEXT_MENU_25, /**< Libellé des menus « 25 ». */
    FT_TEXT_MENU_NAME, /**< Libellé des menus « NAME ». */
    FT_TEXT_MENU_GEARBOX, /**< Libellé des menus « GEARBOX ». */
    FT_TEXT_MENU_MANUAL, /**< Libellé des menus « MANUAL ». */
    FT_TEXT_MENU_AUTO, /**< Libellé des menus « AUTO ». */
    FT_TEXT_MENU_CONTROLS, /**< Libellé des menus « CONTROLS ». */
    FT_TEXT_MENU_KEYBOARD, /**< Libellé des menus « KEYBOARD ». */
    FT_TEXT_MENU_JOYSTICK, /**< Libellé des menus « JOYSTICK ». */
    FT_TEXT_MENU_PEDALS, /**< Libellé des menus « PEDALS ». */
    FT_TEXT_MENU_JOYPAD, /**< Libellé des menus « JOYPAD ». */
    FT_TEXT_MENU_AUTO_ACC, /**< Libellé des menus « AUTO ACC ». */
    FT_TEXT_MENU_KEYBOARD_CONFIG, /**< Libellé des menus « KEYBOARD CONFIG ». */
    FT_TEXT_MENU_JOYSTICK_CALIB, /**< Libellé des menus « JOYSTICK CALIB ». */
    FT_TEXT_MENU_PEDALS_CALIB, /**< Libellé des menus « PEDALS CALIB ». */
    FT_TEXT_MENU_CHAMPIONSHIP, /**< Libellé des menus « CHAMPIONSHIP ». */
    FT_TEXT_MENU_SINGLE_RACE, /**< Libellé des menus « SINGLE RACE ». */
    FT_TEXT_MENU_TIME_TRIAL, /**< Libellé des menus « TIME TRIAL ». */
    FT_TEXT_MENU_PURSUE_MODE, /**< Libellé des menus « PURSUE MODE ». */
    FT_TEXT_MENU_SPLITSCREEN, /**< Libellé des menus « SPLITSCREEN ». */
    FT_TEXT_MENU_NETWORK_GAME, /**< Libellé des menus « NETWORK GAME ». */
    FT_TEXT_MENU_MOOSEJAW_FALLS, /**< Libellé des menus « MOOSEJAW FALLS ». */
    FT_TEXT_MENU_TIME, /**< Libellé des menus « TIME ». */
    FT_TEXT_MENU_TOTAL, /**< Libellé des menus « TOTAL ». */
    FT_TEXT_MENU_LAP, /**< Libellé des menus « LAP ». */
    FT_TEXT_MENU_GAME_OPTIONS, /**< Libellé des menus « GAME OPTIONS ». */
    FT_TEXT_MENU_GFX_OPTIONS, /**< Libellé des menus « GFX OPTIONS ». */
    FT_TEXT_MENU_SOUND_OPTIONS, /**< Libellé des menus « SOUND OPTIONS ». */
    FT_TEXT_MENU_PLAYER_1_OPTIONS, /**< Libellé des menus « PLAYER 1 OPTIONS ». */
    FT_TEXT_MENU_PLAYER_2_OPTIONS, /**< Libellé des menus « PLAYER 2 OPTIONS ». */
    FT_TEXT_MENU_RESTORE_SETTINGS, /**< Libellé des menus « RESTORE SETTINGS ». */
    FT_TEXT_MENU_RESET_GHOST_CAR, /**< Libellé des menus « RESET GHOST CAR ». */
    FT_TEXT_MENU_SINGLE_PLAYER, /**< Libellé des menus « SINGLE PLAYER ». */
    FT_TEXT_MENU_MULTI_PLAYER, /**< Libellé des menus « MULTI PLAYER ». */
    FT_TEXT_MENU_OPTIONS, /**< Libellé des menus « OPTIONS ». */
    FT_TEXT_MENU_BEST_TIMES, /**< Libellé des menus « BEST TIMES ». */
    FT_TEXT_MENU_LANGUAGE, /**< Libellé des menus « LANGUAGE » (options de jeu, ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_AUTO, /**< Langue : celle du système (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_ENGLISH, /**< Langue : anglais, écrit dans sa langue (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_GERMAN, /**< Langue : allemand, écrit dans sa langue (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_ITALIAN, /**< Langue : italien, écrit dans sa langue (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_SPANISH, /**< Langue : espagnol, écrit dans sa langue (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_SWEDISH, /**< Langue : suédois, écrit dans sa langue (ajout de la recomp). */
    FT_TEXT_MENU_LANGUAGE_FRENCH, /**< Langue : français, écrit dans sa langue, sans cédille comme les polices du jeu (ajout de la recomp). */
    FT_TEXT_MENU_ENGINE, /**< Libellé des menus « MOTEUR » (options graphiques, ajout de la recomp). */
    FT_TEXT_MENU_ENGINE_SOFTWARE, /**< Moteur : logiciel, l'image d'origine (ajout de la recomp). */
    FT_TEXT_MENU_ENGINE_DIRECT3D, /**< Moteur : Direct3D 12 (ajout de la recomp). */
    FT_TEXT_MENU_ENGINE_VULKAN, /**< Moteur : Vulkan (ajout de la recomp). */
    FT_TEXT_MENU_ENGINE_METAL, /**< Moteur : Metal (ajout de la recomp). */
    FT_TEXT_MENU_FORMAT, /**< Libellé des menus « FORMAT » de l'image 3D (options graphiques, ajout de la recomp). */
    FT_TEXT_MENU_FORMAT_WIDE, /**< Format : écran large (ajout de la recomp). */
    FT_TEXT_MENU_FORMAT_4_3, /**< Format : 4:3 (ajout de la recomp). */
    FT_TEXT_MENU_DEMO, /**< Libellé des menus de la course de démo en fond (options graphiques, ajout de la recomp). */
    FT_TEXT_MENU_FILTERING, /**< Ligne FILTRAGE des options graphiques (docs/GRAPHICS_PLAN.md). */
    FT_TEXT_MENU_FILTERING_SHARP, /**< Filtrage : net (texels francs). */
    FT_TEXT_MENU_FILTERING_SMOOTH, /**< Filtrage : lissé. */
    FT_TEXT_MENU_MIPMAPS, /**< Ligne MIPMAPS des options graphiques (docs/GRAPHICS_PLAN.md). */
    FT_TEXT_MENU_ANISOTROPY, /**< Ligne ANISOTROPE des options graphiques. */
    FT_TEXT_MENU_TIMES_2, /**< Valeur « 2X ». */
    FT_TEXT_MENU_TIMES_4, /**< Valeur « 4X ». */
    FT_TEXT_MENU_TIMES_8, /**< Valeur « 8X ». */
    FT_TEXT_MENU_TIMES_16, /**< Valeur « 16X ». */
    FT_TEXT_MENU_SHARPNESS, /**< Ligne NETTETE des options graphiques. */
    FT_TEXT_MENU_SHARPNESS_LOW, /**< Netteté : faible. */
    FT_TEXT_MENU_SHARPNESS_MEDIUM, /**< Netteté : moyenne. */
    FT_TEXT_MENU_ANTIALIASING, /**< Ligne ANTICRENELAGE des options graphiques. */
    FT_TEXT_MENU_FXAA, /**< Anticrénelage : FXAA. */
    FT_TEXT_MENU_MSAA_4, /**< Anticrénelage : MSAA 4X. */
    FT_TEXT_MENU_TEXTURES, /**< Ligne TEXTURES des options graphiques : le pack de textures. */
    FT_TEXT_MENU_TEXTURES_ORIGINAL, /**< Textures : d'origine (aucun pack). */
    FT_TEXT_MENU_WEATHER, /**< Ligne METEO des options graphiques. */
    FT_TEXT_MENU_WEATHER_ORIGINAL, /**< Météo : celle du circuit. */
    FT_TEXT_MENU_WEATHER_RAIN, /**< Météo : pluie. */
    FT_TEXT_MENU_WEATHER_STORM, /**< Météo : orage. */
    FT_TEXT_MENU_WEATHER_SNOW, /**< Météo : neige. */
    FT_TEXT_MENU_WEATHER_ON_CAMERA, /**< Ligne METEO SUR CAMERA des options graphiques. */
    FT_TEXT_MENU_LIGHTING, /**< Ligne ECLAIRAGE des options graphiques. */
    FT_TEXT_MENU_LIGHTING_DYNAMIC, /**< Éclairage : dynamique. */
    FT_TEXT_MENU_SHADOWS, /**< Ligne OMBRES des options graphiques. */
    FT_TEXT_MENU_SHADOWS_SIMPLE, /**< Ombres : voitures seules. */
    FT_TEXT_MENU_SHADOWS_DETAILED, /**< Ombres : voitures et décor. */
    FT_TEXT_MENU_REFLECTIONS, /**< Ligne REFLETS des options graphiques. */
    FT_TEXT_MENU_REFLECTIONS_FULL, /**< Valeur COMPLETS de la ligne REFLETS (reflets en espace écran). */
    FT_TEXT_MENU_SMOOTH_INTERFACE, /**< Ligne LISSAGE INTERFACE des options graphiques. */
    FT_TEXT_MENU_FPS_COUNTER, /**< Ligne COMPTEUR FPS des options graphiques. */
    FT_TEXT_MENU_RIPPLES, /**< Ligne IMPACTS DE PLUIE des options graphiques. */
    FT_TEXT_MENU_SKY,     /**< Ligne CIEL des options graphiques (docs/SKY_PLAN.md). */
    FT_TEXT_MENU_RELIEF, /**< Ligne RELIEF des options graphiques. */
    FT_TEXT_MENU_ROUND_WHEELS, /**< Ligne ROUES RONDES des options graphiques. */
    FT_TEXT_MENU_FRAME_RATE, /**< Ligne IMAGES/SECONDE des options graphiques (docs/SMOOTH_FRAMES_PLAN.md). */
    FT_TEXT_MENU_FPS_36, /**< Valeur « 36 » (images par seconde du jeu de 1997). */
    FT_TEXT_MENU_FPS_60, /**< Valeur « 60 ». */
    FT_TEXT_MENU_FPS_120, /**< Valeur « 120 ». */
    FT_TEXT_MENU_FPS_144, /**< Valeur « 144 ». */
    FT_TEXT_MENU_FPS_MAX, /**< Valeur « MAX » : le rythme de l'écran. */
    FT_TEXT_MENU_MENU_SIZE, /**< Ligne TAILLE MENUS des options graphiques. */
    FT_TEXT_MENU_SIZE_NORMAL, /**< Valeur « NORMALE » (taille des menus). */
    FT_TEXT_MENU_SIZE_LARGE, /**< Valeur « GRANDE ». */
    FT_TEXT_MENU_SIZE_LARGER, /**< Valeur « TRES GRANDE ». */
    FT_TEXT_MENU_SUSPENSION, /**< Ligne SUSPENSION des options graphiques. */
    FT_TEXT_MENU_SMOOTH_SURFACES, /**< Ligne SURFACES LISSES des options graphiques. */
    FT_TEXT_MENU_ROUNDED_SHAPES, /**< Ligne FORMES ARRONDIES des options graphiques. */
    FT_TEXT_MENU_CAMERA_SHAKE, /**< Ligne SECOUSSES CAMERA des options graphiques. */
    FT_TEXT_MENU_TIME_OF_DAY, /**< Ligne MOMENT des options graphiques. */
    FT_TEXT_MENU_DAY, /**< Moment : jour. */
    FT_TEXT_MENU_DUSK, /**< Moment : crépuscule. */
    FT_TEXT_MENU_NIGHT, /**< Moment : nuit. */
    FT_TEXT_MENU_LIGHT_BALANCE, /**< Ligne LUMIERE du sous-menu ATMOSPHÈRE (docs/ATMOSPHERE_PLAN.md). */
    FT_TEXT_MENU_LIGHT_SOFT, /**< Lumière : douce. */
    FT_TEXT_MENU_LIGHT_REALISTIC, /**< Lumière : réaliste. */
    FT_TEXT_MENU_SUN_HEIGHT, /**< Ligne HAUTEUR DU SOLEIL du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_SUN_DIRECTION, /**< Ligne DIRECTION DU SOLEIL du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_MOON_PHASE, /**< Ligne PHASE DE LA LUNE du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_SOFT_SHADOWS, /**< Ligne OMBRES DOUCES du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_FILM_LOOK, /**< Ligne RENDU FILM du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_BLOOM, /**< Ligne HALO du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_GOD_RAYS, /**< Ligne RAYONS DE LUMIÈRE du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_AMBIENT_OCCLUSION, /**< Ligne OCCLUSION du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_CLOUDS, /**< Ligne NUAGES du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_RAIN_AMOUNT, /**< Ligne FORCE DE LA PLUIE du sous-menu ATMOSPHÈRE. */
    FT_TEXT_MENU_WIND, /**< Ligne VENT du sous-menu ATMOSPHÈRE. */
    FT_TEXT_WARNING_LAST, /**< Mode poursuite : la voiture est dernière (0x0043F050). */
    FT_TEXT_LAP_RECORD, /**< Message : record du tour. */
    FT_TEXT_TRACK_RECORD, /**< Message : record du circuit. */
    FT_TEXT_PLAYERS_TITLE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Titre du panneau des joueurs. */
    FT_TEXT_PLAYERS_FREE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Place libre du panneau « rejoindre ». */
    FT_TEXT_PLAYERS_KEYBOARD_LEFT, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Appareil : moitié gauche du clavier. */
    FT_TEXT_PLAYERS_KEYBOARD_RIGHT, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Appareil : moitié droite du clavier. */
    FT_TEXT_PLAYERS_UNPLUGGED, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Appareil débranché. */
    FT_TEXT_PLAYERS_CHOOSE_CAR, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Titre du choix des voitures. */
    FT_TEXT_PLAYERS_READY, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Joueur prêt. */
    FT_TEXT_PLAYERS_SETTINGS, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Titre des réglages d'un joueur. */
    FT_TEXT_PLAYERS_DEVICE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Ligne de l'appareil. */
    FT_TEXT_PLAYERS_ACTION_LEFT, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : gauche. */
    FT_TEXT_PLAYERS_ACTION_RIGHT, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : droite. */
    FT_TEXT_PLAYERS_ACTION_ACCELERATE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : accélérer. */
    FT_TEXT_PLAYERS_ACTION_BRAKE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : freiner. */
    FT_TEXT_PLAYERS_ACTION_GEAR_UP, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : rapport supérieur. */
    FT_TEXT_PLAYERS_ACTION_GEAR_DOWN, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : rapport inférieur. */
    FT_TEXT_PLAYERS_ACTION_TURBO, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : turbo. */
    FT_TEXT_PLAYERS_ACTION_REAR_VIEW, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : regard arrière. */
    FT_TEXT_PLAYERS_ACTION_PAUSE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Action : pause. */
    FT_TEXT_PLAYERS_ACTION_HEADLIGHTS, /**< Recomp : Action : phares. */
    FT_TEXT_PLAYERS_DEFAULTS, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Ligne des commandes par défaut. */
    FT_TEXT_PLAYERS_GEARBOX, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Ligne de la boîte. */
    FT_TEXT_PLAYERS_MANUAL, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Boîte manuelle. */
    FT_TEXT_PLAYERS_AUTOMATIC, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Boîte automatique. */
    FT_TEXT_PLAYERS_AUTO_ACCELERATE, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Ligne de l'accélération automatique. */
    FT_TEXT_PLAYERS_PRESS_CONTROL, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Saisie d'une commande. */
    FT_TEXT_PLAYERS_TAKEN, /**< Recomp (docs/MULTIPLAYER_PLAN.md) : Commande déjà prise par un autre joueur (suivi de son numéro). */
    FT_TEXT_3DFX_TITLE, /**< Recomp (docs/3DFX_PLAN.md) : titre du sous-menu 3DFX. */
    FT_TEXT_MENU_OPTIONS_ATMOSPHERE, /**< Recomp (docs/SKY_PLAN.md) : entrée ATMOSPHÈRE de la page OPTIONS. */
    FT_TEXT_ATMOSPHERE_TITLE, /**< Titre du sous-menu ATMOSPHÈRE. */
    FT_TEXT_3DFX_PRESET, /**< Ligne PRÉRÉGLAGE du sous-menu 3DFX. */
    FT_TEXT_3DFX_EFFECTS, /**< Ligne EFFETS du sous-menu 3DFX. */
    FT_TEXT_3DFX_SCENERY, /**< Ligne DÉCOR du sous-menu 3DFX. */
    FT_TEXT_3DFX_RAIN, /**< Ligne PLUIE du sous-menu 3DFX. */
    FT_TEXT_3DFX_SHADOWS, /**< Ligne OMBRES du sous-menu 3DFX. */
    FT_TEXT_3DFX_COLORS, /**< Ligne COULEURS du sous-menu 3DFX. */
    FT_TEXT_3DFX_ORIGINAL, /**< Valeur : celle du jeu. */
    FT_TEXT_3DFX_3DFX, /**< Valeur : celle de la version 3dfx. */
    FT_TEXT_3DFX_CUSTOM, /**< Valeur du préréglage : lignes mélangées. */
    FT_TEXT_3DFX_24_BIT, /**< Valeur : couleurs 24 bits. */
    FT_TEXT_3DFX_16_BIT, /**< Valeur : couleurs 16 bits. */
    FT_TEXT_MENU_OPTIONS_3DFX, /**< Entrée 3DFX de la page OPTIONS. */
    FT_TEXT_LOBBY_NAME, /**< Ligne NOM du salon : nom du joueur 1. */
    FT_TEXT_LOBBY_CREATE, /**< Ligne CRÉER UNE PARTIE du salon. */
    FT_TEXT_LOBBY_ADDRESS, /**< Ligne ADRESSE du salon : adresse de l'hôte à rejoindre. */
    FT_TEXT_LOBBY_JOIN, /**< Ligne REJOINDRE CETTE ADRESSE du salon. */
    FT_TEXT_LOBBY_FOUND, /**< Titre de la liste des parties trouvées sur le réseau local. */
    FT_TEXT_LOBBY_SEARCHING, /**< Aucune partie trouvée pour l'instant. */
    FT_TEXT_LOBBY_CONNECTING, /**< Connexion à une partie en cours. */
    FT_TEXT_NETWORK_LINK, /**< Recomp : qualité de la liaison sur la page de session (aller-retour en ms, pertes en %). */
    FT_TEXT_NET_NOT_FOUND, /**< Salon : aucun hôte n'a répondu. */
    FT_TEXT_NET_CLOSED, /**< Salon : l'hôte refuse (course lancée ou partie pleine). */
    FT_TEXT_NET_VERSION, /**< Salon : l'hôte a une autre version de la recomp. */
    FT_TEXT_NET_PORT_BUSY, /**< Salon : le port de la partie est déjà pris sur ce poste. */
    FT_TEXT_NET_HOST_LEFT, /**< Salon : l'hôte est parti pendant l'attente de la course. */
    FT_TEXT_MENU_UPDATES, /**< Recomp : Ligne MISES A JOUR des options graphiques (vérification au lancement). */
    FT_TEXT_UPDATE_AVAILABLE, /**< Recomp : Mise à jour : titre du panneau, suivi du numéro de version. */
    FT_TEXT_UPDATE_INSTALL, /**< Recomp : Mise à jour : télécharger, installer et relancer le jeu. */
    FT_TEXT_UPDATE_LATER, /**< Recomp : Mise à jour : ne pas l'installer maintenant. */
    FT_TEXT_UPDATE_DOWNLOADING, /**< Recomp : Mise à jour : téléchargement en cours. */
    FT_TEXT_UPDATE_FAILED, /**< Recomp : Mise à jour : téléchargement manqué. */
    FT_TEXT_PREPARING_3D, /**< Recomp (docs/FAST_START_PLAN.md) : libellé de la barre de préparation du moteur 3D. */
    FT_TEXT_MENU_CONTROLLER, /**< Recomp (issue 11) : valeur MANETTE de la ligne COMMANDES des joueurs 1 et 2. */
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
