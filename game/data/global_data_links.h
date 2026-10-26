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
#include "game/application/menu_object_records.h"
#include "game/renderer/cdp_types.h"
#include "game/renderer/menu_frontend_state.h"
#include "render/software/resource_memory.h"
#include "render/world/world_scene.h"
#include "render/software/lft_font.h"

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

/** Recopie size octets du bloc des tables de voiture de l'original (poids de surface, effets,
 *  valeurs de son, S_PAN), à offset octets de 0x004972B0 ; zéros hors du bloc. */
void ft_app_read_car_table_block(int32_t offset, void *out, size_t size);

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
/** Décalage en x de chaque roue (quatre par modèle de voiture) depuis le centre de la voiture. */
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
/** Hauteur de chute de la pluie ou de la neige, par caméra : descend à chaque image et repart
 *  d'en haut sous -800. */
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
/** Roue d'un modèle de voiture (4 par modèle) : nombre de sommets de son maillage, demi-largeur
 *  du pneu et écart latéral par rapport au centre de la voiture. */
typedef struct FtSimWheelRecord {
    int32_t vertex_count;
    int32_t half_width;
    int32_t lateral_offset;
} FtSimWheelRecord;

/** Table des roues des modèles de voiture (FtSimWheelRecord, 4 par modèle). */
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
/** Coordonnées x des triangles de piste trouvés sous une sonde de voiture. */
extern int32_t g_sim_track_collision_positions_x[10];

/* --- Session et présentation de course (race_session.c, race_presentation.c, HUD) -------------- */


/** Polices LFT de la course, une par définition d'écran (0 basse, 1 normale, 2 haute). */
typedef struct FtRaceFontHandles {
    int32_t yellow[3];   /**< Cases 17 à 19 de l'original : textes du tableau de bord. */
    int32_t position[3]; /**< Cases 23 à 25 : rang. */
    int32_t speed[3];    /**< Cases 26 à 28 : temps et vitesse. */
} FtRaceFontHandles;
/** Échelle et rotation des sprites dessinés par l'interface (paramètres du rendu logiciel). */

/* --- Tables des voitures et du score (définies avec update_script_player_object_transforms.c) -- */


/* --- Réseau (définis avec multiplayer_sync.c) --------------------------------------------------- */

/* Le paquet de synchronisation des voitures est déclaré dans application/multiplayer_sync.h. */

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

/** Requête de son remplie par ft_sound_start_positional_sound puis passée à
 *  ft_audio_start_sound_voice. Bizarrerie d'origine : la requête lit un mot à +0x1C, après la fin
 *  de ces 28 octets. */
extern uint8_t g_audio_sound_request[28];
/** Image 8 bits de la course (489 600 octets, jusqu'à 800 × 600), où tout est tracé avant la
 *  présentation. */
extern uint8_t *g_frame_buffer;
/** Temps écoulé depuis l'image précédente, en unités d'horloge du jeu. */
extern double g_frame_delta_time;
/** Hauteur de l'image de course, en pixels. */
extern uint32_t g_frame_height;
/** Largeur de l'image de course, en pixels. */
extern uint32_t g_frame_width;
/** Palette en cours d'affichage (768 octets), envoyée à l'écran par le réglage de l'affichage. */
extern uint8_t *g_game_active_palette_buffer_address;
/** Vue 3D principale : caméra et projection de la scène du monde (menus et course). */
extern FtWorldRendererState *g_game_main_render_state_address;
/** 1 quand l'écran des résultats du championnat propose de continuer (circuit suivant ou
 *  nouvelle tentative), 0 quand le championnat est fini ou perdu. */
extern int32_t g_game_mode7_confirm_enabled;
/** Suite de la course une fois finie : 1 la recommencer (nouvelle tentative du championnat ou
 *  demande de l'hôte réseau), sinon retour aux menus (0, ou 2 après une question validée). */
extern int32_t g_game_mode7_output_flag;
/** 1 : le prochain réglage de l'affichage saute la préparation (palette, effacement, échange). */
extern int32_t g_game_skip_display_mode_prepass_once;
/** Mis à 1 quand un message d'erreur graphique est écrit (mode graphique refusé) et lu par aucun
 *  code ; remis à 0 à l'initialisation du jeu. */
extern int32_t g_game_unread_graphics_error_flag;
/** Mode d'affichage choisi (0 320 × 200, 1 640 × 480, 2 800 × 600), indice de
 *  g_display_dimensions. */
extern uint32_t g_gfx_display_mode_index;
/** 1 quand le son des menus est actif (carte son présente et initialisée). */
extern int32_t g_gfx_is_sound_queue_enabled;
/** Image 8 bits des menus (64 321 octets), où le frontend trace ses pages. */
extern uint8_t *g_gfx_software_framebuffer;
/** Message d'erreur graphique (« Cannot set graphics mode. »), affiché en quittant le jeu. */
extern char g_graphics_error_buffer_anchor[256];
/** États des touches (un octet par code) que le lecteur de script lit pour les commandes des
 *  pages. */
extern uint8_t *g_input_state_byte_table_base;
/** SHD level buffer, aligned on 64 KB by ft_app_load_level_data_bundle. */
extern uint8_t *g_level_shd_aligned_allocation;
/** Réglage de la musique (g_settings_menu.cd_track) déjà appliqué au lecteur de CD ; -99 au
 *  départ pour forcer la première lecture. Origine : 0x004BE62C. */
extern int32_t g_menu_applied_cd_track_setting;
/** Dernier volume CD appliqué par le menu (-99 au départ : aucun) ; le volume réel vaut ce niveau fois 25,5. */
extern int32_t g_menu_applied_cd_volume;
/** Table de 256 octets indexée par code de touche DirectInput : non nul si la touche peut être affectée à une commande. */
extern uint8_t *g_menu_assignable_keys;
/** Image hors écran du menu (64321 octets) où se composent les pages avant l'affichage. */
extern uint8_t *g_menu_back_buffer;
/** Sens du dernier changement de voiture dans le carrousel : -1 vers la gauche, 1 vers la droite. */
extern int32_t g_menu_car_carousel_direction;
/** Contenu de baltazar/data/menucar.msh (voitures du menu), alloué au chargement des menus. */
extern uint8_t *g_menu_car_mesh_file;
/** Taille de baltazar/data/menucar.msh. */
extern int32_t g_menu_car_mesh_file_size;
/** Image de la voiture choisie, refaite depuis g_menu_car_pictures à chaque changement de voiture. */
extern FtSoftwareRendererResourceHandle *g_menu_car_picture_sprite;
/** Contenu de baltazar/data/bilar.pic : images des voitures, 11346 octets chacune. */
extern uint8_t *g_menu_car_pictures;
/** Contenu de baltazar/data/menucar.plc : placements des voitures du menu. */
extern uint8_t *g_menu_car_placement_file;
/** Taille de baltazar/data/menucar.plc. */
extern int32_t g_menu_car_placement_file_size;
/** Contenu de baltazar/data/car_sel.pic. */
extern uint8_t *g_menu_car_select_pictures;
/** Image 255 x 74 tirée de baltazar/data/car_sel.pic, affichée en (32, 122) sur la page des voitures. */
extern FtSoftwareRendererResourceHandle *g_menu_car_select_sprite;
/** Avance de l'animation de rotation de l'image de voiture (0 : immobile) ; l'échelle vaut 1 - 0,00625 fois ce temps. */
extern int32_t g_menu_car_spin_time;
/** Allocation de baltazar/data/menucar.tex agrandie de 64 Ko ; les textures sont placées à l'adresse alignée sur 64 Ko qu'elle contient. */
extern uint8_t *g_menu_car_texture_allocation;
/** Taille de baltazar/data/menucar.tex. */
extern int32_t g_menu_car_texture_size;
/** Temps cumulé (27 par image) avant de vérifier que la piste CD joue encore ; vérifiée au-delà de 2000. */
extern int32_t g_menu_cd_check_timer;
/** Table de couleurs des menus (menu.tab). Origine : 0x004BE86C. */
extern FtMenuColorTable g_menu_color_table;
/** Image 253 x 58 des crédits tirée des graphismes système, affichée en (160, 125) quand la phase de crédits vaut -2. */
extern FtSoftwareRendererResourceHandle *g_menu_credits_first_sprite;
/** Image 126 x 106 des crédits tirée des graphismes système, affichée en (160, 125) quand la phase de crédits vaut -3. */
extern FtSoftwareRendererResourceHandle *g_menu_credits_second_sprite;
/** Temps des crédits ; à partir de 1080, une phase de crédits dure 168. */
extern double g_menu_credits_time;
/** Groupes de libellés de pistes déjà construits pour la banque allemande (un bit par groupe). */
extern unsigned char g_menu_de_track_label_loaded_groups;
/** Hauteur de l'écran pour le lecteur de pages. */
extern uint32_t g_menu_display_height;
/** Largeur de l'écran pour le lecteur de pages. */
extern uint32_t g_menu_display_width;
/** Groupes de libellés de pistes déjà construits pour la banque anglaise (un bit par groupe). */
extern unsigned char g_menu_en_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque espagnole (un bit par groupe). */
extern unsigned char g_menu_es_track_label_loaded_groups;
/** Image flaggor.pic (drapeaux), 38 796 octets. Origine : 0x004BE8A8. */
extern uint8_t *g_menu_flags_picture;
/** Polices du système données au lecteur de pages. */
extern int32_t *g_menu_font_table;
/** Groupes de libellés de pistes déjà construits pour la banque française (un bit par groupe). */
extern unsigned char g_menu_fr_track_label_loaded_groups;
/** Images de la séquence des menus affichées depuis l'initialisation. Origine : 0x004BE72C. */
extern int32_t g_menu_frame_count;
/** Pas d'horloge traité dans la boucle de mise à jour du frontend (0 jusqu'au temps écoulé de l'image). */
extern int32_t g_menu_frame_tick;
/** Avance de l'horloge du frontend pour cette image (au moins 1), ajoutée à tous ses minuteurs. */
extern double g_menu_frame_time_step;
/** Résultat du frontend rendu chaque image : 1 rester dans les menus, 2 lancer la course, 3 quitter le jeu. */
extern int32_t g_menu_frontend_result;
/** Image ign_logo.pic, 9 861 octets. Origine : 0x004BEB48. */
extern uint8_t *g_menu_ign_logo_picture;
/** Temps restant pendant lequel les commandes des menus sont ignorées ; baisse de 27 par pas
 *  du lecteur de script. */
extern int32_t g_menu_input_lock_time;
/** Décodeur de l'animation CDP d'introduction du frontend (ign*.cdp), image après image. */
extern FtCdpDecoder g_menu_intro_decoder;
/** Image courante de l'animation d'introduction (0 à 6). */
extern int32_t g_menu_intro_frame_index;
/** Temps accumulé de l'animation d'introduction du frontend ; une image avance tous les 2,3931 unités. */
extern double g_menu_intro_frame_time;
/** Contenu des six animations CDP d'introduction, joués l'un après l'autre. */
extern uint8_t *g_menu_intro_videos[6];
/** Non nul : les positions des pages (sur 3200 x 2400) sont ramenées à la taille de l'écran. */
extern uint32_t g_menu_is_coordinate_scaling;
/** Non nul : une page garde son entrée choisie quand on y revient. */
extern uint32_t g_menu_is_entry_selection_kept;
/** Non nul quand la touche saisie est déjà prise par une autre commande : le menu affiche son avertissement. */
extern int32_t g_menu_is_key_conflict_shown;
/** Mis à 1 à la fin du chargement des menus. Bizarrerie d'origine : jamais lu. */
extern int32_t g_menu_is_loaded;
/** Mis à 1 quand la page ou l'entrée choisie du menu change, remis à 0 à chaque image sauf la première. */
extern int32_t g_menu_is_page_changed;
/** Non nul une fois fun_win.btz écrit en sortie de frontend ; le frontend s'arrête alors. */
extern int32_t g_menu_is_settings_saved;
/** Non nul : la vignette de piste est à refaire à la prochaine image des pages de piste. */
extern int32_t g_menu_is_track_picture_dirty;
/** Groupes de libellés de pistes déjà construits pour la banque italienne (un bit par groupe). */
extern unsigned char g_menu_it_track_label_loaded_groups;
/** Langue des textes de menu (0 anglais à 5 français), indice des banques de textes. */
extern int32_t g_menu_language_index;
/** Dernière voix sonore résolue par le menu (structure de voix du mixeur). */
extern FtAudioVoice *g_menu_last_voice;
/** Mis à 1 sur la page des voitures quand les deux joueurs sont prêts. Bizarrerie d'origine : jamais lu. */
extern int32_t g_menu_local_ready_state;
/** Mis à 1 en partie réseau quand le second joueur n'est pas prêt, -1 à l'initialisation. Bizarrerie d'origine : jamais lu. */
extern int32_t g_menu_network_ready_state;
/** Axes des manettes déjà traduits en touche fléchée. Origine : 0x004BE5E0. */
extern FtMenuPadAxisLatches g_menu_pad_axis_latches;
/** Boutons des manettes déjà traduits en touche. Origine : 0x004BE830. */
extern FtMenuPadButtonLatches g_menu_pad_button_latches;
/** Images passées sur la page courante du menu ; à la première, l'entrée et la sélection du menu sont remises à zéro. */
extern int32_t g_menu_page_entry_frame_count;
/** Description d'image du lecteur de pages (images des entrées de page). */
extern FtSpriteDescriptor g_menu_page_sprite_descriptor;
/** Palette des menus (768 octets lus dans le fichier de palette), installée à l'affichage des menus. */
extern uint8_t *g_menu_palette;
/** Palette des menus et ressources libérées à la fermeture. Origine : 0x004BE614. */
extern FtMenuPaletteResources g_menu_palette_resources;
/** Choix à rendre à la page du rôle réseau après un changement de mode graphique en partie réseau (1 ou 2 : entrée choisie plus un ; 0 : rien). */
extern int32_t g_menu_pending_network_role_selection;
/** Phase de l'oscillation de l'aperçu 3D du menu, ramenée dans une période de 2,1176. */
extern double g_menu_preview_phase;
/** Fondu de sortie du jeu depuis les menus : 0 au repos, part de 0,01 ; à 28,8 les réglages
 *  sont écrits et le frontend rend 3 (quitter). */
extern double g_menu_quit_fade_time;
/** Description d'image que les menus remplissent avant chaque création de ressource. */
extern FtSpriteDescriptor g_menu_resource_descriptor;
/** Mis à 1 quand une commande arrive sur la page de choix de ressource, 0 à l'initialisation. Bizarrerie d'origine : jamais lu. */
extern int32_t g_menu_resource_page_command_seen;
/** Temps de la vague d'entrée dans la scène du menu (0 : aucune) ; elle dure 28,8 unités. */
extern double g_menu_ripple_in_time;
/** Table des écrans de la langue courante (128 pages, l'indice est le numéro d'écran). */
extern FtMenuObjectRecord **g_menu_screens;
/** Table des écrans de chaque langue (0 anglais à 5 français). */
extern FtMenuObjectRecord **g_menu_screens_by_language[6];
/** Contenu de baltazar/data/test.pfm : script d'animation du frontend (blocs LI) donné au lecteur de script. */
extern uint8_t *g_menu_script_file;
/** src/game/application/menu_canada_resources.cpp */
extern int32_t g_menu_script_file_size;
/** Temps écoulé de l'image pour le lecteur de script des menus ; il joue un pas par unité entière. */
extern double g_menu_script_frame_delta;
/** Table des états d'entrée (un octet par commande) que le lecteur de script donne aux pages. */
extern uint8_t *g_menu_script_input_states;
/** Part du pas courant à jouer : 1 pour un pas entier, la fraction restante pour le dernier. */
extern double g_menu_script_step_fraction;
/** Pas courant du lecteur de script dans l'image (0 jusqu'au temps écoulé). */
extern int32_t g_menu_script_step_index;
/** Non nul : la mise à jour du frontend s'arrête aussitôt. Le jeu ne fait que le remettre à 0 à l'initialisation des menus. */
extern int32_t g_menu_skip_frontend_update;
/** 1 si le son a pu être initialisé au réglage de l'affichage des menus. */
extern int32_t g_menu_sound_available;
/** src/game/renderer/update_frontend_sequence_frame.cpp */
extern int32_t g_menu_sound_output_level;
/** Copie de g_gfx_is_sound_queue_enabled donnée au lecteur de script : non nul, les pages
 *  jouent leurs sons. */
extern int32_t g_menu_sound_queue_flag_address;
/** Fondu de départ de la course depuis les menus : 0 au repos, part de 0,01 ; à 28,8 les
 *  réglages sont écrits et le frontend rend 2 (lancer la course). */
extern double g_menu_start_race_fade_time;
/** Groupes de libellés de pistes déjà construits pour la banque suédoise (un bit par groupe). */
extern unsigned char g_menu_sv_track_label_loaded_groups;
/** Texte saisi dans le menu (nom du joueur…), terminé par 0 ; sa longueur est g_menu_text_input_length. */
extern char g_menu_text_input[260];
/** Image du titre tirée des graphismes système, affichée en (54, 2). */
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
/** Vignette de la piste choisie (tirée de g_menu_track_sprites), affichée en (251, 136). */
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
/** Contenu de baltazar/data/trk_spr.pic : vignettes des pistes du menu. */
extern uint8_t *g_menu_track_sprites;
/** Actions des entrées de menu : une entrée d'action n > 0 appelle la fonction n - 1 à la
 *  validation. */
extern FtMenuTransitionCallback *g_menu_transition_callbacks;
/** Nombre de pages de la table des transitions (25). */
extern uint32_t g_menu_transition_count;
/** Dernière transition de page jouée par le lecteur de script. Bizarrerie d'origine : jamais
 *  lue. */
extern int32_t g_menu_transition_index;
/** Table des transitions entre pages (FtRendererTransitionRecord par page). */
extern FtMenuTransition *g_menu_transitions;
/** Échelle de l'affichage des pages (1 dans le jeu). */
extern uint32_t g_menu_view_scale;
/** Premier son de la voix du menu ; sa voix est coupée quand le minuteur de voix s'achève. */
extern int32_t g_menu_voice_first_handle;
/** Second son de la voix du menu, coupé avec le premier. */
extern int32_t g_menu_voice_second_handle;
/** Temps écoulé de la voix du menu ; ramené à 1278 tant qu'il est positif et plus petit. */
extern double g_menu_voice_timer;
/** Palette blanche (768 octets à 255) vers laquelle et depuis laquelle le frontend fait ses fondus. */
extern uint8_t *g_menu_white_palette;
/** Transformations des objets voiture (32 octets par voiture : position, angles), allouées à la
 *  création du monde. */
extern FtAnimatedObjectTransform *g_race_car_object_transforms;
/** Réglage is_mip_mapping_enabled de la course : 1 construit des textures réduites selon la
 *  distance (avec la table de conversion de palette), 0 garde une seule taille. */
extern int32_t g_race_is_mip_mapping_enabled;
/** Nombre de lignes du tableau des résultats : participants arrivés ou éliminés. */
extern int32_t g_race_result_row_count;
/** Horloge du compte à rebours de départ, en unités d'horloge (1/36 ms × 1 000) : de 0 à 200, puis
 *  -1 une fois la course lancée. */
extern double g_race_start_countdown_time;
/** Table des blocs alloués par ft_render_allocate_pointer_table_memory (un pointeur par
 *  emplacement). */
extern FtPointerTableState g_render_allocation_table;
/** Les trente emplacements des polices LFT (1 600 octets chacun en 32 bits). */
extern FtLftFontSlot g_render_lft_font_slots[FT_LFT_FONT_SLOT_COUNT];
/** Chaîne d'indices des ressources du moteur de rendu. */
extern FtPointerTableState g_render_resource_index_chain;
/** Table de recherche des ressources du moteur de rendu. */
extern FtPointerTableState g_render_resource_lookup_table;
/** Table des descripteurs de ressource du moteur de rendu, indexée par poignée (copie par
 *  indice). */
extern FtPointerTableState g_render_resource_next_slot;
/** Table des enregistrements de ressource du moteur de rendu. */
extern FtPointerTableState g_render_resource_record_table;
/** État des arêtes du rendu logiciel par échantillons (lu par l'assembleur de
 *  software_sample_rasterization.c). */
extern uint8_t g_render_sample_edge_state[36];
/** État du rastériseur de triangles logiciel (sommets, coordonnées de texture), lu par
 *  software_triangle_rasterizer.c. */
extern uint8_t g_render_triangle_rasterizer_state[128];
/** Table des variantes d'enregistrement de ressource du moteur de rendu (8 réservées). */
extern FtPointerTableState g_render_variant_table;
/** Jeux de commandes des voitures mémorisés par la simulation. */
extern uint8_t g_sim_saved_car_command_sets[176];
/** Phase de la météo (objets de pluie et d'éclair). */
extern int32_t g_sim_weather_phase;

#endif /* FT_GLOBAL_DATA_LINKS_H */
