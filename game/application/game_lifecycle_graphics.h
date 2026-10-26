/**
 * @file game_lifecycle_graphics.h
 * @brief Cycle de vie du jeu (démarrage, image de jeu, arrêt), graphismes du système et tables
 * de données de la course (textes par langue, cadres de sprites, réglages des voitures).
 */
#ifndef FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#define FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#include "game/base_types.h"
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/simulation/update_active_car_input_and_audio.h"
#include "game/simulation/dynamic_world_simulation.h"
#include "game/simulation/spawn_active_car_dynamic_effects.h"
#include "game/simulation/update_active_car_sound_and_particle_effects.h"
#include "game/simulation/update_car_looping_sound_voices.h"
#include "game/simulation/update_car_heading_alignment_counter.h"
#include "game/simulation/update_car_physics_state.h"
#include "game/simulation/update_car_mesh_state.h"
#include "game/simulation/update_car_track_collision_state.h"
#include "game/application/race_loading.h"
#include "game/application/multiplayer_sync.h"
#include "platform/engine/joystick_devices.h"
#include "game/application/race_session_state.h"
#include "game/simulation/update_car_and_wheel_objects.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/application/race_presentation.h"
#include "game/application/race_render_and_audio_setup.h"
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "render/world/world_scene.h"
#include "platform/engine/directinput_backend.h"
#include "platform/engine/directplay.h"
#include "game/application/race_session.h"
#include "platform/engine/file_utility.h"
#include "game/audio/sound_runtime.h"
#include "game/audio/cd_audio.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/simulation/car.h"
#include "game/application/menu_network_session.h"
#include "game/data/global_data_links.h"
#include "platform/ft_fs.h"
#include <stdio.h>
#include <stdlib.h>
#include "render/software/software_render_parameters.h"
enum FtMultiplayerEvent {
    FT_MULTIPLAYER_EVENT_HOST_QUIT = 100,
    FT_MULTIPLAYER_EVENT_HOST_RESTART = 101,
    FT_MULTIPLAYER_EVENT_PARTICIPANT_QUIT = 102,
    FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE = 50,
    FT_MULTIPLAYER_NOTIFICATION_LIFETIME = 80,
    FT_MULTIPLAYER_NOTIFICATION_DISPLAY = 8,
    FT_MULTIPLAYER_PARTICIPANT_COUNT = 8
};
#pragma pack(push, 8)
typedef struct FtLocalizedMultiplayerNotificationText {
    char text[FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE];
    char next_language_padding[100];
} FtLocalizedMultiplayerNotificationText;
#pragma pack(pop)
#pragma pack(push, 8)
#pragma pack(pop)
/**
 * Vue côté jeu d'un emplacement de police LFT (FtLftFontSlot, engine/renderer/lft_font.h, 0x640
 * octets) : ce module déclare g_render_lft_font_slots comme un tableau et ne peut donc pas
 * inclure lft_font.h. Seuls les deux premiers mots servent ici.
 */
typedef struct FtAppLftFontSlotView {
    int32_t is_loaded;
    int32_t horizontal_alignment; /**< 0 à gauche de x, 1 centré sur x, 2 à droite de x. */
    uint8_t glyph_data[0x640 - 8];
} FtAppLftFontSlotView;

/** Démarre le jeu : état 2 (écran « insérez le CD »), menus non lancés, puis initialise le cœur
 *  du jeu et termine l'initialisation. */
int ft_app_initialize_game_lifecycle(void);
/** Arrête le jeu (libère le cœur du jeu). Rend 0. */
int ft_app_shutdown_game_lifecycle(void);
/** Une image du jeu : écran du CD, menus, chargement de la course, puis course (temps,
 *  voitures, monde, entrées, rendu et son). Rend 0. */
int32_t ft_app_run_game_frame(void);
/** Affiche le message de l'événement réseau en attente (hôte parti, course relancée, joueur
 *  parti) et en tire les conséquences sur la course. */
void ft_app_process_pending_multiplayer_notification(void);
/** Initialise le cœur du jeu : arène mémoire, table de couleurs, cibles de rendu, graphismes du
 *  système, manettes et CD audio. Rend 1. */
int ft_app_initialize_game_core(void);
/** Charge les graphismes du système (n_Sysgfx.pic), leurs couleurs et les polices LFT. */
void ft_app_load_system_graphics_and_fonts(void);
/** Écran « insérez le CD » : l'affiche tant que le disque manque, puis termine l'initialisation. */
void ft_app_update_insert_cd_loading_screen(void);
/** Fin de l'initialisation : lit les pistes du CD audio s'il est présent et prépare les menus. */
int32_t ft_app_finalize_game_initialization(void);
/** Applique le mode graphique choisi (0 : 320 × 200 en 8 bits...) aux dimensions de l'affichage. */
int32_t ft_app_apply_selected_graphics_mode(void);
/** Cible de rendu par défaut : l'image de 320 × 200 en 8 bits. */
int32_t ft_app_configure_default_320x200_render_target(void);

/** 1 pendant la pause de la course. */
extern int32_t g_game_paused;
/** Anti-répétition du bouton B de la manette dans les menus de course (2 tant qu'il reste
 *  enfoncé). */
extern int32_t g_app_selected_menu_repeat;
/** État du cycle de vie : 2 attente du CD, 1 retour aux menus demandé, 0 en marche. */
extern int32_t g_game_lifecycle_state;
/** Message « insérez le CD » en deux lignes, par langue. */
extern char g_app_insert_cd_prompt_text_by_language[6][2][50];
/** Dossier des polices (FONTS\). */
extern char g_font_asset_directory_name[32];
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/** Interrupteurs du journal de mise au point, trois octets à la suite (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
/** Copie d'un mot de l'état du CD audio (+0x38C) à la fin de l'initialisation, remise à 0 par la
 *  physique des voitures et lue par aucun code. */
extern int32_t g_game_unread_cd_audio_word;

/** Charge MenuBkg.dat et la table de correspondance des caractères des menus
 *  (renderer/region_rendering.c). */
void ft_gfx_load_menu_background_data(void);

/** Cadres de sprite des particules de la voiture active (x, y, largeur, hauteur...). */
extern uint32_t g_app_active_car_particle_resource_grid[36];
/** Noms des modèles de voiture (dossiers de sons et de maillages), par numéro de voiture. */
extern char g_app_car_model_names[11][9];
/** Message de fin de championnat en sept lignes, par langue. */
extern char g_app_championship_completed_text_by_language[6][7][35];
/** Images par seconde mesurées, affichées en course. */
extern int32_t g_app_current_frame_rate;
/** Nom de la feuille de sprites de la fumée noire (DARKSMOK). */
extern char g_app_dark_smoke_sprite_name[16];
/** Message de fin de niveau de difficulté, par langue (lignes de 100 octets). */
extern char g_app_difficulty_completed_text_by_language[600];
/** Noms des quatre niveaux de difficulté (dont le mode miroir), par langue. */
extern char g_app_difficulty_names_by_language[6][4][30];
/** Nom de la feuille de sprites de la fumée d'explosion (EXSMOKE). */
extern char g_app_explosion_smoke_sprite_name[16];
/** Nom de la feuille de sprites des explosions (BOOM). */
extern char g_app_explosion_sprite_name[16];
/** Cadres de sprite des flammes des débris projetés. */
extern unsigned char g_app_flying_parts_flame_frames[256];
/** Cadres de sprite de la fumée des débris projetés. */
extern unsigned char g_app_flying_parts_smoke_frames[400];
/** Dossier des données communes (GENERAL\), préfixe des sons et sprites de course. */
extern char g_app_general_asset_directory_name[32];
/** Message en deux lignes « il faut la statuette d'or », par langue. */
extern char g_app_gold_statue_requirement_line1[6][2][35];
/** Nom de la feuille de sprites des lumières (LIGHT). */
extern char g_app_light_sprite_name[16];
/** Texte « chargement », par langue (lignes de 30 octets). */
extern char g_app_loading_text_by_language[184];
/** Textes du menu pause par langue : CONTINUER, RECOMMENCER, QUITTER, PISTE CD, REJOUER,
 *  DÉFAUT, HASARD. */
extern char g_app_localized_pause_menu_texts[6][7][30];
/** Nom de la feuille de sprites divers (DIVSPR). */
extern char g_app_misc_sprite_name[16];
/** Message « entrée pour le circuit suivant », par langue (lignes de 100 octets). */
extern char g_app_next_track_prompt_by_language[600];
/** Voiture suivie par la caméra (vue de la course). */
extern int32_t g_app_observed_car_index;
/** Images écoulées depuis le dernier changement de voiture suivie. */
extern int32_t g_app_observed_car_switch_delay;
/** Message en deux lignes « il faut finir troisième ou mieux », par langue. */
extern char g_app_place_required_text_by_language[6][2][50];
/** Question « rejouer le circuit ? (O/N) », par langue (lignes de 45 octets). */
extern char g_app_play_track_again_prompt_by_language[272];
/** Format « %d PTS », par langue (lignes de 16 octets). Bizarrerie d'origine : seule la première
 *  ligne (anglais) sert. */
extern char g_app_points_format_by_language[96];
/** Texte « appuyez sur Entrée pour continuer », par langue. */
extern char g_app_press_return_to_continue_text[6][50];
/** Courbe en escalier lue par ft_sim_evaluate_quantized_curve (valeur × 200 en indice, résultat
 *  × 0,005). */
extern int32_t g_app_quantized_curve_lookup[294];
/** Question « quitter ? (O/N) », par langue (lignes de 30 octets). */
extern char g_app_quit_prompt_text_by_language[180];
/** Question « recommencer ? (O/N) », par langue (lignes de 30 octets). */
extern char g_app_restart_prompt_text_by_language[180];
/** Numéro de la prochaine capture d'écran. */
extern int32_t g_app_screenshot_sequence_number;
/** Nom du fichier des réglages et meilleurs temps (fun_win.btz), relu au départ de chaque course. */
extern char *g_app_settings_file_name;
/** Nom de la feuille de sprites de la fumée (SMOKE). */
extern char g_app_smoke_sprite_name[16];
/** Titre « score total », par langue (lignes de 30 octets). */
extern char g_app_total_score_title_by_language[184];
/** Noms des sept circuits, par langue (lignes de 15 octets, zéro final compris). */
extern char g_app_track_names_by_language[632];
/** Titre « résultats du circuit », par langue (lignes de 30 octets). */
extern char g_app_track_results_title_by_language[184];
/** Titre « score du circuit », par langue (lignes de 30 octets). */
extern char g_app_track_score_title_by_language[184];
/** Format « essayez maintenant le niveau %s », par langue (lignes de 40 octets). */
extern char g_app_try_league_message_format[240];
/** Codes de trois lettres des voitures (dix voitures, puis IGN), quatre octets chacun. */
extern char g_app_vehicle_code_table[11 * 4];
/** Texte « attente de l'hôte », par langue (lignes de 30 octets). Bizarrerie d'origine : la version
 *  française dit « ECHEC DE CONNEXION ». */
extern char g_app_waiting_for_host_text_by_language[184];
/** Dossier des voitures (CARS\). */
extern char g_car_asset_directory_name[32];
/** Réglage de mise au point (0 dans l'original) : à 1, les coordonnées de la voiture s'affichent. */
extern int32_t g_car_coordinate_debug_overlay_enabled;
/** Correspondance des états d'effet des voitures (lue par l'effet 0 de la voiture active). */
extern int32_t g_car_effect_state_configuration[68];
/** Adhérence de chaque code de surface, ajoutée pour les roues de la voiture. */
extern double g_car_motion_slot_weights[30];
/** Valeur du son de roulement selon la surface sous la voiture (code de surface modulo 10). */
extern int32_t g_car_sound_route_values[10];
/** Caméras fixes au bord de la piste après l'arrivée, trois par circuit (7 circuits). */
extern FtSimTrackCamera g_car_sound_track_references[21];
/** Priorité de chaque genre d'objet dynamique : table pleine, un nouvel objet remplace celui de
 *  plus faible priorité s'il le dépasse. */
extern int32_t g_dynamic_world_object_type_priority[20];
/** Images comptées pour la mesure des images par seconde. */
extern int32_t g_frame_rate_sample_count;
/** Somme des temps d'image de la mesure en cours. */
extern int32_t g_frame_rate_sample_total;
/** Octets pris dans l'arène mémoire principale par les allocations de la course (somme tenue par
 *  chaque allocateur). */
extern uint32_t g_game_arena_allocated_byte_count;
/** Réglage de mise au point (0 dans l'original) : à 1, le second jeu d'effets de voiture est
 *  émis sur toutes les cases de piste. */
extern int32_t g_game_debug_forces_car_effects;
/** Mode de copie de l'image vers l'écran (1 : copie directe par le pilote graphique, sinon
 *  conversion de palette). */
extern int32_t g_game_frame_presentation_mode;
/** Bonus de puissance des voitures des joueurs selon leur place, recalculé toutes les 182 unités
 *  d'horloge hors mode de jeu 2 (toujours 1). */
extern int32_t g_game_is_player_catch_up_enabled;
/** Direction horizontale donnée à la manette dans les menus (-1, 0, 1). */
extern int32_t g_menu_horizontal_intent;
/** Direction horizontale de l'image précédente (une seule action par poussée). */
extern int32_t g_menu_previous_horizontal_intent;
/** Direction verticale de l'image précédente (une seule action par poussée). */
extern int32_t g_menu_previous_vertical_intent;
/** Direction verticale donnée à la manette dans les menus (-1, 0, 1). */
extern int32_t g_menu_vertical_intent;
/** Piste du CD jouée par défaut sur chaque circuit (réglage cd_track à 0). */
extern int32_t g_race_default_cd_track_by_track[8];
/** Image d'un coin de l'écran dans les graphismes du système (20 × 20 en (236, 0) ; les quatre coins
 *  sont l'un sous l'autre), publiée à l'initialisation des graphismes. */
extern FtImageRect g_race_default_render_target_descriptor;
/** Positions de l'interface de course pour la configuration de rendu 2 (28 mots). */
extern int32_t g_race_hud_configuration_h[28];
/** Positions de l'interface de course pour la configuration de rendu 1 (28 mots). */
extern int32_t g_race_hud_configuration_n[28];
/** Positions de l'interface de course pour la configuration de rendu 0 (28 mots). */
extern int32_t g_race_hud_configuration_s[28];
/** Rectangles du tableau de bord H_PAN (configuration de rendu 2). */
extern FtImageRect g_race_panel_layout_h[36];
/** Rectangles du tableau de bord N_PAN (configuration de rendu 1). */
extern FtImageRect g_race_panel_layout_n[36];
/** Rectangles du tableau de bord S_PAN (configuration de rendu 0), lus par la préparation de ses
 *  images (renderer/race_panel_sprites.c). */
extern FtImageRect g_race_panel_layout_s[36];
/** Place de départ de chaque participant, recopiée du réglage participant_order au départ de la
 *  course. */
extern int32_t g_race_participant_start_order[8];
/** Distances de rendu de la configuration 0 (petite image). */
extern int32_t g_race_render_configuration_preset0[8];
/** Distances de rendu de la configuration 1. */
extern int32_t g_race_render_configuration_preset1[8];
/** Distances de rendu de la configuration 2 (grande image). */
extern int32_t g_race_render_configuration_preset2[8];
/** Icône de panneau affichée pour chaque valeur 1 à 20, par niveau de difficulté ; le mode miroir
 *  (3) échange les paires gauche et droite. */
extern int32_t g_race_sign_icon_order_by_difficulty[4][20];
/** Couleur de fond (indice de palette) de chaque circuit dans la présentation hors course. */
extern int32_t g_race_track_fill_colours[8];
/** Ordre des circuits du championnat (4 niveaux × 7 circuits), lu à l'indice difficulté × 7 +
 *  circuit. */
extern int32_t g_race_track_order_by_difficulty[4][7];
/** Largeur et hauteur de la vue de course multipliées par 500, écrites à la configuration des vues
 *  et lues par aucun code. */
extern int32_t g_race_unread_viewport_extents[2];
/** Échelles de largeur et de hauteur de la vue de course, par configuration de rendu. */
extern double g_race_view_scale_pairs[8];
/** Deux suites de cadres de sprite des particules émises par les voitures. */
extern int32_t g_sim_car_particle_frames[2][16];
/** Cadres de sprite des effets de surface sous les voitures (poussière, eau), passés aux commandes
 *  d'effet. */
extern int32_t g_sim_car_surface_effect_frames[36];
/** Cadres de sprite des objets de collision. */
extern int32_t g_sim_collision_object_sprite_frames[20];
/** Maillage de l'éclair passé par ft_sim_update_lightning_object au rendu : 17 sommets et 22 faces. */
extern char g_sim_lightning_mesh[2032];
/** Cadre de sprite unique des particules projetées au hasard par les voitures. */
extern int32_t g_sim_single_particle_frame[4];
/** Cadres de sprite des objets dynamiques du genre 7. */
extern int32_t g_sim_type7_object_sprite_frames[44];
/** Paramètres du rendu logiciel de la vue (liste de commandes, rectangle 0..319 × 0..199). */
extern FtSoftwareRenderParameters g_software_render_parameters;
/** Images entre deux pas d'animation des objets du monde, par circuit. */
extern int32_t g_track_world_frame_intervals[7];
/** Descripteur des objets d'éclat de lentille (lens flare) créés avec les objets du monde. */
extern int32_t g_world_lens_flare_object_descriptor[12];

#endif /* FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H */
