/**
 * @file game_lifecycle_graphics.c
 * @brief Cycle de vie du jeu et initialisation des graphismes et des polices
 * (0x004171B0-0x0041826F), avec les tables de données de la course.
 *
 * Fichier d'origine de ft_app_run_game_frame : sa réserve de constantes 0x004797C8-0x004797FF
 * (1, 1800, 0, -1, 0,036, 0,45, 0,5) n'est émise que par lui. Les routines sans constante qui
 * suivent restent ici : rien ne dit où le fichier finit avant
 * ft_app_update_insert_cd_loading_screen (0x00418270), dont la réserve répète 0,45 et 0,5.
 */
#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "game/application/timed_messages.h"
#include "game/application/remote_car_smoothing.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/players/race_humans.h"
#include "game/application/menu_demo.h"
#include "game/text/ft_text.h"
#include "game/text/ft_language.h"
#include "render/ft_render.h"
#include "render/software/lft_font.h"
#include "game/renderer/menu_pills.h"
#include "render/software/software_renderer.h"
#include <string.h>
#include "game/application/race_presentation.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "render/software/software_render_parameters.h"
#include "game/audio/cd_audio.h"
#include "game/application/application_main_window.h"
#include "game/application/multiplayer_notifications.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/renderer/byte_band_lookup.h"
#include "game/renderer/region_rendering.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/confirmation_prompt_overlay.h"
#include "game/ui/pause_menu_overlay.h"
#include "platform/engine/debug_logging.h"
#include "platform/engine/directplay_session_shutdown.h"

static void make_preparing_3d_label(void);

/* Remplissage de zéros des tables de textes. */
#define FT_Z1 "\0"
#define FT_Z2 FT_Z1 FT_Z1
#define FT_Z4 FT_Z2 FT_Z2
#define FT_Z8 FT_Z4 FT_Z4
#define FT_Z16 FT_Z8 FT_Z8

/* Voitures (18 508 octets) et participants (76 octets) par indice et décalage, et alignement
 * horizontal de chaque police (pas de 1 600 octets). */
#define FT_BYTE_PTR(value) ((unsigned char *)(uintptr_t)(value))
#define FT_FONT_ALIGNMENT(index) (g_render_lft_font_slots[index].horizontal_alignment)

/* Données initialisées de ce fichier. 0x00494958-0x004949CF : version du jeu, puis l'état
 * commun du jeu, mis à zéro explicitement (donc en .data et non en COMMON). */
/* Origine : 0x00493CD0 g_FtObservedInitializedBlock_00493CD0. */
/** Maillage de l'éclair passé par ft_sim_update_lightning_object au rendu : 17 sommets et 22 faces. */
char g_sim_lightning_mesh[2032] =
    "\021\000\000\000"
    "\026\000\000\000"
    "\012\000\000\000"
    "h\374\377\377\013\000\000\000"
    "\001\000\000\000"
    "E\377\377\377\005\000\000\000"
    "\025\000\000\000"
    ",\377\377\377\003\000\000\000"
    "\011\000\000\000"
    "T\377\377\377\004\000\000\000"
    "\367\377\377\377`\377\377\377\006\000\000\000"
    "\362\377\377\377g\374\377\377\013\000\000\000"
    "\012\000\000\000"
    "h\374\377\377\370\377\377\377\001\000\000\000"
    "E\377\377\377\375\377\377\377\025\000\000\000"
    ",\377\377\377\376\377\377\377\000\000\000\000"
    "\377\377\377\377\000\000\000\000"
    "\011\000\000\000"
    "T\377\377\377\375\377\377\377\367\377\377\377`\377\377\377\373\377\377\377\362\377\377\377g\374\377\377\370\377\377\377<\000\000\000"
    "\360\377\377\377:\000\000\000"
    "\303\377\377\377\360\377\377\377:\000\000\000"
    "<\000\000\000"
    "\360\377\377\377\301\377\377\377\303\377\377\377\360\377\377\377\301\377\377\377\017\000\000\000"
    "\003\000\000\000"
    "\011\000\000\000"
    "\002\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\003\000\000\000"
    "\002\000\000\000"
    "\001\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\004\000\000\000"
    "\003\000\000\000"
    "\001\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\005\000\000\000"
    "\004\000\000\000"
    "\001\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\005\000\000\000"
    "\001\000\000\000\000\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000\000\000\000\000"
    "\001\000\000\000"
    "\007\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000\000\000\000\000"
    "\007\000\000\000"
    "\006\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\001\000\000\000"
    "\002\000\000\000"
    "\010\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\001\000\000\000"
    "\010\000\000\000"
    "\007\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\002\000\000\000"
    "\011\000\000\000"
    "\010\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\011\000\000\000"
    "\003\000\000\000"
    "\012\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\003\000\000\000"
    "\004\000\000\000"
    "\013\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\003\000\000\000"
    "\013\000\000\000"
    "\012\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\004\000\000\000"
    "\005\000\000\000"
    "\014\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\004\000\000\000"
    "\014\000\000\000"
    "\013\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\010\000\000\000"
    "\011\000\000\000"
    "\012\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\007\000\000\000"
    "\010\000\000\000"
    "\012\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\007\000\000\000"
    "\012\000\000\000"
    "\013\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\007\000\000\000"
    "\013\000\000\000"
    "\014\000\000\000"
    "\373\000\000\000"
    "\017\000\000\000"
    "\006\000\000\000"
    "\007\000\000\000"
    "\014\000\000\000"
    "\373\000\000\000"
    "\024\000\000\000"
    "\015\000\000\000"
    "\017\000\000\000"
    "\020\000\000\000\000\000\000\000"
    "\024\000\000\000"
    "\015\000\000\000"
    "\020\000\000\000"
    "\016\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\012\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\004\000\000\000"
    "\007\000\000\000"
    "\013\000\000\000"
    "\017\000\000\000"
    "\022\000\000\000"
    "\025\000\000\000"
    "\027\000\000\000"
    "\032\000\000\000"
    "\034\000\000\000"
    "\037\000\000\000"
    "\"\000\000\000"
    "%\000\000\000"
    "'\000\000\000"
    "*\000\000\000"
    ",\000\000\000"
    ".\000\000\000"
    "0\000\000\000"
    "1\000\000\000"
    "4\000\000\000"
    "6\000\000\000"
    "8\000\000\000"
    ":\000\000\000"
    ";\000\000\000"
    "<\000\000\000"
    ">\000\000\000"
    "?\000\000\000"
    "@\000\000\000"
    "A\000\000\000"
    "B\000\000\000"
    "C\000\000\000"
    "E\000\000\000"
    "F\000\000\000"
    "G\000\000\000"
    "G\000\000\000"
    "H\000\000\000"
    "I\000\000\000"
    "J\000\000\000"
    "J\000\000\000"
    "K\000\000\000"
    "L\000\000\000"
    "M\000\000\000"
    "M\000\000\000"
    "N\000\000\000"
    "O\000\000\000"
    "O\000\000\000"
    "P\000\000\000"
    "P\000\000\000"
    "Q\000\000\000"
    "R\000\000\000"
    "R\000\000\000"
    "S\000\000\000"
    "S\000\000\000"
    "T\000\000\000"
    "T\000\000\000"
    "U\000\000\000"
    "U\000\000\000"
    "U\000\000\000"
    "V\000\000\000"
    "V\000\000\000"
    "W\000\000\000"
    "W\000\000\000"
    "X\000\000\000"
    "X\000\000\000"
    "Y\000\000\000"
    "Z\000\000\000"
    "Z\000\000\000"
    "Z\000\000\000"
    "[\000\000\000"
    "[\000\000\000"
    "\\\000\000\000"
    "\\\000\000\000"
    "\\\000\000\000"
    "]\000\000\000"
    "^\000\000\000"
    "^\000\000\000"
    "^\000\000\000"
    "_\000\000\000"
    "`\000\000\000"
    "`\000\000\000"
    "`\000\000\000"
    "a\000\000\000"
    "a\000\000\000"
    "b\000\000\000"
    "b\000\000\000"
    "b\000\000\000"
    "c\000\000\000"
    "c\000\000\000"
    "c\000\000\000"
    "c\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000"
    "\200?\000\000"
    "\200?\000\000\000"
    "@\000\000\000"
    "@\000\000"
    "@@\000\000"
    "\200@\000\000"
    "\200@\000\000"
    "\240@\000\000"
    "\300@\000\000"
    "\340@\000\000\000"
    "A\000\000\000"
    "A\000\000"
    "\020A\000\000"
    " A\000\000"
    "0A\000\000"
    "@A\000\000"
    "PA\000\000"
    "`A\000\000"
    "pA\000\000"
    "pA\000\000"
    "\200A\000\000"
    "\210A\000\000"
    "\210A\000\000"
    "\220A\000\000"
    "\230A\000\000"
    "\240A\000\000"
    "\250A\000\000"
    "\260A\000\000"
    "\270A\000\000"
    "\270A\000\000"
    "\300A\000\000"
    "\310A\000\000"
    "\320A\000\000"
    "\320A\000\000"
    "\330A\000\000"
    "\340A\000\000"
    "\350A\000\000"
    "\350A\000\000"
    "\360A\000\000"
    "\370A\000\000\000"
    "B\000\000"
    "\004B\000\000"
    "\010B\000\000"
    "\014B\000\000"
    "\020B\000\000"
    "\020B\000\000"
    "\024B\000\000"
    "\030B\000\000"
    "\034B\000\000"
    " B\000\000"
    "(B\000\000"
    ",B\000\000"
    "0B\000\000"
    "4B\000\000"
    "8B\000\000"
    "<B\000\000"
    "@B\000\000"
    "DB\000\000"
    "HB\000\000"
    "LB\000\000"
    "TB\000\000"
    "XB\000\000"
    "\\B\000\000"
    "dB\000\000"
    "hB\000\000"
    "lB\000\000"
    "tB\000\000"
    "xB\000\000"
    "|B\000\000"
    "\202B\000\000"
    "\204B\000\000"
    "\206B\000\000"
    "\212B\000\000"
    "\214B\000\000"
    "\222B\000\000"
    "\224B\000\000"
    "\226B\000\000"
    "\232B\000\000"
    "\234B\000\000"
    "\240B\000\000"
    "\242B\000\000"
    "\246B\000\000"
    "\250B\000\000"
    "\254B\000\000"
    "\256B\000\000"
    "\260B\000\000"
    "\262B\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";
/* Origine : 0x004944C0 g_FtQuantizedCurveLookup. */
int32_t g_app_quantized_curve_lookup[294] = {
    0, 1, 1, 1, 1, 1,
    1, 1, 1, 2, 2, 2,
    2, 2, 3, 3, 3, 3,
    3, 4, 4, 4, 5, 5,
    5, 6, 6, 6, 6, 7,
    7, 7, 8, 8, 9, 9,
    9, 10, 10, 11, 11, 11,
    12, 12, 13, 13, 14, 14,
    14, 15, 16, 16, 17, 17,
    18, 19, 19, 20, 21, 21,
    22, 23, 24, 25, 26, 27,
    28, 29, 29, 30, 31, 32,
    34, 35, 37, 38, 40, 42,
    44, 45, 47, 48, 50, 52,
    53, 55, 58, 60, 61, 63,
    65, 67, 69, 70, 73, 76,
    79, 80, 82, 84, 87, 89,
    90, 93, 95, 98, 99, 101,
    103, 106, 108, 109, 112, 115,
    118, 119, 122, 125, 128, 129,
    131, 133, 135, 137, 138, 140,
    143, 145, 146, 148, 151, 153,
    154, 156, 158, 160, 161, 162,
    163, 164, 165, 166, 167, 169,
    170, 171, 172, 174, 175, 176,
    177, 177, 178, 179, 180, 181,
    181, 182, 183, 184, 184, 185,
    185, 186, 187, 187, 188, 188,
    189, 190, 190, 190, 191, 191,
    192, 192, 192, 193, 194, 194,
    194, 195, 195, 195, 196, 196,
    196, 196, 197, 197, 197, 198,
    198, 198, 199, 199, 199, 199,
    199, 199, 199, 0, 99, 99,
    99, 99, 99, 99, 99, 99,
    99, 99, 99, 98, 98, 98,
    98, 98, 98, 97, 97, 97,
    97, 97, 97, 97, 96, 96,
    96, 95, 95, 95, 94, 94,
    93, 93, 92, 92, 92, 91,
    91, 90, 90, 90, 89, 88,
    87, 87, 86, 86, 85, 84,
    84, 83, 82, 82, 81, 81,
    80, 79, 78, 77, 76, 75,
    74, 73, 72, 71, 70, 69,
    68, 65, 64, 62, 59, 57,
    55, 54, 52, 50, 47, 45,
    42, 40, 36, 31, 28, 23,
    17, 13, 9, 5, 0, 0
};
/* Origine : 0x00494958 g_FtObservedAbsoluteData_00494958. */
/** Numéro de version du jeu (6.56), écrit dans le journal au démarrage. */
double g_game_version = 6.56; /* game version */
/* Origine : 0x00494960 g_FtArenaAllocatedByteCountByOffset494960. */
/** Octets pris dans l'arène mémoire principale par les allocations de la course (somme tenue par
 *  chaque allocateur). */
uint32_t g_game_arena_allocated_byte_count = 0;
/* Origine : 0x00494964 g_FtCurrentFrameRate. */
int32_t g_app_current_frame_rate = 0;
/* Origine : 0x00494968 g_FtFrameRateSampleTotal. */
int32_t g_frame_rate_sample_total = 0;
/* Origine : 0x0049496C g_FtFrameRateSampleCount. */
int32_t g_frame_rate_sample_count = 0;
/* Origine : 0x00494970 g_FtGamePaused. */
int32_t g_game_paused = 0;
/* Origine : 0x0049497C g_FtSelectedMenuRepeat. */
int32_t g_app_selected_menu_repeat = 0;
/* Origine : 0x00494980 g_FtObservedAbsoluteData_00494980. */
/** Dernière vérification de la musique du CD, en secondes de course : la piste est relancée toutes
 *  les 5 secondes si elle s'est arrêtée. */
int32_t g_game_last_cd_music_check_s = 0;
/* Origine : 0x00494984 g_FtObservedCarIndex. */
int32_t g_app_observed_car_index = 0;
/* Origine : 0x00494988 g_FtObservedCarSwitchDelay. */
int32_t g_app_observed_car_switch_delay = 0;
/* Origine : 0x00494990 g_FtObservedAbsoluteData_00494990. */
/** Réglage de mise au point (0 dans l'original) : à 1, le second jeu d'effets de voiture est
 *  émis sur toutes les cases de piste. */
int32_t g_game_debug_forces_car_effects = 0;
/* Origine : 0x00494998 g_FtObservedAbsoluteData_00494990. */
/** Mis à 1 après le chargement de la surface du niveau et lu par aucun code. */
int32_t g_game_unread_level_surface_flag = 0;
/* Origine : 0x0049499C g_FtCarCoordinateDebugOverlayEnabled. */
int32_t g_car_coordinate_debug_overlay_enabled = 0;
/* Origine : 0x004949A0 g_FtObservedAbsoluteData_004949A0. */
/** Bonus de puissance des voitures des joueurs selon leur place, recalculé toutes les 182 unités
 *  d'horloge hors mode de jeu 2 (toujours 1). */
int32_t g_game_is_player_catch_up_enabled = 1;
/* Origine : 0x004949A4 g_FtFramePresentationModeByOffset4949A4. */
/** Mode de copie de l'image vers l'écran (1 : copie directe par le pilote graphique, sinon
 *  conversion de palette). */
int32_t g_game_frame_presentation_mode = 0;
/* Origine : 0x004949A8 g_FtScreenshotSequenceNumber. */
int32_t g_app_screenshot_sequence_number = 0;
/* Origine : 0x004949AC g_FtMenuHorizontalIntent. */
int32_t g_menu_horizontal_intent = 0;
/* Origine : 0x004949B0 g_FtMenuVerticalIntent. */
int32_t g_menu_vertical_intent = 0;
/* Origine : 0x004949B4 g_FtMenuPreviousHorizontalIntent. */
int32_t g_menu_previous_horizontal_intent = 0;
/* Origine : 0x004949B8 g_FtMenuPreviousVerticalIntent. */
int32_t g_menu_previous_vertical_intent = 0;
/* Origine : 0x004949C0 g_FtGameStateByOffset4949C0. */
/** Copie d'un mot de l'état du CD audio (+0x38C) à la fin de l'initialisation, remise à 0 par la
 *  physique des voitures et lue par aucun code. */
int32_t g_game_unread_cd_audio_word = 0;
/* Origine : 0x004949D0 g_FtRaceViewScalePairs. */
double g_race_view_scale_pairs[8] = {
    1.0, 1.0,
    0.8, 1.0,
    0.6, 1.0,
    0.5, 0.83
};
/* Origine : 0x00494A10 g_FtCarAssetDirectoryName. */
char g_car_asset_directory_name[32] = "CARS\\";
/* Origine : 0x00494A30 g_FtFontAssetDirectoryName. */
char g_font_asset_directory_name[32] = "FONTS\\";
/* Origine : 0x00494A50 g_FtString00494A50. */
/** Noms des modèles de voiture (dossiers de sons et de maillages), par numéro de voiture. */
char g_app_car_model_names[11][9] = {
    "COOPER", "PORSCHE", "JEEP", "COP", "MUSTANG", "SCHOOL",
    "VAN", "VW", "TRUCK", "DODGE", "NASCAR"
};
/* Origine : 0x00494AB8 g_FtObservedPointer_00494AB8. */
/** Nom du fichier des réglages et meilleurs temps (fun_win.btz), relu au départ de chaque course. */
char *g_app_settings_file_name = "fun_win.btz";
/* Origine : 0x004971E0 g_FtVehicleCodeTable. */
/* Eleven codes of four characters: the ten vehicles, then IGN. */
char g_app_vehicle_code_table[11 * 4] =
    "COO\0BAN\0VAC\0ENF\0RED\0BUS\0MON\0BUG\0SMO\0VEG\0IGN";
/* Origine : 0x00497210 g_FtString00497210. */
/** Nom de la feuille de sprites des lumières (LIGHT). */
char g_app_light_sprite_name[16] = "LIGHT";
/* Origine : 0x00497220 g_FtString00497220. */
/** Nom de la feuille de sprites de la fumée (SMOKE). */
char g_app_smoke_sprite_name[16] = "SMOKE";
/* Origine : 0x00497230 g_FtString00497230. */
/** Nom de la feuille de sprites de la fumée noire (DARKSMOK). */
char g_app_dark_smoke_sprite_name[16] = "DARKSMOK";
/* Origine : 0x00497240 g_FtString00497240. */
/** Nom de la feuille de sprites des explosions (BOOM). */
char g_app_explosion_sprite_name[16] = "BOOM";
/* Origine : 0x00497250 g_FtString00497250. */
/** Nom de la feuille de sprites de la fumée d'explosion (EXSMOKE). */
char g_app_explosion_smoke_sprite_name[16] = "EXSMOKE";
/* Origine : 0x00497260 g_FtString00497260. */
/** Nom de la feuille de sprites divers (DIVSPR). */
char g_app_misc_sprite_name[16] = "DIVSPR";
/* Origine : 0x00497270 g_FtString00497270. */
/** Dossier des données communes (GENERAL\), préfixe des sons et sprites de course. */
char g_app_general_asset_directory_name[32] = "GENERAL\\";
/* Origine : 0x00497290 g_FtObservedInitializedBlock_00497290. */
/** Place de départ de chaque participant, recopiée du réglage participant_order au départ de la
 *  course. */
int32_t g_race_participant_start_order[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
/* Origine : 0x004972B0 g_FtCarMotionSlotWeights. */
double g_car_motion_slot_weights[30] = {
    4.5, 4.0, 4.5, 4.5, 3.5, 3.5, 3.5, 4.5, 4.5, 0.01,
    4.5, 4.0, 4.5, 4.5, 3.5, 3.5, 3.5, 4.5, 4.5, 0.01,
    4.5, 4.0, 4.5, 4.5, 3.5, 3.5, 3.5, 4.5, 4.5, 0.01
};
/* Origine : 0x004973A0 g_FtCarEffectStateConfiguration. */
int32_t g_car_effect_state_configuration[68] = {
    38, 92, 92, 38, 42, 38, -1, 42,
    -1, 0, 38, 92, 92, 38, 42, 38,
    -1, 42, -1, 0, 38, 92, 92, 38,
    42, 38, -1, 42, -1, 0, 16777472, 1,
    16777216, 65792, 0, 16777472, 1, 0, 10000, 12000,
    0, 0, 12000, 0, 0, 10000, 0, 0,
    65536, 32768, 0, 0, 32768, 0, 0, 65536,
    0, 0, 15000, 1000, 0, 0, 1000, 0,
    0, 15000, 0, 0
};
/* Origine : 0x004974B0 g_FtCarSoundRouteValues. */
int32_t g_car_sound_route_values[10] = {
    16384, 24576, 0, 24576, 0, 0, 0, 16384, 0, 0
};
/* Origine : 0x004974D8 g_FtObservedAbsoluteData_004974D8. */
/** Rectangles du tableau de bord S_PAN (configuration de rendu 0), lus par la préparation de ses
 *  images (renderer/race_panel_sprites.c). */
FtImageRect g_race_panel_layout_s[36] = {
    { 0, 0, 55, 8 }, { 0, 8, 42, 8 }, { 0, 16, 23, 8 }, { 0, 24, 41, 33 },
    { 0, 57, 13, 22 }, { 13, 57, 13, 22 }, { 26, 57, 13, 22 }, { 39, 57, 13, 22 },
    { 52, 57, 13, 22 }, { 65, 57, 13, 22 }, { 78, 57, 13, 22 }, { 91, 57, 13, 22 },
    { 104, 57, 13, 22 }, { 0, 75, 24, 22 }, { 54, 0, 16, 16 }, { 70, 0, 16, 16 },
    { 86, 0, 16, 16 }, { 102, 0, 16, 16 }, { 118, 0, 16, 16 }, { 54, 16, 16, 16 },
    { 70, 16, 16, 16 }, { 86, 16, 16, 16 }, { 54, 32, 16, 16 }, { 70, 32, 16, 16 },
    { 86, 32, 16, 16 }, { 102, 32, 16, 16 }, { 0, 79, 8, 8 }, { 21, 89, 10, 29 },
    { 21, 79, 10, 10 }, { 31, 79, 10, 10 }, { 21, 89, 10, 29 }, { 0, 87, 7, 9 },
    { 0, 0, 1, 1 }, { 123, 139, 104, 33 }, { 0, 0, 14, 14 }, { 127, 0, 20, 18 }
};

/**
 * @brief Recopie des octets du bloc de tables voisines de l'exe d'origine (poids de surface, configuration
 *        des effets, valeurs de son, rectangles S_PAN, 0x004972B0 à 0x00497717), d'après leur décalage, sans
 *        dépendre de la place des tables en mémoire. Deux lecteurs du jeu sortent de leur table et lisent la
 *        voisine : les poids pour un code de surface de 30 ou plus (79 et 90 sur Lost Ruins), les valeurs de
 *        son pour un code négatif. Hors du bloc, des zéros.
 * @param offset Décalage depuis 0x004972B0, en octets.
 * @param out Reçoit les octets.
 * @param size Nombre d'octets.
 */
void ft_app_read_car_table_block(int32_t offset, void *out, size_t size)
{
    const struct FtCarTablePart {
        const void *data;
        size_t size;
    } tables[] = {
        { g_car_motion_slot_weights, sizeof(g_car_motion_slot_weights) },
        { g_car_effect_state_configuration, sizeof(g_car_effect_state_configuration) },
        { g_car_sound_route_values, sizeof(g_car_sound_route_values) },
        { g_race_panel_layout_s, sizeof(g_race_panel_layout_s) },
    };
    uint8_t *destination = (uint8_t *)out;
    size_t table_start = 0;
    size_t index;
    size_t byte;

    memset(out, 0, size);
    for (index = 0; index < sizeof(tables) / sizeof(tables[0]); ++index) {
        for (byte = 0; byte < size; ++byte) {
            int64_t position = (int64_t)offset + (int64_t)byte - (int64_t)table_start;
            if (position >= 0 && position < (int64_t)tables[index].size) {
                destination[byte] = ((const uint8_t *)tables[index].data)[position];
            }
        }
        table_start += tables[index].size;
    }
}
/* Origine : 0x00497718 g_FtObservedAbsoluteData_00497718. */
/** Rectangles du tableau de bord N_PAN (configuration de rendu 1). */
FtImageRect g_race_panel_layout_n[36] = {
    { 0, 0, 83, 12 }, { 0, 12, 70, 12 }, { 0, 24, 27, 12 }, { 0, 36, 78, 64 },
    { 0, 100, 22, 39 }, { 22, 100, 22, 39 }, { 44, 100, 22, 39 }, { 66, 100, 22, 39 },
    { 88, 100, 22, 39 }, { 110, 100, 22, 39 }, { 132, 100, 22, 39 }, { 154, 100, 22, 39 },
    { 176, 100, 22, 39 }, { 0, 139, 46, 44 }, { 83, 0, 32, 32 }, { 115, 0, 32, 32 },
    { 147, 0, 32, 32 }, { 179, 0, 32, 32 }, { 211, 0, 32, 32 }, { 104, 32, 32, 32 },
    { 136, 32, 32, 32 }, { 168, 32, 32, 32 }, { 104, 64, 32, 32 }, { 136, 64, 32, 32 },
    { 168, 64, 32, 32 }, { 200, 64, 32, 32 }, { 109, 139, 14, 14 }, { 46, 159, 21, 58 },
    { 46, 139, 21, 20 }, { 88, 139, 21, 20 }, { 0, 139, 9, 100 }, { 9, 139, 12, 17 },
    { 9, 207, 10, 19 }, { 123, 139, 104, 33 }, { 0, 0, 28, 28 }, { 127, 0, 20, 18 }
};
/* Origine : 0x00497958 g_FtObservedAbsoluteData_00497958. */
/** Rectangles du tableau de bord H_PAN (configuration de rendu 2). */
FtImageRect g_race_panel_layout_h[36] = {
    { 0, 0, 161, 24 }, { 0, 24, 129, 24 }, { 0, 48, 64, 24 }, { 0, 72, 157, 130 },
    { 0, 56, 45, 76 }, { 45, 56, 45, 76 }, { 90, 56, 45, 76 }, { 135, 56, 45, 76 },
    { 180, 56, 45, 76 }, { 0, 132, 45, 76 }, { 45, 132, 45, 76 }, { 90, 132, 45, 76 },
    { 135, 132, 45, 76 }, { 0, 139, 46, 44 }, { 83, 0, 32, 32 }, { 115, 0, 32, 32 },
    { 147, 0, 32, 32 }, { 179, 0, 32, 32 }, { 211, 0, 32, 32 }, { 104, 32, 32, 32 },
    { 136, 32, 32, 32 }, { 168, 32, 32, 32 }, { 104, 64, 32, 32 }, { 136, 64, 32, 32 },
    { 168, 64, 32, 32 }, { 200, 64, 32, 32 }, { 0, 202, 29, 29 }, { 161, 88, 45, 111 },
    { 161, 0, 45, 44 }, { 161, 44, 45, 44 }, { 0, 139, 9, 100 }, { 9, 139, 12, 17 },
    { 9, 207, 10, 19 }, { 123, 139, 104, 33 }, { 0, 0, 56, 56 }, { 83, 0, 44, 38 }
};
/* Origine : 0x00497B98 g_FtObservedAbsoluteData_00497958. */
/** Image d'un coin de l'écran dans les graphismes du système (20 × 20 en (236, 0) ; les quatre coins
 *  sont l'un sous l'autre), publiée à l'initialisation des graphismes. */
FtImageRect g_race_default_render_target_descriptor = { 236, 0, 20, 20 };
/* Origine : 0x00497BA8 g_FtRaceRenderConfigurationPreset0. */
int32_t g_race_render_configuration_preset0[8] = {
    15, 32, 42, 52, 4, -20, -18, -11
};
/* Origine : 0x00497BC8 g_FtRaceRenderConfigurationPreset1. */
int32_t g_race_render_configuration_preset1[8] = {
    20, 46, 59, 72, 8, -40, -44, -29
};
/* Origine : 0x00497BE8 g_FtRaceRenderConfigurationPreset2. */
int32_t g_race_render_configuration_preset2[8] = {
    40, 98, 124, 150, 16, -80, -88, -56
};
/* Origine : 0x00497C08 g_FtObservedAbsoluteData_00497C08. */
/** Positions de l'interface de course pour la configuration de rendu 0 (28 mots). */
int32_t g_race_hud_configuration_s[28] = {
        24, 4, -27, -13, -37, -41, -32, -27, -19, -24, -16, 1,
        12, -12, -70, -12, -78, -10, -44, -6, 14, -101, 14, -50,
        96, 30, -197, 1
    };
/* Origine : 0x00497C78 g_FtObservedAbsoluteData_00497C78. */
/** Positions de l'interface de course pour la configuration de rendu 1 (28 mots). */
int32_t g_race_hud_configuration_n[28] = {
        33, 8, -55, -28, -73, -88, -69, -62, -43, -56, -37, 3,
        26, -23, -130, -23, -150, -19, -79, -7, 14, -101, 14, -50,
        96, 30, -176, 1
    };
/* The block observed at 0x00497D54 starts at offset 108. */
/* Origine : 0x00497CE8 g_FtObservedAbsoluteData_00497CE8. */
/** Positions de l'interface de course pour la configuration de rendu 2 (28 mots). */
int32_t g_race_hud_configuration_h[28] = {
        66, 12, -110, -56, -146, -176, -138, -125, -87, -110, -72, 6,
        52, -46, -260, -46, -304, -38, -156, -10, 28, -202, 28, -50,
        96, 60, -352, 2
    };
/* Origine : 0x00497D58 g_FtObservedAbsoluteData_00497CE8. */
/** Icône de panneau affichée pour chaque valeur 1 à 20, par niveau de difficulté ; le mode miroir
 *  (3) échange les paires gauche et droite. */
int32_t g_race_sign_icon_order_by_difficulty[4][20] = { {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17, 18, 19
    }, {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17, 18, 19
    }, {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17, 18, 19
    }, {
        1, 0, 3, 2, 5, 4, 7, 6, 8, 9, 11, 10,
        12, 13, 14, 15, 16, 17, 18, 19
    } };
/* Origine : 0x00497E98 g_FtObservedAbsoluteData_00497CE8. */
/** Piste du CD jouée par défaut sur chaque circuit (réglage cd_track à 0). */
int32_t g_race_default_cd_track_by_track[8] = { 2, 3, 4, 5, 6, 6, 7, 0 };
/* Origine : 0x00497EB8 g_FtObservedAbsoluteData_00497CE8. */
/** Couleur de fond (indice de palette) de chaque circuit dans la présentation hors course. */
int32_t g_race_track_fill_colours[8] = { 189, 41, 121, 103, 114, 190, 229, 0 };
/* Origine : 0x00497ED8 g_FtObservedAbsoluteData_00497CE8. */
/** Cadres de sprite des objets de collision. */
int32_t g_sim_collision_object_sprite_frames[20] = {
        0, 0, 64, 64, 64, 0, 128, 64, 128, 0, 192, 64,
        192, 0, 256, 64, 0, 64, 64, 128
    };
/* Origine : 0x00497F28 g_FtObservedAbsoluteData_00497CE8. */
/** Cadres de sprite des objets dynamiques du genre 7. */
int32_t g_sim_type7_object_sprite_frames[44] = {
        64, 64, 128, 128, 128, 64, 192, 128, 192, 64, 256, 128,
        0, 128, 64, 192, 64, 128, 128, 192, 128, 128, 192, 192,
        192, 128, 256, 192, 0, 192, 64, 256, 64, 192, 128, 256,
        128, 192, 192, 256, 192, 192, 256, 256
    };
/* Origine : 0x00497FD8 g_FtActiveCarSurfaceEffectResourceAnchor. */
/** Cadres de sprite des effets de surface sous les voitures (poussière, eau), passés aux commandes
 *  d'effet. */
int32_t g_sim_car_surface_effect_frames[36] = {
    0, 0, 64, 64, 64, 0,
    128, 64, 128, 0, 192, 64,
    192, 0, 256, 64, 0, 64,
    64, 128, 64, 64, 128, 128,
    128, 64, 192, 128, 192, 64,
    256, 128, 192, 64, 256, 128
};
/* Origine : 0x00498068 g_FtActiveCarParticleResourceGrid. */
uint32_t g_app_active_car_particle_resource_grid[36] = {
    0u, 128u, 64u, 192u, 64u, 128u,
    128u, 192u, 128u, 128u, 192u, 192u,
    192u, 128u, 256u, 192u, 0u, 192u,
    64u, 256u, 64u, 192u, 128u, 256u,
    128u, 192u, 192u, 256u, 192u, 192u,
    256u, 256u, 192u, 192u, 256u, 256u
};
/* Origine : 0x004980F8 g_FtFlyingPartsSmokeFrames. */
unsigned char g_app_flying_parts_smoke_frames[400] = {
    0, 0, 0, 0, 0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0,
    64, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 64, 0, 0, 0,
    128, 0, 0, 0, 0, 0, 0, 0, 192, 0, 0, 0, 64, 0, 0, 0,
    192, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 64, 0, 0, 0,
    0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0,
    64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0, 128, 0, 0, 0,
    128, 0, 0, 0, 64, 0, 0, 0, 192, 0, 0, 0, 128, 0, 0, 0,
    192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0, 128, 0, 0, 0,
    192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0, 128, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0,
    64, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 64, 0, 0, 0,
    128, 0, 0, 0, 0, 0, 0, 0, 192, 0, 0, 0, 64, 0, 0, 0,
    192, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 64, 0, 0, 0,
    0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0,
    64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0, 128, 0, 0, 0,
    128, 0, 0, 0, 64, 0, 0, 0, 192, 0, 0, 0, 128, 0, 0, 0,
    192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0, 128, 0, 0, 0,
    0, 0, 0, 0, 128, 0, 0, 0, 64, 0, 0, 0, 192, 0, 0, 0,
    64, 0, 0, 0, 128, 0, 0, 0, 128, 0, 0, 0, 192, 0, 0, 0,
    128, 0, 0, 0, 128, 0, 0, 0, 192, 0, 0, 0, 192, 0, 0, 0,
    192, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0, 192, 0, 0, 0,
    0, 0, 0, 0, 192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0,
    64, 0, 0, 0, 192, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0,
    128, 0, 0, 0, 192, 0, 0, 0, 192, 0, 0, 0, 0, 1, 0, 0,
    192, 0, 0, 0, 192, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
};
/* Origine : 0x00498288 g_FtFlyingPartsFlameFrames. */
unsigned char g_app_flying_parts_flame_frames[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0,
    64, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0, 0, 64, 0, 0, 0,
    128, 0, 0, 0, 0, 0, 0, 0, 192, 0, 0, 0, 64, 0, 0, 0,
    192, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 64, 0, 0, 0,
    0, 0, 0, 0, 64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0,
    64, 0, 0, 0, 64, 0, 0, 0, 128, 0, 0, 0, 128, 0, 0, 0,
    128, 0, 0, 0, 64, 0, 0, 0, 192, 0, 0, 0, 128, 0, 0, 0,
    192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0, 128, 0, 0, 0,
    0, 0, 0, 0, 128, 0, 0, 0, 64, 0, 0, 0, 192, 0, 0, 0,
    64, 0, 0, 0, 128, 0, 0, 0, 128, 0, 0, 0, 192, 0, 0, 0,
    128, 0, 0, 0, 128, 0, 0, 0, 192, 0, 0, 0, 192, 0, 0, 0,
    192, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0, 192, 0, 0, 0,
    0, 0, 0, 0, 192, 0, 0, 0, 64, 0, 0, 0, 0, 1, 0, 0,
    64, 0, 0, 0, 192, 0, 0, 0, 128, 0, 0, 0, 0, 1, 0, 0,
    128, 0, 0, 0, 192, 0, 0, 0, 192, 0, 0, 0, 0, 1, 0, 0,
    192, 0, 0, 0, 192, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
};
/* Origine : 0x00498388 g_FtObservedInitializedBlock_00498388. */
/** Deux suites de cadres de sprite des particules émises par les voitures. */
int32_t g_sim_car_particle_frames[2][16] = { {
        0, 0, 42, 42, 42, 0, 84, 42, 84, 0, 126, 42,
        126, 0, 168, 42
    }, {
        0, 42, 42, 84, 42, 42, 84, 84, 84, 42, 126, 84,
        126, 42, 168, 84
    } };
/* Origine : 0x00498418 g_FtObservedInitializedBlock_00498388. */
/** Cadre de sprite unique des particules projetées au hasard par les voitures. */
int32_t g_sim_single_particle_frame[4] = { 0, 148, 33, 181 };
/* Origine : 0x00498428 g_FtObservedInitializedBlock_00498388 et 0x00498458 (ses deux derniers mots). */
/** Descripteur des objets d'éclat de lentille (lens flare) créés avec les objets du monde : un sommet
 *  et un sprite (code 7) dont la largeur et la hauteur, mots 12 et 13, sont réécrites à la
 *  configuration des vues (échelles de la vue × 500). */
int32_t g_world_lens_flare_object_descriptor[14] = {
    1, 1, 0, 0, 0, 7, 0, 0, 0, 16384, 16384, 0, 6553500, 6553500
};
/* Origine : 0x00498460 g_FtTrackWorldFrameIntervals. */
int32_t g_track_world_frame_intervals[7] = { 6, 20, 2, 4, 12, 9, 12 };
/* Origine : 0x00498480 g_FtObservedInitializedBlock_00498480. */
/** Ordre des circuits du championnat (4 niveaux × 7 circuits), lu à l'indice difficulté × 7 +
 *  circuit. */
int32_t g_race_track_order_by_difficulty[4][7] = { { 0, 1, 2, 3, 4, 0, 0 }, { 3, 2, 0, 4, 1, 5, 0 }, { 4, 3, 5, 1, 0, 2, 6 }, { 5, 0, 4, 6, 2, 1, 3 } };
/* Origine : 0x00498518 g_FtCarSoundTrackReferences. */
/** Caméras fixes au bord de la piste après l'arrivée, trois par circuit (7 circuits). */
FtSimTrackCamera g_car_sound_track_references[21] = {
    { 27271.0f, 1380.0f, 24168.0f, 1.0f, 1.71000004f },
    { 25496.0f, 685.0f, 29226.0f, 0.74000001f, 4.67000008f },
    { 20893.0f, 930.0f, 21161.0f, 0.860000014f, 0.460000008f },
    { 25763.0f, 2415.0f, 25466.0f, 1.09000003f, 3.95000005f },
    { 25467.0f, 580.0f, 28550.0f, 0.639999986f, 4.51999998f },
    { 27824.0f, 930.0f, 23659.0f, 0.810000002f, 5.86999989f },
    { 29574.0f, -396.0f, 24628.0f, 1.10000002f, 0.810000002f },
    { 30184.0f, -397.0f, 21494.0f, 0.949999988f, 5.84000015f },
    { 23627.0f, -745.0f, 29066.0f, 0.819999993f, 4.9000001f },
    { 19066.0f, 895.0f, 25362.0f, 0.949999988f, 2.42000008f },
    { 25317.0f, 1035.0f, 21688.0f, 1.05999994f, 4.88000011f },
    { 27566.0f, -220.0f, 32713.0f, 0.75999999f, 3.17000008f },
    { 25187.0f, 245.0f, 24708.0f, 0.939999998f, 0.270000011f },
    { 29237.0f, 155.0f, 23979.0f, 0.910000026f, 5.11000013f },
    { 23877.0f, 1265.0f, 20036.0f, 1.02999997f, 2.3499999f },
    { 26833.0f, 290.0f, 27697.0f, 0.779999971f, 0.280000001f },
    { 21149.0f, 660.0f, 26885.0f, 0.870000005f, 0.409999996f },
    { 19892.0f, 190.0f, 24149.0f, 0.75f, 5.03999996f },
    { 26307.0f, 510.0f, 28597.0f, 0.879999995f, 4.71000004f },
    { 29128.0f, 160.0f, 25507.0f, 0.649999976f, 0.74000001f },
    { 21943.0f, 475.0f, 24885.0f, 0.839999974f, 6.11999989f }
};
/* Origine : 0x004986C0 g_FtDynamicWorldObjectTypePriority. */
int32_t g_dynamic_world_object_type_priority[20] = {
    0, 5, 2, 90, 20, 10, 10, 90, 2, 50,
    90, 10, 238, 171, 209, 113, 252, 236, 215, 0
};
/* Origine : 0x00498710 g_FtSoftwareRenderParameters. */
FtSoftwareRenderParameters g_software_render_parameters = {
    0, 0, 0, 0, 0, 0, 319, 199
};

/* Origine : 0x00525E5C g_FtGameStateByOffset525E5C. */
/** Course en cours : la boucle de jeu avance la simulation et le rendu de la course. */
int32_t g_game_is_race_running;

/* Origine : 0x0054F9C8 g_FtObservedAbsoluteData_0054F9C8. */
/** Mis à 1 au retour aux menus après une course, à 0 au lancement d'une course ; lu par aucun code. */
int32_t g_game_is_back_from_race;

/* Origine : 0x00553290 g_FtGameStateByOffset553290. */
/** Étape du chargement de course : 1 mémoire et niveau, 2 objets du monde, 3 surface ; 0 hors
 *  chargement. */
int32_t g_game_race_loading_step;

/* Origine : 0x00563BF4 g_FtGameStateByOffset563BF4. */
/** Fin de course : ressources de session rechargées, puis nouvelle course ou retour aux menus. */
int32_t g_game_is_race_ending;

/* Origine : 0x00563C3C g_FtGameStateByOffset563C3C. */
/** Menus en cours : la boucle de jeu avance la séquence des menus. */
int32_t g_game_is_frontend_running;

/* Origine : 0x00563DA4 g_FtGameStateByOffset563DA4. */
/** Menus terminés : les ressources des menus sont libérées avant de lancer la course ou de quitter. */
int32_t g_game_is_frontend_done;

/* Origine : 0x005A2100 g_FtLookupAlignmentAnchor. */
unsigned char g_app_lookup_alignment_anchor[131072];

/* Origine : 0x005C2164 g_FtGameLifecycleState. */
int32_t g_game_lifecycle_state;

/* Origine : 0x004171B0 InitializeGameLifecycle. */
/**
 * @brief Démarre le jeu : état 2 (écran « insérez le CD »), menus non lancés, puis initialise le cœur du
 *        jeu et termine l'initialisation (voir game_lifecycle_graphics.h).
 */
int ft_app_initialize_game_lifecycle(void)
{
    int32_t zero;

    g_game_lifecycle_state = 2;
    zero = 0;
    g_game_is_frontend_running = zero;
    g_game_is_frontend_done = zero;
    g_game_race_loading_step = zero;
    g_game_is_race_running = zero;
    g_game_is_race_ending = zero;
    g_game_unread_graphics_error_flag = zero;
    ft_app_initialize_game_core();
    ft_app_finalize_game_initialization();
    return 1;
}

/**
 * @brief État de session réseau remis aux routines de synchronisation pendant la course. Bizarrerie d'origine
 *        : la course passait l'adresse de g_race_network_mode comme celle d'un bloc FtMenuNetworkSession ; le
 *        mot +8 était g_race_session_stage (0x00552F18), voisin en mémoire. Les globales étant séparées ici,
 *        le bloc est reconstruit et l'étape recopiée au retour.
 * @return Le bloc de session reconstruit.
 */
static FtMenuNetworkSession race_network_session_view(void)
{
    FtMenuNetworkSession session;

    session.role = g_race_network_mode;
    session.unused_slot = 0;
    session.sync_stage = g_race_session_stage;
    session.active_player_count = 0;
    return session;
}

/**
 * @brief Écran d'attente d'une course en réseau : image noire et « attente des autres joueurs »,
 *        présentée hors pause (étapes 2 et 3 de la synchronisation).
 */
static void present_waiting_screen(void)
{
    char text[100];
    int32_t row;
    int32_t column;

    row = 0;
    if (((int32_t)g_frame_height) > row) {
        do {
            column = 0;
            if (((int32_t)g_frame_width) > column) {
                do {
                    FT_BYTE_PTR(g_frame_buffer)[((int32_t)g_frame_width)*row+column] = 0;
                    ++column;
                } while (((int32_t)g_frame_width) > column);
            }
            ++row;
        } while (row < ((int32_t)g_frame_height));
    }
    sprintf(text, "%s", ft_text(FT_TEXT_WAITING_FOR_PLAYERS, g_settings_race.language));
    FT_FONT_ALIGNMENT(g_app_system_font_handles[7]) = 1;
    ft_render_lft_text(text,g_app_system_font_handles[7],(int32_t)((double)((int32_t)g_frame_width)*0.5),(int32_t)((double)((int32_t)g_frame_height)*0.45));
    FT_FONT_ALIGNMENT(g_app_system_font_handles[7]) = 0;
    if (g_game_paused == 0)
        ft_gfx_present_frame();
}

/* Origine : 0x004171F0 RunGameFrame. */
/**
 * @brief Une image du jeu : écran du CD, menus, chargement de la course, puis course (temps, voitures,
 *        monde, entrées, rendu et son) (voir game_lifecycle_graphics.h).
 */
int32_t ft_app_run_game_frame(void)
{
    FtMenuNetworkSession race_session;
    int32_t frontend_result, placement_index, index;
    int32_t remaining, now;
    FtSimCar *car_cursor;
    FtAnimatedObjectTransform *name_object;
    double frame_delta;
    /* Recomp : non nul quand l'image de course a été dessinée dans ce tour (voir la pause). */
    int is_race_frame_drawn = 0;

    if (g_game_lifecycle_state == 2)
        ft_app_update_insert_cd_loading_screen();
    if (g_game_lifecycle_state == 1) {
        ft_net_shutdown_direct_play_session();
        g_net_session_mode = 0;
        if (ft_gfx_initialize_menu_scene_resources() == 0)
            goto exit_application;
        g_game_lifecycle_state = 0;
        g_game_is_frontend_done = 0;
        g_game_is_frontend_running = 1;
    }
    if (g_game_is_frontend_running == 1) {
        frontend_result = ft_gfx_update_frontend_sequence_frame();
        if (frontend_result > 1) {
            g_game_is_frontend_done = 1;
            g_game_lifecycle_state = 0;
            g_game_is_frontend_running = 0;
        }
    } else {
        /* L'original lit ici un mot non initialisé de la pile ; sans effet, la fermeture du menu
         * ayant toujours traité le résultat lors de l'image qui l'a produit. */
        frontend_result = 0;
    }
    /* Recomp : la course de démo des menus (menu_demo.h) est libérée avec eux. */
    if (g_game_is_frontend_done == 1) {
        ft_menu_demo_stop();
    }
    if (g_game_is_frontend_done == 1 && ft_gfx_shutdown_game_runtime_resources() != 0) {
        if (frontend_result == 2) {
            g_game_race_loading_step = 1;
            g_race_championship_retries_left = 3;
            g_game_lifecycle_state = 0;
            g_game_is_frontend_running = 0;
            g_game_is_frontend_done = 0;
            (g_game_is_back_from_race) = 0;
        } else if (frontend_result == 3) {
            goto exit_application;
        }
    }
    if (g_game_race_loading_step == 3) {
        g_game_mode7_output_flag = 0;
        ft_app_load_level_surface();
        g_race_is_prompt_active = 0;
        g_game_unread_level_surface_flag = 1;
        g_game_race_loading_step = 0;
        g_game_is_race_running = 1;
        g_game_is_race_ending = 0;
    }
    if (g_game_race_loading_step == 2) {
        ft_app_initialize_world_assets_with_progress();
        g_game_race_loading_step = 3;
        g_game_is_race_running = 0;
        g_game_is_race_ending = 0;
    }
    if (g_game_race_loading_step == 1) {
        ft_app_initialize_race_session_memory_and_load_level();
        g_game_race_loading_step = 2;
        g_game_is_race_running = 0;
        g_game_is_race_ending = 0;
    }
    if (g_game_is_race_running == 1) {
        ft_render_restore_graphics_surfaces();
        frame_delta = ft_app_compute_frame_delta();
        ft_platform_poll_direct_input_events();
        if ((g_game_paused == 0 || g_race_network_mode != 2) &&
            !(frame_delta < 1.0) && g_race_session_stage == 4) {
            g_app_simulation_frame_delta = frame_delta;
            g_ghost_frame_time += frame_delta;
            ft_app_update_frame_and_race_timers();
            if (g_app_host_quit_notification_age > 0) {
                g_app_host_quit_notification_age = (int32_t)((double)g_app_host_quit_notification_age+g_app_simulation_frame_delta);
                if (g_app_host_quit_notification_age > 30) {
                    g_race_end_request = 1;
                    g_game_mode7_output_flag = 0;
                }
            }
            if (g_app_host_restart_notification_age > 0) {
                g_app_host_restart_notification_age = (int32_t)((double)g_app_host_restart_notification_age+g_app_simulation_frame_delta);
                if (g_app_host_restart_notification_age > 30) {
                    g_race_end_request = 1;
                    g_game_mode7_output_flag = 1;
                }
            }
            if (g_race_network_mode != 2) {
                if (g_app_pending_multiplayer_event_code != 0)
                    ft_app_process_pending_multiplayer_notification();
                ((FtSimCar *)g_car_state_base)[0].weather_values[1] = g_ghost_frame_time;
                if (g_race_network_mode == 3) {
                    for (placement_index = 0; placement_index < g_sim_active_car_count; ++placement_index) {
                        if (FT_SIM_PARTICIPANT(placement_index)->driver_kind == 1)
                            ((FtSimCar *)g_car_state_base)[placement_index].weather_values[1] = g_ghost_frame_time;
                    }
                }
                race_session = race_network_session_view();
                ft_app_broadcast_multiplayer_session_state(&race_session,(FtSimCar *)(uintptr_t)g_car_state_base,(FtSimCarBody *)(uintptr_t)g_car_motion_base);
                ft_app_update_multiplayer_sync_state_machine(&race_session,(FtSimCar *)(uintptr_t)g_car_state_base,(FtSimCarBody *)(uintptr_t)g_car_motion_base,
                    ((int32_t *)(void *)&g_ghost_frame_time)[0],((int32_t *)(void *)&g_ghost_frame_time)[1]);
                if (g_app_pending_multiplayer_event_code != 0)
                    ft_app_process_pending_multiplayer_notification();
                index = 0;
                remaining = g_sim_active_car_count;
                if (remaining > 0) {
                    car_cursor = (FtSimCar *)g_car_state_base;
                    do {
                        if (car_cursor->has_finished == 1)
                            ++index;
                        if (car_cursor->network_event == 10 && g_race_timing_state == 0)
                            g_race_timing_state = 1;
                        ++car_cursor;
                        --remaining;
                    } while (remaining != 0);
                }
                g_race_revealed_result_rows = 0;
                g_race_result_row_count = index;
            }
            /* frontend_result sert ici de compteur de voitures. */
            frontend_result = 0;
            if (g_sim_active_car_count > frontend_result) {
                do {
                    ft_sim_update_car_pair_averages(frontend_result);
                    ++frontend_result;
                } while (g_sim_active_car_count > frontend_result);
            }
            ft_app_update_race_cars(g_app_simulation_frame_delta);
            g_app_active_race_participant_index = 0;
            if (g_sim_active_car_count > 0) {
                do {
                    if (((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].position_y > 1800.0)
                        ft_sim_update_car_mesh_state();
                    if (((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].is_recovering_fall == 0 && ((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].is_recovering_crash == 0) {
                        /* Recomp : une voiture distante est montrée lissée (remote_car_smoothing.h). */
                        ft_remote_smoothing_begin_car(g_app_active_race_participant_index);
                        ft_sim_update_car_and_wheel_objects(g_app_active_race_participant_index);
                        ft_remote_smoothing_end_car(g_app_active_race_participant_index);
                    } else {
                        ((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].speed_kmh = 0.0;
                        if (FT_SIM_ACTIVE_PARTICIPANT->driver_kind == 2 && g_app_active_race_participant_index != 0) {
                            name_object = &g_race_car_name_objects[g_app_active_race_participant_index];
                            if (name_object->movement_mode == 1 && ft_scene_remove_world_spatial_object(name_object) != 0)
                                ft_diag_debug_log("FEL VID LI_HIDEOBJECT HANDLE CAR NAME\n");
                        }
                    }
                    ft_sim_update_car_camera();
                    ft_sim_process_active_car_effects_if_unblocked();
                    if (g_race_is_sound_effects_enabled == 1)
                        ft_audio_process_sound_queue();
                    if (ft_race_is_human_car(g_app_active_race_participant_index)) {
                        ft_app_update_participant_speed_range_flags();
                        ft_sim_update_car_heading_alignment_counter(g_app_active_race_participant_index,frame_delta);
                    }
                    ++g_app_active_race_participant_index;
                } while (g_sim_active_car_count > g_app_active_race_participant_index);
            }
            if (g_race_game_mode == 2 && g_race_start_countdown_time == -1.0 && g_race_is_ghost_car_enabled == 1 && g_ghost_recording_buffer_full == 0)
                ft_sim_update_ghost_car_objects();
            /* Recomp : en réseau, la course continue en pause, et l'image a déjà été présentée
             * avec le menu de pause, à la fin du tour précédent. Le jeu de 1997 la présentait de
             * nouveau ici, sans effet en logiciel ; en 3D, la scène déjà montrée n'y serait plus. */
            if (g_game_paused == 0)
                ft_gfx_present_frame();
            g_race_simulation_step_accumulator += frame_delta;
            if (g_race_simulation_step_accumulator > 1.0) {
                do {
                    ft_sim_update_weather_system();
                    if (g_race_is_results_retry_taken == 0 && g_race_pause_restart_ticks == 0)
                        ft_app_process_race_frame_input_and_state();
                    g_app_active_race_participant_index = 0;
                    if (g_sim_active_car_count > 0) {
                        do {
                            if (((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].is_qualified == 0 &&
                                (FT_SIM_ACTIVE_PARTICIPANT->driver_kind == 0 ||
                                (FT_SIM_ACTIVE_PARTICIPANT->driver_kind == 2 && g_app_active_race_participant_index == 0)))
                                ft_app_update_active_participant_controls();
                            if (FT_SIM_ACTIVE_PARTICIPANT->driver_kind == 2 && g_app_active_race_participant_index != 0) {
                                ft_sim_update_active_car_sound_and_particle_effects();
                                if (FT_SIM_ACTIVE_PARTICIPANT->vehicle_model == 8)
                                    ft_sim_spawn_active_car_dynamic_effects();
                            }
                            if (((FtSimCar *)g_car_state_base)[g_app_active_race_participant_index].is_just_recovered == 1)
                                ft_sim_update_car_mesh_state();
                            ++g_app_active_race_participant_index;
                        } while (g_sim_active_car_count > g_app_active_race_participant_index);
                    }
                    ft_sim_update_dynamic_world_objects();
                    g_race_simulation_step_accumulator -= 1.0;
                } while (g_race_simulation_step_accumulator > 1.0);
            }
            g_race_animated_object_step_accumulator += (double)(g_application_clock_milliseconds-g_race_clock_baseline_milliseconds)*0.036-g_race_animated_object_clock;
            if (g_race_animated_object_step_accumulator >= 1.0) {
                do {
                    ft_sim_update_animated_object();
                    g_race_animated_object_step_accumulator -= 1.0;
                } while (g_race_animated_object_step_accumulator >= 1.0);
            }
            g_race_animated_object_clock = (double)(g_application_clock_milliseconds-g_race_clock_baseline_milliseconds)*0.036;
            ft_app_render_race_frame(frame_delta);
            is_race_frame_drawn = 1;
        } else {
            if (g_race_is_results_retry_taken == 0 && g_race_pause_restart_ticks == 0) {
                ft_app_process_race_frame_input_and_state();
                if (g_game_paused == 1 && FT_SIM_PARTICIPANT(0)->control_device > 0)
                    ft_sim_update_active_car_input_and_audio();
            }
            /* Recomp (docs/SMOOTH_FRAMES_PLAN.md) : en attendant le pas suivant, le moteur 3D trace
             * des images entre l'image présentée et celle que le jeu vient de finir. */
            if (frame_delta < 1.0 && g_game_paused == 0 && g_race_session_stage == 4)
                ft_render_present_between(frame_delta, g_app_simulation_frame_delta);
        }
        now = (int32_t)g_race_elapsed_seconds;
        if (g_game_last_cd_music_check_s+5 < now && g_settings_race.is_cd_music_enabled != 0) {
            g_game_last_cd_music_check_s = now;
            if (ft_audio_is_cd_audio_playing() == 0)
                ft_audio_play_cd_audio_track(g_race_cd_track_number);
        }
        if (g_race_session_stage == 2) {
            present_waiting_screen();
            race_session = race_network_session_view();
            ft_app_process_multiplayer_sync_stage3(&race_session);
            g_race_session_stage = race_session.sync_stage;
            if (g_race_session_stage == 3) {
                ft_audio_update_cd_audio_status();
                if (g_audio_cd_state.is_media_present == 1) {
                    ft_audio_read_cd_audio_disc_track_information();
                    ft_audio_play_cd_audio_track(g_race_cd_track_number);
                }
            }
        }
        if (g_race_session_stage == 3) {
            /* Recomp : l'attente du départ montre aussi l'écran d'attente. Sur Internet, elle dure un
             * aller-retour, que le jeu de 1997 passait à tourner à vide, sans image. */
            present_waiting_screen();
            race_session = race_network_session_view();
            ft_app_process_multiplayer_sync_stage4(&race_session);
            g_race_session_stage = race_session.sync_stage;
            if (g_race_session_stage == 4) {
                ft_app_compute_frame_delta();
                ft_app_reset_race_timing_state();
                ft_remote_smoothing_reset();
                g_race_start_countdown_time = 0.0;
            }
        }
        if (g_game_paused == 1) {
            if (g_race_network_mode == 2) {
                ft_app_render_race_frame(0.0);
                if (g_dynamic_world_object_distance_gate_flag != 1) {
                    if (g_ui_confirmation_prompt_mode == 0) ft_app_render_pause_menu_overlay();
                    else ft_app_render_confirmation_prompt_overlay();
                }
                ft_gfx_present_frame();
                if (g_race_pause_restart_ticks > 0) {
                    g_race_pause_restart_ticks = (int32_t)((double)g_race_pause_restart_ticks+frame_delta);
                    if (g_race_pause_restart_ticks > 20)
                        g_race_end_request = 1;
                }
            } else {
                if (g_dynamic_world_object_distance_gate_flag != 1) {
                    /* Recomp : en réseau, la course continue sous la pause, mais n'est redessinée
                     * qu'aux tours où une unité de temps du jeu (1/36 s) est passée. Aux autres, le
                     * jeu de 1997 présentait de nouveau l'image restée dans la surface du moteur
                     * logiciel ; en 3D, la scène est à redonner à chaque image, sans quoi une image
                     * sur deux était noire sous le menu (écran à plus de 36 images par seconde). */
                    if (!is_race_frame_drawn)
                        ft_app_render_race_frame(0.0);
                    if (g_ui_confirmation_prompt_mode == 0) ft_app_render_pause_menu_overlay();
                    ft_gfx_present_frame();
                }
            }
        }
        if (g_ui_confirmation_prompt_mode == 1)
            ft_app_render_confirmation_prompt_overlay();
        if (g_race_end_request != 0) {
            g_game_race_loading_step = 0;
            g_game_is_race_running = 0;
            g_game_is_race_ending = 1;
        }
    }
    if (g_game_is_race_ending == 1) {
        ft_app_reload_session_resources();
        if (g_game_mode7_output_flag == 1) {
            (g_game_is_back_from_race) = 0;
            g_game_is_race_running = 0;
            g_game_is_race_ending = 0;
            g_game_race_loading_step = 1;
            goto frame_done;
        }
        (g_game_is_back_from_race) = 1;
        g_game_race_loading_step = 0;
        g_game_is_race_running = 0;
        g_game_is_race_ending = 0;
        g_game_lifecycle_state = 1;
    }
frame_done:
    return 0;
exit_application:
    g_application_lifecycle_phase = 2;
    return 0;
}

/* Origine : 0x00417C70 ProcessPendingMultiplayerNotification. */
/** Affiche le message de l'événement réseau en attente (hôte parti, course relancée, joueur
 *  parti) et en tire les conséquences sur la course. */
void ft_app_process_pending_multiplayer_notification(void)
{
    char message[100];
    FtRaceParticipant *participants;
    FtSimCar *cars;

    if (g_app_pending_multiplayer_event_code == FT_MULTIPLAYER_EVENT_HOST_QUIT &&
        g_app_host_quit_notification_age == 0) {
        ft_app_add_timed_message(
            ft_text(FT_TEXT_HOST_QUIT, g_settings_race.language),
            FT_MULTIPLAYER_NOTIFICATION_LIFETIME,
            FT_MULTIPLAYER_NOTIFICATION_DISPLAY,
            -1);
        g_app_host_quit_notification_age = 1;
    }

    if (g_app_pending_multiplayer_event_code ==
            FT_MULTIPLAYER_EVENT_HOST_RESTART &&
        g_app_host_restart_notification_age == 0) {
        ft_app_add_timed_message(
            ft_text(FT_TEXT_HOST_RESTARTING, g_settings_race.language),
            FT_MULTIPLAYER_NOTIFICATION_LIFETIME,
            FT_MULTIPLAYER_NOTIFICATION_DISPLAY,
            -1);
        g_app_host_restart_notification_age = 1;
    }

    if (g_app_pending_multiplayer_event_code !=
            FT_MULTIPLAYER_EVENT_PARTICIPANT_QUIT ||
        g_app_host_quit_notification_age != 0) {
        return;
    }

    if (g_participant_quit_handled[
            g_app_pending_multiplayer_participant_index] != 0) {
        return;
    }

    participants = (FtRaceParticipant *)(uintptr_t)
        g_race_participant_base;
    sprintf(
        message,
        ft_text(FT_TEXT_PLAYER_QUIT, g_settings_race.language),
        participants[g_app_pending_multiplayer_participant_index].name);
    ft_app_add_timed_message(
        message,
        FT_MULTIPLAYER_NOTIFICATION_LIFETIME,
        FT_MULTIPLAYER_NOTIFICATION_DISPLAY,
        -1);

    cars = (FtSimCar *)(uintptr_t)g_car_state_base;
    cars[g_app_pending_multiplayer_participant_index].has_finished = 1;
    cars = (FtSimCar *)(uintptr_t)g_car_state_base;
    cars[g_app_pending_multiplayer_participant_index].laps_completed = 0;
    if (g_app_pending_multiplayer_participant_index == 0) {
        g_app_host_quit_notification_age = 1;
    }
    g_participant_quit_handled[
        g_app_pending_multiplayer_participant_index] = 1;
}

/* Origine : 0x00417DE0 ShutdownGameLifecycle. */
/** @brief Arrête le jeu (libère le cœur du jeu) (voir game_lifecycle_graphics.h). */
int ft_app_shutdown_game_lifecycle(void)
{
    ft_app_shutdown_game_core();
    return 0;
}

/* Origine : 0x00417DF0 InitializeGameCore. */
/**
 * @brief Initialise le cœur du jeu : arène mémoire, table de couleurs, cibles de rendu, graphismes du
 *        système, manettes et CD audio (voir game_lifecycle_graphics.h).
 */
int ft_app_initialize_game_core(void)
{
    FtSpriteDescriptor sprite;
    FtFsFile *file_handle;
    int column;
    int row_offset;
    int row;
    int index;
    int source_offset;
    uint8_t *lookup_address;

    file_handle = ft_fs_open_read("LEVELS\\JAPAN\\JAPAN.COL");
    if (file_handle == NULL) {
        exit(0);
    }
    ft_fs_close(file_handle);

    g_frame_buffer = ft_platform_allocate_from_memory_arena(g_race_memory_arena, 489600);
    g_frame_buffer += 800;

    /* Table alignée sur 64 Kio dans sa réserve. */
    lookup_address = (uint8_t *)(((uintptr_t)g_app_lookup_alignment_anchor + 65536u) & ~(uintptr_t)0xFFFFu);
    g_race_color_lookup_table = lookup_address;
    column = 0;
    row_offset = 0;
    do {
        row = 0;
        do {
            lookup_address = g_race_color_lookup_table;
            lookup_address += row;
            ((unsigned char *)lookup_address)[row_offset] = (unsigned char)column;
            ++row;
        } while (row < 256);
        row_offset += 256;
        ++column;
    } while (row_offset < 65536);

    g_render_active_color_lookup_table = g_race_color_lookup_table;
    /* Recomp : table des sprites de l'interface, dans une réserve du programme. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, g_race_color_lookup_table, 65536u,
                               FT_RENDER_OWNER_PERMANENT, 0);
    g_gfx_byte_band_lookup_arena_index = ft_platform_create_named_memory_arena(0);

    g_graphics_width = 640;
    g_graphics_height = 480;
    g_graphics_color_depth = 8;
    g_graphics_back_buffer_count = 1;
    if (ft_render_reinitialize_graphics_backend() == 0) {
        sprintf(g_graphics_error_buffer_anchor, "Cannot set graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        exit(0);
    }

    g_graphics_width = 320;
    g_graphics_height = 200;
    g_graphics_color_depth = 8;
    g_graphics_back_buffer_count = 1;
    if (ft_render_reinitialize_graphics_backend() == 0) {
        sprintf(g_graphics_error_buffer_anchor, "Cannot set graphics mode.\n");
        g_game_unread_graphics_error_flag = 1;
        exit(0);
    }

    for (index = 0; index < 192; ++index) {
        ((int *)g_graphics_backend_config_block)[index] = 0;
    }
    ft_render_upload_graphics_palette(g_graphics_backend_config_block);

    (*(int *)&g_frame_width) = 320;
    g_frame_height = 200;
    ft_render_configure_software_render_target(g_frame_buffer, 320, 320, 200, 8);
    /* Rectangle par défaut (0x00497B98). */
    g_race_render_target_descriptor = &g_race_default_render_target_descriptor;

    ft_diag_initialize_debug_log();
    g_diag_debug_log_switches.console_output = 0;
    g_diag_debug_log_switches.file_output = 1;
    ft_diag_debug_log("Fun Tracks version %.2f initiated\n", g_game_version);
    ft_app_load_system_graphics_and_fonts();

    for (index = 0; index < 4; ++index) {
        /* Coin n : n hauteurs sous la première image ; 256 octets par ligne. */
        sprite.width = g_race_render_target_descriptor->width;
        sprite.height = g_race_render_target_descriptor->height;
        sprite.pitch = 256;
        sprite.origin_x = 0;
        sprite.origin_y = 0;
        source_offset = ((g_race_render_target_descriptor->height * index + g_race_render_target_descriptor->y) << 8) +
                        g_race_render_target_descriptor->x;
        sprite.pixels = g_app_system_graphics_data + source_offset + 846;
        g_app_shutdown_renderer_handles[index] = ft_render_manage_software_resource_handle(&sprite, 0);
    }

    sprite.width = 61;
    sprite.height = 58;
    sprite.pitch = 256;
    sprite.origin_x = 0;
    sprite.origin_y = 0;
    sprite.pixels = g_app_system_graphics_data + 49639;
    g_app_additional_shutdown_renderer_handle = ft_render_manage_software_resource_handle(&sprite, 0);

    ft_gfx_load_menu_background_data();
    /* Recomp : polices et capsules des menus prêtes. */
    make_preparing_3d_label();
    ft_app_initialize_800x405_byte_band_lookup();
    ft_app_apply_selected_graphics_mode();

    for (index = 0; index < 10; ++index) {
        g_keyboard_cheat_toggle_flags[index] = 0;
    }

    ft_platform_initialize_joystick_input_devices();
    ft_audio_initialize_cd_audio_device();
    ft_audio_set_cd_audio_output_for_level(255);
    ft_render_upload_graphics_palette(g_app_system_color_data + 8);

    return 1;
}

/** Libellé de la barre de préparation du moteur 3D : une ligne de capsules des menus, 320 de large. */
#define PREPARING_LABEL_WIDTH 320
#define PREPARING_LABEL_HEIGHT FT_MENU_PILL_ROWS_HEIGHT(1)

/**
 * @brief Recomp (docs/FAST_START_PLAN.md, étape 4) : pendant la préparation du moteur 3D, écrit le
 *        libellé de sa barre (PREPARATION 3D, dans la langue du joueur) comme une valeur des menus :
 *        police bleue claire sur sa capsule bleue (menu_pills.h), dans une image à part convertie par
 *        les couleurs du système (SYS.COL, celles des menus), puis le donne au rendu. Le tracé du
 *        rendu logiciel revient ensuite là où il était. À appeler une fois les polices et les
 *        capsules (MenuBkg.dat) chargées.
 */
static void make_preparing_3d_label(void)
{
    static uint8_t s_pixels[PREPARING_LABEL_WIDTH * PREPARING_LABEL_HEIGHT];
    static uint8_t s_surface[PREPARING_LABEL_WIDTH * PREPARING_LABEL_HEIGHT];
    static uint32_t s_colors[PREPARING_LABEL_WIDTH * PREPARING_LABEL_HEIGHT];
    static FtMenuPills s_pills;
    const uint8_t *palette = g_app_system_color_data + 8;
    uint8_t *target = g_software_renderer_buffer;
    uint32_t pitch = g_software_renderer_pitch;
    uint32_t width = g_software_renderer_width;
    uint32_t height = g_software_renderer_height;
    uint32_t bits = g_software_renderer_bits_per_pixel;
    int index;

    if (ft_render_pending_3d_progress() < 0 || g_app_system_font_handles[FT_MENU_PILL_FONT_VALUE_CHOSEN] < 0) {
        return;
    }
    ft_menu_pills_begin(&s_pills, s_pixels, s_surface, PREPARING_LABEL_WIDTH, PREPARING_LABEL_HEIGHT);
    ft_menu_pills_add(&s_pills, ft_text(FT_TEXT_PREPARING_3D, ft_language_current()), FT_MENU_PILL_FONT_VALUE_CHOSEN,
                      PREPARING_LABEL_WIDTH / 2, 0, FT_MENU_PILL_ALIGN_CENTER);
    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(target, pitch, width, height, bits);
    for (index = 0; index < PREPARING_LABEL_WIDTH * PREPARING_LABEL_HEIGHT; ++index) {
        const uint8_t *rgb = palette + 3 * s_pixels[index];

        s_colors[index] = s_surface[index] == 0 ? 0u :
                          0xff000000u | ((uint32_t)rgb[0] << 16) | ((uint32_t)rgb[1] << 8) | (uint32_t)rgb[2];
    }
    ft_render_set_progress_label(s_colors, PREPARING_LABEL_WIDTH, PREPARING_LABEL_HEIGHT);
}

/* Origine : 0x004180D0 LoadSystemGraphicsAndFonts. */
/** Charge les graphismes du système (n_Sysgfx.pic), leurs couleurs et les polices LFT. */
void ft_app_load_system_graphics_and_fonts(void)
{
    char color_file_name[52];
    int32_t font_index;
    int32_t font_handle;

    g_app_system_graphics_data =
        ft_file_load_file_into_tracked_allocation("n_Sysgfx.pic");
    if (g_app_system_graphics_data == 0u) {
        ft_diag_debug_log("Error while loading N_SYSGFX.PIC\n");
        exit(1);
    }

    g_app_system_graphics2_data =
        ft_file_load_file_into_tracked_allocation("n_Sysg_2.pic");
    if (g_app_system_graphics2_data == 0u) {
        ft_diag_debug_log("Error while loading N_SYSG_2.PIC\n");
        exit(1);
    }
    /* Recomp : planches de l'interface, pour le pack de textures (docs/TEXTURE_PACKS_PLAN.md). */
    ft_render_texture_pack_note_picture("n_Sysgfx.pic", (const uint8_t *)g_app_system_graphics_data + 846);
    ft_render_texture_pack_note_picture("n_Sysg_2.pic", (const uint8_t *)g_app_system_graphics2_data + 846);

    sprintf(color_file_name, "SYS.COL");
    g_app_system_color_data = ft_file_load_file_into_tracked_allocation(color_file_name);
    if (g_app_system_color_data == 0u) {
        ft_diag_debug_log("Error while loading SYS.COL\n");
        exit(1);
    }

    g_app_system_font_handles[0] = ft_render_load_lft_font("baltazar\\data\\red_dark.lft", 0);
    g_app_system_font_handles[1] = ft_render_load_lft_font("baltazar\\data\\red_lite.lft", 0);
    g_app_system_font_handles[2] = ft_render_load_lft_font("baltazar\\data\\bluedark.lft", 0);
    g_app_system_font_handles[3] = ft_render_load_lft_font("baltazar\\data\\bluelite.lft", 0);
    g_app_system_font_handles[4] = ft_render_load_lft_font("baltazar\\data\\red_grey.lft", 0);
    g_app_system_font_handles[5] = ft_render_load_lft_font("baltazar\\data\\bluegrey.lft", 0);
    g_app_system_font_handles[6] = ft_render_load_lft_font("fonts\\mini.lft", 0);

    g_app_system_font_handles[7] = ft_render_load_lft_font("fonts\\small.lft", 0u);
    for (font_index = 0;
         font_index < 8;
         ++font_index) {
        font_handle = g_app_system_font_handles[font_index];
        /* Bizarrerie d'origine : écrit avant le test, donc aussi pour une poignée -1. */
        g_render_lft_font_slots[font_handle].use_variable_widths = 1;
        g_render_lft_font_slots[font_handle].glyph_spacing = 1;
        if (font_handle == -1) {
            ft_diag_debug_log(
                (const char *)g_graphics_error_buffer_anchor,
                "Could not get a font handle (%d).\n",
                font_index);
            g_game_unread_graphics_error_flag = 1;
            exit(-1);
        }
    }
}
