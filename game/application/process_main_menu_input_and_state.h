/**
 * @file process_main_menu_input_and_state.h
 * @brief Pages du menu principal, traitement de ses entrées et codes secrets.
 */
#ifndef FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#define FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#include "game/application/menu_object_records.h"
#include "render/software/sprite_descriptor.h"
#include "game/renderer/cdp_types.h"

#include "game/application/main_menu_runtime.h"
#include "game/application/menu_pages.h"

/** Valeur rendue par ft_app_process_main_menu_input_and_state quand le menu a pris l'entrée (0x441). */
#define FT_MENU_INPUT_HANDLED 1089

/** Page anglaise « question « Quitter ? » ». */
extern FtMenuObjectRecord g_menu_en_quit_confirmation;
/** Page anglaise « question « Rétablir les réglages ? » ». */
extern FtMenuObjectRecord g_menu_en_restore_settings_confirmation;
/** Page anglaise « question « Effacer les fantômes ? » ». */
extern FtMenuObjectRecord g_menu_en_reset_ghost_confirmation;
/** Page anglaise « réglage de la manette du joueur 1 ». */
extern FtMenuObjectRecord g_menu_en_player1_joystick_calibration;
/** Page anglaise « réglage de la manette du joueur 2 ». */
extern FtMenuObjectRecord g_menu_en_player2_joystick_calibration;
/** Page anglaise « réglage du pédalier du joueur 1 ». */
extern FtMenuObjectRecord g_menu_en_player1_pedals_calibration;
/** Page anglaise « réglage du pédalier du joueur 2 ». */
extern FtMenuObjectRecord g_menu_en_player2_pedals_calibration;
/** Page anglaise « touches du joueur 1 ». */
extern FtMenuObjectRecord g_menu_en_player1_keys;
/** Page anglaise « touches du joueur 2 ». */
extern FtMenuObjectRecord g_menu_en_player2_keys;
/** Page anglaise « options de course ». */
extern FtMenuObjectRecord g_menu_en_race_options;
/** Page anglaise « options d'affichage ». */
extern FtMenuObjectRecord g_menu_en_display_options;
/** Page anglaise « options du son ». */
extern FtMenuObjectRecord g_menu_en_sound_options;
/** Page anglaise « options du joueur 1 ». */
extern FtMenuObjectRecord g_menu_en_player1_options;
/** Page anglaise « options du joueur 2 ». */
extern FtMenuObjectRecord g_menu_en_player2_options;
/** Page anglaise « partie en réseau ». */
extern FtMenuObjectRecord g_menu_en_network_session;
/** Page anglaise « choix du circuit ». */
extern FtMenuObjectRecord g_menu_en_track;
/** Page anglaise « voiture du joueur 2 ». */
extern FtMenuObjectRecord g_menu_en_player2_car;
/** Page anglaise « voiture du joueur 1 ». */
extern FtMenuObjectRecord g_menu_en_player1_car;
/** Page anglaise « mode de jeu ». */
extern FtMenuObjectRecord g_menu_en_game_mode;
/** Page anglaise « rôle en réseau (créer ou rejoindre) ». */
extern FtMenuObjectRecord g_menu_en_network_role;
/** Page anglaise « plusieurs joueurs ». */
extern FtMenuObjectRecord g_menu_en_multiplayer;
/** Page anglaise « meilleurs temps ». */
extern FtMenuObjectRecord g_menu_en_best_times;
/** Page anglaise « options ». */
extern FtMenuObjectRecord g_menu_en_options;
/** Page anglaise « menu principal ». */
extern FtMenuObjectRecord g_menu_en_main;
/** Page du choix de la langue, commune aux six langues (première page affichée). */
extern FtMenuObjectRecord g_menu_language_page;
/** Pages du menu en anglais, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_en_screens[128];
/** Pages du menu en allemand, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_de_screens[128];
/** Pages du menu en italien, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_it_screens[128];
/** Pages du menu en espagnol, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_es_screens[128];
/** Pages du menu en suédois, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_sv_screens[128];
/** Pages du menu en français, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_fr_screens[128];
/** Tables d'origine des pages : 25 pages par langue, 6 langues, dans l'ordre de FtMenuPage. */
extern FtMenuObjectRecord *g_menu_default_language_pages[150];
/** 1 quand la page de menu doit être redessinée. */
extern int32_t g_menu_needs_redraw;
/** Voitures proposées dans les pages de choix de voiture (numéros de voiture, dans l'ordre). */
extern int32_t g_menu_available_car_indices[11];
/** 1 quand l'image du circuit choisi doit être rechargée. */
extern int32_t g_menu_is_track_picture_refresh_requested;
/** Nombre de voitures proposées (6, 11 avec le code secret). */
extern int32_t g_menu_available_car_count;
/** Pages de chaque langue (0 anglais à 5 français), recopiées au démarrage depuis g_menu_default_language_pages. */
extern FtMenuObjectRecord *g_menu_language_pages[6][FT_MENU_PAGE_COUNT];
/** Drapeaux des codes secrets tapés au clavier, inversés à chaque saisie (sept codes). */
extern int32_t g_keyboard_cheat_toggle_flags[10];

/** Libellés des circuits des six langues, pages du menu et réglages. Le dernier libellé de chaque
 * groupe garde ses champs de fin déjà initialisés. */
FtMenuObjectRecord *ft_app_initialize_track_label_record_banks(void);
/** Traite une entrée dans la page de menu courante : input_code est comparé aux touches des
 *  entrées, command est l'ordre de navigation (-6, -3, 6, 3...). Rend FT_MENU_INPUT_HANDLED quand
 *  le menu a pris l'entrée, sinon 0. */
int __cdecl ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command);
/** Reconnaît les codes secrets tapés au clavier et applique leurs effets aux pages du menu
 *  (circuits et voitures supplémentaires). */
void ft_app_process_keyboard_cheat_codes(void);

/** Pages de la langue courante, copiées depuis g_menu_language_pages au changement de langue. */
extern FtMenuObjectRecord *g_menu_pages[25]; /** FT_MENU_PAGE_COUNT (menu_pages.h) */
extern FtMenuTransition g_render_default_transitions[25];

#endif /* FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H */
