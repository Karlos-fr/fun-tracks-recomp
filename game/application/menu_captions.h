/**
 * @file menu_captions.h
 * @brief Libellés des pages du menu, en un seul exemplaire, remplis dans la langue choisie.
 *
 * Le jeu de 1997 recopiait chaque page du menu dans ses six langues. La recomp garde une seule
 * arborescence (pages, entrées, champs de valeur) ; seuls les libellés changent avec la langue :
 * leur texte et leur abscisse. ft_menu_apply_language les remplit depuis une table qui donne,
 * pour chaque libellé, son texte (FtTextId) et ses abscisses dans chaque langue ; les champs de
 * valeur (nom saisi, touches affectées) ont aussi une abscisse par langue.
 *
 * Origine : libellés des tables de 1997 (0x0047EAE0-0x004920EF) ; réunis par la recomp
 * (docs/LANGUAGES_PLAN.md, étape 4).
 */
#ifndef FT_MENU_CAPTIONS_H
#define FT_MENU_CAPTIONS_H

#include "game/application/menu_object_records.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Libellés « confirmation yes captions ». */
extern FtMenuTextElement g_menu_confirmation_yes_captions[2];
/** Libellés « confirmation no captions ». */
extern FtMenuTextElement g_menu_confirmation_no_captions[2];
/** Libellés « player1 keys turn left captions ». */
extern FtMenuTextElement g_menu_player1_keys_turn_left_captions[2];
/** Libellés « player1 keys turn right captions ». */
extern FtMenuTextElement g_menu_player1_keys_turn_right_captions[2];
/** Libellés « player1 keys accelerate captions ». */
extern FtMenuTextElement g_menu_player1_keys_accelerate_captions[2];
/** Libellés « player1 keys brake captions ». */
extern FtMenuTextElement g_menu_player1_keys_brake_captions[2];
/** Libellés « player1 keys gear up captions ». */
extern FtMenuTextElement g_menu_player1_keys_gear_up_captions[2];
/** Libellés « player1 keys gear down captions ». */
extern FtMenuTextElement g_menu_player1_keys_gear_down_captions[2];
/** Libellés « player1 keys boost captions ». */
extern FtMenuTextElement g_menu_player1_keys_boost_captions[2];
/** Libellés « player1 keys rear view captions ». */
extern FtMenuTextElement g_menu_player1_keys_rear_view_captions[2];
/** Libellés « player2 keys turn left captions ». */
extern FtMenuTextElement g_menu_player2_keys_turn_left_captions[2];
/** Libellés « player2 keys turn right captions ». */
extern FtMenuTextElement g_menu_player2_keys_turn_right_captions[2];
/** Libellés « player2 keys accelerate captions ». */
extern FtMenuTextElement g_menu_player2_keys_accelerate_captions[2];
/** Libellés « player2 keys brake captions ». */
extern FtMenuTextElement g_menu_player2_keys_brake_captions[2];
/** Libellés « player2 keys gear up captions ». */
extern FtMenuTextElement g_menu_player2_keys_gear_up_captions[2];
/** Libellés « player2 keys gear down captions ». */
extern FtMenuTextElement g_menu_player2_keys_gear_down_captions[2];
/** Libellés « player2 keys boost captions ». */
extern FtMenuTextElement g_menu_player2_keys_boost_captions[2];
/** Libellés « player2 keys rear view captions ». */
extern FtMenuTextElement g_menu_player2_keys_rear_view_captions[2];
/** Libellés « race options difficulty captions ». */
extern FtMenuTextElement g_menu_race_options_difficulty_captions[10];
/** Libellés « race options ghost car captions ». */
extern FtMenuTextElement g_menu_race_options_ghost_car_captions[6];
/** Libellés « race options obstacles captions ». */
extern FtMenuTextElement g_menu_race_options_obstacles_captions[6];
/** Libellés de la ligne « langue » des options de jeu (ajout de la recomp). */
extern FtMenuTextElement g_menu_race_options_language_captions[16];
/** Libellés « display options resolution captions ». */
extern FtMenuTextElement g_menu_display_options_resolution_captions[16];
/** Libellés « display options screen size captions ». */
extern FtMenuTextElement g_menu_display_options_screen_size_captions[10];
/** Libellés « display options mip mapping captions ». */
extern FtMenuTextElement g_menu_display_options_mip_mapping_captions[12];
/** Libellés « display options perspective polygons captions ». */
extern FtMenuTextElement g_menu_display_options_perspective_polygons_captions[12];
/** Libellés « display options skid marks captions ». */
extern FtMenuTextElement g_menu_display_options_skid_marks_captions[6];
/** Libellés « display options smoke captions ». */
extern FtMenuTextElement g_menu_display_options_smoke_captions[6];
/** Nombre de libellés de la ligne MOTEUR : l'entrée, puis une paire par moteur de la plateforme
 * (logiciel, puis Direct3D et Vulkan sous Windows 64 bits, Metal sous macOS, Vulkan ailleurs). */
#if defined(_WIN32) && defined(_WIN64)
#define FT_MENU_ENGINE_CAPTION_COUNT 8
#else
#define FT_MENU_ENGINE_CAPTION_COUNT 6
#endif
/** Recomp : ligne MOTEUR des options graphiques. */
extern FtMenuTextElement g_menu_display_options_engine_captions[FT_MENU_ENGINE_CAPTION_COUNT];
/** Recomp : ligne FORMAT des options graphiques (libellés actifs, puis grisés). */
extern FtMenuTextElement g_menu_display_options_format_captions[12];
/** Recomp : ligne DEMO EN FOND des options graphiques (libellés actifs, puis grisés). */
extern FtMenuTextElement g_menu_display_options_demo_captions[12];
/** Recomp : ligne MISES A JOUR des options graphiques (vérification au lancement, active avec les deux moteurs). */
extern FtMenuTextElement g_menu_display_options_updates_captions[6];
/** Plus grand nombre de libellés d'une ligne d'amélioration du rendu : l'entrée et huit valeurs, actifs
 *  puis grisés. */
#define FT_MENU_RENDER_OPTION_CAPTION_MAX 36
/** Recomp (docs/GRAPHICS_PLAN.md) : lignes des améliorations du rendu, à la suite des options
 *  graphiques, une par réglage de render/ft_render_options.h. */
extern FtMenuTextElement g_menu_render_option_captions[][FT_MENU_RENDER_OPTION_CAPTION_MAX];

/**
 * @brief Recomp (docs/MENU_PLAN.md, étape 3) : aligne les deux colonnes de la page des options
 *        graphiques, libellés et valeurs, sur le plus long libellé et la plus longue valeur, centrées sur
 *        l'écran ; elles prennent les marges de la grande image des menus en 3D. Sans la place (moteur
 *        logiciel), les colonnes restent celles du jeu.
 * @param page Page des options graphiques (entrée choisie et entrée : deux premiers libellés de chaque
 *        ligne, puis les valeurs, puis les mêmes grisés pour les lignes qui peuvent l'être).
 * @param margin_x Marge de chaque côté de l'écran des menus (menu_canvas.h).
 */
void ft_menu_align_value_column(FtMenuObjectRecord *page, int32_t margin_x);

/**
 * @brief Texte d'une ligne d'amélioration du rendu (page OPTIONS du menu pause).
 * @param option Un FtRenderOption.
 * @param value Rang de la valeur, ou -1 pour l'entrée.
 * @return Un FtTextId.
 */
int ft_menu_render_option_text(int option, int value);

/**
 * @brief Nombre de valeurs d'une ligne d'amélioration du rendu.
 * @param option Un FtRenderOption.
 * @return Nombre de valeurs.
 */
int ft_menu_render_option_value_count(int option);
/** Libellés « sound options cd music captions ». */
extern FtMenuTextElement g_menu_sound_options_cd_music_captions[6];
/** Libellés « sound options sfx volume captions ». */
extern FtMenuTextElement g_menu_sound_options_sfx_volume_captions[24];
/** Libellés « sound options cd track captions ». */
extern FtMenuTextElement g_menu_sound_options_cd_track_captions[56];
/** Libellés « player1 options name captions ». */
extern FtMenuTextElement g_menu_player1_options_name_captions[2];
/** Libellés « player1 options gearbox captions ». */
extern FtMenuTextElement g_menu_player1_options_gearbox_captions[6];
/** Libellés « player1 options controls captions ». */
extern FtMenuTextElement g_menu_player1_options_controls_captions[10];
/** Libellés « player1 options auto accelerate captions ». */
extern FtMenuTextElement g_menu_player1_options_auto_accelerate_captions[6];
/** Libellés « player1 options keyboard configuration captions ». */
extern FtMenuTextElement g_menu_player1_options_keyboard_configuration_captions[2];
/** Libellés « player1 options joystick calibration captions ». */
extern FtMenuTextElement g_menu_player1_options_joystick_calibration_captions[2];
/** Libellés « player1 options pedals calibration captions ». */
extern FtMenuTextElement g_menu_player1_options_pedals_calibration_captions[2];
/** Libellés « player2 options name captions ». */
extern FtMenuTextElement g_menu_player2_options_name_captions[2];
/** Libellés « player2 options gearbox captions ». */
extern FtMenuTextElement g_menu_player2_options_gearbox_captions[6];
/** Libellés « player2 options controls captions ». */
extern FtMenuTextElement g_menu_player2_options_controls_captions[10];
/** Libellés « player2 options auto accelerate captions ». */
extern FtMenuTextElement g_menu_player2_options_auto_accelerate_captions[6];
/** Libellés « player2 options keyboard configuration captions ». */
extern FtMenuTextElement g_menu_player2_options_keyboard_configuration_captions[2];
/** Libellés « player2 options joystick calibration captions ». */
extern FtMenuTextElement g_menu_player2_options_joystick_calibration_captions[2];
/** Libellés « player2 options pedals calibration captions ». */
extern FtMenuTextElement g_menu_player2_options_pedals_calibration_captions[2];
/** Libellés « track moosejaw falls captions ». */
extern FtMenuTextElement g_menu_track_moosejaw_falls_captions[4];
/** Libellés « track gold rush captions ». */
extern FtMenuTextElement g_menu_track_gold_rush_captions[4];
/** Libellés « track snake island captions ». */
extern FtMenuTextElement g_menu_track_snake_island_captions[4];
/** Libellés « track lost ruins captions ». */
extern FtMenuTextElement g_menu_track_lost_ruins_captions[4];
/** Libellés « track yodel peaks captions ». */
extern FtMenuTextElement g_menu_track_yodel_peaks_captions[4];
/** Libellés « track cape thor captions ». */
extern FtMenuTextElement g_menu_track_cape_thor_captions[4];
/** Libellés « track tokyo bullet captions ». */
extern FtMenuTextElement g_menu_track_tokyo_bullet_captions[4];
/** Libellés « game mode championship captions ». */
extern FtMenuTextElement g_menu_game_mode_championship_captions[4];
/** Libellés « game mode single race captions ». */
extern FtMenuTextElement g_menu_game_mode_single_race_captions[2];
/** Libellés « game mode time trial captions ». */
extern FtMenuTextElement g_menu_game_mode_time_trial_captions[4];
/** Libellés « game mode pursuit mode captions ». */
extern FtMenuTextElement g_menu_game_mode_pursuit_mode_captions[4];
/** Libellés « multiplayer splitscreen captions ». */
extern FtMenuTextElement g_menu_multiplayer_splitscreen_captions[2];
/** Libellés « multiplayer network game captions ». */
extern FtMenuTextElement g_menu_multiplayer_network_game_captions[4];
/** Libellés « best times track captions ». */
extern FtMenuTextElement g_menu_best_times_track_captions[16];
/** Libellés « best times time captions ». */
extern FtMenuTextElement g_menu_best_times_time_captions[6];
/** Libellés « options race options captions ». */
extern FtMenuTextElement g_menu_options_race_options_captions[2];
/** Libellés « options display options captions ». */
extern FtMenuTextElement g_menu_options_display_options_captions[2];
/** Libellés « options sound options captions ». */
extern FtMenuTextElement g_menu_options_sound_options_captions[2];
/** Libellés « options player1 options captions ». */
extern FtMenuTextElement g_menu_options_player1_options_captions[2];
/** Libellés « options player2 options captions ». */
extern FtMenuTextElement g_menu_options_player2_options_captions[2];
/** Libellés « options restore settings captions ». */
extern FtMenuTextElement g_menu_options_restore_settings_captions[2];
/** Libellés « options reset ghost car captions ». */
extern FtMenuTextElement g_menu_options_reset_ghost_car_captions[2];
/** Recomp : entrée JOUEURS de la page OPTIONS (docs/MULTIPLAYER_PLAN.md). */
extern FtMenuTextElement g_menu_options_players_captions[2];
/** Recomp : entrée 3DFX de la page OPTIONS (docs/3DFX_PLAN.md). */
extern FtMenuTextElement g_menu_options_3dfx_captions[2];
/** Recomp (docs/SKY_PLAN.md) : entrée ATMOSPHÈRE de la page OPTIONS. */
extern FtMenuTextElement g_menu_options_atmosphere_captions[2];
/** Libellés « main single player captions ». */
extern FtMenuTextElement g_menu_main_single_player_captions[2];
/** Libellés « main multi player captions ». */
extern FtMenuTextElement g_menu_main_multi_player_captions[4];
/** Libellés « main options captions ». */
extern FtMenuTextElement g_menu_main_options_captions[2];
/** Libellés « main best times captions ». */
extern FtMenuTextElement g_menu_main_best_times_captions[2];
/** Libellés « main quit captions ». */
extern FtMenuTextElement g_menu_main_quit_captions[2];

/** Champ de valeur « player1 keys turn left value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_turn_left_value_field;
/** Champ de valeur « player1 keys turn right value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_turn_right_value_field;
/** Champ de valeur « player1 keys accelerate value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_accelerate_value_field;
/** Champ de valeur « player1 keys brake value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_brake_value_field;
/** Champ de valeur « player1 keys gear up value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_gear_up_value_field;
/** Champ de valeur « player1 keys gear down value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_gear_down_value_field;
/** Champ de valeur « player1 keys boost value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_boost_value_field;
/** Champ de valeur « player1 keys rear view value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_keys_rear_view_value_field;
/** Champ de valeur « player2 keys turn left value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_turn_left_value_field;
/** Champ de valeur « player2 keys turn right value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_turn_right_value_field;
/** Champ de valeur « player2 keys accelerate value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_accelerate_value_field;
/** Champ de valeur « player2 keys brake value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_brake_value_field;
/** Champ de valeur « player2 keys gear up value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_gear_up_value_field;
/** Champ de valeur « player2 keys gear down value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_gear_down_value_field;
/** Champ de valeur « player2 keys boost value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_boost_value_field;
/** Champ de valeur « player2 keys rear view value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_keys_rear_view_value_field;
/** Champ de valeur « player1 options name value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player1_options_name_value_field;
/** Champ de valeur « player2 options name value field » (process_main_menu_input_and_state.cpp). */
extern FtMenuValueField g_menu_player2_options_name_value_field;

/**
 * @brief Remplit les libellés de toutes les pages du menu dans une langue et place les champs de
 *        valeur.
 * @param language Langue (FtLanguage).
 */
void ft_menu_apply_language(int language);

#ifdef __cplusplus
}
#endif

#endif /* FT_MENU_CAPTIONS_H */
