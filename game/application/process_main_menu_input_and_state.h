/**
 * @file process_main_menu_input_and_state.h
 * @brief Pages du menu principal, traitement de ses entrées et codes secrets.
 */
#ifndef FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#define FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#include "render/ft_render_options.h"
#include "game/application/menu_object_records.h"
#include "render/software/sprite_descriptor.h"
#include "game/renderer/cdp_types.h"

#include "game/application/main_menu_runtime.h"
#include "game/application/menu_pages.h"

/** Valeur rendue par ft_app_process_main_menu_input_and_state quand le menu a pris l'entrée (0x441). */
#define FT_MENU_INPUT_HANDLED 1089

/** Page « question « Quitter ? » ». */
extern FtMenuObjectRecord g_menu_quit_confirmation;
/** Page « question « Rétablir les réglages ? » ». */
extern FtMenuObjectRecord g_menu_restore_settings_confirmation;
/** Page « question « Effacer les fantômes ? » ». */
extern FtMenuObjectRecord g_menu_reset_ghost_confirmation;
/** Page « réglage de la manette du joueur 1 ». */
extern FtMenuObjectRecord g_menu_player1_joystick_calibration;
/** Page « réglage de la manette du joueur 2 ». */
extern FtMenuObjectRecord g_menu_player2_joystick_calibration;
/** Page « réglage du pédalier du joueur 1 ». */
extern FtMenuObjectRecord g_menu_player1_pedals_calibration;
/** Page « réglage du pédalier du joueur 2 ». */
extern FtMenuObjectRecord g_menu_player2_pedals_calibration;
/** Page « touches du joueur 1 ». */
extern FtMenuObjectRecord g_menu_player1_keys;
/** Page « touches du joueur 2 ». */
extern FtMenuObjectRecord g_menu_player2_keys;
/** Page « options de course ». */
extern FtMenuObjectRecord g_menu_race_options;
/** Page « options d'affichage ». */
extern FtMenuObjectRecord g_menu_display_options;
/** Page « options du son ». */
extern FtMenuObjectRecord g_menu_sound_options;
/** Page « options du joueur 1 ». */
extern FtMenuObjectRecord g_menu_player1_options;
/** Page « options du joueur 2 ». */
extern FtMenuObjectRecord g_menu_player2_options;
/** Page « partie en réseau ». */
extern FtMenuObjectRecord g_menu_network_session_page;
/** Page « choix du circuit ». */
extern FtMenuObjectRecord g_menu_track;
/** Page « voiture du joueur 2 ». */
extern FtMenuObjectRecord g_menu_player2_car;
/** Page « voiture du joueur 1 ». */
extern FtMenuObjectRecord g_menu_player1_car;
/** Page « mode de jeu ». */
extern FtMenuObjectRecord g_menu_game_mode;
/** Page « rôle en réseau (créer ou rejoindre) ». */
extern FtMenuObjectRecord g_menu_network_role;
/** Page « plusieurs joueurs ». */
extern FtMenuObjectRecord g_menu_multiplayer;
/** Page « meilleurs temps ». */
extern FtMenuObjectRecord g_menu_best_times;
/** Page « options ». */
extern FtMenuObjectRecord g_menu_options;
/** Page « menu principal ». */
extern FtMenuObjectRecord g_menu_main;
/** Page du choix de la langue, commune aux six langues (première page affichée). */
extern FtMenuObjectRecord g_menu_language_page;
/** Pages du menu, rangées comme FtMenuPage puis entrées de transition (128). */
extern FtMenuObjectRecord *g_menu_screen_table[128];
/** Choix de la ligne « langue » des options de jeu : 0 langue du système, 1 + FtLanguage sinon. */
extern int32_t g_menu_language_choice;
/** Choix de la ligne MOTEUR des options graphiques : rang du moteur (ft_render_engine_at). */
extern int32_t g_menu_engine_choice;
/** Choix de la ligne FORMAT des options graphiques : 0 écran large, 1 4:3. */
extern int32_t g_menu_format_choice;
/** Choix de la ligne DEMO EN FOND des options graphiques : 0 non, 1 oui. */
extern int32_t g_menu_demo_choice;
/** Choix de la ligne MISES A JOUR des options graphiques : 0 non, 1 oui (vérification au lancement). */
extern int32_t g_menu_update_choice;
/** Rangs des lignes des options graphiques (docs/MENU_PLAN.md, étape 3 : MOTEUR en premier, puis
 *  les six lignes du jeu, FORMAT et DEMO EN FOND). */
#define FT_MENU_DISPLAY_OPTIONS_ENGINE 0
#define FT_MENU_DISPLAY_OPTIONS_RESOLUTION 1
#define FT_MENU_DISPLAY_OPTIONS_SMOOTHING 3
#define FT_MENU_DISPLAY_OPTIONS_PERSPECTIVE 4
#define FT_MENU_DISPLAY_OPTIONS_FORMAT 7
#define FT_MENU_DISPLAY_OPTIONS_DEMO 8
#define FT_MENU_DISPLAY_OPTIONS_UPDATES 9
/** Rang de la première ligne des améliorations du rendu dans la page des options graphiques. */
#define FT_MENU_DISPLAY_OPTIONS_FIRST_RENDER_OPTION 10
/** Entrées de la page OPTIONS : les 7 du jeu, puis JOUEURS, 3DFX et ATMOSPHÈRE (recomp, en 3D
 *  seulement : la page en montre 7 avec le moteur logiciel). */
#define FT_MENU_OPTIONS_GAME_ITEM_COUNT 7
#define FT_MENU_OPTIONS_ITEM_COUNT 10
/** Lignes de la page des options graphiques : les dix du jeu et de la recomp, puis les améliorations. */
#define FT_MENU_DISPLAY_OPTIONS_ITEM_COUNT (FT_MENU_DISPLAY_OPTIONS_FIRST_RENDER_OPTION + FT_RENDER_OPTION_GRAPHICS_COUNT)
/** Choix des lignes des améliorations du rendu, une par FtRenderOption (ajout de la recomp). */
extern int32_t g_menu_render_option_choices[FT_RENDER_OPTION_GRAPHICS_COUNT];
/** Pages du menu, dans l'ordre de FtMenuPage. */
extern FtMenuObjectRecord *g_menu_default_pages[FT_MENU_PAGE_COUNT];
/** 1 quand la page de menu doit être redessinée. */
extern int32_t g_menu_needs_redraw;
/** Voitures proposées dans les pages de choix de voiture (numéros de voiture, dans l'ordre). */
extern int32_t g_menu_available_car_indices[11];
/** 1 quand l'image du circuit choisi doit être rechargée. */
extern int32_t g_menu_is_track_picture_refresh_requested;
/** Nombre de voitures proposées (6, 11 avec le code secret). */
extern int32_t g_menu_available_car_count;
/** Drapeaux des codes secrets tapés au clavier, inversés à chaque saisie (sept codes). */
extern int32_t g_keyboard_cheat_toggle_flags[10];

/**
 * @brief Pages du menu et réglages : libellés dans la langue courante (l'original écrivait ici les libellés
 *        des circuits de chacune des six langues), choix de chaque page, puis fun_win.btz.
 * @return La première page du menu.
 */
FtMenuObjectRecord *ft_app_initialize_track_label_record_banks(void);
/**
 * @brief Traite une entrée dans la page de menu courante.
 * @param input_code Code comparé aux touches des entrées.
 * @param command Ordre de navigation (-6, -3, 6, 3...).
 * @return FT_MENU_INPUT_HANDLED quand le menu a pris l'entrée, sinon 0.
 */
int __cdecl ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command);
/** Reconnaît les codes secrets tapés au clavier et applique leurs effets aux pages du menu
 *  (circuits et voitures supplémentaires). */
void ft_app_process_keyboard_cheat_codes(void);

/** Pages du menu, dans l'ordre de FtMenuPage. */
extern FtMenuObjectRecord *g_menu_pages[25]; /** FT_MENU_PAGE_COUNT (menu_pages.h) */
extern FtMenuTransition g_render_default_transitions[25];

#endif /* FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H */
