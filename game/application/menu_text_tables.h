/**
 * @file menu_text_tables.h
 * @brief Textes et tables des menus : textes par langue, noms, touches, actions et images.
 */
#ifndef FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H
#define FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H

#include "game/base_types.h"
#include "game/renderer/display_modes.h"
#include "game/application/menu_object_records.h"

/** Noms du générique (codage des polices du jeu), terminés par un pointeur nul ; les textes des
 *  menus par langue sont dans game/text/ft_text.c. */
extern const char *g_menu_credits_names[18];
/** Noms des circuits, par rang (le dernier : nom vide). */
extern char *g_menu_track_display_names[8];

/** Meilleurs temps par défaut des circuits (noms de trois lettres et
 *  temps), recopiés dans les réglages quand ils sont remis à zéro. */
extern unsigned char g_app_default_configuration_word_storage[840];
/** Comptes à rebours des textes animés des menus. */
extern double g_app_timed_text_slot_countdowns[10];
/** Les trois modes : 320 × 200, 640 × 480, 800 × 600. Origine : 0x0047DC28. */
extern FtDisplayDimensions g_display_dimensions[3];
/** Codes secrets, lus par ft_app_process_keyboard_cheat_codes (0x00409ED0). */
extern const char *g_keyboard_cheat_code_table[7];
/** Codes de trois lettres des voitures, affichés dans les choix de voiture. */
extern const char *g_menu_car_short_names[12];
/** Étapes du générique (mots de 16 bits ; -1, -2, -3 : marqueurs). */
extern uint8_t g_menu_credits_phases[128];
/** 1 pour chaque code de touche qu'on peut attribuer à une commande. */
extern uint8_t g_menu_default_assignable_keys[256];
/** Ordre de menu de chaque code de touche (250 retour, 6 validation...). */
extern uint8_t g_menu_default_key_commands[256];
/** Actions des entrées de menu (quitter, départ, réglages par défaut,
 *  effacer les fantômes...). */
/** Rappels des entrées des menus : les cinq du jeu, puis les entrées JOUEURS et 3DFX de la page OPTIONS (recomp). */
#define FT_MENU_TRANSITION_CALLBACK_COUNT 8
/** Action (FtMenuItem.action) de l'entrée JOUEURS de la page OPTIONS : son rappel, sixième. */
#define FT_MENU_ACTION_PLAYERS_SETTINGS 6
/** Action de l'entrée 3DFX de la page OPTIONS : son rappel, septième (docs/3DFX_PLAN.md). */
#define FT_MENU_ACTION_3DFX_SETTINGS 7
/** Action de l'entrée ATMOSPHÈRE de la page OPTIONS : son rappel, huitième (docs/SKY_PLAN.md). */
#define FT_MENU_ACTION_ATMOSPHERE_SETTINGS 8
/** Rappels des entrées des menus (FtMenuItem.action n : rappel n - 1). */
extern FtMenuTransitionCallback g_menu_default_transition_callbacks[FT_MENU_TRANSITION_CALLBACK_COUNT];
/** Vidéos de la séquence d'accueil (baltazar/data/ign1.cdp à ign6.cdp). */
extern const char *g_menu_intro_video_files[6];
/** Recomp : mêmes vidéos sous les noms d'Ignition (version anglaise, vendue sur Steam et GOG), prises
 *  quand celles de Fun Tracks manquent. */
extern const char *g_menu_intro_video_files_ignition[6];
/** 1 tant que le son d'ambiance des menus reste à lancer. */
extern int32_t g_menu_is_ambient_sound_pending;
/** 1 jusqu'à la première entrée dans les menus (la séquence d'accueil
 *  est alors jouée). */
extern int32_t g_menu_is_first_frontend_entry;
/** Ordre de menu de chaque code de touche, pour les pages de menu. */
extern uint8_t g_menu_key_commands[256];
/** Décalage de l'image de chaque circuit dans les images des circuits du menu. */
extern int32_t g_menu_renderer_offsets[8];
/** 1 une fois l'avertissement « pas de carte son » accepté. */
extern int32_t g_sound_card_warning_acknowledged;

#endif /* FUNTRACKS_APPLICATION_MENU_TEXT_TABLES_H */
