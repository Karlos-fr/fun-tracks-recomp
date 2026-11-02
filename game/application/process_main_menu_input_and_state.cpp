/**
 * @file process_main_menu_input_and_state.cpp
 * @brief Pages du menu principal des six langues (0x0047EAE0-0x004920EF), initialisation des
 * libellés des circuits, traitement des entrées du menu et codes secrets (0x00404A40-0x00409F89).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479188-0x004791AF (0,0, 1080,0,
 * 1278,0, 0,01, 200,0) : le fichier précédent garde son propre 0,01 (0x00479180) et le suivant
 * ses propres 0,0, 1080,0 et 1278,0. Profil du compilateur : MSVC 4.2 /O2 /G5.
 */
#include <math.h>
#include "render/software/sprite_descriptor.h"
#include "game/audio/audio.h"
#include "game/text/ft_text.h"
#include "game/application/menu_object_records.h"
#include "game/settings/game_settings.h"
#include "game/application/update_notice.h"
#include <stdio.h>
#include <string.h>

/* Compilé en C++ pour les opérateurs new et delete (0x004695E0, 0x004695F0,
 * appelés par les routines d'origine) ; tous les noms gardent l'édition de liens C. */
extern "C" {
#include "game/renderer/display_menu_runtime.h"
#include "platform/engine/directinput_backend.h"
#include "game/renderer/cdp_decoder.h"
#include "game/application/menu_canada_resources.h"
#include "game/audio/sound_resource_bank.h"
#include "game/application/script_player_runtime.h"
#include "game/renderer/configure_current_display_mode.h"
#include "game/audio/sound_runtime.h"
#include "platform/engine/file_utility.h"
#include "platform/ft_fs.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "game/application/menu_text_tables.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/renderer/renderer_state_initialization.h"
#include "game/renderer/renderer_state_snapshot.h"
#include "platform/engine/directplay_state_initialization.h"

#include "game/application/render_main_menu_screen.h"

#include "game/base_types.h"
#include "game/application/menu_pages.h"
#include "game/text/ft_language.h"
#include "game/application/menu_captions.h"
#include "render/ft_render.h"
#include "game/application/menu_demo.h"
#include "game/application/menu_network_session.h"
#include "game/renderer/cdp_types.h"

#include "game/data/absolute_symbols.h"

/* Pages des menus 0x0047EAE0-0x004920EF : données initialisées de ce fichier. Elles se placent
 * entre les constantes de reset_menu_input_and_selection_state (0x0047EA54-0x0047EADF) et
 * celles de update_and_render_main_menu (0x004920F0), les fichiers liés juste avant et juste
 * après, et seul le code de ce fichier (0x00404A40) les emploie. */
/* Origine : 0x0047EB40 g_FtInitialMenuObject22Items. */
FtMenuItem g_menu_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EB78 g_FtInitialMenuObject23Items. */
FtMenuItem g_menu_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EBB0 g_FtInitialMenuObject24Items. */
FtMenuItem g_menu_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EBE8 g_FtInitialMenuObject17Items. */
FtMenuItem g_menu_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC08 g_FtInitialMenuObject18Items. */
FtMenuItem g_menu_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC28 g_FtInitialMenuObject19Items. */
FtMenuItem g_menu_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC48 g_FtInitialMenuObject20Items. */
FtMenuItem g_menu_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EDE8 g_FtMenuValueField_0047EDE8. */
FtMenuValueField g_menu_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 16, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE00 g_FtMenuValueField_0047EE00. */
FtMenuValueField g_menu_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 16, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE18 g_FtMenuValueField_0047EE18. */
FtMenuValueField g_menu_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 16, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE30 g_FtMenuValueField_0047EE30. */
FtMenuValueField g_menu_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 16, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE48 g_FtMenuValueField_0047EE48. */
FtMenuValueField g_menu_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 16, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE60 g_FtMenuValueField_0047EE60. */
FtMenuValueField g_menu_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 16, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE78 g_FtMenuValueField_0047EE78. */
FtMenuValueField g_menu_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 16, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE90 g_FtMenuValueField_0047EE90. */
FtMenuValueField g_menu_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 16, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EEA8 g_FtInitialMenuObject13Items. */
FtMenuItem g_menu_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_player1_keys_turn_left_captions, 0, 0, &g_menu_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_turn_right_captions, 0, 0, &g_menu_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_accelerate_captions, 0, 0, &g_menu_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_brake_captions, 0, 0, &g_menu_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_gear_up_captions, 0, 0, &g_menu_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_gear_down_captions, 0, 0, &g_menu_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_boost_captions, 0, 0, &g_menu_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_player1_keys_rear_view_captions, 0, 0, &g_menu_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0047F108 g_FtMenuValueField_0047F108. */
FtMenuValueField g_menu_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 16, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F120 g_FtMenuValueField_0047F120. */
FtMenuValueField g_menu_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 16, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F138 g_FtMenuValueField_0047F138. */
FtMenuValueField g_menu_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 16, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F150 g_FtMenuValueField_0047F150. */
FtMenuValueField g_menu_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 16, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F168 g_FtMenuValueField_0047F168. */
FtMenuValueField g_menu_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 16, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F180 g_FtMenuValueField_0047F180. */
FtMenuValueField g_menu_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 16, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F198 g_FtMenuValueField_0047F198. */
FtMenuValueField g_menu_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 16, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F1B0 g_FtMenuValueField_0047F1B0. */
FtMenuValueField g_menu_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 16, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F1C8 g_FtInitialMenuObject14Items. */
FtMenuItem g_menu_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_player2_keys_turn_left_captions, 0, 0, &g_menu_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_turn_right_captions, 0, 0, &g_menu_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_accelerate_captions, 0, 0, &g_menu_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_brake_captions, 0, 0, &g_menu_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_gear_up_captions, 0, 0, &g_menu_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_gear_down_captions, 0, 0, &g_menu_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_boost_captions, 0, 0, &g_menu_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_player2_keys_rear_view_captions, 0, 0, &g_menu_player2_keys_rear_view_value_field, 1 }
};

/** Choix de la ligne « langue » des options de jeu : 0 langue du système, 1 + FtLanguage sinon
 *  (ajout de la recomp ; appliqué par ft_app_update_and_render_main_menu). */
int32_t g_menu_language_choice;

/* Origine : 0x0047F4B8 g_FtInitialMenuObject15Items. */
FtMenuItem g_menu_race_options_items[4] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_race_options_obstacles_captions, 0, 0, 0, 1 },
    /* Recomp : langue (0 : celle du système, puis les six langues). */
    { &g_menu_language_choice, 0, FT_LANGUAGE_COUNT, g_menu_race_options_language_captions, 0, 0, 0, 1 }
};

/** Choix de la ligne MOTEUR des options graphiques : rang dans les moteurs de la plateforme
 *  (ft_render_engine_at ; ajout de la recomp, appliqué par ft_app_update_and_render_main_menu). */
int32_t g_menu_engine_choice;
/** Choix de la ligne FORMAT des options graphiques : 0 écran large, 1 4:3 (ajout de la recomp). */
int32_t g_menu_format_choice;
/** Choix de la ligne DEMO EN FOND des options graphiques : 0 non, 1 oui (ajout de la recomp). */
int32_t g_menu_demo_choice;
/** Choix de la ligne MISES A JOUR des options graphiques : 0 non, 1 oui (ajout de la recomp). */
int32_t g_menu_update_choice;

/** Choix des lignes des améliorations du rendu (docs/GRAPHICS_PLAN.md), une par FtRenderOption ;
 *  appliqués par ft_app_update_and_render_main_menu. */
int32_t g_menu_render_option_choices[FT_RENDER_OPTION_GRAPHICS_COUNT];

/* Origine : 0x0047F900 g_FtInitialMenuObject9Items. Recomp : suivies des lignes des améliorations du
 * rendu, remplies à l'ouverture des menus. */
FtMenuItem g_menu_display_options_items[FT_MENU_DISPLAY_OPTIONS_ITEM_COUNT] = {
    /* Recomp (docs/MENU_PLAN.md, étape 3) : moteur d'affichage en premier (ses libellés montent à la
     * première ligne, ft_menu_apply_language). */
    { &g_menu_engine_choice, 0, FT_MENU_ENGINE_CAPTION_COUNT / 2 - 2, g_menu_display_options_engine_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_display_options_smoke_captions, 0, 0, 0, 1 },
    /* Recomp : format de l'image 3D et course de démo en fond des menus (grisés en logiciel). */
    { &g_menu_format_choice, 0, 1, g_menu_display_options_format_captions, 0, 0, 0, 1 },
    { &g_menu_demo_choice, 0, 1, g_menu_display_options_demo_captions, 0, 0, 0, 1 },
    /* Recomp : vérification des mises à jour au lancement (platform/ft_update.h). */
    { &g_menu_update_choice, 0, 1, g_menu_display_options_updates_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004801B8 g_FtInitialMenuObject10Items. */
FtMenuItem g_menu_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004804E0 g_FtMenuValueField_004804E0. */
FtMenuValueField g_menu_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 14, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x004804F8 g_FtInitialMenuObject11Items. */
FtMenuItem g_menu_player1_options_items[7] = {
    { 0, 0, 0, g_menu_player1_options_name_captions, 0, 0, &g_menu_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480890 g_FtMenuValueField_00480890. */
FtMenuValueField g_menu_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 14, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x004808A8 g_FtInitialMenuObject12Items. */
FtMenuItem g_menu_player2_options_items[7] = {
    { 0, 0, 0, g_menu_player2_options_name_captions, 0, 0, &g_menu_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480970 g_FtInitialMenuObject8Items. */
FtMenuItem g_menu_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480C30 g_FtInitialMenuObject6Items. */
FtMenuItem g_menu_track_items[7] = {
    { 0, 0, 0, g_menu_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480CF8 g_FtInitialMenuObject4Items. */
FtMenuItem g_menu_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480D18 g_FtInitialMenuObject5Items. */
FtMenuItem g_menu_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480E88 g_FtInitialMenuObject3Items. */
FtMenuItem g_menu_game_mode_items[4] = {
    { 0, 0, 0, g_menu_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480EF8 g_FtInitialMenuObject7Items. */
FtMenuItem g_menu_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480FC0 g_FtInitialMenuObject2Items. */
FtMenuItem g_menu_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x00481208 g_FtInitialMenuObject16Items. */
FtMenuItem g_menu_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00481390 g_FtInitialMenuObject1Items. */
/* Origine : 0x00481390 g_FtInitialMenuObject1Items. Recomp : suivies de l'entrée JOUEURS (réglages des
 * joueurs, docs/MULTIPLAYER_PLAN.md). */
FtMenuItem g_menu_options_items[FT_MENU_OPTIONS_ITEM_COUNT] = {
    { 0, 0, 0, g_menu_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_reset_ghost_car_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_players_captions, FT_MENU_ACTION_PLAYERS_SETTINGS, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_3dfx_captions, FT_MENU_ACTION_3DFX_SETTINGS, 0, 0, 1 },
    { 0, 0, 0, g_menu_options_atmosphere_captions, FT_MENU_ACTION_ATMOSPHERE_SETTINGS, 0, 0, 1 }
};

/* Origine : 0x00481578 g_FtInitialMenuObject0Items. */
FtMenuItem g_menu_main_items[5] = {
    { 0, 0, 0, g_menu_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00481608 g_FtDefaultMenuObjectItems. */
FtMenuItem g_menu_language_items[1] = {
    { (int32_t *)&g_settings_menu.language, 0, 4, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481628 g_FtInitialMenuObject22. */
FtMenuObjectRecord g_menu_quit_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_quit_confirmation_items, 0 };
/* Origine : 0x00481640 g_FtInitialMenuObject23. */
FtMenuObjectRecord g_menu_restore_settings_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_restore_settings_confirmation_items, 0 };
/* Origine : 0x00481658 g_FtInitialMenuObject24. */
FtMenuObjectRecord g_menu_reset_ghost_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_reset_ghost_confirmation_items, 0 };
/* Origine : 0x00481670 g_FtInitialMenuObject17. */
FtMenuObjectRecord g_menu_player1_joystick_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player1_joystick_calibration_items, 0 };
/* Origine : 0x00481688 g_FtInitialMenuObject18. */
FtMenuObjectRecord g_menu_player2_joystick_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player2_joystick_calibration_items, 0 };
/* Origine : 0x004816A0 g_FtInitialMenuObject19. */
FtMenuObjectRecord g_menu_player1_pedals_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player1_pedals_calibration_items, 0 };
/* Origine : 0x004816B8 g_FtInitialMenuObject20. */
FtMenuObjectRecord g_menu_player2_pedals_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player2_pedals_calibration_items, 0 };
/* Origine : 0x004816D0 g_FtInitialMenuObject13. */
FtMenuObjectRecord g_menu_player1_keys = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_player1_keys_items, 0 };
/* Origine : 0x004816E8 g_FtInitialMenuObject14. */
FtMenuObjectRecord g_menu_player2_keys = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_player2_keys_items, 0 };
/* Origine : 0x00481700 g_FtInitialMenuObject15. */
FtMenuObjectRecord g_menu_race_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_race_options_items, 0 };
/* Origine : 0x00481718 g_FtInitialMenuObject9. */
FtMenuObjectRecord g_menu_display_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, FT_MENU_DISPLAY_OPTIONS_ITEM_COUNT, g_menu_display_options_items, 0 };
/* Origine : 0x00481730 g_FtInitialMenuObject10. */
FtMenuObjectRecord g_menu_sound_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_sound_options_items, 1 };
/* Origine : 0x00481748 g_FtInitialMenuObject11. */
FtMenuObjectRecord g_menu_player1_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_player1_options_items, 0 };
/* Origine : 0x00481760 g_FtInitialMenuObject12. */
FtMenuObjectRecord g_menu_player2_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_player2_options_items, 0 };
/* Origine : 0x00481778 g_FtInitialMenuObject8. */
FtMenuObjectRecord g_menu_network_session_page = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_network_session_items, 0 };
/* Origine : 0x00481790 g_FtInitialMenuObject6. */
FtMenuObjectRecord g_menu_track = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_track_items, 0 };
/* Origine : 0x004817A8 g_FtInitialMenuObject5. */
FtMenuObjectRecord g_menu_player2_car = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player2_car_items, 0 };
/* Origine : 0x004817C0 g_FtInitialMenuObject4. */
FtMenuObjectRecord g_menu_player1_car = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_player1_car_items, 0 };
/* Origine : 0x004817D8 g_FtInitialMenuObject3. */
FtMenuObjectRecord g_menu_game_mode = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_game_mode_items, 0 };
/* Origine : 0x004817F0 g_FtInitialMenuObject7. */
FtMenuObjectRecord g_menu_network_role = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_network_role_items, 0 };
/* Origine : 0x00481808 g_FtInitialMenuObject2. */
FtMenuObjectRecord g_menu_multiplayer = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_multiplayer_items, 0 };
/* Origine : 0x00481820 g_FtInitialMenuObject16. */
FtMenuObjectRecord g_menu_best_times = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_best_times_items, 0 };
/* Origine : 0x00481838 g_FtInitialMenuObject1. */
FtMenuObjectRecord g_menu_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, FT_MENU_OPTIONS_GAME_ITEM_COUNT, g_menu_options_items, 0 };
/* Origine : 0x00481850 g_FtInitialMenuObject0. */
FtMenuObjectRecord g_menu_main = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_main_items, 0 };
/* Origine : 0x00481868 g_FtDefaultMenuObject. */
FtMenuObjectRecord g_menu_language_page = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_language_items, 0 };

/* Table des pages de la langue 0, 128 entrées. ft_app_move_renderer_selection (0x00411580)
 * la lit avec des cibles de transition au-delà de l'entrée 25 : la table est d'un seul tenant. */
/* Origine : 0x00481880 g_FtMenuObjectBankStorage0. */
FtMenuObjectRecord *g_menu_screen_table[128] = {
    &g_menu_multiplayer,
    &g_menu_main,
    &g_menu_best_times,
    0,
    &g_menu_options,
    &g_menu_network_role,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    &g_menu_game_mode,
    0,
    0,
    0,
    &g_menu_display_options,
    &g_menu_sound_options,
    &g_menu_player1_options,
    &g_menu_player2_options,
    &g_menu_race_options,
    /* entries 25..127 (0x004818E4) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_player1_keys, &g_menu_player2_keys, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_player1_car,
    &g_menu_player2_car, 0, 0, 0, 0, &g_menu_player1_joystick_calibration, &g_menu_player2_joystick_calibration, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_player1_pedals_calibration, &g_menu_player2_pedals_calibration, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_track,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_network_session_page,
    0, 0, 0, &g_menu_quit_confirmation, &g_menu_restore_settings_confirmation, &g_menu_reset_ghost_confirmation, 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/** Pages du menu, dans l'ordre de FtMenuPage (l'original en rangeait 25 par langue). */
/* Origine : 0x00490788 g_FtObservedDataBlock_00404A40_00490788. */
FtMenuObjectRecord *g_menu_default_pages[FT_MENU_PAGE_COUNT] = {
    &g_menu_main,
    &g_menu_options,
    &g_menu_multiplayer,
    &g_menu_game_mode,
    &g_menu_player1_car,
    &g_menu_player2_car,
    &g_menu_track,
    &g_menu_network_role,
    &g_menu_network_session_page,
    &g_menu_display_options,
    &g_menu_sound_options,
    &g_menu_player1_options,
    &g_menu_player2_options,
    &g_menu_player1_keys,
    &g_menu_player2_keys,
    &g_menu_race_options,
    &g_menu_best_times,
    &g_menu_player1_joystick_calibration,
    &g_menu_player2_joystick_calibration,
    &g_menu_player1_pedals_calibration,
    &g_menu_player2_pedals_calibration,
    &g_menu_language_page,
    &g_menu_quit_confirmation,
    &g_menu_restore_settings_confirmation,
    &g_menu_reset_ghost_confirmation
};

/* Origine : 0x004909E0 g_FtRendererDefaultTransitions. */
FtMenuTransition g_render_default_transitions[25] = {
    { 0, 1, 1, 16, 1, 48, 0, -2, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 1, 16, 2, 48, 0, 96, 0, -2, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 1, 16, 3, 48, 0, 96, 0, -2, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 1, 16, 4, 48, 0, 96, 0, -2, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 1, 16, 1, 48, 0, 49, 0, -2, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 1, 16, 2, 48, 0, 49, 0, 96, 0, -2, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 1, 16, 3, 48, 0, 49, 0, 96, 0, -2, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 1, 16, 4, 48, 0, 49, 0, 96, 0, -2, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 2, 5, 1, 16, 2, 48, 0, 96, 0, 112, 0, -2,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 2, 5, 1, 16, 3, 48, 0, 96, 0, 112, 0, -2,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 2, 5, 1, 16, 4, 48, 0, 96, 0, 112, 0, -2,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 2, 0, 2, 5, 2, 48, 0, 112, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 1, 24, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 2, 20, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 3, 21, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 4, 22, 5, 38, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 4, 22, 6, 54, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 4, 22, 7, 70, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 5, 23, 5, 39, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 5, 23, 6, 55, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 5, 23, 7, 71, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 6, 117, 1, -4, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 3, 4, 7, 118, 1, -5, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 4, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { 0, 1, 5, 116, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
      -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 }
};



















































































































































































































































































































































/* Données non initialisées du menu ; leur fichier d'origine n'est pas établi (l'original les
 * mêle aux données non initialisées d'autres fichiers). */
/** Pages du menu, dans l'ordre de FtMenuPage. */
/* Origine : 0x004BE768 g_FtObservedDataBlock_00404A40_004BE768. */
FtMenuObjectRecord *g_menu_pages[FT_MENU_PAGE_COUNT];




/* Mutable cheat state belongs to the menu routines above. The shared
 * cheat-string table retains its existing external storage owner. */
#undef g_menu_needs_redraw
/* Origine : 0x004BE58C g_FtCheatStateDirtyFlagByOffset4BE58C. */
int32_t g_menu_needs_redraw;

#undef g_menu_available_car_indices
/* Origine : 0x004BE6E0 g_FtCheatIndexOrderByOffset4BE6E0. */
int32_t g_menu_available_car_indices[11];

#undef g_menu_is_track_picture_refresh_requested

/* Origine : 0x004BE728 g_FtCheatSelectionRefreshFlagByOffset4BE728. */
int32_t g_menu_is_track_picture_refresh_requested;

#undef g_menu_available_car_count
/* Origine : 0x004BE858 g_FtCheatIndexCountByOffset4BE858. */
int32_t g_menu_available_car_count;

#undef g_keyboard_cheat_toggle_flags

/* Origine : 0x0054F920 g_FtKeyboardCheatToggleFlags. */
int32_t g_keyboard_cheat_toggle_flags[10];


#include "game/application/record_bank_initialization.h"
#include "game/application/record_bank_initialization_symbols.h"

/* Pages du menu et réglages : libellés dans la langue courante (l'original écrivait ici les
 * libellés des circuits de chacune des six langues), choix de chaque page, puis fun_win.btz. */
/* Origine : 0x00404A40 InitializeTrackLabelRecordBanks. */
FtMenuObjectRecord *ft_app_initialize_track_label_record_banks(void)
{
    int32_t page_index;

    /* Pages, dans l'ordre des rangs FtMenuPage. */
    memcpy(g_menu_pages, g_menu_default_pages, sizeof(g_menu_pages));
    ft_app_initialize_input_defaults();

    /* Réglages par défaut : choix initiaux des pages, meilleurs temps de la table d'origine ; puis
     * ceux de fun_win.btz s'il est de la version 31. */
    for (page_index = 0; page_index < FT_MENU_PAGE_COUNT; ++page_index) {
        g_settings_menu.menu_option_values[page_index] = g_menu_pages[page_index]->selected_item;
    }
    memcpy(g_settings_menu.track_records, g_app_default_configuration_word_storage,
           sizeof(g_app_default_configuration_word_storage));
    if (ft_file_check_readable_file("fun_win.btz") != 0) {
        /* Le fichier n'est repris que s'il est de la version 31 (premier mot). */
        FtSettings saved = g_settings_menu;

        if (ft_file_read_settings("fun_win.btz", &saved) != 0 && saved.version == 31) {
            g_settings_menu = saved;
        }
    }

    g_settings_menu.screen_size = 3 - g_settings_menu.view_size_index;
    if (g_settings_menu.unlocked_bonus_car_count < g_settings_menu.difficulty) {
        g_settings_menu.difficulty = g_settings_menu.unlocked_bonus_car_count;
    }

    /* Choix des réglages, page principale sur sa première entrée, et autant de niveaux de difficulté
     * que de voitures bonus gagnées (page des options de course). */
    for (page_index = 0; page_index < FT_MENU_PAGE_COUNT; ++page_index) {
        g_menu_pages[page_index]->selected_item = g_settings_menu.menu_option_values[page_index];
        /* Recomp : une page de la recomp a pu perdre des lignes depuis la sauvegarde (options
         * graphiques passées dans ATMOSPHÈRE) ; une ligne qui n'existe plus revient à la première. */
        if (g_menu_pages[page_index]->selected_item < 0 ||
            g_menu_pages[page_index]->selected_item >= g_menu_pages[page_index]->item_count) {
            g_menu_pages[page_index]->selected_item = 0;
        }
    }
    g_menu_pages[FT_MENU_PAGE_MAIN]->selected_item = 0;
    /* Recomp : la page OPTIONS s'ouvre aussi sur sa première entrée au lancement (la sauvegarde la
     * rouvrait sur la dernière entrée de la partie d'avant). */
    g_menu_pages[FT_MENU_PAGE_OPTIONS]->selected_item = 0;
    g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]->items[0].maximum = g_settings_menu.unlocked_bonus_car_count;
    g_menu_language_index = ft_language_current();
    ft_menu_apply_language(g_menu_language_index);
    g_menu_language_choice = ft_language_get_choice() + 1;
    g_menu_engine_choice = ft_render_engine_index(ft_render_get_engine());
    g_menu_format_choice = ft_render_get_wide_format() ? 0 : 1;
    g_menu_demo_choice = ft_menu_demo_is_enabled() ? 1 : 0;
    g_menu_update_choice = ft_update_notice_is_check_enabled();
    {
        int option;

        for (option = 0; option < FT_RENDER_OPTION_GRAPHICS_COUNT; ++option) {
            FtMenuItem *item = &g_menu_display_options_items[FT_MENU_DISPLAY_OPTIONS_FIRST_RENDER_OPTION + option];

            item->value = &g_menu_render_option_choices[option];
            item->minimum = 0;
            item->maximum = ft_render_option_value_count(option) - 1;
            item->captions = g_menu_render_option_captions[option];
            item->is_enabled = 1;
            g_menu_render_option_choices[option] = ft_render_option_get(option);
        }
    }
    g_menu_display_width = g_display_dimensions[g_gfx_display_mode_index].width;
    g_menu_display_height = g_display_dimensions[g_gfx_display_mode_index].height;

    /* Moteur des pages : ouverture sur la page des langues. */
    g_menu_root_page = &g_menu_language_page;
    g_menu_transition_callbacks = g_menu_default_transition_callbacks;
    g_input_state_byte_table_base = g_direct_input_state_bytes;
    g_menu_assignable_keys = g_menu_default_assignable_keys;
    g_menu_transitions = g_render_default_transitions;
    g_menu_transition_count = 25;
    g_menu_sound_queue_flag_address = g_gfx_is_sound_queue_enabled;
    g_menu_screens = g_menu_screen_table;
    g_menu_font_table = g_app_system_font_handles;
    g_menu_view_scale = 1;
    g_menu_is_coordinate_scaling = 0;
    g_menu_is_entry_selection_kept = 1;

    ft_app_initialize_renderer_interaction_state();
    return &g_menu_language_page;
}

#undef g_display_dimensions
#undef g_input_state_byte_table_base

#include "game/data/absolute_symbols.h"








#define g_menu_needs_redraw (*(int *)&g_menu_needs_redraw)
#define g_menu_available_car_count (*(int *)&g_menu_available_car_count)
#define g_menu_is_track_picture_refresh_requested (*(int *)&g_menu_is_track_picture_refresh_requested)
/* Origine : 0x004095F0 ProcessMainMenuInputAndState. */
/** Traite une entrée dans la page de menu courante : input_code est comparé aux touches des
 *  entrées, command est l'ordre de navigation (-6, -3, 6, 3...). Rend FT_MENU_INPUT_HANDLED quand
 *  le menu a pris l'entrée, sinon 0. */
int __cdecl ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command)
{
    int j;
    int abs_command;
    FtExclusionLocals exclusion;
    int one = 1;
    int candidate_count;
    int file_size;
    int width;
    int *candidate_output;
    signed char cmd;
    FtAudioVoice *voice;
    /* Local order preserves the closer MSVC 4.2 allocation in the list scans. */
    int i;

    exclusion.indices[0] = 10;
    exclusion.indices[1] = 9;
    exclusion.indices[2] = 6;
    exclusion.indices[3] = (signed char)one;

    ft_app_process_keyboard_cheat_codes();

    /* Expired transient timer/state. */
    if (g_menu_credits_time != 0.0) {
        if (g_menu_credits_time >= 1080.0) {
            g_menu_credits_time = 0.0;
            g_menu_needs_redraw = one;
            return FT_MENU_INPUT_HANDLED;
        }
        g_menu_credits_time = 0.0;
    }

    /* A second timer terminates an audio/voice sequence. */
    if (0.0 < g_menu_voice_timer) {
        if (g_menu_voice_timer < 1278.0) {
            g_menu_voice_timer = 1278.0;
            ft_render_upload_graphics_palette(g_menu_white_palette);

            voice = ft_audio_resolve_sound_voice_handle(g_menu_voice_first_handle);
            g_menu_last_voice = voice;
            if (voice != NULL) {
                voice->playback_rate_hz = 0;
            }

            voice = ft_audio_resolve_sound_voice_handle(g_menu_voice_second_handle);
            g_menu_last_voice = voice;
            if (voice != NULL) {
                voice->playback_rate_hz = 0;
            }
            ft_audio_clear_sound_output_buffer_forwarder();
            return FT_MENU_INPUT_HANDLED;
        }
    }

    cmd = command;

    /* Some menu contexts swallow the cmd immediately. */
    if (g_menu_pages[FT_MENU_PAGE_NETWORK_SESSION] == g_menu_snapshot_page) {
        if (cmd == -6 && g_menu_network_session.role == 4) {
            return FT_MENU_INPUT_HANDLED;
        }
        if (cmd == -6 && g_menu_network_session.role == 3) {
            return FT_MENU_INPUT_HANDLED;
        }
        if (cmd != 6 || g_menu_network_session.role != 3 || g_net_active_direct_play_player_count <= 0) {
            return FT_MENU_INPUT_HANDLED;
        }
    }

    abs_command = cmd < 0 ? -(int)cmd : (int)cmd;
    if (abs_command != 0) {
        g_menu_needs_redraw = 1;
    } else {
        if (((uint16_t)g_menu_snapshot_player_mode) != 0) {
            g_menu_needs_redraw = 1;
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS] == g_menu_snapshot_page) {
        if (g_menu_snapshot_entry_index == 0) {
            if (g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]->items[0].maximum == 0) {
                if (abs_command == 3) {
                    ft_gfx_start_non_positional_sound(0, 2, 65000, FT_SOUND_RATE_HZ);
                    return FT_MENU_INPUT_HANDLED;
                }
            }
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_LANGUAGE] != g_menu_snapshot_page) {
        switch (abs_command) {
        case 1: ft_gfx_start_non_positional_sound(0, 1, 50000, FT_SOUND_RATE_HZ); break;
        case 2: ft_gfx_start_non_positional_sound(0, 1, 50000, FT_SOUND_RATE_HZ); break;
        case 3: ft_gfx_start_non_positional_sound(0, 1, 50000, FT_SOUND_RATE_HZ); break;
        case 4: ft_gfx_start_non_positional_sound(0, 1, 50000, FT_SOUND_RATE_HZ); break;
        case 5: ft_gfx_start_non_positional_sound(0, 1, 50000, FT_SOUND_RATE_HZ); break;
        case 6: ft_gfx_start_non_positional_sound(0, 0, 50000, FT_SOUND_RATE_HZ); break;
        }
    }

    /* Paired state toggles. */
    if (g_menu_pages[FT_MENU_PAGE_PLAYER1_OPTIONS] == g_menu_snapshot_page && g_menu_snapshot_entry_index == 2 &&
        (g_settings_menu.player_controls[1] == 1 || g_settings_menu.player_controls[1] == 2)) {
        if (g_settings_menu.player_controls[0] == 0 && cmd == 3) {
            g_settings_menu.player_controls[0] = 2;
        } else if (g_settings_menu.player_controls[0] == 3 && cmd == -3) {
            g_settings_menu.player_controls[0] = 1;
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_PLAYER2_OPTIONS] == g_menu_snapshot_page && g_menu_snapshot_entry_index == 2 &&
        (g_settings_menu.player_controls[0] == 1 || g_settings_menu.player_controls[0] == 2)) {
        if (g_settings_menu.player_controls[1] == 0 && cmd == 3) {
            g_settings_menu.player_controls[1] = 2;
        } else if (g_settings_menu.player_controls[1] == 3 && cmd == -3) {
            g_settings_menu.player_controls[1] = 1;
        }
    }

    /* Resource-selection/menu page. */
    if (g_menu_pages[FT_MENU_PAGE_LANGUAGE] == g_menu_snapshot_page) {
        if (cmd != 0) {
            g_menu_resource_page_command_seen = 1;
        }

        if ((g_settings_menu.language == 0 && cmd == 3) ||
            (g_settings_menu.language == 2 && cmd == -3)) {
            g_settings_menu.language = 1;
        }

        if (cmd == 6 && g_menu_voice_timer == 0.0) {
            /* Rebuild option list, excluding a small local set. */
            {
            /* La version française imposait la langue 5 ; la recomp prend la langue choisie, celle
             * du système ou l'anglais (ft_language_current). */
            int language = ft_language_current();

            g_settings_menu.language = language;
            g_menu_language_index = language;
            ft_menu_apply_language(language);
            candidate_output = (int *)g_menu_available_car_indices;
            }

            candidate_count = 0;
            i = 0;
            exclusion.count = 4 - g_settings_menu.unlocked_bonus_car_count;
            for (; i < 11; ++i) {
                int limit = exclusion.count;
                if (g_settings_menu.is_last_bonus_car_unlocked != 0) --limit;
                for (j = 0; j < limit; ++j) {
                    if ((signed char)exclusion.indices[j] == i) break;
                }
                if (j == limit) { *candidate_output++ = i; ++candidate_count; }
            }
            g_menu_available_car_count = candidate_count;

            g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]->items[0].maximum = g_menu_available_car_count - 1;
            g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]->items[0].maximum = g_menu_available_car_count - 1;

            width = g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]->items[0].maximum;
            if (width < g_settings_menu.player_cars[0]) g_settings_menu.player_cars[0] = width;
            width = g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]->items[0].maximum;
            if (width < g_settings_menu.player_cars[1]) g_settings_menu.player_cars[1] = width;

            if (g_menu_is_first_frontend_entry != 0) {
                /* Remet à zéro le temps et l'image de la séquence d'accueil, puis efface l'image
                 * 320x200 en 8 bits (16 000 mots). */
                g_menu_intro_frame_time = 0.0;
                g_menu_intro_frame_index = 0;
                g_menu_voice_timer = 0.01;
                memset(g_gfx_software_framebuffer, 0, 64000);

                {
                    int text_width;
                    text_width = ft_render_measure_lft_text_width(
                        ft_text(FT_TEXT_MENU_FIRST + 46, g_menu_language_index),
                        g_app_system_font_handles[7]);
                    ft_render_lft_text(
                        ft_text(FT_TEXT_MENU_FIRST + 46, g_menu_language_index),
                        g_app_system_font_handles[7], 160 - (text_width / 2), 94);
                    ft_gfx_present_software_framebuffer();
                }

                /* Les six animations CDP d'introduction, lues en entier. Recomp : noms d'Ignition
                 * (Steam, GOG) quand ceux de Fun Tracks manquent ; sans eux, la troisième vidéo
                 * était lue dans un tampon vide et le jeu plantait (issue 1). */
                for (i = 0; i < 6; ++i) {
                    const char *path = g_menu_intro_video_files[i];
                    void *allocation;
                    if (!ft_fs_exists(path)) {
                        path = g_menu_intro_video_files_ignition[i];
                    }
                    file_size = ft_file_get_file_size_by_path(path);
                    allocation = operator new((unsigned int)file_size);
                    g_menu_intro_videos[i] = (uint8_t *)allocation;
                    ft_file_read_exact_file_slice_at_offset(path, allocation, file_size, 0);
                }

                memset(g_gfx_software_framebuffer, 0, 64000);
                ft_gfx_present_software_framebuffer();
                g_menu_intro_decoder.file_data = g_menu_intro_videos[0];
                g_menu_intro_decoder.output_pixels = g_gfx_software_framebuffer;
                ft_gfx_initialize_cdp_decoder_from_file_data(&g_menu_intro_decoder);
            } else {
                g_menu_ripple_in_time = 0.01;
                ft_audio_release_sound_resource_allocation_by_index(0, 0, 3);
                ft_app_initialize_menu_canada_scene_resources();
            }
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_MAIN] == g_menu_snapshot_page && cmd == -6) {
        return FT_MENU_INPUT_HANDLED;
    }
    if (g_menu_pages[FT_MENU_PAGE_MAIN] == g_menu_snapshot_page && cmd == 6) {
        g_menu_pages[FT_MENU_PAGE_GAME_MODE]->items[0].is_enabled = 1;
    }

    if (g_menu_pages[FT_MENU_PAGE_MULTIPLAYER] == g_menu_snapshot_page && cmd == 6) {
        int toggled = g_menu_pages[FT_MENU_PAGE_MULTIPLAYER]->selected_item;
        toggled ^= 1;
        g_menu_pages[FT_MENU_PAGE_GAME_MODE]->items[0].is_enabled = (unsigned short)toggled;
        if (g_menu_pages[FT_MENU_PAGE_GAME_MODE]->items[0].is_enabled == 0 &&
            g_menu_pages[FT_MENU_PAGE_GAME_MODE]->selected_item == 0) {
            g_menu_pages[FT_MENU_PAGE_GAME_MODE]->selected_item = 1;
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_TRACK] == g_menu_snapshot_page && (abs_command == 1 || abs_command == 2)) {
        if (g_menu_selector_spin_time == 0 ||
            (double)g_menu_selector_spin_time > 200.0) {
            if (g_menu_selector_spin_time == 0) {
                g_menu_selector_spin_time = 1;
            } else {
                g_menu_is_track_picture_refresh_requested = 1;
            }
        }
    }

    /* Search input_code in two paired entry lists; a hit triggers the same
       feedback path but from a different owner list. */
    if (g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS] == g_menu_snapshot_page && ((uint16_t)g_menu_snapshot_player_mode) == 3) {
        int count;
        int selected_index;
        i = 0;
        if ((count = g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]->item_count) > i) {
            selected_index = g_menu_snapshot_page->selected_item;
            do {
                if (selected_index != i && g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]->items[i].value_field->value[0] == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(1100);
                    ft_gfx_start_non_positional_sound(0, 2, 65000, FT_SOUND_RATE_HZ);
                    return FT_MENU_INPUT_HANDLED;
                }
                if (g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]->items[i].value_field->value[0] == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(1100);
                    ft_gfx_start_non_positional_sound(0, 2, 65000, FT_SOUND_RATE_HZ);
                    return FT_MENU_INPUT_HANDLED;
                }
                ++i;
            } while (count > i);
        }
    }

    if (g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS] == g_menu_snapshot_page && ((uint16_t)g_menu_snapshot_player_mode) == 3) {
        int count;
        int selected_index;
        i = 0;
        if ((count = g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]->item_count) > i) {
            selected_index = g_menu_snapshot_page->selected_item;
            do {
                if (selected_index != i && g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]->items[i].value_field->value[0] == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(1100);
                    ft_gfx_start_non_positional_sound(0, 2, 65000, FT_SOUND_RATE_HZ);
                    return FT_MENU_INPUT_HANDLED;
                }
                if (g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]->items[i].value_field->value[0] == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(1100);
                    ft_gfx_start_non_positional_sound(0, 2, 65000, FT_SOUND_RATE_HZ);
                    return FT_MENU_INPUT_HANDLED;
                }
                ++i;
            } while (count > i);
        }
    }

    {
        const FtMenuObjectRecord *current_tail = g_menu_snapshot_page;
        if ((g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] == current_tail || g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR] == current_tail) &&
            (abs_command == 3 || abs_command == 4)) {
            g_menu_car_spin_time = 1;
            ft_app_set_menu_input_lock_time(400);
            if (cmd < 0) {
                g_menu_car_carousel_direction = -1;
                return 0;
            }
            g_menu_car_carousel_direction = 1;
        }
    }

    return 0;
}

#undef g_menu_needs_redraw
#undef g_menu_available_car_count
#undef g_menu_is_track_picture_refresh_requested


#define FT_CHEAT_CODE_TABLE g_keyboard_cheat_code_table
#define FT_CHEAT_TOGGLE_FLAGS g_keyboard_cheat_toggle_flags
#define FT_CHEAT_STATE_DIRTY g_menu_needs_redraw
#define FT_CHEAT_INDEX_ORDER g_menu_available_car_indices
#define FT_CHEAT_SELECTION_REFRESH \
    g_menu_is_track_picture_refresh_requested
#define FT_CHEAT_TARGET_RECORD_A \
    g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]
#define FT_CHEAT_TARGET_RECORD_B \
    g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]
#define FT_CHEAT_TARGET_RECORD_C \
    g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]
#define FT_CHEAT_INDEX_COUNT g_menu_available_car_count

/* Première entrée d'une page : les codes secrets changent sa valeur maximale. */
static __inline FtMenuItem *first_page_item(FtMenuObjectRecord *page)
{
    return page->items;
}

/* Origine : 0x00409ED0 ProcessKeyboardCheatCodes. */
/** Reconnaît les codes secrets tapés au clavier et applique leurs effets aux pages du menu
 *  (circuits et voitures supplémentaires). */
void ft_app_process_keyboard_cheat_codes(void)
{
    int32_t index;
    int32_t toggle;

    /* Chaque code tapé inverse son drapeau (sept codes). */
    index = 0;
    do {
        if (ft_platform_find_and_consume_keyboard_cheat_code(FT_CHEAT_CODE_TABLE[index]) != 0) {
            FT_CHEAT_TOGGLE_FLAGS[index] ^= 1;
            ft_gfx_start_non_positional_sound(0, 0, 65000u, FT_SOUND_RATE_HZ);
        }
        ++index;
    } while (index < 7);

    toggle = FT_CHEAT_TOGGLE_FLAGS[1];
    if (toggle != 0) {
        first_page_item(FT_CHEAT_TARGET_RECORD_C)->maximum = 3;
        FT_CHEAT_STATE_DIRTY = 1;
        FT_CHEAT_SELECTION_REFRESH = 1;
    }

    toggle = FT_CHEAT_TOGGLE_FLAGS[2];
    if (toggle != 0) {
        index = 0;
        do {
            FT_CHEAT_INDEX_ORDER[index] = index;
            ++index;
        } while (index < 11);

        FT_CHEAT_INDEX_COUNT = 11;
        first_page_item(FT_CHEAT_TARGET_RECORD_A)->maximum = 10;
        first_page_item(FT_CHEAT_TARGET_RECORD_B)->maximum =
            FT_CHEAT_INDEX_COUNT - 1;
        FT_CHEAT_STATE_DIRTY = 1;
    }
}

#undef FT_CHEAT_CODE_TABLE
#undef FT_CHEAT_TOGGLE_FLAGS
#undef FT_CHEAT_STATE_DIRTY
#undef FT_CHEAT_INDEX_ORDER
#undef FT_CHEAT_SELECTION_REFRESH
#undef FT_CHEAT_TARGET_RECORD_A
#undef FT_CHEAT_TARGET_RECORD_B
#undef FT_CHEAT_TARGET_RECORD_C
#undef FT_CHEAT_INDEX_COUNT



} /* extern "C" */
