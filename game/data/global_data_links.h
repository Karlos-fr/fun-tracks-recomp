/**
 * @file global_data_links.h
 * @brief Données de course partagées sans module d'origine prouvé (global_data_links.c surtout).
 *
 * Le decomp les rangeait en blocs d'octets nommés d'après leur seule adresse dans la .data ou la
 * .bss de l'original ; elles sont ici nommées d'après leurs
 * lecteurs et écrivains. Un bloc de variables sans lien entre elles devient autant de globales.
 *
 * Origine : FUN_WIN.EXE, .bss 0x00525E18-0x005D4D47 (adresses citées sur chaque définition).
 */
#ifndef FT_GLOBAL_DATA_LINKS_H
#define FT_GLOBAL_DATA_LINKS_H

#include <stddef.h>
#include "game/base_types.h"
#include "game/simulation/world_object_records.h"
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/audio/audio.h"

/** Rectangle d'une image dans les graphismes du système (pixels). */
typedef struct FtImageRect {
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
} FtImageRect;

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre de places du classement d'arrivée (une par voiture). */
#define FT_RACE_RESULT_ORDER_COUNT 8

/* --- Réglages recopiés de g_settings_race au départ de la course (0x00418C70) ------------------ */

/** Polygones en perspective (réglage has_perspective_polygons) ; recopié dans l'état du
 *  moteur de rendu du monde à la préparation de la course. */
extern int32_t g_race_has_perspective_polygons;
/** Traces de pneus (réglage has_skid_marks) ; lu par les effets des voitures. */
extern int32_t g_race_has_skid_marks;
/** Obstacles et objets animés du circuit (réglage has_obstacles), forcé à 1 en mode de jeu 0 ;
 *  lu par la création des objets du monde et leurs sons. */
extern int32_t g_race_has_obstacles;
/** Fumée (réglage has_smoke) ; lu par les émetteurs de particules des voitures. */
extern int32_t g_race_has_smoke;
/** Voiture fantôme en course : réglage is_ghost_car_enabled, forcé à 0 hors du mode de jeu 2
 *  ou dès que plus d'un participant n'est pas piloté par l'ordinateur. Définie avec l'affichage
 *  du tableau de bord (render_race_hud_status.c). */
extern int32_t g_race_is_ghost_car_enabled;
/** Taille de la vue de course (réglage view_size_index), recopiée aussi par le menu de pause. */
extern int32_t g_race_view_size_index;
/** Nombre de vues de joueur à l'écran : 1, ou 2 en course à deux joueurs. */
extern int32_t g_race_player_view_count;
/** Volume des effets sonores, réglage sfx_volume multiplié par 10. */
extern int32_t g_race_sound_effects_volume;
/** 1 si le volume des effets sonores n'est pas nul ; lu par la pause en réseau et la boucle
 *  de course. */
extern int32_t g_race_is_sound_effects_enabled;
/** Lignes de la table d'échelle du mixeur logiciel : 6, passé à l'initialisation du son. */
extern int32_t g_race_sound_mixer_scale_row_count;
/** Deuxième mot de la configuration du son : 100, passé à l'initialisation du son. */
extern int32_t g_race_sound_mixer_second_word;
/** Configuration passée à ft_audio_initialize_sound_system au chargement des sons de course
 *  (0x0041F9A0) : 10, g_race_sound_mixer_second_word et g_race_sound_mixer_scale_row_count.
 *  Définie avec la session de course (race_session.c). */
extern FtAudioSystemConfig g_race_sound_initialization_config;

/* --- État de course ------------------------------------------------------------------------------ */

/** Avance accumulée des objets animés, en pas de simulation (1/36 ms × 1 000) : la boucle de course
 *  avance d'un pas tant qu'elle atteint 1. */
extern double g_race_animated_object_step_accumulator;
/** Image du tableau de bord de droite (pan2 en mode haute résolution, sinon la même que
 *  g_race_panel_picture). */
extern uint8_t *g_race_panel_secondary_picture;
/** Image du tableau de bord (S_PAN, N_PAN ou H_PAN1 selon la configuration de rendu). */
extern uint8_t *g_race_panel_picture;
/** Table des objets du monde par genre : enregistrements de 12 octets (indice d'objet, genre,
 *  donnée), allouée à la création du monde. */
extern FtSimWorldObjectKindRecord *g_race_world_object_kind_table;
/** Valeur mise à -1 à la remise à zéro de la course et lue par aucun code. */
extern int32_t g_race_unread_reset_value;
/** Table des émetteurs d'effets du circuit, allouée à la création du monde. */
extern FtSimTrackEffectEmitter *g_race_track_effect_emitters;
/** Classement d'arrivée : indices de voiture triés, du premier au dernier. */
extern int32_t g_race_result_order[FT_RACE_RESULT_ORDER_COUNT];
/** Choix de fin de course : 0 « recommencer », 1 « quitter » (flèches haut et bas). */
extern int32_t g_race_retry_or_quit_choice;
/** Voiture suivie par la caméra hors course (présentation) ; égale au nombre de voitures quand
 *  la caméra fait le tour du circuit. */
extern int32_t g_race_observed_car_index;

/* --- Tables et réglages définis avec le cycle de vie du jeu (game_lifecycle_graphics.c) ---------- */

/** Réglage de mise au point (0 dans l'original) : à 1, le second jeu d'effets de voiture est émis
 *  sur toutes les cases de piste. */
extern int32_t g_game_debug_forces_car_effects;
/** Mis à 1 après le chargement de la surface du niveau et lu par aucun code. */
extern int32_t g_game_unread_level_surface_flag;
/** Place de départ de chaque participant, recopiée du réglage participant_order au départ. */
extern int32_t g_race_participant_start_order[8];
/** Rectangles du tableau de bord S_PAN, N_PAN et H_PAN (configurations de rendu 0, 1 et 2) :
 *  quadruplets lus par la préparation de l'interface de course. */
extern FtImageRect g_race_panel_layout_s[36];
extern FtImageRect g_race_panel_layout_n[36];
extern FtImageRect g_race_panel_layout_h[36];
/** Recopie size octets du bloc des tables de voiture de l'original (poids de surface, effets,
 *  valeurs de son, S_PAN), à offset octets de 0x004972B0 ; zéros hors du bloc. */
void ft_app_read_car_table_block(int32_t offset, void *out, size_t size);
/** Descripteur de la cible de rendu par défaut (quatre mots), publié à l'initialisation. */
extern FtImageRect g_race_default_render_target_descriptor;
/** Positions de l'interface de course (28 mots) des configurations de rendu 0, 1 et 2. */
extern int32_t g_race_hud_configuration_s[28];
extern int32_t g_race_hud_configuration_n[28];
extern int32_t g_race_hud_configuration_h[28];
/** Icône de panneau affichée pour chaque valeur 1 à 20, par niveau de difficulté ; le mode
 *  miroir (3) échange les paires gauche et droite. */
extern int32_t g_race_sign_icon_order_by_difficulty[4][20];
/** Piste du CD jouée par défaut sur chaque circuit (réglage cd_track à 0). */
extern int32_t g_race_default_cd_track_by_track[8];
/** Couleur de fond (indice de palette) de chaque circuit dans la présentation hors course. */
extern int32_t g_race_track_fill_colours[8];
/** Cadres de sprite des objets de collision. */
extern int32_t g_sim_collision_object_sprite_frames[20];
/** Cadres de sprite des objets dynamiques du genre 7. */
extern int32_t g_sim_type7_object_sprite_frames[44];
/** Deux suites de cadres de sprite des particules émises par les voitures. */
extern int32_t g_sim_car_particle_frames[2][16];
/** Cadre de sprite unique des particules projetées au hasard par les voitures. */
extern int32_t g_sim_single_particle_frame[4];
/** Descripteur des objets d'éclat de lentille (lens flare) créés avec les objets du monde. */
extern int32_t g_world_lens_flare_object_descriptor[12];
/** Largeur et hauteur de la vue de course multipliées par 500, lues par aucun code. */
extern int32_t g_race_unread_viewport_extents[2];
/** Ordre des circuits du championnat (4 niveaux × 7 circuits), lu à l'indice difficulté × 7 +
 *  circuit. */
extern int32_t g_race_track_order_by_difficulty[4][7];

/* --- État de course, météo et interface (global_data_links.c) ----------------------------------- */

/** Phase de clignotement de la présentation hors course, remise à 0 au départ. */
extern float g_race_presentation_pulse;
/** Phase du balancement de la neige, par caméra (radians, 0 à 2π). */
extern double g_sim_snow_sway_phase_by_camera[2];
/** Temps du fantôme lu dans son fichier GHOSTS\\<niveau>.GST, en centièmes de seconde. */
extern int32_t g_race_ghost_time_cs;
/** Nom du pilote du fantôme, lu dans son fichier. */
extern char g_race_ghost_driver_name[16];
/** Minuteur de l'animation de fin de course par vue de joueur (0 à 120, -1 au repos) ; seuls
 *  les deux premiers mots servent, les autres voitures y écrivent 0 à leur élimination. */
extern int32_t g_race_finish_banner_timers[11];
/** Table des objets de collision du circuit, allouée à la création du monde. */
extern FtSimCollisionObject *g_sim_collision_object_table;
/** Taille des textures du niveau alignée (octets), mesurée au chargement des textures. */
extern int32_t g_race_level_texture_size;
/** Tableau des scores affiché pendant les étapes 1 à 5 de la fin de course (touche ², bascule). */
extern int32_t g_race_is_score_table_visible;
/** Avance accumulée de la simulation des voitures, en pas : une avance par unité. */
extern double g_race_simulation_step_accumulator;
/** Ligne du tableau des résultats en cours d'apparition. */
extern int32_t g_race_result_reveal_row;
/** Étape de la session de course lue par la boucle de jeu (2, 3, 4 : course en cours). */
extern int32_t g_race_session_stage;
/** Propriétaires spatiaux des objets de la météo, alloués à la création du monde. */
extern FtAnimatedObjectTransform *g_sim_weather_spatial_owners;
/** Adresses des textures chargées : niveau, voitures, DIVSPR, LIGHT, SMOKE, DARKSMOK, BOOM,
 *  EXSMOKE puis fin ; les mots suivants sont recopiés dans l'état du monde. */
extern uint8_t *g_race_level_texture_addresses[50];
/** Emplacements de l'interface de course déjà déclenchés (un mot par emplacement). */
extern int32_t g_race_hud_slot_triggered[4];
/** Décalages des quatre roues de chaque voiture en Z et en X (quatre mots par modèle). */
extern int32_t g_race_wheel_offsets_z[44];
extern int32_t g_race_wheel_offsets_x[44];
/** Positions de l'interface de la configuration de rendu active (g_race_hud_configuration_s,
 *  _n ou _h). */
extern const int32_t *g_race_hud_configuration;
/** Table des sections de piste (enregistrements de 12 octets), construite au chargement. */
extern uint8_t *g_race_track_section_table;
/** Objets des noms de voiture (32 octets par participant). */
extern FtAnimatedObjectTransform *g_race_car_name_objects;
/** Largeur en octets de l'image du tableau de bord active (56, 112 ou 256). */
extern int32_t g_race_panel_picture_pitch;
/** Mode éditeur de la caméra en course (réglage de mise au point). */
extern int32_t g_race_editor_mode;
/** Dernière touche traitée par la boucle de course, pour ne pas répéter une touche maintenue. */
extern int32_t g_race_last_key_code;
/** Bornes secondaires des objets de la météo. */
extern uint8_t *g_sim_weather_secondary_bounds;
/** Informations du niveau chargé (FtLevelInfo). */
extern uint8_t *g_race_level_info;
/** État de la séquence d'apparition de l'interface de course. */
extern int32_t g_race_hud_sequence_state;
/** Descripteur de la cible de rendu active (par défaut g_race_default_render_target_descriptor). */
extern const FtImageRect *g_race_render_target_descriptor;
/** Voiture suivie par la caméra du mode éditeur. */
extern int32_t g_race_editor_car_index;
/** Score de chaque voiture sur le circuit, ajouté aux points de sa place. */
extern int32_t g_race_track_scores[8];
/** Décalage horizontal et vertical de la pluie ou de la neige, par caméra (la chute repart au
 *  sommet sous -800). */
extern int32_t g_sim_precipitation_offset_x_by_camera[2];
extern int32_t g_sim_precipitation_offset_y_by_camera[2];
/** Voiture dont l'interaction avec la piste est recalculée à cette image en réseau, à tour de rôle. */
extern int32_t g_race_network_sync_car_index;
/** Horloge des objets animés à la dernière image, en unités d'horloge (1/36 ms × 1 000). */
extern double g_race_animated_object_clock;
/** Image des panneaux (S_SIGNS, N_SIGNS ou H_SIGNS selon la configuration de rendu). */
extern uint8_t *g_race_signs_picture;
/** Fin de session demandée (1, ou 2 par la présentation) : la boucle de jeu termine la course. */
extern int32_t g_race_end_request;
/** Rectangles du tableau de bord actifs (g_race_panel_layout_s, _n ou _h). */
extern const FtImageRect *g_race_panel_layout;
/** Table des points de maillage des voitures (enregistrements de 12 octets par état). */
extern uint8_t *g_sim_car_mesh_point_table;
/** Largeur de la bande du tableau des résultats en cours d'apparition (319 au début). */
extern int32_t g_race_result_reveal_width;
/** Mot remis à 0 au départ de la course et lu par aucun code. */
extern int32_t g_race_unused_after_reveal_width;
/** Son de la voiture fantôme (identifiant de voix). */
extern int32_t g_race_ghost_car_sound_handle;
/** Circuit suivant du championnat (circuit courant au départ, + 1 après les résultats). */
extern int32_t g_race_next_track_index;
/** Filtre des objets du monde dessinés : 0 pour tous, sinon le genre retenu. */
extern int32_t g_render_world_object_filter;
/** Indice de table de géométrie de chaque circuit. */
extern int16_t g_track_geometry_table_by_track[8];
/** Résultats et positions X des collisions avec la piste. */
/** Résultat commun des recherches de sol sous les sondes des voitures. */
extern struct FtSimTrackContact g_sim_track_collision_results;
extern int32_t g_sim_track_collision_positions_x[10];

/* --- Session et présentation de course (race_session.c, race_presentation.c, HUD) -------------- */

/** Largeur d'une vue en course à deux joueurs (pixels), fixée à la configuration des vues. */
extern int32_t g_race_split_view_width;
/** Question oui/non affichée en course (rejouer, quitter) : les touches y répondent. */
extern int32_t g_race_is_prompt_active;
/** Pas des ressources du tableau de bord (123, 227 ou 256 selon la configuration de rendu). */
extern int32_t g_race_panel_resource_pitch;
/** Éclair de l'orage visible (1 pendant le flash). */
extern int32_t g_race_is_lightning_flash;
/** Ressources du moteur de rendu de la course : sprites du tableau de bord et icônes (indices
 *  fixés par ft_app_apply_race_renderer_resource_set). Les cases 17 à 28 de l'original gardaient les
 *  polices : elles sont dans g_race_font_handles. */
extern FtSoftwareRendererResourceHandle *g_race_resource_handles[134];

/** Polices LFT de la course, une par définition d'écran (0 basse, 1 normale, 2 haute). */
typedef struct FtRaceFontHandles {
    int32_t yellow[3];   /**< Cases 17 à 19 de l'original : textes du tableau de bord. */
    int32_t position[3]; /**< Cases 23 à 25 : rang. */
    int32_t speed[3];    /**< Cases 26 à 28 : temps et vitesse. */
} FtRaceFontHandles;
extern FtRaceFontHandles g_race_font_handles;
/** Avance accumulée de la mise à jour des voitures, par demi-pas (0,5). */
extern double g_race_car_update_accumulator;
/** Demi-pas en cours de la mise à jour des voitures (0 ou 1, alterné à chaque demi-pas). */
extern int32_t g_race_is_second_half_step;
/** Position et angles de caméra mémorisés par le mode éditeur. */
extern int32_t g_race_editor_saved_camera_position[3];
extern int32_t g_race_editor_saved_camera_angles[3];
/** Score de chaque place du classement d'arrivée, trié avec g_race_result_order. */
extern int32_t g_race_result_scores[9];
/** Lignes du tableau des résultats déjà affichées. */
extern int32_t g_race_revealed_result_rows;
/** Nombre de sections de piste retenues au chargement de la géométrie. */
extern int32_t g_track_relevant_section_count;
/** Table des sons des objets du monde, allouée à la création du monde. */
extern FtSimWorldObjectSound *g_sim_world_object_sound_table;
/** Roulis de la caméra du mode éditeur, en dixièmes de degré. */
extern int32_t g_race_editor_camera_roll;
/** Décalage de la caméra du mode éditeur par rapport à la voiture suivie. */
extern double g_race_editor_camera_offset_x;
extern double g_race_editor_camera_offset_y;
extern double g_race_editor_camera_offset_z;
/** Échelle et rotation des sprites dessinés par l'interface (paramètres du rendu logiciel). */
/** Échelle et rotation des sprites du tableau de bord. */
extern struct FtSoftwareRendererTransform g_race_sprite_transform;
/** Position des emplacements de l'interface de course (X puis Y). */
extern int32_t g_race_hud_slot_x[24];
extern int32_t g_race_hud_slot_y[20];

/* --- Tables des voitures et du score (définies avec update_script_player_object_transforms.c) -- */

/** Facteur de puissance des voitures de l'ordinateur, par modèle (multiplie l'état +0x148). */
extern double g_sim_computer_car_power_by_model[11];
/** Facteur de puissance des voitures des joueurs (1,3). */
extern double g_sim_player_car_power_factor;
/** Coefficient d'effet des voitures des joueurs (145), en place du coefficient par modèle. */
extern int32_t g_sim_player_car_effect_coefficient;
/** Progression d'un effet de voiture à chaque image, par modèle (jusqu'à 100). */
extern double g_sim_car_effect_rate_by_model[12];
/** Profils de conduite des voitures de l'ordinateur : 11 modèles × 3 niveaux, huit mots chacun
 *  (le cinquième sert de diviseur de rapport, le huitième de commande de repli). */
extern int32_t g_sim_car_drive_profiles[33][8];
/** Profils de conduite des voitures des joueurs, par niveau (même disposition). */
extern int32_t g_sim_player_drive_profiles[3][8];
/** Diviseur de puissance des joueurs, par niveau de difficulté. */
extern double g_sim_player_difficulty_power[4];
/** Facteur de puissance des voitures de l'ordinateur, par niveau de difficulté. */
extern double g_sim_computer_difficulty_power[4];
/** Points du championnat par place d'arrivée (1re à 6e). */
extern int32_t g_race_points_by_place[6];
/** Arêtes des contours de voiture : paires d'indices des quatre points (deux suites de quatre
 *  paires, pour le contour complet et le contour réduit). */
extern int32_t g_app_car_outline_edges[16];
/** Points de contact entre les contours de deux voitures (Z puis X), huit au plus. */
extern double g_app_car_pair_contact_z[8];
extern double g_app_car_pair_contact_x[8];
/** Points de contact entre une voiture et le bord de piste (Z puis X), huit au plus. */
extern double g_app_car_barrier_contact_z[8];
extern double g_app_car_barrier_contact_x[8];

/* --- Réseau (définis avec multiplayer_sync.c) --------------------------------------------------- */

/* Le paquet de synchronisation des voitures est déclaré dans application/multiplayer_sync.h. */
/** Nombre de participants de la session réseau (réglage participant_count de l'hôte). */
extern int32_t g_net_session_participant_count;

#ifdef __cplusplus
}
#endif


/* Tables de la course partagées par la simulation et le rendu (race_world_initialization.c). */
#pragma pack(push, 4)
/** Composantes extraites du mot de genre d'un objet de placement (12 octets par objet). */
typedef struct FtWorldObjectComponents {
    uint32_t component_12_15; /**< Bits 12 à 15, passés à l'objet spatial de l'objet. */
    uint32_t component_16_23; /**< Bits 16 à 23. */
    uint32_t component_24_31; /**< Bits 24 à 31. */
} FtWorldObjectComponents;

#pragma pack(pop)
/** Maillage de chaque modèle de voiture. */
extern FtWorldMesh *g_car_mesh_table[11];
/** Maillages des roues (quatre par modèle). */
extern FtWorldMesh *g_ghost_wheel_mesh_table_anchor[44];
/** Séquence d'animation de chaque objet de placement (-1 : aucune). */
extern int32_t *g_sim_level_pos_entries;
/** Objets spatiaux des traces de pneus. */
extern FtAnimatedObjectTransform *g_sim_skid_mark_spatial_slots;
/** Composantes du genre de chaque objet de placement. */
extern FtWorldObjectComponents *g_world_object_component_table;

#endif /* FT_GLOBAL_DATA_LINKS_H */
