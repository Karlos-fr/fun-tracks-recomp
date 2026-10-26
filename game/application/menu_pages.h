#ifndef FUNTRACKS_MENU_PAGES_H
#define FUNTRACKS_MENU_PAGES_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"

/* Rang d'une page dans la table des pages du menu (g_menu_pages) : l'ordre des tables d'origine
 * de 0x00490788, une table de 25 pages par langue. */
enum FtMenuPage {
    FT_MENU_PAGE_MAIN = 0,
    FT_MENU_PAGE_OPTIONS = 1,
    FT_MENU_PAGE_MULTIPLAYER = 2,
    FT_MENU_PAGE_GAME_MODE = 3,
    FT_MENU_PAGE_PLAYER1_CAR = 4,
    FT_MENU_PAGE_PLAYER2_CAR = 5,
    FT_MENU_PAGE_TRACK = 6,
    FT_MENU_PAGE_NETWORK_ROLE = 7,
    FT_MENU_PAGE_NETWORK_SESSION = 8,
    FT_MENU_PAGE_DISPLAY_OPTIONS = 9,
    FT_MENU_PAGE_SOUND_OPTIONS = 10,
    FT_MENU_PAGE_PLAYER1_OPTIONS = 11,
    FT_MENU_PAGE_PLAYER2_OPTIONS = 12,
    FT_MENU_PAGE_PLAYER1_KEYS = 13,
    FT_MENU_PAGE_PLAYER2_KEYS = 14,
    FT_MENU_PAGE_RACE_OPTIONS = 15,
    FT_MENU_PAGE_BEST_TIMES = 16,
    FT_MENU_PAGE_PLAYER1_JOYSTICK_CALIBRATION = 17,
    FT_MENU_PAGE_PLAYER2_JOYSTICK_CALIBRATION = 18,
    FT_MENU_PAGE_PLAYER1_PEDALS_CALIBRATION = 19,
    FT_MENU_PAGE_PLAYER2_PEDALS_CALIBRATION = 20,
    FT_MENU_PAGE_LANGUAGE = 21,
    FT_MENU_PAGE_QUIT_CONFIRMATION = 22,
    FT_MENU_PAGE_RESTORE_SETTINGS_CONFIRMATION = 23,
    FT_MENU_PAGE_RESET_GHOST_CONFIRMATION = 24,
    FT_MENU_PAGE_COUNT = 25
};

/* Pages de la langue courante (enregistrements FtMenuObjectRecord), par rang FtMenuPage. */
extern FtMenuObjectRecord *g_menu_pages[FT_MENU_PAGE_COUNT];

#endif
