/**
 * @file menu_captions.c
 * @brief Libellés des pages du menu, en un seul exemplaire, remplis dans la langue choisie.
 *
 * Origine : libellés des tables de 1997 (0x0047EAE0-0x004920EF), dont ceux des circuits que
 * 0x00404A40 écrivait au démarrage pour chaque langue (noms de g_menu_track_display_names) ; réunis par la recomp
 * (docs/LANGUAGES_PLAN.md, étape 4).
 */
#include "render/ft_render_options.h"
#include "game/application/menu_captions.h"

#include <stddef.h>

#include "game/text/ft_text.h"
#include "game/application/menu_canvas.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "render/software/lft_font.h"

/** Texte d'un libellé : aucun. */
#define FT_MENU_CAPTION_NONE (-100)

/** Libellé dans les six langues : seuls le texte et les abscisses changent avec la langue. */
typedef struct FtMenuCaption {
    int16_t text;                         /**< FtTextId, ou FT_MENU_CAPTION_NONE. */
    int16_t image_y;                      /**< Ordonnée de l'image (aucune image dans le jeu). */
    int16_t image_width;                  /**< Largeur de l'image. */
    int16_t image_height;                 /**< Hauteur de l'image. */
    int16_t image_pitch;                  /**< Octets d'une ligne de l'image. */
    int16_t y;                            /**< Ordonnée du texte. */
    int16_t font_index;                   /**< Police du texte. */
    int16_t image_x[FT_LANGUAGE_COUNT];   /**< Abscisse de l'image, par langue. */
    int16_t x[FT_LANGUAGE_COUNT];         /**< Abscisse du texte, par langue. */
} FtMenuCaption;

/** Libellés d'une entrée : le tableau rempli et ses sources. */
typedef struct FtMenuCaptionGroup {
    FtMenuTextElement *captions;
    const FtMenuCaption *sources;
    int count;
} FtMenuCaptionGroup;

/* Origine : 0x0047EAE0 g_FtMenuTextElements_0047EAE0. */
FtMenuTextElement g_menu_confirmation_yes_captions[2];
static const FtMenuCaption s_confirmation_yes_captions[2] = {
    { FT_TEXT_MENU_YES, 15, 16, 16, 128, 15, 1, { -36, -36, -36, -36, -36, -36 }, { -20, -20, -20, -20, -20, -20 } },
    { FT_TEXT_MENU_YES, 15, 16, 16, 128, 15, 0, { -36, -36, -36, -36, -36, -36 }, { -20, -20, -20, -20, -20, -20 } }
};

/* Origine : 0x0047EB10 g_FtMenuTextElements_0047EB10. */
FtMenuTextElement g_menu_confirmation_no_captions[2];
static const FtMenuCaption s_confirmation_no_captions[2] = {
    { FT_TEXT_MENU_NO, 34, 16, 16, 128, 34, 1, { -36, -36, -36, -36, -36, -36 }, { -20, -20, -20, -20, -20, -20 } },
    { FT_TEXT_MENU_NO, 34, 16, 16, 128, 34, 0, { -36, -36, -36, -36, -36, -36 }, { -20, -20, -20, -20, -20, -20 } }
};

/* Origine : 0x0047EC68 g_FtMenuTextElements_0047EC68. */
FtMenuTextElement g_menu_player1_keys_turn_left_captions[2];
static const FtMenuCaption s_player1_keys_turn_left_captions[2] = {
    { FT_TEXT_MENU_TURN_LEFT, -74, 16, 16, 128, -74, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_TURN_LEFT, -74, 16, 16, 128, -74, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047EC98 g_FtMenuTextElements_0047EC98. */
FtMenuTextElement g_menu_player1_keys_turn_right_captions[2];
static const FtMenuCaption s_player1_keys_turn_right_captions[2] = {
    { FT_TEXT_MENU_TURN_RIGHT, -55, 16, 16, 128, -55, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_TURN_RIGHT, -55, 16, 16, 128, -55, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047ECC8 g_FtMenuTextElements_0047ECC8. */
FtMenuTextElement g_menu_player1_keys_accelerate_captions[2];
static const FtMenuCaption s_player1_keys_accelerate_captions[2] = {
    { FT_TEXT_MENU_ACC, -36, 16, 16, 128, -36, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_ACC, -36, 16, 16, 128, -36, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047ECF8 g_FtMenuTextElements_0047ECF8. */
FtMenuTextElement g_menu_player1_keys_brake_captions[2];
static const FtMenuCaption s_player1_keys_brake_captions[2] = {
    { FT_TEXT_MENU_BRAKE, -17, 16, 16, 128, -17, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_BRAKE, -17, 16, 16, 128, -17, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047ED28 g_FtMenuTextElements_0047ED28. */
FtMenuTextElement g_menu_player1_keys_gear_up_captions[2];
static const FtMenuCaption s_player1_keys_gear_up_captions[2] = {
    { FT_TEXT_MENU_GEAR_UP, 2, 16, 16, 128, 2, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_GEAR_UP, 2, 16, 16, 128, 2, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047ED58 g_FtMenuTextElements_0047ED58. */
FtMenuTextElement g_menu_player1_keys_gear_down_captions[2];
static const FtMenuCaption s_player1_keys_gear_down_captions[2] = {
    { FT_TEXT_MENU_GEAR_DOWN, 21, 16, 16, 128, 21, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_GEAR_DOWN, 21, 16, 16, 128, 21, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047ED88 g_FtMenuTextElements_0047ED88. */
FtMenuTextElement g_menu_player1_keys_boost_captions[2];
static const FtMenuCaption s_player1_keys_boost_captions[2] = {
    { FT_TEXT_MENU_BOOST, 40, 16, 16, 128, 40, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_BOOST, 40, 16, 16, 128, 40, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047EDB8 g_FtMenuTextElements_0047EDB8. */
FtMenuTextElement g_menu_player1_keys_rear_view_captions[2];
static const FtMenuCaption s_player1_keys_rear_view_captions[2] = {
    { FT_TEXT_MENU_REAR_VIEW, 59, 16, 16, 128, 59, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_REAR_VIEW, 59, 16, 16, 128, 59, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047EF88 g_FtMenuTextElements_0047EF88. */
FtMenuTextElement g_menu_player2_keys_turn_left_captions[2];
static const FtMenuCaption s_player2_keys_turn_left_captions[2] = {
    { FT_TEXT_MENU_TURN_LEFT, -74, 16, 16, 128, -74, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_TURN_LEFT, -74, 16, 16, 128, -74, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047EFB8 g_FtMenuTextElements_0047EFB8. */
FtMenuTextElement g_menu_player2_keys_turn_right_captions[2];
static const FtMenuCaption s_player2_keys_turn_right_captions[2] = {
    { FT_TEXT_MENU_TURN_RIGHT, -55, 16, 16, 128, -55, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_TURN_RIGHT, -55, 16, 16, 128, -55, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047EFE8 g_FtMenuTextElements_0047EFE8. */
FtMenuTextElement g_menu_player2_keys_accelerate_captions[2];
static const FtMenuCaption s_player2_keys_accelerate_captions[2] = {
    { FT_TEXT_MENU_ACC, -36, 16, 16, 128, -36, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_ACC, -36, 16, 16, 128, -36, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F018 g_FtMenuTextElements_0047F018. */
FtMenuTextElement g_menu_player2_keys_brake_captions[2];
static const FtMenuCaption s_player2_keys_brake_captions[2] = {
    { FT_TEXT_MENU_BRAKE, -17, 16, 16, 128, -17, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_BRAKE, -17, 16, 16, 128, -17, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F048 g_FtMenuTextElements_0047F048. */
FtMenuTextElement g_menu_player2_keys_gear_up_captions[2];
static const FtMenuCaption s_player2_keys_gear_up_captions[2] = {
    { FT_TEXT_MENU_GEAR_UP, 2, 16, 16, 128, 2, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_GEAR_UP, 2, 16, 16, 128, 2, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F078 g_FtMenuTextElements_0047F078. */
FtMenuTextElement g_menu_player2_keys_gear_down_captions[2];
static const FtMenuCaption s_player2_keys_gear_down_captions[2] = {
    { FT_TEXT_MENU_GEAR_DOWN, 21, 16, 16, 128, 21, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_GEAR_DOWN, 21, 16, 16, 128, 21, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F0A8 g_FtMenuTextElements_0047F0A8. */
FtMenuTextElement g_menu_player2_keys_boost_captions[2];
static const FtMenuCaption s_player2_keys_boost_captions[2] = {
    { FT_TEXT_MENU_BOOST, 40, 16, 16, 128, 40, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_BOOST, 40, 16, 16, 128, 40, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F0D8 g_FtMenuTextElements_0047F0D8. */
FtMenuTextElement g_menu_player2_keys_rear_view_captions[2];
static const FtMenuCaption s_player2_keys_rear_view_captions[2] = {
    { FT_TEXT_MENU_REAR_VIEW, 59, 16, 16, 128, 59, 1, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } },
    { FT_TEXT_MENU_REAR_VIEW, 59, 16, 16, 128, 59, 0, { -143, -154, -159, -157, -149, -151 }, { -127, -138, -143, -141, -133, -135 } }
};

/* Origine : 0x0047F2A8 g_FtMenuTextElements_0047F2A8. */
FtMenuTextElement g_menu_race_options_difficulty_captions[10];
static const FtMenuCaption s_race_options_difficulty_captions[10] = {
    { FT_TEXT_MENU_DIFFICULTY, -28, 16, 16, 128, -28, 1, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_DIFFICULTY, -28, 16, 16, 128, -28, 0, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_NOVICE, -28, 16, 16, 128, -28, 3, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_NOVICE, -28, 16, 16, 128, -28, 2, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_AMATEUR, -28, 16, 16, 128, -28, 3, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_AMATEUR, -28, 16, 16, 128, -28, 2, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_PRO, -28, 16, 16, 128, -28, 3, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_PRO, -28, 16, 16, 128, -28, 2, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_MIRROR, -28, 16, 16, 128, -28, 3, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_MIRROR, -28, 16, 16, 128, -28, 2, { 20, 4, -12, 24, -8, 18 }, { 36, 20, 4, 40, 8, 34 } }
};

/* Origine : 0x0047F398 g_FtMenuTextElements_0047F398. */
FtMenuTextElement g_menu_race_options_ghost_car_captions[6];
static const FtMenuCaption s_race_options_ghost_car_captions[6] = {
    { FT_TEXT_MENU_GHOST_CAR, -9, 16, 16, 128, -9, 1, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_GHOST_CAR, -9, 16, 16, 128, -9, 0, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_OFF, -9, 16, 16, 128, -9, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_OFF, -9, 16, 16, 128, -9, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_ON, -9, 16, 16, 128, -9, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_ON, -9, 16, 16, 128, -9, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } }
};

/* Origine : 0x0047F428 g_FtMenuTextElements_0047F428. */
FtMenuTextElement g_menu_race_options_obstacles_captions[6];
static const FtMenuCaption s_race_options_obstacles_captions[6] = {
    { FT_TEXT_MENU_OBSTACLES, 10, 16, 16, 128, 10, 1, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_OBSTACLES, 10, 16, 16, 128, 10, 0, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_OFF, 10, 16, 16, 128, 10, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_OFF, 10, 16, 16, 128, 10, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_ON, 10, 16, 16, 128, 10, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_ON, 10, 16, 16, 128, 10, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } }
};

/* Recomp : ligne « langue » des options de jeu (choix 0 : langue du système, puis les six
 * langues dans l'ordre de FtLanguage). */
FtMenuTextElement g_menu_race_options_language_captions[16];
static const FtMenuCaption s_race_options_language_captions[16] = {
    { FT_TEXT_MENU_LANGUAGE, 29, 16, 16, 128, 29, 1, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_LANGUAGE, 29, 16, 16, 128, 29, 0, { -125, -152, -155, -138, -120, -127 }, { -109, -136, -139, -122, -104, -111 } },
    { FT_TEXT_MENU_LANGUAGE_AUTO, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_AUTO, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_ENGLISH, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_ENGLISH, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_GERMAN, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_GERMAN, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_ITALIAN, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_ITALIAN, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_SPANISH, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_SPANISH, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_SWEDISH, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_SWEDISH, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_FRENCH, 29, 16, 16, 128, 29, 3, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } },
    { FT_TEXT_MENU_LANGUAGE_FRENCH, 29, 16, 16, 128, 29, 2, { 36, 20, 4, 40, 8, 34 }, { 36, 20, 4, 40, 8, 34 } }
};

/* Recomp (docs/WIDESCREEN_PLAN.md, étape 5) : libellés grisés ajoutés après ceux d'origine, pour
 * la ligne sans effet en 3D. */
/* Origine : 0x0047F510 g_FtMenuTextElements_0047F510. */
FtMenuTextElement g_menu_display_options_resolution_captions[16];
static const FtMenuCaption s_display_options_resolution_captions[16] = {
    { FT_TEXT_MENU_RESOLUTION, -28, 16, 16, 128, -28, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_RESOLUTION, -28, 16, 16, 128, -28, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_320X200, -28, 16, 16, 128, -28, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_320X200, -28, 16, 16, 128, -28, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_640X480, -28, 16, 16, 128, -28, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_640X480, -28, 16, 16, 128, -28, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_800X600, -28, 16, 16, 128, -28, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_800X600, -28, 16, 16, 128, -28, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_RESOLUTION, -28, 16, 16, 128, -28, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_RESOLUTION, -28, 16, 16, 128, -28, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_320X200, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_320X200, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_640X480, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_640X480, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_800X600, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_800X600, -28, 16, 16, 128, -28, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Origine : 0x0047F5D0 g_FtMenuTextElements_0047F5D0. */
FtMenuTextElement g_menu_display_options_screen_size_captions[10];
static const FtMenuCaption s_display_options_screen_size_captions[10] = {
    { FT_TEXT_MENU_SCREEN_SIZE, -9, 16, 16, 128, -9, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_SCREEN_SIZE, -9, 16, 16, 128, -9, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_TINY, -9, 16, 16, 128, -9, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_TINY, -9, 16, 16, 128, -9, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_SMALL, -9, 16, 16, 128, -9, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_SMALL, -9, 16, 16, 128, -9, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_MEDIUM, -9, 16, 16, 128, -9, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_MEDIUM, -9, 16, 16, 128, -9, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FULL, -9, 16, 16, 128, -9, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FULL, -9, 16, 16, 128, -9, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Recomp (docs/WIDESCREEN_PLAN.md, étape 5) : libellés grisés ajoutés après ceux d'origine, pour
 * la ligne sans effet en 3D. */
/* Origine : 0x0047F6C0 g_FtMenuTextElements_0047F6C0. */
FtMenuTextElement g_menu_display_options_mip_mapping_captions[12];
static const FtMenuCaption s_display_options_mip_mapping_captions[12] = {
    { FT_TEXT_MENU_MIP_MAPPING, 10, 16, 16, 128, 10, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_MIP_MAPPING, 10, 16, 16, 128, 10, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF_2, 10, 16, 16, 128, 10, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF_2, 10, 16, 16, 128, 10, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 10, 16, 16, 128, 10, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 10, 16, 16, 128, 10, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_MIP_MAPPING, 10, 16, 16, 128, 10, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_MIP_MAPPING, 10, 16, 16, 128, 10, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF_2, 10, 16, 16, 128, 10, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF_2, 10, 16, 16, 128, 10, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 10, 16, 16, 128, 10, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 10, 16, 16, 128, 10, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Recomp (docs/WIDESCREEN_PLAN.md, étape 5) : libellés grisés ajoutés après ceux d'origine, pour
 * la ligne sans effet en 3D. */
/* Origine : 0x0047F750 g_FtMenuTextElements_0047F750. */
FtMenuTextElement g_menu_display_options_perspective_polygons_captions[12];
static const FtMenuCaption s_display_options_perspective_polygons_captions[12] = {
    { FT_TEXT_MENU_PERSP_POLY, 29, 16, 16, 128, 29, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_PERSP_POLY, 29, 16, 16, 128, 29, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF_2, 29, 16, 16, 128, 29, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF_2, 29, 16, 16, 128, 29, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 29, 16, 16, 128, 29, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 29, 16, 16, 128, 29, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_PERSP_POLY, 29, 16, 16, 128, 29, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_PERSP_POLY, 29, 16, 16, 128, 29, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF_2, 29, 16, 16, 128, 29, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF_2, 29, 16, 16, 128, 29, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 29, 16, 16, 128, 29, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 29, 16, 16, 128, 29, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Origine : 0x0047F7E0 g_FtMenuTextElements_0047F7E0. */
FtMenuTextElement g_menu_display_options_skid_marks_captions[6];
static const FtMenuCaption s_display_options_skid_marks_captions[6] = {
    { FT_TEXT_MENU_SKID_MARKS, 48, 16, 16, 128, 48, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_SKID_MARKS, 48, 16, 16, 128, 48, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF_2, 48, 16, 16, 128, 48, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF_2, 48, 16, 16, 128, 48, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 48, 16, 16, 128, 48, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON_2, 48, 16, 16, 128, 48, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Origine : 0x0047F870 g_FtMenuTextElements_0047F870. */
FtMenuTextElement g_menu_display_options_smoke_captions[6];
static const FtMenuCaption s_display_options_smoke_captions[6] = {
    { FT_TEXT_MENU_SMOKE, 67, 16, 16, 128, 67, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_SMOKE, 67, 16, 16, 128, 67, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF, 67, 16, 16, 128, 67, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF, 67, 16, 16, 128, 67, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 67, 16, 16, 128, 67, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 67, 16, 16, 128, 67, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Recomp (docs/WIDESCREEN_PLAN.md, étape 1) : ligne MOTEUR des options graphiques ; une valeur
 * par moteur de la plateforme, dans l'ordre de ft_render_engine_at. */
FtMenuTextElement g_menu_display_options_engine_captions[FT_MENU_ENGINE_CAPTION_COUNT];
static const FtMenuCaption s_display_options_engine_captions[FT_MENU_ENGINE_CAPTION_COUNT] = {
    { FT_TEXT_MENU_ENGINE, 86, 16, 16, 128, 86, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_ENGINE, 86, 16, 16, 128, 86, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_ENGINE_SOFTWARE, 86, 16, 16, 128, 86, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_SOFTWARE, 86, 16, 16, 128, 86, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
#if defined(_WIN32) && defined(_WIN64)
    { FT_TEXT_MENU_ENGINE_DIRECT3D, 86, 16, 16, 128, 86, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_DIRECT3D, 86, 16, 16, 128, 86, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_VULKAN, 86, 16, 16, 128, 86, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_VULKAN, 86, 16, 16, 128, 86, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
#elif defined(__APPLE__)
    { FT_TEXT_MENU_ENGINE_METAL, 86, 16, 16, 128, 86, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_METAL, 86, 16, 16, 128, 86, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
#else
    { FT_TEXT_MENU_ENGINE_VULKAN, 86, 16, 16, 128, 86, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ENGINE_VULKAN, 86, 16, 16, 128, 86, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
#endif
};

/* Recomp : ligne MISES A JOUR des options graphiques (vérification au lancement, platform/ft_update.h). */
FtMenuTextElement g_menu_display_options_updates_captions[6];
static const FtMenuCaption s_display_options_updates_captions[6] = {
    { FT_TEXT_MENU_UPDATES, 143, 16, 16, 128, 143, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_UPDATES, 143, 16, 16, 128, 143, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF, 143, 16, 16, 128, 143, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF, 143, 16, 16, 128, 143, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 143, 16, 16, 128, 143, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 143, 16, 16, 128, 143, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Recomp (docs/MENU_DEMO_PLAN.md) : ligne DEMO EN FOND des options graphiques (course de démo en
 * fond des menus), grisée avec le moteur logiciel. */
FtMenuTextElement g_menu_display_options_demo_captions[12];
static const FtMenuCaption s_display_options_demo_captions[12] = {
    { FT_TEXT_MENU_DEMO, 124, 16, 16, 128, 124, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_DEMO, 124, 16, 16, 128, 124, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF, 124, 16, 16, 128, 124, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF, 124, 16, 16, 128, 124, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 124, 16, 16, 128, 124, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 124, 16, 16, 128, 124, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_DEMO, 124, 16, 16, 128, 124, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_DEMO, 124, 16, 16, 128, 124, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_OFF, 124, 16, 16, 128, 124, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_OFF, 124, 16, 16, 128, 124, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 124, 16, 16, 128, 124, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_ON, 124, 16, 16, 128, 124, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Recomp (docs/WIDESCREEN_PLAN.md, étape 2) : ligne FORMAT des options graphiques (image 3D large
 * ou 4:3), grisée avec le moteur logiciel. */
FtMenuTextElement g_menu_display_options_format_captions[12];
static const FtMenuCaption s_display_options_format_captions[12] = {
    { FT_TEXT_MENU_FORMAT, 105, 16, 16, 128, 105, 1, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_FORMAT, 105, 16, 16, 128, 105, 0, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_FORMAT_WIDE, 105, 16, 16, 128, 105, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_WIDE, 105, 16, 16, 128, 105, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_4_3, 105, 16, 16, 128, 105, 3, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_4_3, 105, 16, 16, 128, 105, 2, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT, 105, 16, 16, 128, 105, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_FORMAT, 105, 16, 16, 128, 105, 4, { -147, -155, -156, -147, -154, -149 }, { -131, -139, -140, -131, -138, -133 } },
    { FT_TEXT_MENU_FORMAT_WIDE, 105, 16, 16, 128, 105, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_WIDE, 105, 16, 16, 128, 105, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_4_3, 105, 16, 16, 128, 105, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } },
    { FT_TEXT_MENU_FORMAT_4_3, 105, 16, 16, 128, 105, 5, { 28, 36, 37, 28, 36, 35 }, { 28, 36, 37, 28, 36, 35 } }
};

/* Origine : 0x0047F9A8 g_FtMenuTextElements_0047F9A8. */
FtMenuTextElement g_menu_sound_options_cd_music_captions[6];
static const FtMenuCaption s_sound_options_cd_music_captions[6] = {
    { FT_TEXT_MENU_CD_MUSIC, -28, 16, 16, 128, -28, 1, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_CD_MUSIC, -28, 16, 16, 128, -28, 0, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_OFF, -28, 16, 16, 128, -28, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_OFF, -28, 16, 16, 128, -28, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_ON, -28, 16, 16, 128, -28, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_ON, -28, 16, 16, 128, -28, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } }
};

/* Origine : 0x0047FA38 g_FtMenuTextElements_0047FA38. */
FtMenuTextElement g_menu_sound_options_sfx_volume_captions[24];
static const FtMenuCaption s_sound_options_sfx_volume_captions[24] = {
    { FT_TEXT_MENU_SFX_VOLUME, -9, 16, 16, 128, -9, 1, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_SFX_VOLUME, -9, 16, 16, 128, -9, 0, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_0, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_0, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_1, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_1, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_2, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_2, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_3, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_3, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_4, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_4, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_5, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_5, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_6, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_6, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_7, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_7, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_8, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_8, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_9, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_9, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_10, -9, 16, 16, 128, -9, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_10, -9, 16, 16, 128, -9, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } }
};

/* Origine : 0x0047FC78 g_FtMenuTextElements_0047FC78. */
FtMenuTextElement g_menu_sound_options_cd_track_captions[56];
static const FtMenuCaption s_sound_options_cd_track_captions[56] = {
    { FT_TEXT_MENU_CD_TRACK, 10, 16, 16, 128, 10, 1, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_CD_TRACK, 10, 16, 16, 128, 10, 0, { -133, -148, -154, -158, -147, -143 }, { -117, -132, -138, -142, -131, -127 } },
    { FT_TEXT_MENU_RANDOM, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_RANDOM, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_DEFAULT, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_DEFAULT, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_1, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_1, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_2, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_2, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_3, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_3, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_4, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_4, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_5, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_5, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_6, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_6, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_7, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_7, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_8, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_8, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_9, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_9, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_10, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_10, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_11, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_11, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_12, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_12, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_13, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_13, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_14, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_14, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_15, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_15, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_16, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_16, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_17, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_17, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_18, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_18, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_19, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_19, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_20, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_20, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_21, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_21, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_22, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_22, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_23, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_23, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_24, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_24, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_25, 10, 16, 16, 128, 10, 3, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } },
    { FT_TEXT_MENU_25, 10, 16, 16, 128, 10, 2, { 35, 32, 14, 30, 42, 28 }, { 35, 32, 14, 30, 42, 28 } }
};

/* Origine : 0x00480210 g_FtMenuTextElements_00480210. */
FtMenuTextElement g_menu_player1_options_name_captions[2];
static const FtMenuCaption s_player1_options_name_captions[2] = {
    { FT_TEXT_MENU_NAME, -36, 16, 16, 128, -36, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_NAME, -36, 16, 16, 128, -36, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x00480240 g_FtMenuTextElements_00480240. */
FtMenuTextElement g_menu_player1_options_gearbox_captions[6];
static const FtMenuCaption s_player1_options_gearbox_captions[6] = {
    { FT_TEXT_MENU_GEARBOX, -17, 16, 16, 128, -17, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_GEARBOX, -17, 16, 16, 128, -17, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_MANUAL, -17, 16, 16, 128, -17, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_MANUAL, -17, 16, 16, 128, -17, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_AUTO, -17, 16, 16, 128, -17, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_AUTO, -17, 16, 16, 128, -17, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x004802D0 g_FtMenuTextElements_004802D0. */
FtMenuTextElement g_menu_player1_options_controls_captions[10];
static const FtMenuCaption s_player1_options_controls_captions[10] = {
    { FT_TEXT_MENU_CONTROLS, 2, 16, 16, 128, 2, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_CONTROLS, 2, 16, 16, 128, 2, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_KEYBOARD, 2, 16, 16, 128, 2, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_KEYBOARD, 2, 16, 16, 128, 2, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYSTICK, 2, 16, 16, 128, 2, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYSTICK, 2, 16, 16, 128, 2, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_PEDALS, 2, 16, 16, 128, 2, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_PEDALS, 2, 16, 16, 128, 2, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYPAD, 2, 16, 16, 128, 2, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYPAD, 2, 16, 16, 128, 2, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x004803C0 g_FtMenuTextElements_004803C0. */
FtMenuTextElement g_menu_player1_options_auto_accelerate_captions[6];
static const FtMenuCaption s_player1_options_auto_accelerate_captions[6] = {
    { FT_TEXT_MENU_AUTO_ACC, 21, 16, 16, 128, 21, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_AUTO_ACC, 21, 16, 16, 128, 21, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_OFF, 21, 16, 16, 128, 21, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_OFF, 21, 16, 16, 128, 21, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_ON, 21, 16, 16, 128, 21, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_ON, 21, 16, 16, 128, 21, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x00480450 g_FtMenuTextElements_00480450. */
FtMenuTextElement g_menu_player1_options_keyboard_configuration_captions[2];
static const FtMenuCaption s_player1_options_keyboard_configuration_captions[2] = {
    { FT_TEXT_MENU_KEYBOARD_CONFIG, 40, 16, 16, 128, 40, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_KEYBOARD_CONFIG, 40, 16, 16, 128, 40, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x00480480 g_FtMenuTextElements_00480480. */
FtMenuTextElement g_menu_player1_options_joystick_calibration_captions[2];
static const FtMenuCaption s_player1_options_joystick_calibration_captions[2] = {
    { FT_TEXT_MENU_JOYSTICK_CALIB, 59, 16, 16, 128, 59, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_JOYSTICK_CALIB, 59, 16, 16, 128, 59, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x004804B0 g_FtMenuTextElements_004804B0. */
FtMenuTextElement g_menu_player1_options_pedals_calibration_captions[2];
static const FtMenuCaption s_player1_options_pedals_calibration_captions[2] = {
    { FT_TEXT_MENU_PEDALS_CALIB, 78, 16, 16, 128, 78, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_PEDALS_CALIB, 78, 16, 16, 128, 78, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x004805C0 g_FtMenuTextElements_004805C0. */
FtMenuTextElement g_menu_player2_options_name_captions[2];
static const FtMenuCaption s_player2_options_name_captions[2] = {
    { FT_TEXT_MENU_NAME, -36, 16, 16, 128, -36, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_NAME, -36, 16, 16, 128, -36, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x004805F0 g_FtMenuTextElements_004805F0. */
FtMenuTextElement g_menu_player2_options_gearbox_captions[6];
static const FtMenuCaption s_player2_options_gearbox_captions[6] = {
    { FT_TEXT_MENU_GEARBOX, -17, 16, 16, 128, -17, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_GEARBOX, -17, 16, 16, 128, -17, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_MANUAL, -17, 16, 16, 128, -17, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_MANUAL, -17, 16, 16, 128, -17, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_AUTO, -17, 16, 16, 128, -17, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_AUTO, -17, 16, 16, 128, -17, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x00480680 g_FtMenuTextElements_00480680. */
FtMenuTextElement g_menu_player2_options_controls_captions[10];
static const FtMenuCaption s_player2_options_controls_captions[10] = {
    { FT_TEXT_MENU_CONTROLS, 2, 16, 16, 128, 2, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_CONTROLS, 2, 16, 16, 128, 2, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_KEYBOARD, 2, 16, 16, 128, 2, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_KEYBOARD, 2, 16, 16, 128, 2, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYSTICK, 2, 16, 16, 128, 2, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYSTICK, 2, 16, 16, 128, 2, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_PEDALS, 2, 16, 16, 128, 2, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_PEDALS, 2, 16, 16, 128, 2, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYPAD, 2, 16, 16, 128, 2, 3, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_JOYPAD, 2, 16, 16, 128, 2, 2, { -2, 4, -12, 9, 2, 15 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x00480770 g_FtMenuTextElements_00480770. */
FtMenuTextElement g_menu_player2_options_auto_accelerate_captions[6];
static const FtMenuCaption s_player2_options_auto_accelerate_captions[6] = {
    { FT_TEXT_MENU_AUTO_ACC, 21, 16, 16, 128, 21, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_AUTO_ACC, 21, 16, 16, 128, 21, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_OFF_2, 21, 16, 16, 128, 21, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_OFF_2, 21, 16, 16, 128, 21, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_ON_2, 21, 16, 16, 128, 21, 3, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } },
    { FT_TEXT_MENU_ON_2, 21, 16, 16, 128, 21, 2, { -137, -143, -150, -138, -144, -146 }, { 14, 20, 4, 25, 18, 31 } }
};

/* Origine : 0x00480800 g_FtMenuTextElements_00480800. */
FtMenuTextElement g_menu_player2_options_keyboard_configuration_captions[2];
static const FtMenuCaption s_player2_options_keyboard_configuration_captions[2] = {
    { FT_TEXT_MENU_KEYBOARD_CONFIG, 40, 16, 16, 128, 40, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_KEYBOARD_CONFIG, 40, 16, 16, 128, 40, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x00480830 g_FtMenuTextElements_00480830. */
FtMenuTextElement g_menu_player2_options_joystick_calibration_captions[2];
static const FtMenuCaption s_player2_options_joystick_calibration_captions[2] = {
    { FT_TEXT_MENU_JOYSTICK_CALIB, 59, 16, 16, 128, 59, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_JOYSTICK_CALIB, 59, 16, 16, 128, 59, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x00480860 g_FtMenuTextElements_00480860. */
FtMenuTextElement g_menu_player2_options_pedals_calibration_captions[2];
static const FtMenuCaption s_player2_options_pedals_calibration_captions[2] = {
    { FT_TEXT_MENU_PEDALS_CALIB, 78, 16, 16, 128, 78, 1, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } },
    { FT_TEXT_MENU_PEDALS_CALIB, 78, 16, 16, 128, 78, 0, { -137, -143, -150, -138, -144, -146 }, { -121, -127, -134, -122, -128, -130 } }
};

/* Origine : 0x00480990 g_FtMenuTextElements_00480990. */
FtMenuTextElement g_menu_track_moosejaw_falls_captions[4];
static const FtMenuCaption s_track_moosejaw_falls_captions[4] = {
    { FT_TEXT_TRACK_MOOSEJAW_FALLS, -37, 16, 16, 128, -37, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_MOOSEJAW_FALLS, -37, 16, 16, 128, -37, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_MOOSEJAW_FALLS, -37, 16, 16, 128, -37, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_MOOSEJAW_FALLS, -37, 16, 16, 128, -37, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x004809F0 g_FtMenuTextElements_004809F0. */
FtMenuTextElement g_menu_track_gold_rush_captions[4];
static const FtMenuCaption s_track_gold_rush_captions[4] = {
    { FT_TEXT_TRACK_GOLD_RUSH, -18, 16, 16, 128, -18, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_GOLD_RUSH, -18, 16, 16, 128, -18, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_GOLD_RUSH, -18, 16, 16, 128, -18, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_GOLD_RUSH, -18, 16, 16, 128, -18, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480A50 g_FtMenuTextElements_00480A50. */
FtMenuTextElement g_menu_track_snake_island_captions[4];
static const FtMenuCaption s_track_snake_island_captions[4] = {
    { FT_TEXT_TRACK_SNAKE_ISLAND, 1, 16, 16, 128, 1, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_SNAKE_ISLAND, 1, 16, 16, 128, 1, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_SNAKE_ISLAND, 1, 16, 16, 128, 1, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_SNAKE_ISLAND, 1, 16, 16, 128, 1, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480AB0 g_FtMenuTextElements_00480AB0. */
FtMenuTextElement g_menu_track_lost_ruins_captions[4];
static const FtMenuCaption s_track_lost_ruins_captions[4] = {
    { FT_TEXT_TRACK_LOST_RUINS, 20, 16, 16, 128, 20, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_LOST_RUINS, 20, 16, 16, 128, 20, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_LOST_RUINS, 20, 16, 16, 128, 20, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_LOST_RUINS, 20, 16, 16, 128, 20, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480B10 g_FtMenuTextElements_00480B10. */
FtMenuTextElement g_menu_track_yodel_peaks_captions[4];
static const FtMenuCaption s_track_yodel_peaks_captions[4] = {
    { FT_TEXT_TRACK_YODEL_PEAKS, 39, 16, 16, 128, 39, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_YODEL_PEAKS, 39, 16, 16, 128, 39, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_YODEL_PEAKS, 39, 16, 16, 128, 39, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_YODEL_PEAKS, 39, 16, 16, 128, 39, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480B70 g_FtMenuTextElements_00480B70. */
FtMenuTextElement g_menu_track_cape_thor_captions[4];
static const FtMenuCaption s_track_cape_thor_captions[4] = {
    { FT_TEXT_TRACK_CAPE_THOR, 58, 16, 16, 128, 58, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_CAPE_THOR, 58, 16, 16, 128, 58, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_CAPE_THOR, 58, 16, 16, 128, 58, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_CAPE_THOR, 58, 16, 16, 128, 58, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480BD0 g_FtMenuTextElements_00480BD0. */
FtMenuTextElement g_menu_track_tokyo_bullet_captions[4];
static const FtMenuCaption s_track_tokyo_bullet_captions[4] = {
    { FT_TEXT_TRACK_TOKYO_BULLET, 77, 16, 16, 128, 77, 1, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_TOKYO_BULLET, 77, 16, 16, 128, 77, 0, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_TOKYO_BULLET, 77, 16, 16, 128, 77, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } },
    { FT_TEXT_TRACK_TOKYO_BULLET, 77, 16, 16, 128, 77, 4, { -142, -142, -142, -142, -142, -142 }, { -126, -126, -126, -126, -126, -126 } }
};

/* Origine : 0x00480D38 g_FtMenuTextElements_00480D38. */
FtMenuTextElement g_menu_game_mode_championship_captions[4];
static const FtMenuCaption s_game_mode_championship_captions[4] = {
    { FT_TEXT_MENU_CHAMPIONSHIP, -28, 16, 16, 128, -28, 1, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_CHAMPIONSHIP, -28, 16, 16, 128, -28, 0, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_CHAMPIONSHIP, -28, 16, 16, 128, -28, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_CHAMPIONSHIP, -28, 16, 16, 128, -28, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } }
};

/* Origine : 0x00480D98 g_FtMenuTextElements_00480D98. */
FtMenuTextElement g_menu_game_mode_single_race_captions[2];
static const FtMenuCaption s_game_mode_single_race_captions[2] = {
    { FT_TEXT_MENU_SINGLE_RACE, -9, 16, 16, 128, -9, 1, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_SINGLE_RACE, -9, 16, 16, 128, -9, 0, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } }
};

/* Origine : 0x00480DC8 g_FtMenuTextElements_00480DC8. */
FtMenuTextElement g_menu_game_mode_time_trial_captions[4];
static const FtMenuCaption s_game_mode_time_trial_captions[4] = {
    { FT_TEXT_MENU_TIME_TRIAL, 10, 16, 16, 128, 10, 1, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_TIME_TRIAL, 10, 16, 16, 128, 10, 0, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_TIME_TRIAL, 10, 16, 16, 128, 10, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_TIME_TRIAL, 10, 16, 16, 128, 10, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } }
};

/* Origine : 0x00480E28 g_FtMenuTextElements_00480E28. */
FtMenuTextElement g_menu_game_mode_pursuit_mode_captions[4];
static const FtMenuCaption s_game_mode_pursuit_mode_captions[4] = {
    { FT_TEXT_MENU_PURSUE_MODE, 29, 16, 16, 128, 29, 1, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_PURSUE_MODE, 29, 16, 16, 128, 29, 0, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_PURSUE_MODE, 29, 16, 16, 128, 29, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } },
    { FT_TEXT_MENU_PURSUE_MODE, 29, 16, 16, 128, 29, 4, { -90, -90, -134, -90, -90, -90 }, { -74, -74, -118, -74, -74, -74 } }
};

/* Origine : 0x00480F30 g_FtMenuTextElements_00480F30. */
FtMenuTextElement g_menu_multiplayer_splitscreen_captions[2];
static const FtMenuCaption s_multiplayer_splitscreen_captions[2] = {
    { FT_TEXT_MENU_SPLITSCREEN, -28, 16, 16, 128, -28, 1, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } },
    { FT_TEXT_MENU_SPLITSCREEN, -28, 16, 16, 128, -28, 0, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } }
};

/* Origine : 0x00480F60 g_FtMenuTextElements_00480F60. */
FtMenuTextElement g_menu_multiplayer_network_game_captions[4];
static const FtMenuCaption s_multiplayer_network_game_captions[4] = {
    { FT_TEXT_MENU_NETWORK_GAME, -9, 16, 16, 128, -9, 1, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } },
    { FT_TEXT_MENU_NETWORK_GAME, -9, 16, 16, 128, -9, 0, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } },
    { FT_TEXT_MENU_NETWORK_GAME, -9, 16, 16, 128, -9, 4, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } },
    { FT_TEXT_MENU_NETWORK_GAME, -9, 16, 16, 128, -9, 4, { -92, -92, -92, -92, -92, -92 }, { -76, -76, -76, -76, -76, -76 } }
};

/* Origine : 0x00480FF8 g_FtMenuTextElements_00480FF8. */
FtMenuTextElement g_menu_best_times_track_captions[16];
static const FtMenuCaption s_best_times_track_captions[16] = {
    { FT_TEXT_MENU_08_TRACK, -67, 16, 16, 128, -67, 1, { -149, -150, -149, -141, -138, -149 }, { -133, -134, -133, -125, -122, -133 } },
    { FT_TEXT_MENU_08_TRACK, -67, 16, 16, 128, -67, 0, { -149, -150, -149, -141, -138, -149 }, { -133, -134, -133, -125, -122, -133 } },
    { FT_TEXT_MENU_MOOSEJAW_FALLS, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_MENU_MOOSEJAW_FALLS, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_GOLD_RUSH, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_GOLD_RUSH, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_SNAKE_ISLAND, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_SNAKE_ISLAND, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_LOST_RUINS, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_LOST_RUINS, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_YODEL_PEAKS, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_YODEL_PEAKS, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_CAPE_THOR, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_CAPE_THOR, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_TOKYO_BULLET, -67, 16, 16, 128, -67, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_TRACK_TOKYO_BULLET, -67, 16, 16, 128, -67, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } }
};

/* Origine : 0x00481178 g_FtMenuTextElements_00481178. */
FtMenuTextElement g_menu_best_times_time_captions[6];
static const FtMenuCaption s_best_times_time_captions[6] = {
    { FT_TEXT_MENU_TIME, -48, 16, 16, 128, -48, 1, { -149, -150, -149, -141, -138, -149 }, { -133, -134, -133, -125, -122, -133 } },
    { FT_TEXT_MENU_TIME, -48, 16, 16, 128, -48, 0, { -149, -150, -149, -141, -138, -149 }, { -133, -134, -133, -125, -122, -133 } },
    { FT_TEXT_MENU_TOTAL, -48, 16, 16, 128, -48, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_MENU_TOTAL, -48, 16, 16, 128, -48, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_MENU_LAP, -48, 16, 16, 128, -48, 3, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } },
    { FT_TEXT_MENU_LAP, -48, 16, 16, 128, -48, 2, { -56, -34, -56, -42, -56, -43 }, { -40, -18, -40, -26, -40, -27 } }
};

/* Origine : 0x00481240 g_FtMenuTextElements_00481240. */
FtMenuTextElement g_menu_options_race_options_captions[2];
static const FtMenuCaption s_options_race_options_captions[2] = {
    { FT_TEXT_MENU_GAME_OPTIONS, -36, 16, 16, 128, -36, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_GAME_OPTIONS, -36, 16, 16, 128, -36, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x00481270 g_FtMenuTextElements_00481270. */
FtMenuTextElement g_menu_options_display_options_captions[2];
static const FtMenuCaption s_options_display_options_captions[2] = {
    { FT_TEXT_MENU_GFX_OPTIONS, -17, 16, 16, 128, -17, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_GFX_OPTIONS, -17, 16, 16, 128, -17, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x004812A0 g_FtMenuTextElements_004812A0. */
FtMenuTextElement g_menu_options_sound_options_captions[2];
static const FtMenuCaption s_options_sound_options_captions[2] = {
    { FT_TEXT_MENU_SOUND_OPTIONS, 2, 16, 16, 128, 2, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_SOUND_OPTIONS, 2, 16, 16, 128, 2, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x004812D0 g_FtMenuTextElements_004812D0. */
FtMenuTextElement g_menu_options_player1_options_captions[2];
static const FtMenuCaption s_options_player1_options_captions[2] = {
    { FT_TEXT_MENU_PLAYER_1_OPTIONS, 21, 16, 16, 128, 21, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_PLAYER_1_OPTIONS, 21, 16, 16, 128, 21, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x00481300 g_FtMenuTextElements_00481300. */
FtMenuTextElement g_menu_options_player2_options_captions[2];
static const FtMenuCaption s_options_player2_options_captions[2] = {
    { FT_TEXT_MENU_PLAYER_2_OPTIONS, 40, 16, 16, 128, 40, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_PLAYER_2_OPTIONS, 40, 16, 16, 128, 40, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x00481330 g_FtMenuTextElements_00481330. */
FtMenuTextElement g_menu_options_restore_settings_captions[2];
static const FtMenuCaption s_options_restore_settings_captions[2] = {
    { FT_TEXT_MENU_RESTORE_SETTINGS, 59, 16, 16, 128, 59, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_RESTORE_SETTINGS, 59, 16, 16, 128, 59, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x00481360 g_FtMenuTextElements_00481360. */
FtMenuTextElement g_menu_options_reset_ghost_car_captions[2];
static const FtMenuCaption s_options_reset_ghost_car_captions[2] = {
    { FT_TEXT_MENU_RESET_GHOST_CAR, 78, 16, 16, 128, 78, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_RESET_GHOST_CAR, 78, 16, 16, 128, 78, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Recomp (docs/MULTIPLAYER_PLAN.md) : entrée JOUEURS de la page OPTIONS, sous la dernière du jeu ; elle
 * ouvre les réglages des joueurs (players_menu.h). */
FtMenuTextElement g_menu_options_players_captions[2];
static const FtMenuCaption s_options_players_captions[2] = {
    { FT_TEXT_PLAYERS_TITLE, 97, 16, 16, 128, 97, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_PLAYERS_TITLE, 97, 16, 16, 128, 97, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Recomp (docs/3DFX_PLAN.md) : entrée 3DFX de la page OPTIONS, sous JOUEURS ; elle ouvre le sous-menu
 * des différences de la version 3dfx (settings_menu.h). */
FtMenuTextElement g_menu_options_3dfx_captions[2];
static const FtMenuCaption s_options_3dfx_captions[2] = {
    { FT_TEXT_MENU_OPTIONS_3DFX, 116, 16, 16, 128, 116, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_OPTIONS_3DFX, 116, 16, 16, 128, 116, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Recomp (docs/SKY_PLAN.md, étape 4) : entrée ATMOSPHÈRE de la page OPTIONS, sous 3DFX ; elle ouvre le
 * sous-menu de la météo, du moment et du ciel (settings_menu.h). */
FtMenuTextElement g_menu_options_atmosphere_captions[2];
static const FtMenuCaption s_options_atmosphere_captions[2] = {
    { FT_TEXT_MENU_OPTIONS_ATMOSPHERE, 135, 16, 16, 128, 135, 1, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } },
    { FT_TEXT_MENU_OPTIONS_ATMOSPHERE, 135, 16, 16, 128, 135, 0, { -109, -139, -141, -136, -109, -148 }, { -93, -123, -125, -120, -93, -132 } }
};

/* Origine : 0x00481458 g_FtMenuTextElements_00481458. */
FtMenuTextElement g_menu_main_single_player_captions[2];
static const FtMenuCaption s_main_single_player_captions[2] = {
    { FT_TEXT_MENU_SINGLE_PLAYER, -28, 16, 16, 128, -28, 1, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_SINGLE_PLAYER, -28, 16, 16, 128, -28, 0, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } }
};

/* Origine : 0x00481488 g_FtMenuTextElements_00481488. */
FtMenuTextElement g_menu_main_multi_player_captions[4];
static const FtMenuCaption s_main_multi_player_captions[4] = {
    { FT_TEXT_MENU_MULTI_PLAYER, -9, 16, 16, 128, -9, 1, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_MULTI_PLAYER, -9, 16, 16, 128, -9, 0, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_MULTI_PLAYER, -9, 16, 16, 128, -9, 4, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_MULTI_PLAYER, -9, 16, 16, 128, -9, 4, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } }
};

/* Origine : 0x004814E8 g_FtMenuTextElements_004814E8. */
FtMenuTextElement g_menu_main_options_captions[2];
static const FtMenuCaption s_main_options_captions[2] = {
    { FT_TEXT_MENU_OPTIONS, 10, 16, 16, 128, 10, 1, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_OPTIONS, 10, 16, 16, 128, 10, 0, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } }
};

/* Origine : 0x00481518 g_FtMenuTextElements_00481518. */
FtMenuTextElement g_menu_main_best_times_captions[2];
static const FtMenuCaption s_main_best_times_captions[2] = {
    { FT_TEXT_MENU_BEST_TIMES, 29, 16, 16, 128, 29, 1, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_MENU_BEST_TIMES, 29, 16, 16, 128, 29, 0, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } }
};

/* Origine : 0x00481548 g_FtMenuTextElements_00481548. */
FtMenuTextElement g_menu_main_quit_captions[2];
static const FtMenuCaption s_main_quit_captions[2] = {
    { FT_TEXT_PAUSE_QUIT, 48, 16, 16, 128, 48, 1, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } },
    { FT_TEXT_PAUSE_QUIT, 48, 16, 16, 128, 48, 0, { -93, -93, -109, -93, -93, -93 }, { -77, -77, -93, -77, -77, -77 } }
};

/** Libellés de toutes les pages. */
static const FtMenuCaptionGroup s_caption_groups[] = {
    { g_menu_confirmation_yes_captions, s_confirmation_yes_captions, 2 },
    { g_menu_confirmation_no_captions, s_confirmation_no_captions, 2 },
    { g_menu_player1_keys_turn_left_captions, s_player1_keys_turn_left_captions, 2 },
    { g_menu_player1_keys_turn_right_captions, s_player1_keys_turn_right_captions, 2 },
    { g_menu_player1_keys_accelerate_captions, s_player1_keys_accelerate_captions, 2 },
    { g_menu_player1_keys_brake_captions, s_player1_keys_brake_captions, 2 },
    { g_menu_player1_keys_gear_up_captions, s_player1_keys_gear_up_captions, 2 },
    { g_menu_player1_keys_gear_down_captions, s_player1_keys_gear_down_captions, 2 },
    { g_menu_player1_keys_boost_captions, s_player1_keys_boost_captions, 2 },
    { g_menu_player1_keys_rear_view_captions, s_player1_keys_rear_view_captions, 2 },
    { g_menu_player2_keys_turn_left_captions, s_player2_keys_turn_left_captions, 2 },
    { g_menu_player2_keys_turn_right_captions, s_player2_keys_turn_right_captions, 2 },
    { g_menu_player2_keys_accelerate_captions, s_player2_keys_accelerate_captions, 2 },
    { g_menu_player2_keys_brake_captions, s_player2_keys_brake_captions, 2 },
    { g_menu_player2_keys_gear_up_captions, s_player2_keys_gear_up_captions, 2 },
    { g_menu_player2_keys_gear_down_captions, s_player2_keys_gear_down_captions, 2 },
    { g_menu_player2_keys_boost_captions, s_player2_keys_boost_captions, 2 },
    { g_menu_player2_keys_rear_view_captions, s_player2_keys_rear_view_captions, 2 },
    { g_menu_race_options_difficulty_captions, s_race_options_difficulty_captions, 10 },
    { g_menu_race_options_ghost_car_captions, s_race_options_ghost_car_captions, 6 },
    { g_menu_race_options_obstacles_captions, s_race_options_obstacles_captions, 6 },
    { g_menu_race_options_language_captions, s_race_options_language_captions, 16 },
    { g_menu_display_options_resolution_captions, s_display_options_resolution_captions, 16 },
    { g_menu_display_options_screen_size_captions, s_display_options_screen_size_captions, 10 },
    { g_menu_display_options_mip_mapping_captions, s_display_options_mip_mapping_captions, 12 },
    { g_menu_display_options_perspective_polygons_captions, s_display_options_perspective_polygons_captions, 12 },
    { g_menu_display_options_skid_marks_captions, s_display_options_skid_marks_captions, 6 },
    { g_menu_display_options_smoke_captions, s_display_options_smoke_captions, 6 },
    { g_menu_display_options_engine_captions, s_display_options_engine_captions, FT_MENU_ENGINE_CAPTION_COUNT },
    { g_menu_display_options_format_captions, s_display_options_format_captions, 12 },
    { g_menu_display_options_demo_captions, s_display_options_demo_captions, 12 },
    { g_menu_display_options_updates_captions, s_display_options_updates_captions, 6 },
    { g_menu_sound_options_cd_music_captions, s_sound_options_cd_music_captions, 6 },
    { g_menu_sound_options_sfx_volume_captions, s_sound_options_sfx_volume_captions, 24 },
    { g_menu_sound_options_cd_track_captions, s_sound_options_cd_track_captions, 56 },
    { g_menu_player1_options_name_captions, s_player1_options_name_captions, 2 },
    { g_menu_player1_options_gearbox_captions, s_player1_options_gearbox_captions, 6 },
    { g_menu_player1_options_controls_captions, s_player1_options_controls_captions, 10 },
    { g_menu_player1_options_auto_accelerate_captions, s_player1_options_auto_accelerate_captions, 6 },
    { g_menu_player1_options_keyboard_configuration_captions, s_player1_options_keyboard_configuration_captions, 2 },
    { g_menu_player1_options_joystick_calibration_captions, s_player1_options_joystick_calibration_captions, 2 },
    { g_menu_player1_options_pedals_calibration_captions, s_player1_options_pedals_calibration_captions, 2 },
    { g_menu_player2_options_name_captions, s_player2_options_name_captions, 2 },
    { g_menu_player2_options_gearbox_captions, s_player2_options_gearbox_captions, 6 },
    { g_menu_player2_options_controls_captions, s_player2_options_controls_captions, 10 },
    { g_menu_player2_options_auto_accelerate_captions, s_player2_options_auto_accelerate_captions, 6 },
    { g_menu_player2_options_keyboard_configuration_captions, s_player2_options_keyboard_configuration_captions, 2 },
    { g_menu_player2_options_joystick_calibration_captions, s_player2_options_joystick_calibration_captions, 2 },
    { g_menu_player2_options_pedals_calibration_captions, s_player2_options_pedals_calibration_captions, 2 },
    { g_menu_track_moosejaw_falls_captions, s_track_moosejaw_falls_captions, 4 },
    { g_menu_track_gold_rush_captions, s_track_gold_rush_captions, 4 },
    { g_menu_track_snake_island_captions, s_track_snake_island_captions, 4 },
    { g_menu_track_lost_ruins_captions, s_track_lost_ruins_captions, 4 },
    { g_menu_track_yodel_peaks_captions, s_track_yodel_peaks_captions, 4 },
    { g_menu_track_cape_thor_captions, s_track_cape_thor_captions, 4 },
    { g_menu_track_tokyo_bullet_captions, s_track_tokyo_bullet_captions, 4 },
    { g_menu_game_mode_championship_captions, s_game_mode_championship_captions, 4 },
    { g_menu_game_mode_single_race_captions, s_game_mode_single_race_captions, 2 },
    { g_menu_game_mode_time_trial_captions, s_game_mode_time_trial_captions, 4 },
    { g_menu_game_mode_pursuit_mode_captions, s_game_mode_pursuit_mode_captions, 4 },
    { g_menu_multiplayer_splitscreen_captions, s_multiplayer_splitscreen_captions, 2 },
    { g_menu_multiplayer_network_game_captions, s_multiplayer_network_game_captions, 4 },
    { g_menu_best_times_track_captions, s_best_times_track_captions, 16 },
    { g_menu_best_times_time_captions, s_best_times_time_captions, 6 },
    { g_menu_options_race_options_captions, s_options_race_options_captions, 2 },
    { g_menu_options_display_options_captions, s_options_display_options_captions, 2 },
    { g_menu_options_sound_options_captions, s_options_sound_options_captions, 2 },
    { g_menu_options_player1_options_captions, s_options_player1_options_captions, 2 },
    { g_menu_options_player2_options_captions, s_options_player2_options_captions, 2 },
    { g_menu_options_restore_settings_captions, s_options_restore_settings_captions, 2 },
    { g_menu_options_reset_ghost_car_captions, s_options_reset_ghost_car_captions, 2 },
    { g_menu_options_players_captions, s_options_players_captions, 2 },
    { g_menu_options_3dfx_captions, s_options_3dfx_captions, 2 },
    { g_menu_options_atmosphere_captions, s_options_atmosphere_captions, 2 },
    { g_menu_main_single_player_captions, s_main_single_player_captions, 2 },
    { g_menu_main_multi_player_captions, s_main_multi_player_captions, 4 },
    { g_menu_main_options_captions, s_main_options_captions, 2 },
    { g_menu_main_best_times_captions, s_main_best_times_captions, 2 },
    { g_menu_main_quit_captions, s_main_quit_captions, 2 }
};

/** Ligne d'une amélioration du rendu : son libellé et ceux de ses valeurs, dans l'ordre des valeurs ;
 *  un curseur (ft_render_option_slider_step) n'a que celui de sa position 0, les autres sont des
 *  nombres. */
typedef struct FtMenuRenderOptionLine {
    int16_t label;                                                    /**< FtTextId de l'entrée. */
    int16_t values[(FT_MENU_RENDER_OPTION_CAPTION_MAX / 2 - 2) / 2]; /**< FtTextId de chaque valeur. */
    int value_count;                                                  /**< Nombre de valeurs. */
} FtMenuRenderOptionLine;

/** Lignes des améliorations du rendu (options graphiques et sous-menu ATMOSPHÈRE), dans l'ordre de
 *  FtRenderOption. */
static const FtMenuRenderOptionLine s_render_option_lines[FT_RENDER_OPTION_FIRST_3DFX] = {
    { FT_TEXT_MENU_FILTERING, { FT_TEXT_MENU_FILTERING_SHARP, FT_TEXT_MENU_FILTERING_SMOOTH }, 2 },
    { FT_TEXT_MENU_MIPMAPS, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_ANISOTROPY,
      { FT_TEXT_MENU_OFF, FT_TEXT_MENU_TIMES_2, FT_TEXT_MENU_TIMES_4, FT_TEXT_MENU_TIMES_8, FT_TEXT_MENU_TIMES_16 }, 5 },
    { FT_TEXT_MENU_SHARPNESS, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_SHARPNESS_LOW, FT_TEXT_MENU_SHARPNESS_MEDIUM }, 3 },
    { FT_TEXT_MENU_ANTIALIASING, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_FXAA, FT_TEXT_MENU_MSAA_4 }, 3 },
    { FT_TEXT_MENU_SMOOTH_INTERFACE, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_TEXTURES, { FT_TEXT_MENU_TEXTURES_ORIGINAL, FT_TEXT_MENU_TEXTURES_HD2, FT_TEXT_MENU_TEXTURES_HD4 }, 3 },
    { FT_TEXT_MENU_LIGHTING, { FT_TEXT_MENU_WEATHER_ORIGINAL, FT_TEXT_MENU_LIGHTING_DYNAMIC }, 2 },
    { FT_TEXT_MENU_SHADOWS,
      { FT_TEXT_MENU_WEATHER_ORIGINAL, FT_TEXT_MENU_SHADOWS_SIMPLE, FT_TEXT_MENU_SHADOWS_DETAILED }, 3 },
    { FT_TEXT_MENU_REFLECTIONS, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON, FT_TEXT_MENU_REFLECTIONS_FULL }, 3 },
    { FT_TEXT_MENU_RELIEF, { FT_TEXT_MENU_OFF }, 1 },
    { FT_TEXT_MENU_ROUND_WHEELS, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_FPS_COUNTER, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_WEATHER,
      { FT_TEXT_MENU_WEATHER_ORIGINAL, FT_TEXT_MENU_WEATHER_RAIN, FT_TEXT_MENU_WEATHER_STORM, FT_TEXT_MENU_WEATHER_SNOW }, 4 },
    { FT_TEXT_MENU_WEATHER_ON_CAMERA, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_RIPPLES, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_TIME_OF_DAY,
      { FT_TEXT_MENU_WEATHER_ORIGINAL, FT_TEXT_MENU_DAY, FT_TEXT_MENU_DUSK, FT_TEXT_MENU_NIGHT }, 4 },
    { FT_TEXT_MENU_SKY, { FT_TEXT_MENU_WEATHER_ORIGINAL, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_LIGHT_BALANCE, { FT_TEXT_MENU_LIGHT_SOFT, FT_TEXT_MENU_LIGHT_REALISTIC }, 2 },
    { FT_TEXT_MENU_SUN_HEIGHT, { FT_TEXT_MENU_WEATHER_ORIGINAL }, 1 },
    { FT_TEXT_MENU_SUN_DIRECTION, { FT_TEXT_MENU_WEATHER_ORIGINAL }, 1 },
    { FT_TEXT_MENU_MOON_PHASE, { FT_TEXT_MENU_WEATHER_ORIGINAL }, 1 },
    { FT_TEXT_MENU_SOFT_SHADOWS, { FT_TEXT_MENU_OFF }, 1 },
    { FT_TEXT_MENU_FILM_LOOK, { FT_TEXT_MENU_OFF, FT_TEXT_MENU_ON }, 2 },
    { FT_TEXT_MENU_BLOOM, { FT_TEXT_MENU_OFF }, 1 },
    { FT_TEXT_MENU_GOD_RAYS, { FT_TEXT_MENU_OFF }, 1 },
    { FT_TEXT_MENU_AMBIENT_OCCLUSION, { FT_TEXT_MENU_OFF }, 1 },
    { FT_TEXT_MENU_CLOUDS, { FT_TEXT_MENU_WEATHER_ORIGINAL }, 1 },
    { FT_TEXT_MENU_RAIN_AMOUNT, { FT_TEXT_MENU_WEATHER_ORIGINAL }, 1 },
    { FT_TEXT_MENU_WIND, { FT_TEXT_MENU_OFF }, 1 },
};

FtMenuTextElement g_menu_render_option_captions[FT_RENDER_OPTION_GRAPHICS_COUNT][FT_MENU_RENDER_OPTION_CAPTION_MAX];

/** @brief Texte d'une ligne d'amélioration du rendu (voir menu_captions.h). */
int ft_menu_render_option_text(int option, int value)
{
    const FtMenuRenderOptionLine *line = &s_render_option_lines[option];

    return value < 0 || value >= line->value_count ? line->label : line->values[value];
}

/** @brief Nombre de valeurs d'une ligne d'amélioration du rendu (voir menu_captions.h). */
int ft_menu_render_option_value_count(int option)
{
    return s_render_option_lines[option].value_count;
}

/**
 * @brief Un libellé d'une ligne d'amélioration du rendu, placé comme ceux des options graphiques
 *        (entrée à gauche, valeur à droite, abscisses de chaque langue).
 * @param caption Libellé à remplir.
 * @param text FtTextId du texte.
 * @param y Ordonnée de la ligne dans la page.
 * @param font_index Police : 1 entrée choisie, 0 entrée, 3 valeur choisie, 2 valeur, 4 et 5 grisées.
 * @param is_label Non nul pour l'entrée, nul pour une valeur.
 * @param language Langue (FtLanguage).
 */
static void set_render_option_caption(FtMenuTextElement *caption, int text, int y, int font_index, int is_label,
                                      int language)
{
    static const int16_t k_label_x[FT_LANGUAGE_COUNT] = { -131, -139, -140, -131, -138, -133 };
    static const int16_t k_value_x[FT_LANGUAGE_COUNT] = { 28, 36, 37, 28, 36, 35 };

    caption->image_pixels = NULL;
    caption->image_x = (int16_t)((is_label ? k_label_x[language] : k_value_x[language]) - (is_label ? 16 : 0));
    caption->image_y = (int16_t)y;
    caption->image_width = 16;
    caption->image_height = 16;
    caption->image_pitch = 128;
    caption->text = ft_text(text, language);
    caption->x = is_label ? k_label_x[language] : k_value_x[language];
    caption->y = (int16_t)y;
    caption->font_index = (int16_t)font_index;
}

/** Libellés d'une ligne des options graphiques qui descend d'une ligne (move_engine_line_first). */
typedef struct FtMenuShiftedCaptions {
    FtMenuTextElement *captions; /**< Libellés de la ligne. */
    int count;                   /**< Nombre de libellés. */
} FtMenuShiftedCaptions;

/**
 * @brief Recomp (docs/MENU_PLAN.md, étape 3) : la ligne MOTEUR monte à la première ligne des options
 *        graphiques ; les six lignes du jeu (résolution à fumée) descendent d'une ligne (19 pixels).
 */
static void move_engine_line_first(void)
{
    static const FtMenuShiftedCaptions k_shifted[] = {
        { g_menu_display_options_resolution_captions, 16 },
        { g_menu_display_options_screen_size_captions, 10 },
        { g_menu_display_options_mip_mapping_captions, 12 },
        { g_menu_display_options_perspective_polygons_captions, 12 },
        { g_menu_display_options_skid_marks_captions, 6 },
        { g_menu_display_options_smoke_captions, 6 },
    };
    /* Première ligne de la page : celle de la résolution dans le jeu. */
    int16_t first_y = g_menu_display_options_resolution_captions[0].y;
    size_t group;
    int index;

    for (group = 0; group < sizeof(k_shifted) / sizeof(k_shifted[0]); ++group) {
        for (index = 0; index < k_shifted[group].count; ++index) {
            k_shifted[group].captions[index].y += 19;
            k_shifted[group].captions[index].image_y += 19;
        }
    }
    for (index = 0; index < FT_MENU_ENGINE_CAPTION_COUNT; ++index) {
        g_menu_display_options_engine_captions[index].y = first_y;
        g_menu_display_options_engine_captions[index].image_y = first_y;
    }
}

/**
 * @brief Libellés des lignes des améliorations du rendu, après les neuf lignes des options graphiques
 *        (19 pixels par ligne) : entrée et valeurs actives, puis grisées.
 * @param language Langue (FtLanguage).
 */
static void apply_render_option_language(int language)
{
    int option;

    for (option = 0; option < FT_RENDER_OPTION_GRAPHICS_COUNT; ++option) {
        const FtMenuRenderOptionLine *line = &s_render_option_lines[option];
        FtMenuTextElement *captions = g_menu_render_option_captions[option];
        int half = 2 + 2 * line->value_count;
        int y = 162 + 19 * option;
        int value;

        set_render_option_caption(&captions[0], line->label, y, 1, 1, language);
        set_render_option_caption(&captions[1], line->label, y, 0, 1, language);
        set_render_option_caption(&captions[half], line->label, y, 4, 1, language);
        set_render_option_caption(&captions[half + 1], line->label, y, 4, 1, language);
        for (value = 0; value < line->value_count; ++value) {
            set_render_option_caption(&captions[2 + 2 * value], line->values[value], y, 3, 0, language);
            set_render_option_caption(&captions[3 + 2 * value], line->values[value], y, 2, 0, language);
            set_render_option_caption(&captions[half + 2 + 2 * value], line->values[value], y, 5, 0, language);
            set_render_option_caption(&captions[half + 3 + 2 * value], line->values[value], y, 5, 0, language);
        }
    }
}

/** Champ de valeur dont l'abscisse dépend de la langue. */
typedef struct FtMenuValueFieldPlacement {
    FtMenuValueField *field;
    int16_t x[FT_LANGUAGE_COUNT];   /**< Abscisse du champ, par langue. */
} FtMenuValueFieldPlacement;

/** Champs de valeur des pages (nom saisi, touches affectées). */
static const FtMenuValueFieldPlacement s_value_fields[] = {
    { &g_menu_player1_keys_turn_left_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_turn_right_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_accelerate_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_brake_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_gear_up_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_gear_down_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_boost_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_keys_rear_view_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_turn_left_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_turn_right_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_accelerate_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_brake_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_gear_up_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_gear_down_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_boost_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player2_keys_rear_view_value_field, { 16, 28, 32, 32, 24, 28 } },
    { &g_menu_player1_options_name_value_field, { 14, 20, 4, 25, 18, 31 } },
    { &g_menu_player2_options_name_value_field, { 14, 20, 4, 25, 18, 31 } }
};

/**
 * @brief Remplit les libellés de toutes les pages du menu dans une langue et place les champs de
 *        valeur.
 * @param language Langue (FtLanguage).
 */
void ft_menu_apply_language(int language)
{
    size_t group;
    int index;

    if (language < 0 || language >= FT_LANGUAGE_COUNT) {
        language = FT_LANGUAGE_ENGLISH;
    }
    for (group = 0; group < sizeof(s_caption_groups) / sizeof(s_caption_groups[0]); ++group) {
        for (index = 0; index < s_caption_groups[group].count; ++index) {
            const FtMenuCaption *source = &s_caption_groups[group].sources[index];
            FtMenuTextElement *caption = &s_caption_groups[group].captions[index];

            caption->image_pixels = NULL;
            caption->image_x = source->image_x[language];
            caption->image_y = source->image_y;
            caption->image_width = source->image_width;
            caption->image_height = source->image_height;
            caption->image_pitch = source->image_pitch;
            if (source->text == FT_MENU_CAPTION_NONE) {
                caption->text = NULL;
            } else {
                caption->text = ft_text(source->text, language);
            }
            caption->x = source->x[language];
            caption->y = source->y;
            caption->font_index = source->font_index;
        }
    }
    for (group = 0; group < sizeof(s_value_fields) / sizeof(s_value_fields[0]); ++group) {
        s_value_fields[group].field->x = s_value_fields[group].x[language];
    }
    apply_render_option_language(language);
    move_engine_line_first();
}

/**
 * @brief Dit si une ligne des options graphiques a des libellés grisés après les siens (lignes sans
 *        effet selon le moteur, améliorations du rendu).
 * @param index Rang de la ligne.
 * @return Non nul si elle en a.
 */
static int has_greyed_captions(int index)
{
    return index == FT_MENU_DISPLAY_OPTIONS_RESOLUTION || index == FT_MENU_DISPLAY_OPTIONS_SMOOTHING ||
           index == FT_MENU_DISPLAY_OPTIONS_PERSPECTIVE || index == FT_MENU_DISPLAY_OPTIONS_FORMAT ||
           index == FT_MENU_DISPLAY_OPTIONS_DEMO || index >= FT_MENU_DISPLAY_OPTIONS_FIRST_RENDER_OPTION;
}

/**
 * @brief Largeur de la plus longue valeur d'une ligne (police des valeurs choisies).
 * @param item Ligne.
 * @return Largeur en pixels.
 */
static int32_t widest_value(const FtMenuItem *item)
{
    int32_t widest = 0;
    int value;

    for (value = 0; value < item->maximum - item->minimum + 1; ++value) {
        const FtMenuTextElement *caption = &item->captions[2 + 2 * value];
        int32_t width = caption->text != NULL ? ft_render_measure_lft_text_width(caption->text, g_app_system_font_handles[3]) : 0;

        widest = width > widest ? width : widest;
    }
    return widest;
}

/** @brief Aligne les colonnes des options graphiques (voir menu_captions.h). */
void ft_menu_align_value_column(FtMenuObjectRecord *page, int32_t margin_x)
{
    int32_t widest_label = 0;
    int32_t widest_values = 0;
    int32_t label_x;
    int32_t value_x;
    int index;

    for (index = 0; index < page->item_count; ++index) {
        const FtMenuItem *item = &page->items[index];
        int32_t width;

        if (item->value == NULL || item->captions[0].text == NULL) {
            continue;
        }
        width = ft_render_measure_lft_text_width(item->captions[0].text, g_app_system_font_handles[1]);
        widest_label = width > widest_label ? width : widest_label;
        width = widest_value(item);
        widest_values = width > widest_values ? width : widest_values;
    }
    /* Deux colonnes, centrées sur l'écran : 26 pixels entre les textes (fonds de 13 pixels de chaque
     * côté). Sans la place (moteur logiciel, 320 pixels), chaque valeur garde sa colonne d'origine. */
    if (widest_label + 26 + widest_values + 26 > FT_MENU_CANVAS_BAND_WIDTH + 2 * margin_x) {
        return;
    }
    label_x = -(widest_label + 26 + widest_values) / 2 + 13;
    value_x = label_x + widest_label + 26;
    for (index = 0; index < page->item_count; ++index) {
        FtMenuItem *item = &page->items[index];
        int values;
        int caption;

        if (item->value == NULL) {
            continue;
        }
        values = item->maximum - item->minimum + 1;
        for (caption = 0; caption < 2; ++caption) {
            item->captions[caption].x = (int16_t)label_x;
            item->captions[caption].image_x = (int16_t)label_x;
            if (has_greyed_captions(index)) {
                item->captions[2 + 2 * values + caption].x = (int16_t)label_x;
                item->captions[2 + 2 * values + caption].image_x = (int16_t)label_x;
            }
        }
        for (caption = 2; caption < 2 + 2 * values; ++caption) {
            item->captions[caption].x = (int16_t)value_x;
            item->captions[caption].image_x = (int16_t)value_x;
            if (has_greyed_captions(index)) {
                item->captions[2 + 2 * values + caption].x = (int16_t)value_x;
                item->captions[2 + 2 * values + caption].image_x = (int16_t)value_x;
            }
        }
    }
}
