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

#include "base_types.h"
#include "audio/audio.h"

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
extern FtSoundInitializationConfigPartial g_race_sound_initialization_config;

/* --- État de course ------------------------------------------------------------------------------ */

/** Avance accumulée des objets animés, en pas de simulation (1/36 ms × 1 000) : la boucle de course
 *  avance d'un pas tant qu'elle atteint 1. */
extern double g_race_animated_object_step_accumulator;
/** Image du tableau de bord de droite (pan2 en mode haute résolution, sinon la même que
 *  g_race_panel_picture). */
extern FtAddress32 g_race_panel_secondary_picture;
/** Image du tableau de bord (S_PAN, N_PAN ou H_PAN1 selon la configuration de rendu). */
extern FtAddress32 g_race_panel_picture;
/** Table des objets du monde par genre : enregistrements de 12 octets (indice d'objet, genre,
 *  donnée), allouée à la création du monde. */
extern FtAddress32 g_race_world_object_kind_table;
/** Valeur mise à -1 à la remise à zéro de la course et lue par aucun code. */
extern int32_t g_race_unread_reset_value;
/** Table des émetteurs d'effets du circuit, allouée à la création du monde. */
extern FtAddress32 g_race_track_effect_emitters;
/** Classement d'arrivée : indices de voiture triés, du premier au dernier. */
extern int32_t g_race_result_order[FT_RACE_RESULT_ORDER_COUNT];
/** Mot après le classement, lu par aucun code. */
extern int32_t g_race_unused_after_result_order;
/** Choix de fin de course : 0 « recommencer », 1 « quitter » (flèches haut et bas). */
extern int32_t g_race_retry_or_quit_choice;
/** Voiture suivie par la caméra hors course (présentation) ; égale au nombre de voitures quand
 *  la caméra fait le tour du circuit. */
extern int32_t g_race_observed_car_index;

/* --- Tables et réglages définis avec le cycle de vie du jeu (game_lifecycle_graphics.c) ---------- */

/** Réglage de mise au point (0 dans l'original) : à 1, le second jeu d'effets de voiture est émis
 *  sur toutes les cases de piste. */
extern int32_t g_game_debug_forces_car_effects;
/** Réglage de mise au point (0 dans l'original) : affiche les images par seconde en course. */
extern int32_t g_game_debug_frame_rate_enabled;
/** Mis à 1 après le chargement de la surface du niveau et lu par aucun code. */
extern int32_t g_game_unread_level_surface_flag;
/** Place de départ de chaque participant, recopiée du réglage participant_order au départ. */
extern int32_t g_race_participant_start_order[8];
/** Rectangles du tableau de bord S_PAN, N_PAN et H_PAN (configurations de rendu 0, 1 et 2) :
 *  quadruplets lus par la préparation de l'interface de course. */
extern int32_t g_race_panel_layout_s[144];
extern int32_t g_race_panel_layout_n[144];
extern int32_t g_race_panel_layout_h[144];
/** Descripteur de la cible de rendu par défaut (quatre mots), publié à l'initialisation. */
extern int32_t g_race_default_render_target_descriptor[4];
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
/** Cadre de sprite lu par aucun code. */
extern int32_t g_sim_unused_particle_frame[4];
/** Cadre de sprite unique des particules projetées au hasard par les voitures. */
extern int32_t g_sim_single_particle_frame[4];
/** Descripteur des objets d'éclat de lentille (lens flare) créés avec les objets du monde. */
extern int32_t g_world_lens_flare_object_descriptor[12];
/** Largeur et hauteur de la vue de course multipliées par 500, lues par aucun code. */
extern int32_t g_race_unread_viewport_extents[2];
/** Ordre des circuits du championnat (4 niveaux × 7 circuits), lu à l'indice difficulté × 7 +
 *  circuit. */
extern int32_t g_race_track_order_by_difficulty[4][7];
/** Dix mots après l'ordre des circuits, lus par aucun code. */
extern int32_t g_race_unused_after_track_order[10];

#ifdef __cplusplus
}
#endif

#endif /* FT_GLOBAL_DATA_LINKS_H */
