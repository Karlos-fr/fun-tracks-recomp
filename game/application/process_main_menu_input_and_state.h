#ifndef FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#define FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H
#include "game/application/menu_object_records.h"
#include "render/software/sprite_descriptor.h"
#include "game/renderer/cdp_types.h"

#include "game/application/main_menu_runtime.h"
#include "game/application/menu_pages.h"

extern FtMenuObjectRecord g_menu_en_quit_confirmation;
extern FtMenuObjectRecord g_menu_en_restore_settings_confirmation;
extern FtMenuObjectRecord g_menu_en_reset_ghost_confirmation;
extern FtMenuObjectRecord g_menu_en_player1_joystick_calibration;
extern FtMenuObjectRecord g_menu_en_player2_joystick_calibration;
extern FtMenuObjectRecord g_menu_en_player1_pedals_calibration;
extern FtMenuObjectRecord g_menu_en_player2_pedals_calibration;
extern FtMenuObjectRecord g_menu_en_player1_keys;
extern FtMenuObjectRecord g_menu_en_player2_keys;
extern FtMenuObjectRecord g_menu_en_race_options;
extern FtMenuObjectRecord g_menu_en_display_options;
extern FtMenuObjectRecord g_menu_en_sound_options;
extern FtMenuObjectRecord g_menu_en_player1_options;
extern FtMenuObjectRecord g_menu_en_player2_options;
extern FtMenuObjectRecord g_menu_en_network_session;
extern FtMenuObjectRecord g_menu_en_track;
extern FtMenuObjectRecord g_menu_en_player2_car;
extern FtMenuObjectRecord g_menu_en_player1_car;
extern FtMenuObjectRecord g_menu_en_game_mode;
extern FtMenuObjectRecord g_menu_en_network_role;
extern FtMenuObjectRecord g_menu_en_multiplayer;
extern FtMenuObjectRecord g_menu_en_best_times;
extern FtMenuObjectRecord g_menu_en_options;
extern FtMenuObjectRecord g_menu_en_main;
extern FtMenuObjectRecord g_menu_language_page;
extern FtMenuObjectRecord *g_menu_en_screens[128];
extern FtMenuObjectRecord *g_menu_de_screens[128];
extern FtMenuObjectRecord *g_menu_it_screens[128];
extern FtMenuObjectRecord *g_menu_es_screens[128];
extern FtMenuObjectRecord *g_menu_sv_screens[128];
extern FtMenuObjectRecord *g_menu_fr_screens[128];
/** Tables d'origine des pages : 25 pages par langue, 6 langues, dans l'ordre de FtMenuPage. */
extern FtMenuObjectRecord *g_menu_default_language_pages[150];
extern int32_t g_menu_needs_redraw;
extern int32_t g_menu_available_car_indices[11];
extern int32_t g_menu_is_track_picture_refresh_requested;
extern int32_t g_menu_available_car_count;
/** Pages de chaque langue (0 anglais à 5 français), recopiées au démarrage depuis g_menu_default_language_pages. */
extern FtMenuObjectRecord *g_menu_language_pages[6][FT_MENU_PAGE_COUNT];
extern int32_t g_keyboard_cheat_toggle_flags[10];

/** Libellés des circuits des six langues, pages du menu et réglages. Le dernier libellé de chaque
 * groupe garde ses champs de fin déjà initialisés. */
FtMenuObjectRecord *ft_app_initialize_track_label_record_banks(void);
int __cdecl ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command);
void ft_app_process_keyboard_cheat_codes(void);

/** Pages de la langue courante, copiées depuis g_menu_language_pages au changement de langue. */
extern FtMenuObjectRecord *g_menu_pages[25]; /** FT_MENU_PAGE_COUNT (menu_pages.h) */
extern FtMenuTransition g_render_default_transitions[25];

#endif /* FUNTRACKS_APPLICATION_PROCESS_MAIN_MENU_INPUT_AND_STATE_H */
