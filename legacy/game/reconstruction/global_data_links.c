/*
 * Named linkage carriers for proven original globals that otherwise remain
 * anonymous compiler literals.  This source is linked after reconstructed
 * function sources so exposing the names does not perturb their literal pools.
 */

#include "base_types.h"
#include "renderer/sprite_descriptor.h"
#include "renderer/cdp_types.h"
#include "reconstruction/global_data_links.h"
#include "renderer/resource_memory.h"
#include "application/menu_object_records.h"
#include "renderer/menu_frontend_state.h"

/*
 * Partially understood zero-filled state blocks.  Their byte extents are
 * proven by the original accesses and the adjacent known symbols; field
 * layouts remain intentionally opaque.
 */

/* Version text after the sound state (0x004BA79C); referenced by no code,
 * owner object unknown. */
/* Defined by sound_runtime.c (0x004BA7A0). */
extern char g_FtString004BA7A0[];

/* Origine : 0x005C4338 g_FtSoftwareRasterizerStatePartial5C4338. */
/** État du rastériseur de triangles logiciel (sommets, coordonnées de texture), lu par
 *  software_triangle_rasterizer.c. */
uint8_t g_render_triangle_rasterizer_state[128];

#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_diag_debug_log_switches;

/* Defined by world_scene.c (0x0049C9AC). */
extern int32_t g_FtRendererModeFlag49C9AC;

/* Palette search tables 0x004BCD60-0x004BE55F (zero, filled at run time by
 * the palette routines). Not the palette file's data: its .data is the one
 * pointer at 0x0047C67C, directly followed by the menu texts. File of origin
 * not proven. */
/* Origine : 0x004BCD60 g_PaletteIndicesLumaBelow96. */
/** Indices de palette par bande de luminance (moins de 96, 33 à 159, 97 à 223, plus de 160),
 *  chaque liste terminée par -1. Bizarrerie d'origine : quatre tableaux contigus que la
 *  recherche de couleur parcourt d'un seul pointeur (bande × 256) ; réunis ici en un seul. */
long g_palette_indices_by_luma_band[4][256];
/* Origine : 0x004BDD60 g_PaletteGreenShareByIndex. */
/** Part du vert de chaque entrée de palette (0 à 255). */
long g_palette_green_share_by_index[256];
/* Origine : 0x004BE160 g_PaletteRedShareByIndex. */
/** Part du rouge de chaque entrée de palette (0 à 255 ; 85 pour un gris). */
long g_palette_red_share_by_index[256];


/* BEGIN PORTED SCALAR CONSTANTS */

/* END PORTED SCALAR CONSTANTS */

/* Origine : 0x00552E48 g_FtRaceControlTimeValueByOffset552E48. */
/** Horloge du compte à rebours de départ, en unités d'horloge (1/36 ms × 1 000) : de 0 à 200, puis
 *  -1 une fois la course lancée. */
double g_race_start_countdown_time;

/* BEGIN AUTO-PORTED STRING DATA */




/* Mesh passed by ft_sim_update_lightning_object (0x00430300) to 0x004471A0.
 * Header: 17 vertices, 22 faces; then 17 x/y/z triples and 22 five-word
 * faces (0x00493D9C-0x00493F5B). 163 words = 652 bytes; the words after
 * 0x00493F5C have no proven link to this mesh. */


/* END AUTO-PORTED STRING DATA */

/* BEGIN FPO-DEPENDENCY DATA */

/** Largeur de l'écran pour le lecteur de pages. */
/* Origine : 0x004C50D0 g_FtObservedDataBlock_00404A40_004C50D0+0x0. */
unsigned long g_menu_display_width;
/** Hauteur de l'écran pour le lecteur de pages. */
/* Origine : 0x004C50D4 g_FtObservedDataBlock_00404A40_004C50D0+0x4. */
unsigned long g_menu_display_height;

/** Polices du système données au lecteur de pages. */
/* Origine : 0x004C50F8 g_FtObservedDataBlock_00404A40_004C50F8+0x0. */
FtAddress32 g_menu_font_table;
/** Échelle de l'affichage des pages (1 dans le jeu). */
/* Origine : 0x004C50FC g_FtObservedDataBlock_00404A40_004C50F8+0x4. */
unsigned long g_menu_view_scale;
/** Non nul : les positions des pages (sur 3200 x 2400) sont ramenées à la taille de l'écran. */
/* Origine : 0x004C5100 g_FtObservedDataBlock_00404A40_004C50F8+0x8. */
unsigned long g_menu_is_coordinate_scaling;
/** Non nul : une page garde son entrée choisie quand on y revient. */
/* Origine : 0x004C5104 g_FtObservedDataBlock_00404A40_004C50F8+0xc. */
unsigned long g_menu_is_entry_selection_kept;

/* Data owned by exact-only translation units in the global build. */


/* Origine : 0x004CDD17 g_FtPaletteConversionTableWriteBias. */
uint8_t g_palette_conversion_table_write_bias;


/* END FPO-DEPENDENCY DATA */

/* BEGIN BATCH-PORTED GLOBAL STATE */

extern void __cdecl ft_app_update_and_render_main_menu(void);
extern int __cdecl ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command);
extern uint8_t g_menu_key_commands[256];
extern char g_FtNetworkGameText[13];
extern char g_FtTrackText[6];

extern FtMenuObjectRecord g_menu_de_pages[24];
extern FtMenuObjectRecord g_menu_it_pages[24];
extern FtMenuObjectRecord g_menu_es_pages[24];
extern FtMenuObjectRecord g_menu_sv_pages[24];
extern FtMenuObjectRecord g_menu_fr_pages[24];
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
extern FtMenuItem g_menu_fr_quit_confirmation_items[2];
extern FtMenuItem g_menu_fr_restore_settings_confirmation_items[2];
extern FtMenuItem g_menu_fr_reset_ghost_confirmation_items[2];
extern FtMenuItem g_menu_fr_player1_joystick_calibration_items[1];
extern FtMenuItem g_menu_fr_player2_joystick_calibration_items[1];

/* Menu texts referenced by the text elements (contents of the original). */
/* Menu texts 0x00491020-0x00491F93 are defined by main_menu_runtime.c. */


/* Bank 5 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */


/* 25 default transition records of 32 signed words. */

/* 0x00498710 and 0x0049871C: owned by the render context block in
 * src/renderer/software_render_frame_advance.c. */

/* Defined by world_scene.c (0x0049C9A4). */

/* Defined by world_scene.c (0x0049C9B4). */
extern int32_t g_FtWorldState49C9B4;

/* After the keyboard table (0x004BA658, 84 bytes): four zero bytes, then
 * the font module version text; referenced by no code, owner object unknown. */

/* In the .data of the span assembly module (0x004BAD58). */
extern uint8_t g_FtRasterizerLookupCarryByOffset4BAD58;

/* In the .data of the span assembly module (0x004BAD5C). */
extern uint32_t g_FtRasterizerLookupStepByOffset4BAD5C;

/* In the .data of the span assembly module (0x004BAD60). */
extern FtAddress32 g_FtRasterizerLookupSourceByOffset4BAD60;

/* In the .data of the span assembly module (0x004BAEF4). */
extern uint8_t g_FtRasterizerSampleCarryByOffset4BAEF4;

/* In the .data of the span assembly module (0x004BAEF8). */
extern uint32_t g_FtRasterizerSampleStepByOffset4BAEF8;

/* In the .data of the span assembly module (0x004BAEFC). */
extern FtAddress32 g_FtRasterizerSampleSourceByOffset4BAEFC;

/* Origine : 0x004BE730 g_FtDisplayModeIndexByOffset4BE730. */
uint32_t g_gfx_display_mode_index;

/* Origine : 0x004BE840 g_FtSoftwareFramebufferByOffset4BE840. */
FtAddress32 g_gfx_software_framebuffer;

/* Origine : 0x004BE8C0 g_FtInputRateAField4BE8C0. */
double g_menu_quit_fade_time;


/* Storage for 0x004BE8C8 is owned by main_menu_runtime.c. */


/* Origine : 0x0051FE30 g_FtRendererStateByOffset51FE30. */
/** Table des variantes d'enregistrement de ressource du moteur de rendu (8 réservées). */
FtPointerTableState g_render_variant_table;

/* Origine : 0x0051FE98 g_FtRendererStateByOffset51FE98. */
/** Chaîne d'indices des ressources du moteur de rendu. */
FtPointerTableState g_render_resource_index_chain;

/* Origine : 0x0054F970 g_FtInitializationStatusByOffset54F970. */
/** Mis à 1 quand un message d'erreur graphique est écrit (mode graphique refusé) et lu par aucun
 *  code ; remis à 0 à l'initialisation du jeu. */
int32_t g_game_unread_graphics_error_flag;

/* Origine : 0x00552F20 g_FtCarObjectTransformRecordBaseByOffset552F20. */
/** Transformations des objets voiture (32 octets par voiture : position, angles), allouées à la
 *  création du monde. */
FtAddress32 g_race_car_object_transforms;

/* Origine : 0x00553000 g_FtFrameWidth. */
uint32_t g_frame_width;

/* Origine : 0x00553280 g_FtRaceParticipantProcessingCountByOffset553280. */
/** Nombre de lignes du tableau des résultats : participants arrivés ou éliminés. */
int32_t g_race_result_row_count;

/* Origine : 0x00563C10 g_FtFrameHeight. */
uint32_t g_frame_height;

/* Origine : 0x00563DB0 g_FtFrameBuffer. */
FtAddress32 g_frame_buffer;

/* Origine : 0x0058C3C0 g_FtGraphicsErrorBufferAnchor. */
char g_graphics_error_buffer_anchor[256];

/* Origine : 0x005C80B0 g_FtLftFontSlotLoadedByOffset5C80B0. */
/* Thirty 1600-byte font slots form one contiguous arena. */
/** Arène des polices LFT : trente emplacements de 1 600 octets, lus par lft_font.c au travers de
 *  ses vues. */
int32_t g_render_lft_font_slots[13093];

/* END BATCH-PORTED GLOBAL STATE */

/* BEGIN PORTED STRING DATA FROM UNREGISTERED FALLBACK SOURCES */
/* END PORTED STRING DATA FROM UNREGISTERED FALLBACK SOURCES */

/* BEGIN PORTED CRT CONSTANT DATA */

/* END PORTED CRT CONSTANT DATA */

/* BEGIN PORTED RDATA CONSTANT BLOCKS */

/* 0x00479E10 (500.0) and 0x00479E18 (850.0) are compiler constants of
 * car_simulation_runtime (ft_sim_find_track_surface_near_car). The three doubles that
 * follow (0.0, 0.0, 1.0) are referenced by no code; owner unknown. */
/* 0x0047AEB0..0x0047AEBF are the two opcode 8 scale constants emitted by
 * world_renderer_commands.c; only the float 1.0 that follows stays here. */

/* 0x0047AEF0..0x0047AFC7 is the literal pool of renderer/resource_memory.c.
 * The words that follow belong to later objects not yet rebuilt in C. */
/* END PORTED RDATA CONSTANT BLOCKS */

/* BEGIN AUTO-PORTED TABLE DATA */

typedef void (*FtRendererOpcodeHandler)(void);

/* 26 small values after the opcode handler table; referenced by no
 * code, owner object unknown. */
/* Defined by world_scene.c (0x0049C938). */
extern long g_FtObservedAbsoluteData_0049C938[26];

/* In the .data of the span assembly module (0x004BAD64). */
extern uint8_t g_FtRasterizerLookupTableByOffset4BAD64[4];

/* Storage for 0x004BE768 is owned by main_menu_runtime.c. */


/* Origine : 0x0051FC88 g_FtPointerTableFreeCursorByOffset51FC88. */
/** Table des blocs alloués par ft_render_allocate_pointer_table_memory (un pointeur par
 *  emplacement). */
FtPointerTableState g_render_allocation_table;

/* Origine : 0x00520360 g_FtResourceLookupStateByOffset520360. */
/** Table de recherche des ressources du moteur de rendu. */
FtPointerTableState g_render_resource_lookup_table;


/* Origine : 0x00520380 g_FtRendererResourceNextSlot. */
FtPointerTableState g_render_resource_next_slot;

/* Origine : 0x005203B8 g_FtResourceRecordStateByOffset5203B8. */
/** Table des enregistrements de ressource du moteur de rendu. */
FtPointerTableState g_render_resource_record_table;


/* Origine : 0x00563DD0 g_FtCarMeshAssetTableAnchor. */
uint8_t g_car_mesh_asset_table_anchor[44];


/* END AUTO-PORTED TABLE DATA */

/* BEGIN RESOLVED ABSOLUTE STRINGS */


/* END RESOLVED ABSOLUTE STRINGS */

/* BEGIN RESOLVED ABSOLUTE DATA RANGES */

/* Origine : 0x0051FEF0 g_FtObservedAbsoluteData_0051FEF0. */
/** Zone de travail des maillages du moteur de rendu (coins, matrice, matériau). */
uint8_t g_render_mesh_scratch[104];

/* Origine : 0x004C5488 g_FtObservedAbsoluteData_004C5488. */
int16_t g_track_geometry_table_by_track[8];
/* Origine : 0x004C5498 g_FtObservedAbsoluteData_004C5488. */
int32_t g_sim_track_collision_results[16];
/* Origine : 0x004C54D8 g_FtObservedAbsoluteData_004C5488. */
int32_t g_sim_track_collision_positions_x[10];


/* Origine : 0x00525E18 g_FtObservedAbsoluteData_00525E18. */
int32_t g_race_unused_before_presentation_pulse[5];
/* Origine : 0x00525E2C g_FtObservedAbsoluteData_00525E18. */
float g_race_presentation_pulse;
/* Origine : 0x00525E30 g_FtObservedAbsoluteData_00525E18. */
double g_sim_snow_sway_phase_by_camera[2];

/* Joystick input: two 68-byte joystick records, then the 32 button bit
 * masks (1, 2, 4, ... 0x80000000) the polling loop tests one by one. */
/* Defined by joystick_devices.c (0x004BA9E8). */
extern uint8_t g_FtObservedAbsoluteData_004BA9E8[264];


/* Origine : 0x00525E68 g_FtObservedAbsoluteData_00525E68. */
int32_t g_race_has_perspective_polygons;
/* Origine : 0x00525E6C g_FtObservedAbsoluteData_00525E68. */
FtAddress32 g_race_track_effect_emitters;
/* Origine : 0x00525E70 g_FtObservedAbsoluteData_00525E68. */
int32_t g_race_result_order[8];
/* Origine : 0x00525E90 g_FtObservedAbsoluteData_00525E68. */
int32_t g_race_unused_after_result_order;

/* Origine : 0x0051AA80 g_FtObservedAbsoluteData_0051AA80. */
/** État des arêtes du rendu logiciel par échantillons (lu par l'assembleur de
 *  software_sample_rasterization.c). */
uint8_t g_render_sample_edge_state[36];

/* Origine : 0x005530F0 g_FtObservedAbsoluteData_005530F0. */
FtAddress32 g_race_level_texture_addresses[50];

/* Origine : 0x005532D0 g_FtObservedAbsoluteData_005532D0. */
/** Requête de son remplie par ft_sound_start_positional_sound puis passée à
 *  ft_audio_start_sound_voice. Bizarrerie d'origine : la requête lit un mot à +0x1C, après la fin
 *  de ces 28 octets. */
uint8_t g_audio_sound_request[28];

/* Origine : 0x00563BD0 g_FtObservedAbsoluteData_00563BD0. */
double g_race_animated_object_step_accumulator;
/* Origine : 0x00563BD8 g_FtObservedAbsoluteData_00563BD0. */
FtAddress32 g_race_panel_secondary_picture;
/* Origine : 0x00563BDC g_FtObservedAbsoluteData_00563BD0. */
FtAddress32 g_race_panel_picture;
/* Origine : 0x00563BE0 g_FtObservedAbsoluteData_00563BD0. */
int32_t g_race_has_smoke;

/** Image 126 x 106 des crédits tirée des graphismes système, affichée en (160, 125) quand la phase de crédits vaut -3. */
/* Origine : 0x004BE844 g_FtObservedAbsoluteData_004BE844+0x0. */
FtAddress32 g_menu_credits_second_sprite;
/** Image de la voiture choisie, refaite depuis g_menu_car_pictures à chaque changement de voiture. */
/* Origine : 0x004BE848 g_FtObservedAbsoluteData_004BE844+0x4. */
long g_menu_car_picture_sprite;
/** Contenu de baltazar/data/bilar.pic : images des voitures, 11346 octets chacune. */
/* Origine : 0x004BE84C g_FtObservedAbsoluteData_004BE844+0x8. */
FtAddress32 g_menu_car_pictures;
/** Temps écoulé de la voix du menu ; ramené à 1278 tant qu'il est positif et plus petit. */
/* Origine : 0x004BE850 g_FtObservedAbsoluteData_004BE844+0xc. */
double g_menu_voice_timer;

/** Avance de l'horloge du frontend pour cette image (au moins 1), ajoutée à tous ses minuteurs. */
/* Origine : 0x004BE578 g_FtObservedAbsoluteData_004BE578+0x0. */
double g_menu_frame_time_step;
/** Palette blanche (768 octets à 255) vers laquelle et depuis laquelle le frontend fait ses fondus. */
/* Origine : 0x004BE580 g_FtObservedAbsoluteData_004BE578+0x8. */
FtAddress32 g_menu_white_palette;
/** Dernière voix sonore résolue par le menu (structure de voix du mixeur). */
/* Origine : 0x004BE584 g_FtObservedAbsoluteData_004BE578+0xc. */
FtAddress32 g_menu_last_voice;
/** Mis à 1 en partie réseau quand le second joueur n'est pas prêt, -1 à l'initialisation. Bizarrerie d'origine : jamais lu. */
/* Origine : 0x004BE588 g_FtObservedAbsoluteData_004BE578+0x10. */
long g_menu_network_ready_state;




/** Premier son de la voix du menu ; sa voix est coupée quand le minuteur de voix s'achève. */
/* Origine : 0x004BE8B0 g_FtObservedAbsoluteData_004BE8B0+0x0. */
long g_menu_voice_first_handle;
/** Second son de la voix du menu, coupé avec le premier. */
/* Origine : 0x004BE8B4 g_FtObservedAbsoluteData_004BE8B0+0x4. */
long g_menu_voice_second_handle;
/** Image hors écran du menu (64321 octets) où se composent les pages avant l'affichage. */
/* Origine : 0x004BE8B8 g_FtObservedAbsoluteData_004BE8B0+0x8. */
FtAddress32 g_menu_back_buffer;
/** Dernier volume CD appliqué par le menu (-99 au départ : aucun) ; le volume réel vaut ce niveau fois 25,5. */
/* Origine : 0x004BE8BC g_FtObservedAbsoluteData_004BE8B0+0xc. */
long g_menu_applied_cd_volume;

/* Origine : 0x00553300 g_FtObservedAbsoluteData_00553300. */
int32_t g_race_wheel_offsets_z[44];

/* Origine : 0x005533B0 g_FtObservedAbsoluteData_005533B0. */
int32_t g_race_wheel_offsets_x[44];

/* Origine : 0x00563D44 g_FtObservedAbsoluteData_00563D44. */
int32_t g_race_network_sync_car_index;
/* Origine : 0x00563D48 g_FtObservedAbsoluteData_00563D44. */
double g_race_animated_object_clock;
/* Origine : 0x00563D50 g_FtObservedAbsoluteData_00563D44. */
FtAddress32 g_race_signs_picture;

/** Temps accumulé de l'animation d'introduction du frontend ; une image avance tous les 2,3931 unités. */
/* Origine : 0x004BE560 g_FtObservedAbsoluteData_004BE560+0x0. */
double g_menu_intro_frame_time;
/** Images passées sur la page courante du menu ; à la première, l'entrée et la sélection du menu sont remises à zéro. */
/* Origine : 0x004BE568 g_FtObservedAbsoluteData_004BE560+0x8. */
long g_menu_page_entry_frame_count;
/** Image courante de l'animation d'introduction (0 à 6). */
/* Origine : 0x004BE56C g_FtObservedAbsoluteData_004BE560+0xc. */
long g_menu_intro_frame_index;


/* Origine : 0x005531D0 g_FtObservedAbsoluteData_005531D0. */
/** Jeux de commandes des voitures mémorisés par la simulation. */
uint8_t g_sim_saved_car_command_sets[176];

/* Origine : 0x00553780 g_FtObservedAbsoluteData_00553780. */
FtAddress32 g_race_hud_configuration;
/* Origine : 0x00553784 g_FtObservedAbsoluteData_00553780. */
FtAddress32 g_race_track_section_table;
/* Origine : 0x00553788 g_FtObservedAbsoluteData_00553780. */
FtAddress32 g_race_car_name_objects;

/* Mode 7 output flag (0, 1 or 2), set by the race frame and the car input. */
/* Origine : 0x00527F70 g_FtMode7OutputFlag. */
long g_game_mode7_output_flag;

/* SHD level buffer, aligned on 64 KB by ft_app_load_level_data_bundle. */
/* Origine : 0x00527F74 g_FtLevelShdAlignedAllocation. */
FtAddress32 g_level_shd_aligned_allocation;

/* Palette mode read from the track configuration. */
/* Origine : 0x00527F78 g_FtPaletteMode. */
long g_race_is_mip_mapping_enabled;

/* Origine : 0x00563C64 g_FtObservedAbsoluteData_00563C64. */
int32_t g_race_unread_reset_value;
/* Origine : 0x00563C68 g_FtObservedAbsoluteData_00563C64. */
FtAddress32 g_race_world_object_kind_table;
/* Origine : 0x00563C6C g_FtObservedAbsoluteData_00563C64. */
int32_t g_race_view_size_index;

/* Origine : 0x00563C30 g_FtObservedAbsoluteData_00563C30. */
FtAddress32 g_sim_weather_secondary_bounds;
/* Origine : 0x00563C34 g_FtObservedAbsoluteData_00563C30. */
FtAddress32 g_race_level_info;
/* Origine : 0x00563C38 g_FtObservedAbsoluteData_00563C30. */
int32_t g_race_hud_sequence_state;


/* Storage for 0x004BF580 is owned by main_menu_runtime.c. */


/** Phase de l'oscillation de l'aperçu 3D du menu, ramenée dans une période de 2,1176. */
/* Origine : 0x004BF570 g_FtObservedAbsoluteData_004BF570+0x0. */
double g_menu_preview_phase;
/** Taille de baltazar/data/menucar.msh. */
/* Origine : 0x004BF578 g_FtObservedAbsoluteData_004BF570+0x8. */
long g_menu_car_mesh_file_size;

/* Origine : 0x005D4D44 g_FtObservedAbsoluteData_005D4D44. */
int32_t g_game_unused_bss_tail[3];


/* Origine : 0x0058A450 g_FtObservedAbsoluteData_0058A450. */
char g_race_ghost_driver_name[16];


/* Origine : 0x0054F988 g_FtObservedAbsoluteData_0054F988. */
int32_t g_race_retry_or_quit_choice;
/* Origine : 0x0054F98C g_FtObservedAbsoluteData_0054F988. */
int32_t g_race_player_view_count;

/* Origine : 0x00527F40 g_FtObservedAbsoluteData_00527F40. */
int32_t g_race_finish_banner_timers[11];

/* Origine : 0x0054F974 g_FtObservedAbsoluteData_0054F974. */
int32_t g_race_level_texture_size;
/* Origine : 0x0054F978 g_FtObservedAbsoluteData_0054F974. */
int32_t g_race_is_score_table_visible;

/* Origine : 0x00563C14 g_FtObservedAbsoluteData_00563C14. */
int32_t g_race_editor_mode;
/* Origine : 0x00563C18 g_FtObservedAbsoluteData_00563C14. */
int32_t g_race_last_key_code;

/* Origine : 0x00563C58 g_FtObservedAbsoluteData_00563C58. */
FtAddress32 g_race_render_target_descriptor;
/* Origine : 0x00563C5C g_FtObservedAbsoluteData_00563C58. */
int32_t g_race_editor_car_index;

/* Origine : 0x00563E08 g_FtObservedAbsoluteData_00563E08. */
int32_t g_race_result_reveal_width;
/* Origine : 0x00563E0C g_FtObservedAbsoluteData_00563E08. */
int32_t g_race_unused_after_reveal_width;

/* Origine : 0x0058A434 g_FtObservedAbsoluteData_0058A434. */
int32_t g_race_observed_car_index;
/* Origine : 0x0058A438 g_FtObservedAbsoluteData_0058A434. */
int32_t g_race_sound_effects_volume;

/* Origine : 0x004BE614 g_FtObservedAbsoluteData_004BE614. */
FtMenuPaletteResources g_menu_palette_resources;

/* Origine : 0x0054F958 g_FtObservedAbsoluteData_0054F958. */
int32_t g_race_sound_mixer_scale_row_count;

/** Description d'image que les menus remplissent avant chaque création de ressource. */
/* Origine : 0x004BE738 g_FtMenuResourceDescriptor. */
FtSpriteDescriptor g_menu_resource_descriptor;

/* Size of baltazar\data\menucar.plc (menu_canada_resources.c). It was only
 * reachable through the former 0x004BE748[20] block, which overlapped it. */
/* Origine : 0x004BE758 g_FtMenuCarPlacementFileSize. */
long g_menu_car_placement_file_size;


/* Origine : 0x0054F9A0 g_FtObservedAbsoluteData_0054F9A0. */
double g_race_simulation_step_accumulator;

/* Origine : 0x005531C0 g_FtObservedAbsoluteData_005531C0. */
int32_t g_race_hud_slot_triggered[4];

/* Origine : 0x00563D28 g_FtObservedAbsoluteData_00563D28. */
int32_t g_sim_precipitation_offset_x_by_camera[2];

/* Origine : 0x00563D38 g_FtObservedAbsoluteData_00563D38. */
int32_t g_sim_precipitation_offset_y_by_camera[2];


/* Origine : 0x00563D00 g_FtObservedAbsoluteData_00563D00. */
int32_t g_race_track_scores[8];



/* END RESOLVED ABSOLUTE DATA RANGES */

/* BEGIN RESOLVED ABSOLUTE SCALARS */



/* Origine : 0x00563DAC g_FtObservedAbsoluteData_00563DAC. */
FtAddress32 g_sim_car_mesh_point_table;

/* Origine : 0x005C53A8 g_FtObservedAbsoluteData_005C53A8. */
int32_t g_render_world_object_filter;

/* Origine : 0x00553084 g_FtObservedAbsoluteData_00553084. */
int32_t g_race_has_obstacles;

/* Origine : 0x00525E44 g_FtObservedAbsoluteData_00525E44. */
int32_t g_race_ghost_time_cs;

/* Origine : 0x0054F9D0 g_FtObservedAbsoluteData_0054F9D0. */
int32_t g_race_result_reveal_row;

/* Origine : 0x00563D8C g_FtObservedAbsoluteData_00563D8C. */
int32_t g_race_end_request;


/** Image 255 x 74 tirée de baltazar/data/car_sel.pic, affichée en (32, 122) sur la page des voitures. */
/* Origine : 0x004BE800 g_FtObservedAbsoluteData_004BE800+0x0. */
FtAddress32 g_menu_car_select_sprite;

/** Mis à 1 quand la page ou l'entrée choisie du menu change, remis à 0 à chaque image sauf la première. */
/* Origine : 0x004C5336 g_FtObservedAbsoluteData_004C5336+0x0. */
long g_menu_is_page_changed;

/* Origine : 0x00552F18 g_FtObservedAbsoluteData_00552F18. */
int32_t g_race_session_stage;

/* Zero-filled race words of 0x00552F58-0x00552FBF; file of origin not
 * proven. */
/* Car arrow mesh: vertex count, flags and one 48-byte vertex. */

/* Mode 7 confirmation enabled (0 or 1), set by the race menus. */
/* Origine : 0x00563D68 g_FtMode7ConfirmEnabled. */
long g_game_mode7_confirm_enabled;

/* Origine : 0x00563D94 g_FtObservedAbsoluteData_00563D94. */
FtAddress32 g_race_panel_layout;

/* Origine : 0x00563DBC g_FtObservedAbsoluteData_00563DBC. */
int32_t g_race_is_sound_effects_enabled;

/* Origine : 0x005A20E0 g_FtObservedAbsoluteData_005A20E0. */
int32_t g_race_next_track_index;

/** Mis à 1 quand une commande arrive sur la page de choix de ressource, 0 à l'initialisation. Bizarrerie d'origine : jamais lu. */
/* Origine : 0x004BE6D8 g_FtObservedAbsoluteData_004BE6D8+0x0. */
long g_menu_resource_page_command_seen;


/* Origine : 0x00527F20 g_FtObservedAbsoluteData_00527F20. */
int32_t g_race_sound_mixer_second_word;

/* Origine : 0x0054F904 g_FtObservedAbsoluteData_0054F904. */
FtAddress32 g_sim_collision_object_table;

/* Origine : 0x00552E58 g_FtObservedAbsoluteData_00552E58. */
int32_t g_race_has_skid_marks;

/* Origine : 0x00553030 g_FtObservedAbsoluteData_00553030. */
FtAddress32 g_sim_weather_spatial_owners;

/* Origine : 0x00563BF8 g_FtObservedAbsoluteData_00563BF8. */
int32_t g_race_panel_picture_pitch;

/* Origine : 0x00563CF4 g_FtObservedAbsoluteData_00563CF4. */
/** Phase de la météo (objets de pluie et d'éclair). */
long g_sim_weather_phase;

/* Origine : 0x0058C8A8 g_FtObservedAbsoluteData_0058C8A8. */
int32_t g_race_ghost_car_sound_handle;


/* Version texts after the DirectPlay enumeration flag (0x004BAB00);
 * referenced by no code, owner object unknown. The first array keeps the
 * four zero bytes at 0x004BAB0C. */
/* Defined by directplay.c (0x004BAB04). */
extern char g_FtString004BAB04[12];

/* Defined by directplay.c (0x004BAB10). */
extern char g_FtString004BAB10[8];






/* END RESOLVED ABSOLUTE SCALARS */

/* BEGIN RESOLVED ABSOLUTE POINTER DATA */

extern void _fptrap(void);

/* END RESOLVED ABSOLUTE POINTER DATA */

/* BEGIN RESOLVED ABSOLUTE REVIEWED RANGES */
/* END RESOLVED ABSOLUTE REVIEWED RANGES */

/* Zero-filled data used by the menu files compiled as C++ (which would
 * place it in their own .bss); file of origin not proven. */
/* src/game/application/menu_canada_resources.cpp */
/* Origine : 0x004BE734 g_FtObservedAbsoluteData_004BE734. */
long g_menu_script_file_size;
/* Origine : 0x004BE814 g_FtObservedAbsoluteData_004BE814. */
long g_menu_car_texture_size;
/* src/game/renderer/update_frontend_sequence_frame.cpp */
/* Origine : 0x004BE590 g_FtMenuSoundOutputLevel. */
long g_menu_sound_output_level;
/** Mis à 1 sur la page des voitures quand les deux joueurs sont prêts. Bizarrerie d'origine : jamais lu. */
/* Origine : 0x004BE594 g_FtObservedAbsoluteData_004BE594+0x0. */
long g_menu_local_ready_state;
/** Temps des crédits ; à partir de 1080, une phase de crédits dure 168. */
/* Origine : 0x004BE598 g_FtObservedAbsoluteData_004BE594+0x4. */
double g_menu_credits_time;
/** Résultat du frontend rendu chaque image : 1 rester dans les menus, 2 lancer la course, 3 quitter le jeu. */
/* Origine : 0x004BE5A0 g_FtObservedAbsoluteData_004BE594+0xc. */
long g_menu_frontend_result;
/** Temps de la vague d'entrée dans la scène du menu (0 : aucune) ; elle dure 28,8 unités. */
/* Origine : 0x004BE5A8 g_FtObservedAbsoluteData_004BE5A8+0x0. */
double g_menu_ripple_in_time;
/** Palette des menus (768 octets lus dans le fichier de palette), installée à l'affichage des menus. */
/* Origine : 0x004BE5B0 g_FtObservedAbsoluteData_004BE5A8+0x8. */
FtAddress32 g_menu_palette;
/** Décodeur de l'animation CDP d'introduction du frontend (ign*.cdp), image après image. */
/* Origine : 0x004BE5B8 g_FtObservedAbsoluteData_004BE5B8. */
FtCdpDecoder g_menu_intro_decoder;
/* Origine : 0x004BE5E0 g_FtObservedAbsoluteData_004BE5E0. */
FtMenuPadAxisLatches g_menu_pad_axis_latches;
/* Origine : 0x004BE5F0 g_FtMenuSoundAvailable. */
long g_menu_sound_available;
/** Contenu de baltazar/data/menucar.msh (voitures du menu), alloué au chargement des menus. */
/* Origine : 0x004BE5F4 g_FtObservedAbsoluteData_004BE5F4+0x0. */
FtAddress32 g_menu_car_mesh_file;
/** Contenu de baltazar/data/test.pfm : script d'animation du frontend (blocs LI) donné au lecteur de script. */
/* Origine : 0x004BE5F8 g_FtObservedAbsoluteData_004BE5F4+0x4. */
FtAddress32 g_menu_script_file;
/** Sens du dernier changement de voiture dans le carrousel : -1 vers la gauche, 1 vers la droite. */
/* Origine : 0x004BE5FC g_FtObservedAbsoluteData_004BE5F4+0x8. */
long g_menu_car_carousel_direction;
/** Non nul : la mise à jour du frontend s'arrête aussitôt. Le jeu ne fait que le remettre à 0 à l'initialisation des menus. */
/* Origine : 0x004BE600 g_FtObservedAbsoluteData_004BE5F4+0xc. */
long g_menu_skip_frontend_update;
/** Contenu de baltazar/data/menucar.plc : placements des voitures du menu. */
/* Origine : 0x004BE604 g_FtObservedAbsoluteData_004BE5F4+0x10. */
FtAddress32 g_menu_car_placement_file;
/** Temps cumulé (27 par image) avant de vérifier que la piste CD joue encore ; vérifiée au-delà de 2000. */
/* Origine : 0x004BE608 g_FtObservedAbsoluteData_004BE5F4+0x14. */
long g_menu_cd_check_timer;
/** Langue des textes de menu (0 anglais à 5 français), indice des banques de textes. */
/* Origine : 0x004BE60C g_FtObservedAbsoluteData_004BE5F4+0x18. */
long g_menu_language_index;
/* Origine : 0x004BE62C g_FtObservedAbsoluteData_004BE62C. */
int32_t g_menu_applied_cd_track_setting;
/** Choix à rendre à la page du rôle réseau après un changement de mode graphique en partie réseau (1 ou 2 : entrée choisie plus un ; 0 : rien). */
/* Origine : 0x004BE634 g_FtObservedAbsoluteData_004BE634+0x0. */
long g_menu_pending_network_role_selection;
/** Allocation de baltazar/data/menucar.tex agrandie de 64 Ko ; les textures sont placées à l'adresse alignée sur 64 Ko qu'elle contient. */
/* Origine : 0x004BE658 g_FtObservedAbsoluteData_004BE658+0x0. */
FtAddress32 g_menu_car_texture_allocation;
/* Origine : 0x004BE65C g_FtSkipDisplayModePrepassOnce. */
long g_game_skip_display_mode_prepass_once;
/* Origine : 0x004BE72C g_FtObservedAbsoluteData_004BE72C. */
int32_t g_menu_frame_count;
/* Origine : 0x004BE818 g_FtMainRenderStateAddress. */
FtAddress32 g_game_main_render_state_address;
/** Contenu de baltazar/data/trk_spr.pic : vignettes des pistes du menu. */
/* Origine : 0x004BE820 g_FtObservedAbsoluteData_004BE820+0x0. */
FtAddress32 g_menu_track_sprites;
/** Image 253 x 58 des crédits tirée des graphismes système, affichée en (160, 125) quand la phase de crédits vaut -2. */
/* Origine : 0x004BE824 g_FtObservedAbsoluteData_004BE820+0x4. */
FtAddress32 g_menu_credits_first_sprite;
/** Non nul une fois fun_win.btz écrit en sortie de frontend ; le frontend s'arrête alors. */
/* Origine : 0x004BE828 g_FtObservedAbsoluteData_004BE820+0x8. */
long g_menu_is_settings_saved;
/* Origine : 0x004BE830 g_FtObservedAbsoluteData_004BE830. */
FtMenuPadButtonLatches g_menu_pad_button_latches;
/* Origine : 0x004BE86C g_FtObservedAbsoluteData_004BE86C. */
FtMenuColorTable g_menu_color_table;
/* Origine : 0x004BE874 g_FtSoundQueueEnabledByOffset4BE874. */
int32_t g_gfx_is_sound_queue_enabled;
/** Pas d'horloge traité dans la boucle de mise à jour du frontend (0 jusqu'au temps écoulé de l'image). */
/* Origine : 0x004BE878 g_FtObservedAbsoluteData_004BE878+0x0. */
long g_menu_frame_tick;
/** Avance de l'animation de rotation de l'image de voiture (0 : immobile) ; l'échelle vaut 1 - 0,00625 fois ce temps. */
/* Origine : 0x004BE87C g_FtObservedAbsoluteData_004BE878+0x4. */
long g_menu_car_spin_time;
/** Contenu des six animations CDP d'introduction, joués l'un après l'autre. */
/* Origine : 0x004BE880 g_FtObservedAbsoluteData_004BE878+0x8. */
FtAddress32 g_menu_intro_videos[6];
/* Origine : 0x004BE8A0 g_FtInputRateBField4BE8A0. */
double g_menu_start_race_fade_time;
/* Origine : 0x004BE8A8 g_FtObservedAbsoluteData_004BE8A8. */
FtAddress32 g_menu_flags_picture;
/* Origine : 0x004BEB38 g_FtActivePaletteBufferAddress. */
FtAddress32 g_game_active_palette_buffer_address;
/* Origine : 0x004BEB40 g_FtFrameDeltaTime. */
double g_frame_delta_time;
/* Origine : 0x004BEB48 g_FtObservedAbsoluteData_004BEB48. */
FtAddress32 g_menu_ign_logo_picture;
/** Mis à 1 à la fin du chargement des menus. Bizarrerie d'origine : jamais lu. */
/* Origine : 0x004BF550 g_FtObservedAbsoluteData_004BF550+0x0. */
long g_menu_is_loaded;
/** Non nul : la vignette de piste est à refaire à la prochaine image des pages de piste. */
/* Origine : 0x004BF554 g_FtObservedAbsoluteData_004BF550+0x4. */
long g_menu_is_track_picture_dirty;
/** Image du titre tirée des graphismes système, affichée en (54, 2). */
/* Origine : 0x004BF558 g_FtObservedAbsoluteData_004BF550+0x8. */
FtAddress32 g_menu_title_sprite;
/** Vignette de la piste choisie (tirée de g_menu_track_sprites), affichée en (251, 136). */
/* Origine : 0x004BF55C g_FtObservedAbsoluteData_004BF550+0xc. */
long g_menu_track_picture_sprite;
/** Contenu de baltazar/data/car_sel.pic. */
/* Origine : 0x004BF560 g_FtObservedAbsoluteData_004BF550+0x10. */
FtAddress32 g_menu_car_select_pictures;
/** Non nul quand la touche saisie est déjà prise par une autre commande : le menu affiche son avertissement. */
/* Origine : 0x004BF564 g_FtObservedAbsoluteData_004BF550+0x14. */
long g_menu_is_key_conflict_shown;
/* src/game/application/script_player_runtime.cpp */
/** Part du pas courant à jouer : 1 pour un pas entier, la fraction restante pour le dernier. */
/* Origine : 0x004C4E48 g_FtObservedAbsoluteData_004C4E48+0x0. */
double g_menu_script_step_fraction;
/** Table des états d'entrée (un octet par commande) que le lecteur de script donne aux pages. */
/* Origine : 0x004C4E54 g_FtObservedAbsoluteData_004C4E54+0x0. */
FtAddress32 g_menu_script_input_states;
/* Origine : 0x004C4E5C g_FtInputCounterByOffset4C4E5C. */
int32_t g_menu_input_lock_time;
/** Texte saisi dans le menu (nom du joueur…), terminé par 0 ; sa longueur est g_menu_text_input_length. */
/* Origine : 0x004C4FC8 g_FtObservedAbsoluteData_004C4FC7+0x1. */
char g_menu_text_input[260];
/* Origine : 0x004C50DC g_FtObservedDataBlock_00404A40_004C50DC. */
FtAddress32 g_menu_transition_callbacks;
/* Origine : 0x004C50E0 g_FtInputStateByteTableBase. */
FtAddress32 g_input_state_byte_table_base;
/** Table de 256 octets indexée par code de touche DirectInput : non nul si la touche peut être affectée à une commande. */
/* Origine : 0x004C50E4 g_FtObservedDataBlock_00404A40_004C50E4+0x0. */
FtAddress32 g_menu_assignable_keys;
/** Table des écrans de la langue courante (128 pages, l'indice est le numéro d'écran). */
/* Origine : 0x004C50E8 g_FtObservedDataBlock_00404A40_004C50E4+0x4. */
FtAddress32 g_menu_screens;
/** Table des transitions entre pages (FtRendererTransitionRecord par page). */
/* Origine : 0x004C50EC g_FtObservedDataBlock_00404A40_004C50E4+0x8. */
FtAddress32 g_menu_transitions;
/** Nombre de pages de la table des transitions (25). */
/* Origine : 0x004C50F0 g_FtObservedDataBlock_00404A40_004C50E4+0xc. */
unsigned long g_menu_transition_count;
/* Origine : 0x004C50F4 g_FtSoundQueueEnabledByOffset4C50F4. */
int32_t g_menu_sound_queue_flag_address;
/* Origine : 0x004C510C g_FtObservedAbsoluteData_004C510C. */
long g_menu_transition_index;
/** Description d'image du lecteur de pages (images des entrées de page). */
/* Origine : 0x004C5110 g_FtObservedDescriptorBlock_004C5110. */
FtSpriteDescriptor g_menu_page_sprite_descriptor;
/** Pas courant du lecteur de script dans l'image (0 jusqu'au temps écoulé). */
/* Origine : 0x004C5138 g_FtObservedAbsoluteData_004C5138+0x0. */
long g_menu_script_step_index;
/** Temps écoulé de l'image pour le lecteur de script des menus ; il joue un pas par unité entière. */
/* Origine : 0x004C5180 g_FtObservedAbsoluteData_004C5180+0x0. */
double g_menu_script_frame_delta;
/* src/game/application/process_main_menu_input_and_state.cpp */
/** Table des écrans de chaque langue (0 anglais à 5 français). */
/* Origine : 0x004BEB20 g_FtObservedDataBlock_00404A40_004BEB20+0x0. */
FtAddress32 g_menu_screens_by_language[6];
/** Groupes de libellés de pistes déjà construits pour la banque française (un bit par groupe). */
/* Origine : 0x004BFB18 g_FtObservedDataBlock_00404A40_004BFB18+0x0. */
unsigned char g_menu_fr_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque anglaise (un bit par groupe). */
/* Origine : 0x004BFB1C g_FtObservedDataBlock_00404A40_004BFB18+0x4. */
unsigned char g_menu_en_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque allemande (un bit par groupe). */
/* Origine : 0x004BFB20 g_FtObservedDataBlock_00404A40_004BFB18+0x8. */
unsigned char g_menu_de_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque italienne (un bit par groupe). */
/* Origine : 0x004BFB24 g_FtObservedDataBlock_00404A40_004BFB18+0xc. */
unsigned char g_menu_it_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque espagnole (un bit par groupe). */
/* Origine : 0x004BFB28 g_FtObservedDataBlock_00404A40_004BFB18+0x10. */
unsigned char g_menu_es_track_label_loaded_groups;
/** Groupes de libellés de pistes déjà construits pour la banque suédoise (un bit par groupe). */
/* Origine : 0x004BFB2C g_FtObservedDataBlock_00404A40_004BFB18+0x14. */
unsigned char g_menu_sv_track_label_loaded_groups;

/* Main window handle (uninitialized, 0x004C539C). Not defined by the
 * engine library: a definition there would make LINK pull
 * directdraw_backend.obj at the first game reference, before directplay,
 * memory management and diagnostics, unlike the original code order. */
/* Origine : 0x004C539C g_FtMainWindow. */
FtAddress32 g_game_main_window;
