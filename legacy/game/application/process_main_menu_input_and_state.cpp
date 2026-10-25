/*
 * Track label record banks, main-menu input and cheat codes (0x00404A40-0x00409F89).
 *
 * Original file proven by its constant pool, 0x00479188-0x004791AF
 * (0.0, 1080.0, 1278.0, 0.01, 200.0): the preceding file keeps its own 0.01
 * (0x00479180) and the next one its own 0.0, 1080.0 and 1278.0. 00404A40 and
 * 00409ED0 use no constant and stay with 004095F0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include <math.h>
#include "settings/game_settings.h"
#include <stdio.h>
#include <string.h>

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "application/process_main_menu_input_and_state.h"
#include "application/update_and_render_main_menu.h"
#include "application/render_main_menu_screen.h"
#include "application/menu_text_tables.h"

#include "base_types.h"
#include "application/menu_pages.h"
#include "application/menu_network_session.h"
#include "renderer/cdp_types.h"

#include "base_types.h"

#include "base_types.h"

#include "reconstruction/absolute_symbols.h"

#include "base_types.h"


extern FtMenuTextElement g_menu_en_track_moosejaw_falls_captions[4];
extern FtMenuTextElement g_menu_en_track_gold_rush_captions[4];
extern FtMenuTextElement g_menu_en_track_snake_island_captions[4];
extern FtMenuTextElement g_menu_en_track_lost_ruins_captions[4];
extern FtMenuTextElement g_menu_en_track_yodel_peaks_captions[4];
extern FtMenuTextElement g_menu_en_track_cape_thor_captions[4];
extern char *g_menu_track_display_names[8];
extern unsigned char g_menu_fr_track_label_loaded_groups;
extern unsigned char g_menu_en_track_label_loaded_groups;
extern unsigned char g_menu_de_track_label_loaded_groups;
extern unsigned char g_menu_it_track_label_loaded_groups;
extern unsigned char g_menu_es_track_label_loaded_groups;
extern unsigned char g_menu_sv_track_label_loaded_groups;
extern unsigned char g_app_default_configuration_word_storage[840];
extern FtAddress32 g_menu_root_page;
extern FtAddress32 g_menu_transition_callbacks;
extern FtAddress32 g_menu_assignable_keys;
extern FtAddress32 g_menu_screens;
extern FtAddress32 g_menu_transitions;
extern unsigned long g_menu_transition_count;
extern FtAddress32 g_menu_font_table;
extern unsigned long g_menu_view_scale;
extern unsigned long g_menu_is_coordinate_scaling;
extern unsigned long g_menu_is_entry_selection_kept;
extern unsigned long g_menu_display_width;
extern unsigned long g_menu_display_height;


extern FtAddress32 g_input_state_byte_table_base;

extern uint8_t g_menu_key_commands[256];

#define g_menu_snapshot_player_mode (*(int16_t *)&g_menu_snapshot_player_mode)
#define g_gfx_software_framebuffer (*(FtAddress32 *)&g_gfx_software_framebuffer)
#define g_display_dimensions ((uint8_t *)&g_display_dimensions)
/* Language text records: 200 bytes per language, base 0x0047DFE0. */

#undef g_menu_snapshot_player_mode
#undef g_gfx_software_framebuffer
#undef g_display_dimensions

/*
 * Rendu logiciel du menu principal, regions de legendes et textes animes.
 *
 * Original routine range: 0x0040B6F0-0x0040C0A1
 * Original compilation unit: not established.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#include "base_types.h"


#define g_display_dimensions ((unsigned char *)&g_display_dimensions)
#define g_gfx_software_framebuffer ((unsigned char *)&g_gfx_software_framebuffer)
#define g_menu_snapshot_player_mode ((unsigned char *)&g_menu_snapshot_player_mode)

#undef g_display_dimensions
#undef g_gfx_software_framebuffer
#undef g_menu_snapshot_player_mode

/*
 * Draws the five race result rows into the software framebuffer.
 *
 * Probable original compilation unit: 0x0040C0B0-0x0040C3E3
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

extern void (__cdecl *g_menu_default_transition_callbacks[5])(long unused, unsigned char code);
extern int16_t g_render_default_transitions[25][32];

#define g_display_dimensions ((unsigned long (*)[2])&g_display_dimensions)
#define g_gfx_software_framebuffer (*(unsigned long *)&g_gfx_software_framebuffer)

#undef g_display_dimensions
#undef g_gfx_software_framebuffer

/*
 * Isolated menu world-object preview renderer.
 *
 * Probable original compilation unit: 0x0040C470-0x0040C5E2
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "base_types.h"

#define g_gfx_software_framebuffer (*(FtAddress32 *)&g_gfx_software_framebuffer)

#undef g_gfx_software_framebuffer

#include "application/record_bank_initialization.h"
#include "application/record_bank_initialization_symbols.h"

/* Initialize six track-label banks and their menu/configuration tables.
 * Repeated stores and independent label reloads preserve MSVC 4.2 codegen.
 * The final record in each group keeps its preinitialized trailing fields.
 */
#define U32_AT(address) (*(volatile unsigned long *)(unsigned long)(address))
/* Origine : 0x00404A40 InitializeTrackLabelRecordBanks. */
int ft_app_initialize_track_label_record_banks(void)
{
    long configuration_version = 0;
    long bank_byte_offset;
    unsigned long entry_byte_offset;
    unsigned long configuration_word_index;
    unsigned long *selection_cursor;
    unsigned long menu_object_address;
    unsigned char initialized_groups;

    /* Inside each initialised group the field assignments are written in
     * the order that reproduces the measured MSVC 4.2 store schedule and
     * constant registers (search on the routine distance, 2026-10-19);
     * the natural field order compiles to different registers there. */
    /* Track-label bank 0. */
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* record 0 */
        g_menu_en_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_en_track_moosejaw_falls_captions[0].x = -126;
        g_menu_en_track_moosejaw_falls_captions[0].y = -37;
        g_menu_en_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_en_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_en_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_en_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_en_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_en_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_en_track_moosejaw_falls_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_en_track_moosejaw_falls_captions[1].x = -126;
        g_menu_en_track_moosejaw_falls_captions[1].y = -37;
        g_menu_en_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_en_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_en_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_en_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_en_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_en_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_en_track_moosejaw_falls_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_en_track_moosejaw_falls_captions[2].x = -126;
        g_menu_en_track_moosejaw_falls_captions[2].y = -37;
        g_menu_en_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_en_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_en_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_en_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_en_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_en_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_en_track_moosejaw_falls_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_en_track_moosejaw_falls_captions[3].x = -126;
        g_menu_en_track_moosejaw_falls_captions[3].y = -37;
        g_menu_en_track_moosejaw_falls_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        /* record 0 */
        g_menu_en_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_en_track_gold_rush_captions[0].x = -126;
        g_menu_en_track_gold_rush_captions[0].y = -18;
        g_menu_en_track_gold_rush_captions[0].font_index = 1;
        g_menu_en_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_en_track_gold_rush_captions[1].image_x = -142;
        g_menu_en_track_gold_rush_captions[1].image_y = -18;
        g_menu_en_track_gold_rush_captions[1].image_width = 16;
        g_menu_en_track_gold_rush_captions[1].image_height = 16;
        g_menu_en_track_gold_rush_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_en_track_gold_rush_captions[1].x = -126;
        g_menu_en_track_gold_rush_captions[1].y = -18;
        g_menu_en_track_gold_rush_captions[1].font_index = 0;
        g_menu_en_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_en_track_gold_rush_captions[2].image_x = -142;
        g_menu_en_track_gold_rush_captions[2].image_y = -18;
        g_menu_en_track_gold_rush_captions[2].image_width = 16;
        g_menu_en_track_gold_rush_captions[2].image_height = 16;
        g_menu_en_track_gold_rush_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_en_track_gold_rush_captions[2].x = -126;
        g_menu_en_track_gold_rush_captions[2].y = -18;
        g_menu_en_track_gold_rush_captions[2].font_index = 4;
        g_menu_en_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_en_track_gold_rush_captions[3].image_x = -142;
        g_menu_en_track_gold_rush_captions[3].image_y = -18;
        g_menu_en_track_gold_rush_captions[3].image_width = 16;
        g_menu_en_track_gold_rush_captions[3].image_height = 16;
        g_menu_en_track_gold_rush_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_en_track_gold_rush_captions[3].x = -126;
        g_menu_en_track_gold_rush_captions[3].y = -18;
        g_menu_en_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_en_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_en_track_snake_island_captions[0].x = -126;
        g_menu_en_track_snake_island_captions[0].y = 1;
        g_menu_en_track_snake_island_captions[0].font_index = 1;
        g_menu_en_track_snake_island_captions[1].image_pixels = 0;
        g_menu_en_track_snake_island_captions[1].image_x = -142;
        g_menu_en_track_snake_island_captions[1].image_y = 1;
        g_menu_en_track_snake_island_captions[1].image_width = 16;
        g_menu_en_track_snake_island_captions[1].image_height = 16;
        g_menu_en_track_snake_island_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_en_track_snake_island_captions[1].x = -126;
        g_menu_en_track_snake_island_captions[1].y = 1;
        g_menu_en_track_snake_island_captions[1].font_index = 0;
        g_menu_en_track_snake_island_captions[2].image_pixels = 0;
        g_menu_en_track_snake_island_captions[2].image_x = -142;
        g_menu_en_track_snake_island_captions[2].image_y = 1;
        g_menu_en_track_snake_island_captions[2].image_width = 16;
        g_menu_en_track_snake_island_captions[2].image_height = 16;
        g_menu_en_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_en_track_snake_island_captions[2].x = -126;
        g_menu_en_track_snake_island_captions[2].y = 1;
        g_menu_en_track_snake_island_captions[2].font_index = 4;
        g_menu_en_track_snake_island_captions[3].image_pixels = 0;
        g_menu_en_track_snake_island_captions[3].image_x = -142;
        g_menu_en_track_snake_island_captions[3].image_y = 1;
        g_menu_en_track_snake_island_captions[3].image_width = 16;
        g_menu_en_track_snake_island_captions[3].image_height = 16;
        g_menu_en_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_en_track_snake_island_captions[3].x = -126;
        g_menu_en_track_snake_island_captions[3].y = 1;
        g_menu_en_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        g_menu_en_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_en_track_lost_ruins_captions[0].x = -126;
        g_menu_en_track_lost_ruins_captions[0].y = 20;
        g_menu_en_track_lost_ruins_captions[1].x = -126;
        g_menu_en_track_lost_ruins_captions[1].image_y = 20;
        g_menu_en_track_lost_ruins_captions[1].image_width = 16;
        g_menu_en_track_lost_ruins_captions[1].image_pitch = 128;
        g_menu_en_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_en_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_en_track_lost_ruins_captions[0].font_index = 1;
        g_menu_en_track_lost_ruins_captions[1].image_height = 16;
        g_menu_en_track_lost_ruins_captions[1].image_x = -142;
        g_menu_en_track_lost_ruins_captions[1].y = 20;
        g_menu_en_track_lost_ruins_captions[1].font_index = 0;
        g_menu_en_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_en_track_lost_ruins_captions[2].image_x = -142;
        g_menu_en_track_lost_ruins_captions[2].image_y = 20;
        g_menu_en_track_lost_ruins_captions[2].image_width = 16;
        g_menu_en_track_lost_ruins_captions[2].image_height = 16;
        g_menu_en_track_lost_ruins_captions[2].image_pitch = 128;
        g_menu_en_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_en_track_lost_ruins_captions[2].x = -126;
        g_menu_en_track_lost_ruins_captions[2].y = 20;
        g_menu_en_track_lost_ruins_captions[2].font_index = 4;
        g_menu_en_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_en_track_lost_ruins_captions[3].image_x = -142;
        g_menu_en_track_lost_ruins_captions[3].image_y = 20;
        g_menu_en_track_lost_ruins_captions[3].image_width = 16;
        g_menu_en_track_lost_ruins_captions[3].image_height = 16;
        g_menu_en_track_lost_ruins_captions[3].image_pitch = 128;
        g_menu_en_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_en_track_lost_ruins_captions[3].x = -126;
        g_menu_en_track_lost_ruins_captions[3].y = 20;
        g_menu_en_track_lost_ruins_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        /* record 0 */
        g_menu_en_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_en_track_yodel_peaks_captions[0].x = -126;
        g_menu_en_track_yodel_peaks_captions[0].y = 39;
        g_menu_en_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_en_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_en_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_en_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_en_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_en_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_en_track_yodel_peaks_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_en_track_yodel_peaks_captions[1].x = -126;
        g_menu_en_track_yodel_peaks_captions[1].y = 39;
        g_menu_en_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_en_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_en_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_en_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_en_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_en_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_en_track_yodel_peaks_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_en_track_yodel_peaks_captions[2].x = -126;
        g_menu_en_track_yodel_peaks_captions[2].y = 39;
        g_menu_en_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_en_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_en_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_en_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_en_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_en_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_en_track_yodel_peaks_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_en_track_yodel_peaks_captions[3].x = -126;
        g_menu_en_track_yodel_peaks_captions[3].y = 39;
        g_menu_en_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        /* record 0 */
        g_menu_en_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_en_track_cape_thor_captions[0].x = -126;
        g_menu_en_track_cape_thor_captions[0].y = 58;
        g_menu_en_track_cape_thor_captions[0].font_index = 1;
        g_menu_en_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_en_track_cape_thor_captions[1].image_x = -142;
        g_menu_en_track_cape_thor_captions[1].image_y = 58;
        g_menu_en_track_cape_thor_captions[1].image_width = 16;
        g_menu_en_track_cape_thor_captions[1].image_height = 16;
        g_menu_en_track_cape_thor_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_en_track_cape_thor_captions[1].x = -126;
        g_menu_en_track_cape_thor_captions[1].y = 58;
        g_menu_en_track_cape_thor_captions[1].font_index = 0;
        g_menu_en_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_en_track_cape_thor_captions[2].image_x = -142;
        g_menu_en_track_cape_thor_captions[2].image_y = 58;
        g_menu_en_track_cape_thor_captions[2].image_width = 16;
        g_menu_en_track_cape_thor_captions[2].image_height = 16;
        g_menu_en_track_cape_thor_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_en_track_cape_thor_captions[2].x = -126;
        g_menu_en_track_cape_thor_captions[2].y = 58;
        g_menu_en_track_cape_thor_captions[2].font_index = 4;
        g_menu_en_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_en_track_cape_thor_captions[3].image_x = -142;
        g_menu_en_track_cape_thor_captions[3].image_y = 58;
        g_menu_en_track_cape_thor_captions[3].image_width = 16;
        g_menu_en_track_cape_thor_captions[3].image_height = 16;
        g_menu_en_track_cape_thor_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_en_track_cape_thor_captions[3].x = -126;
        g_menu_en_track_cape_thor_captions[3].y = 58;
        g_menu_en_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        /* record 0 */
        g_menu_en_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_en_track_tokyo_bullet_captions[0].x = -126;
        g_menu_en_track_tokyo_bullet_captions[0].y = 77;
        g_menu_en_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_en_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_en_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_en_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_en_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_en_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_en_track_tokyo_bullet_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_en_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_en_track_tokyo_bullet_captions[1].x = -126;
        g_menu_en_track_tokyo_bullet_captions[1].y = 77;
        g_menu_en_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_en_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_en_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_en_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_en_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_en_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_en_track_tokyo_bullet_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_en_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_en_track_tokyo_bullet_captions[2].x = -126;
        g_menu_en_track_tokyo_bullet_captions[2].y = 77;
        g_menu_en_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_en_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_en_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_en_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_en_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_en_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_en_track_tokyo_bullet_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_en_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_en_track_tokyo_bullet_captions[3].x = -126;
        g_menu_en_track_tokyo_bullet_captions[3].y = 77;
        g_menu_en_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_en_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_en_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_en_best_times_track_captions[2].text = g_menu_track_display_names[7];
        g_menu_en_best_times_track_captions[2].x = -40;
        g_menu_en_best_times_track_captions[2].y = -67;
        g_menu_en_best_times_track_captions[2].font_index = 3;
        g_menu_en_best_times_track_captions[3].image_pixels = 0;
        g_menu_en_best_times_track_captions[3].image_x = -56;
        g_menu_en_best_times_track_captions[3].image_y = -67;
        g_menu_en_best_times_track_captions[3].image_width = 16;
        g_menu_en_best_times_track_captions[3].image_height = 16;
        g_menu_en_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_en_best_times_track_captions[3].text = g_menu_track_display_names[7];
        g_menu_en_best_times_track_captions[3].x = -40;
        g_menu_en_best_times_track_captions[3].y = -67;
        g_menu_en_best_times_track_captions[3].font_index = 2;
        g_menu_en_best_times_track_captions[4].image_pixels = 0;
        g_menu_en_best_times_track_captions[4].image_x = -56;
        g_menu_en_best_times_track_captions[4].image_y = -67;
        g_menu_en_best_times_track_captions[4].image_width = 16;
        g_menu_en_best_times_track_captions[4].image_height = 16;
        g_menu_en_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_en_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_en_best_times_track_captions[4].x = -40;
        g_menu_en_best_times_track_captions[4].y = -67;
        g_menu_en_best_times_track_captions[4].font_index = 3;
        g_menu_en_best_times_track_captions[5].image_pixels = 0;
        g_menu_en_best_times_track_captions[5].image_x = -56;
        g_menu_en_best_times_track_captions[5].image_y = -67;
        g_menu_en_best_times_track_captions[5].image_width = 16;
        g_menu_en_best_times_track_captions[5].image_height = 16;
        g_menu_en_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_en_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_en_best_times_track_captions[5].x = -40;
        g_menu_en_best_times_track_captions[5].y = -67;
        g_menu_en_best_times_track_captions[5].font_index = 2;
        g_menu_en_best_times_track_captions[6].image_pixels = 0;
        g_menu_en_best_times_track_captions[6].image_x = -56;
        g_menu_en_best_times_track_captions[6].image_y = -67;
        g_menu_en_best_times_track_captions[6].image_width = 16;
        g_menu_en_best_times_track_captions[6].image_height = 16;
        g_menu_en_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_en_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_en_best_times_track_captions[6].x = -40;
        g_menu_en_best_times_track_captions[6].y = -67;
        g_menu_en_best_times_track_captions[6].font_index = 3;
        g_menu_en_best_times_track_captions[7].image_pixels = 0;
        g_menu_en_best_times_track_captions[7].image_x = -56;
        g_menu_en_best_times_track_captions[7].image_y = -67;
        g_menu_en_best_times_track_captions[7].image_width = 16;
        g_menu_en_best_times_track_captions[7].image_height = 16;
        g_menu_en_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_en_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_en_best_times_track_captions[7].x = -40;
        g_menu_en_best_times_track_captions[7].y = -67;
        g_menu_en_best_times_track_captions[7].font_index = 2;
        g_menu_en_best_times_track_captions[8].image_pixels = 0;
        g_menu_en_best_times_track_captions[8].image_x = -56;
        g_menu_en_best_times_track_captions[8].image_y = -67;
        g_menu_en_best_times_track_captions[8].image_width = 16;
        g_menu_en_best_times_track_captions[8].image_height = 16;
        g_menu_en_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_en_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_en_best_times_track_captions[8].x = -40;
        g_menu_en_best_times_track_captions[8].y = -67;
        g_menu_en_best_times_track_captions[8].font_index = 3;
        g_menu_en_best_times_track_captions[9].image_pixels = 0;
        g_menu_en_best_times_track_captions[9].image_x = -56;
        g_menu_en_best_times_track_captions[9].image_y = -67;
        g_menu_en_best_times_track_captions[9].image_width = 16;
        g_menu_en_best_times_track_captions[9].image_height = 16;
        g_menu_en_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_en_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_en_best_times_track_captions[9].x = -40;
        g_menu_en_best_times_track_captions[9].y = -67;
        g_menu_en_best_times_track_captions[9].font_index = 2;
        g_menu_en_best_times_track_captions[10].image_pixels = 0;
        g_menu_en_best_times_track_captions[10].image_x = -56;
        g_menu_en_best_times_track_captions[10].image_y = -67;
        g_menu_en_best_times_track_captions[10].image_width = 16;
        g_menu_en_best_times_track_captions[10].image_height = 16;
        g_menu_en_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_en_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_en_best_times_track_captions[10].x = -40;
        g_menu_en_best_times_track_captions[10].y = -67;
        g_menu_en_best_times_track_captions[10].font_index = 3;
        g_menu_en_best_times_track_captions[11].image_pixels = 0;
        g_menu_en_best_times_track_captions[11].image_x = -56;
        g_menu_en_best_times_track_captions[11].image_y = -67;
        g_menu_en_best_times_track_captions[11].image_width = 16;
        g_menu_en_best_times_track_captions[11].image_height = 16;
        g_menu_en_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_en_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_en_best_times_track_captions[11].x = -40;
        g_menu_en_best_times_track_captions[11].y = -67;
        g_menu_en_best_times_track_captions[11].font_index = 2;
        g_menu_en_best_times_track_captions[12].image_pixels = 0;
        g_menu_en_best_times_track_captions[12].image_x = -56;
        g_menu_en_best_times_track_captions[12].image_y = -67;
        g_menu_en_best_times_track_captions[12].image_width = 16;
        g_menu_en_best_times_track_captions[12].image_height = 16;
        g_menu_en_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_en_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_en_best_times_track_captions[12].x = -40;
        g_menu_en_best_times_track_captions[12].y = -67;
        g_menu_en_best_times_track_captions[12].font_index = 3;
        g_menu_en_best_times_track_captions[13].image_pixels = 0;
        g_menu_en_best_times_track_captions[13].image_x = -56;
        g_menu_en_best_times_track_captions[13].image_y = -67;
        g_menu_en_best_times_track_captions[13].image_width = 16;
        g_menu_en_best_times_track_captions[13].image_height = 16;
        g_menu_en_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_en_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_en_best_times_track_captions[13].x = -40;
        g_menu_en_best_times_track_captions[13].y = -67;
        g_menu_en_best_times_track_captions[13].font_index = 2;
        g_menu_en_best_times_track_captions[14].image_pixels = 0;
        g_menu_en_best_times_track_captions[14].image_x = -56;
        g_menu_en_best_times_track_captions[14].image_y = -67;
        g_menu_en_best_times_track_captions[14].image_width = 16;
        g_menu_en_best_times_track_captions[14].image_height = 16;
        g_menu_en_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_en_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_en_best_times_track_captions[14].x = -40;
        g_menu_en_best_times_track_captions[14].y = -67;
        g_menu_en_best_times_track_captions[14].font_index = 3;
        g_menu_en_best_times_track_captions[15].image_pixels = 0;
        g_menu_en_best_times_track_captions[15].image_x = -56;
        g_menu_en_best_times_track_captions[15].image_y = -67;
        g_menu_en_best_times_track_captions[15].image_width = 16;
        g_menu_en_best_times_track_captions[15].image_height = 16;
        g_menu_en_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_en_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_en_best_times_track_captions[15].x = -40;
        g_menu_en_best_times_track_captions[15].y = -67;
        g_menu_en_best_times_track_captions[15].font_index = 2;
    }

    /* Track-label bank 1. */
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* record 0 */
        g_menu_de_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_de_track_moosejaw_falls_captions[0].x = -126;
        g_menu_de_track_moosejaw_falls_captions[0].y = -37;
        g_menu_de_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_de_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_de_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_de_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_de_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_de_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_de_track_moosejaw_falls_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_de_track_moosejaw_falls_captions[1].x = -126;
        g_menu_de_track_moosejaw_falls_captions[1].y = -37;
        g_menu_de_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_de_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_de_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_de_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_de_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_de_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_de_track_moosejaw_falls_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_de_track_moosejaw_falls_captions[2].x = -126;
        g_menu_de_track_moosejaw_falls_captions[2].y = -37;
        g_menu_de_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_de_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_de_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_de_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_de_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_de_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_de_track_moosejaw_falls_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_de_track_moosejaw_falls_captions[3].x = -126;
        g_menu_de_track_moosejaw_falls_captions[3].y = -37;
        g_menu_de_track_moosejaw_falls_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        /* record 0 */
        g_menu_de_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_de_track_gold_rush_captions[0].x = -126;
        g_menu_de_track_gold_rush_captions[0].y = -18;
        g_menu_de_track_gold_rush_captions[0].font_index = 1;
        g_menu_de_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_de_track_gold_rush_captions[1].image_x = -142;
        g_menu_de_track_gold_rush_captions[1].image_y = -18;
        g_menu_de_track_gold_rush_captions[1].image_width = 16;
        g_menu_de_track_gold_rush_captions[1].image_height = 16;
        g_menu_de_track_gold_rush_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_de_track_gold_rush_captions[1].x = -126;
        g_menu_de_track_gold_rush_captions[1].y = -18;
        g_menu_de_track_gold_rush_captions[1].font_index = 0;
        g_menu_de_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_de_track_gold_rush_captions[2].image_x = -142;
        g_menu_de_track_gold_rush_captions[2].image_y = -18;
        g_menu_de_track_gold_rush_captions[2].image_width = 16;
        g_menu_de_track_gold_rush_captions[2].image_height = 16;
        g_menu_de_track_gold_rush_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_de_track_gold_rush_captions[2].x = -126;
        g_menu_de_track_gold_rush_captions[2].y = -18;
        g_menu_de_track_gold_rush_captions[2].font_index = 4;
        g_menu_de_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_de_track_gold_rush_captions[3].image_x = -142;
        g_menu_de_track_gold_rush_captions[3].image_y = -18;
        g_menu_de_track_gold_rush_captions[3].image_width = 16;
        g_menu_de_track_gold_rush_captions[3].image_height = 16;
        g_menu_de_track_gold_rush_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_de_track_gold_rush_captions[3].x = -126;
        g_menu_de_track_gold_rush_captions[3].y = -18;
        g_menu_de_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_de_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_de_track_snake_island_captions[0].x = -126;
        g_menu_de_track_snake_island_captions[0].y = 1;
        g_menu_de_track_snake_island_captions[0].font_index = 1;
        g_menu_de_track_snake_island_captions[1].image_pixels = 0;
        g_menu_de_track_snake_island_captions[1].image_x = -142;
        g_menu_de_track_snake_island_captions[1].image_y = 1;
        g_menu_de_track_snake_island_captions[1].image_width = 16;
        g_menu_de_track_snake_island_captions[1].image_height = 16;
        g_menu_de_track_snake_island_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_de_track_snake_island_captions[1].x = -126;
        g_menu_de_track_snake_island_captions[1].y = 1;
        g_menu_de_track_snake_island_captions[1].font_index = 0;
        g_menu_de_track_snake_island_captions[2].image_pixels = 0;
        g_menu_de_track_snake_island_captions[2].image_x = -142;
        g_menu_de_track_snake_island_captions[2].image_y = 1;
        g_menu_de_track_snake_island_captions[2].image_width = 16;
        g_menu_de_track_snake_island_captions[2].image_height = 16;
        g_menu_de_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_de_track_snake_island_captions[2].x = -126;
        g_menu_de_track_snake_island_captions[2].y = 1;
        g_menu_de_track_snake_island_captions[2].font_index = 4;
        g_menu_de_track_snake_island_captions[3].image_pixels = 0;
        g_menu_de_track_snake_island_captions[3].image_x = -142;
        g_menu_de_track_snake_island_captions[3].image_y = 1;
        g_menu_de_track_snake_island_captions[3].image_width = 16;
        g_menu_de_track_snake_island_captions[3].image_height = 16;
        g_menu_de_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_de_track_snake_island_captions[3].x = -126;
        g_menu_de_track_snake_island_captions[3].y = 1;
        g_menu_de_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        /* record 0 */
        g_menu_de_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_de_track_lost_ruins_captions[0].x = -126;
        g_menu_de_track_lost_ruins_captions[0].y = 20;
        g_menu_de_track_lost_ruins_captions[0].font_index = 1;
        g_menu_de_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_de_track_lost_ruins_captions[1].image_x = -142;
        g_menu_de_track_lost_ruins_captions[1].image_y = 20;
        g_menu_de_track_lost_ruins_captions[1].image_width = 16;
        g_menu_de_track_lost_ruins_captions[1].image_height = 16;
        g_menu_de_track_lost_ruins_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_de_track_lost_ruins_captions[1].x = -126;
        g_menu_de_track_lost_ruins_captions[1].y = 20;
        g_menu_de_track_lost_ruins_captions[1].font_index = 0;
        g_menu_de_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_de_track_lost_ruins_captions[2].image_x = -142;
        g_menu_de_track_lost_ruins_captions[2].image_y = 20;
        g_menu_de_track_lost_ruins_captions[2].image_width = 16;
        g_menu_de_track_lost_ruins_captions[2].image_height = 16;
        g_menu_de_track_lost_ruins_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_de_track_lost_ruins_captions[2].x = -126;
        g_menu_de_track_lost_ruins_captions[2].y = 20;
        g_menu_de_track_lost_ruins_captions[2].font_index = 4;
        g_menu_de_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_de_track_lost_ruins_captions[3].image_x = -142;
        g_menu_de_track_lost_ruins_captions[3].image_y = 20;
        g_menu_de_track_lost_ruins_captions[3].image_width = 16;
        g_menu_de_track_lost_ruins_captions[3].image_height = 16;
        g_menu_de_track_lost_ruins_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_de_track_lost_ruins_captions[3].x = -126;
        g_menu_de_track_lost_ruins_captions[3].y = 20;
        g_menu_de_track_lost_ruins_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        g_menu_de_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_de_track_yodel_peaks_captions[0].x = -126;
        g_menu_de_track_yodel_peaks_captions[0].y = 39;
        g_menu_de_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_de_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_de_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_de_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_de_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_de_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_de_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_de_track_yodel_peaks_captions[1].image_pitch = 128;
        g_menu_de_track_yodel_peaks_captions[1].x = -126;
        g_menu_de_track_yodel_peaks_captions[1].y = 39;
        g_menu_de_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_de_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_de_track_yodel_peaks_captions[2].image_pitch = 128;
        g_menu_de_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_de_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_de_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_de_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_de_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_de_track_yodel_peaks_captions[2].x = -126;
        g_menu_de_track_yodel_peaks_captions[2].y = 39;
        g_menu_de_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_de_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_de_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_de_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_de_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_de_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_de_track_yodel_peaks_captions[3].image_pitch = 128;
        g_menu_de_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_de_track_yodel_peaks_captions[3].x = -126;
        g_menu_de_track_yodel_peaks_captions[3].y = 39;
        g_menu_de_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        /* record 0 */
        g_menu_de_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_de_track_cape_thor_captions[0].x = -126;
        g_menu_de_track_cape_thor_captions[0].y = 58;
        g_menu_de_track_cape_thor_captions[0].font_index = 1;
        g_menu_de_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_de_track_cape_thor_captions[1].image_x = -142;
        g_menu_de_track_cape_thor_captions[1].image_y = 58;
        g_menu_de_track_cape_thor_captions[1].image_width = 16;
        g_menu_de_track_cape_thor_captions[1].image_height = 16;
        g_menu_de_track_cape_thor_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_de_track_cape_thor_captions[1].x = -126;
        g_menu_de_track_cape_thor_captions[1].y = 58;
        g_menu_de_track_cape_thor_captions[1].font_index = 0;
        g_menu_de_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_de_track_cape_thor_captions[2].image_x = -142;
        g_menu_de_track_cape_thor_captions[2].image_y = 58;
        g_menu_de_track_cape_thor_captions[2].image_width = 16;
        g_menu_de_track_cape_thor_captions[2].image_height = 16;
        g_menu_de_track_cape_thor_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_de_track_cape_thor_captions[2].x = -126;
        g_menu_de_track_cape_thor_captions[2].y = 58;
        g_menu_de_track_cape_thor_captions[2].font_index = 4;
        g_menu_de_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_de_track_cape_thor_captions[3].image_x = -142;
        g_menu_de_track_cape_thor_captions[3].image_y = 58;
        g_menu_de_track_cape_thor_captions[3].image_width = 16;
        g_menu_de_track_cape_thor_captions[3].image_height = 16;
        g_menu_de_track_cape_thor_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_de_track_cape_thor_captions[3].x = -126;
        g_menu_de_track_cape_thor_captions[3].y = 58;
        g_menu_de_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        /* record 0 */
        g_menu_de_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_de_track_tokyo_bullet_captions[0].x = -126;
        g_menu_de_track_tokyo_bullet_captions[0].y = 77;
        g_menu_de_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_de_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_de_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_de_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_de_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_de_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_de_track_tokyo_bullet_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_de_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_de_track_tokyo_bullet_captions[1].x = -126;
        g_menu_de_track_tokyo_bullet_captions[1].y = 77;
        g_menu_de_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_de_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_de_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_de_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_de_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_de_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_de_track_tokyo_bullet_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_de_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_de_track_tokyo_bullet_captions[2].x = -126;
        g_menu_de_track_tokyo_bullet_captions[2].y = 77;
        g_menu_de_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_de_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_de_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_de_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_de_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_de_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_de_track_tokyo_bullet_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_de_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_de_track_tokyo_bullet_captions[3].x = -126;
        g_menu_de_track_tokyo_bullet_captions[3].y = 77;
        g_menu_de_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_de_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_de_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_de_best_times_track_captions[2].text = g_menu_track_display_names[0];
        g_menu_de_best_times_track_captions[2].x = -18;
        g_menu_de_best_times_track_captions[2].y = -67;
        g_menu_de_best_times_track_captions[2].font_index = 3;
        g_menu_de_best_times_track_captions[3].image_pixels = 0;
        g_menu_de_best_times_track_captions[3].image_x = -34;
        g_menu_de_best_times_track_captions[3].image_y = -67;
        g_menu_de_best_times_track_captions[3].image_width = 16;
        g_menu_de_best_times_track_captions[3].image_height = 16;
        g_menu_de_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_de_best_times_track_captions[3].text = g_menu_track_display_names[0];
        g_menu_de_best_times_track_captions[3].x = -18;
        g_menu_de_best_times_track_captions[3].y = -67;
        g_menu_de_best_times_track_captions[3].font_index = 2;
        g_menu_de_best_times_track_captions[4].image_pixels = 0;
        g_menu_de_best_times_track_captions[4].image_x = -34;
        g_menu_de_best_times_track_captions[4].image_y = -67;
        g_menu_de_best_times_track_captions[4].image_width = 16;
        g_menu_de_best_times_track_captions[4].image_height = 16;
        g_menu_de_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_de_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_de_best_times_track_captions[4].x = -18;
        g_menu_de_best_times_track_captions[4].y = -67;
        g_menu_de_best_times_track_captions[4].font_index = 3;
        g_menu_de_best_times_track_captions[5].image_pixels = 0;
        g_menu_de_best_times_track_captions[5].image_x = -34;
        g_menu_de_best_times_track_captions[5].image_y = -67;
        g_menu_de_best_times_track_captions[5].image_width = 16;
        g_menu_de_best_times_track_captions[5].image_height = 16;
        g_menu_de_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_de_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_de_best_times_track_captions[5].x = -18;
        g_menu_de_best_times_track_captions[5].y = -67;
        g_menu_de_best_times_track_captions[5].font_index = 2;
        g_menu_de_best_times_track_captions[6].image_pixels = 0;
        g_menu_de_best_times_track_captions[6].image_x = -34;
        g_menu_de_best_times_track_captions[6].image_y = -67;
        g_menu_de_best_times_track_captions[6].image_width = 16;
        g_menu_de_best_times_track_captions[6].image_height = 16;
        g_menu_de_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_de_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_de_best_times_track_captions[6].x = -18;
        g_menu_de_best_times_track_captions[6].y = -67;
        g_menu_de_best_times_track_captions[6].font_index = 3;
        g_menu_de_best_times_track_captions[7].image_pixels = 0;
        g_menu_de_best_times_track_captions[7].image_x = -34;
        g_menu_de_best_times_track_captions[7].image_y = -67;
        g_menu_de_best_times_track_captions[7].image_width = 16;
        g_menu_de_best_times_track_captions[7].image_height = 16;
        g_menu_de_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_de_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_de_best_times_track_captions[7].x = -18;
        g_menu_de_best_times_track_captions[7].y = -67;
        g_menu_de_best_times_track_captions[7].font_index = 2;
        g_menu_de_best_times_track_captions[8].image_pixels = 0;
        g_menu_de_best_times_track_captions[8].image_x = -34;
        g_menu_de_best_times_track_captions[8].image_y = -67;
        g_menu_de_best_times_track_captions[8].image_width = 16;
        g_menu_de_best_times_track_captions[8].image_height = 16;
        g_menu_de_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_de_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_de_best_times_track_captions[8].x = -18;
        g_menu_de_best_times_track_captions[8].y = -67;
        g_menu_de_best_times_track_captions[8].font_index = 3;
        g_menu_de_best_times_track_captions[9].image_pixels = 0;
        g_menu_de_best_times_track_captions[9].image_x = -34;
        g_menu_de_best_times_track_captions[9].image_y = -67;
        g_menu_de_best_times_track_captions[9].image_width = 16;
        g_menu_de_best_times_track_captions[9].image_height = 16;
        g_menu_de_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_de_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_de_best_times_track_captions[9].x = -18;
        g_menu_de_best_times_track_captions[9].y = -67;
        g_menu_de_best_times_track_captions[9].font_index = 2;
        g_menu_de_best_times_track_captions[10].image_pixels = 0;
        g_menu_de_best_times_track_captions[10].image_x = -34;
        g_menu_de_best_times_track_captions[10].image_y = -67;
        g_menu_de_best_times_track_captions[10].image_width = 16;
        g_menu_de_best_times_track_captions[10].image_height = 16;
        g_menu_de_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_de_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_de_best_times_track_captions[10].x = -18;
        g_menu_de_best_times_track_captions[10].y = -67;
        g_menu_de_best_times_track_captions[10].font_index = 3;
        g_menu_de_best_times_track_captions[11].image_pixels = 0;
        g_menu_de_best_times_track_captions[11].image_x = -34;
        g_menu_de_best_times_track_captions[11].image_y = -67;
        g_menu_de_best_times_track_captions[11].image_width = 16;
        g_menu_de_best_times_track_captions[11].image_height = 16;
        g_menu_de_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_de_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_de_best_times_track_captions[11].x = -18;
        g_menu_de_best_times_track_captions[11].y = -67;
        g_menu_de_best_times_track_captions[11].font_index = 2;
        g_menu_de_best_times_track_captions[12].image_pixels = 0;
        g_menu_de_best_times_track_captions[12].image_x = -34;
        g_menu_de_best_times_track_captions[12].image_y = -67;
        g_menu_de_best_times_track_captions[12].image_width = 16;
        g_menu_de_best_times_track_captions[12].image_height = 16;
        g_menu_de_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_de_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_de_best_times_track_captions[12].x = -18;
        g_menu_de_best_times_track_captions[12].y = -67;
        g_menu_de_best_times_track_captions[12].font_index = 3;
        g_menu_de_best_times_track_captions[13].image_pixels = 0;
        g_menu_de_best_times_track_captions[13].image_x = -34;
        g_menu_de_best_times_track_captions[13].image_y = -67;
        g_menu_de_best_times_track_captions[13].image_width = 16;
        g_menu_de_best_times_track_captions[13].image_height = 16;
        g_menu_de_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_de_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_de_best_times_track_captions[13].x = -18;
        g_menu_de_best_times_track_captions[13].y = -67;
        g_menu_de_best_times_track_captions[13].font_index = 2;
        g_menu_de_best_times_track_captions[14].image_pixels = 0;
        g_menu_de_best_times_track_captions[14].image_x = -34;
        g_menu_de_best_times_track_captions[14].image_y = -67;
        g_menu_de_best_times_track_captions[14].image_width = 16;
        g_menu_de_best_times_track_captions[14].image_height = 16;
        g_menu_de_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_de_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_de_best_times_track_captions[14].x = -18;
        g_menu_de_best_times_track_captions[14].y = -67;
        g_menu_de_best_times_track_captions[14].font_index = 3;
        g_menu_de_best_times_track_captions[15].image_pixels = 0;
        g_menu_de_best_times_track_captions[15].image_x = -34;
        g_menu_de_best_times_track_captions[15].image_y = -67;
        g_menu_de_best_times_track_captions[15].image_width = 16;
        g_menu_de_best_times_track_captions[15].image_height = 16;
        g_menu_de_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_de_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_de_best_times_track_captions[15].x = -18;
        g_menu_de_best_times_track_captions[15].y = -67;
        g_menu_de_best_times_track_captions[15].font_index = 2;
    }

    /* Track-label bank 2. */
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* Store order measured against the original /G5 scheduling of this group. */
        g_menu_it_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_it_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_it_track_moosejaw_falls_captions[0].y = -37;
        g_menu_it_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_it_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_it_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_it_track_moosejaw_falls_captions[1].image_pitch = 128;
        g_menu_it_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_it_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_it_track_moosejaw_falls_captions[0].x = -126;
        g_menu_it_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_it_track_moosejaw_falls_captions[1].x = -126;
        g_menu_it_track_moosejaw_falls_captions[1].y = -37;
        g_menu_it_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_it_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_it_track_moosejaw_falls_captions[2].image_pitch = 128;
        g_menu_it_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_it_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_it_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_it_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_it_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_it_track_moosejaw_falls_captions[2].x = -126;
        g_menu_it_track_moosejaw_falls_captions[2].y = -37;
        g_menu_it_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_it_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_it_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_it_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_it_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_it_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_it_track_moosejaw_falls_captions[3].image_pitch = 128;
        g_menu_it_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_it_track_moosejaw_falls_captions[3].x = -126;
        g_menu_it_track_moosejaw_falls_captions[3].font_index = 4;
        g_menu_it_track_moosejaw_falls_captions[3].y = -37;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        /* record 0 */
        g_menu_it_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_it_track_gold_rush_captions[0].x = -126;
        g_menu_it_track_gold_rush_captions[0].y = -18;
        g_menu_it_track_gold_rush_captions[0].font_index = 1;
        g_menu_it_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_it_track_gold_rush_captions[1].image_x = -142;
        g_menu_it_track_gold_rush_captions[1].image_y = -18;
        g_menu_it_track_gold_rush_captions[1].image_width = 16;
        g_menu_it_track_gold_rush_captions[1].image_height = 16;
        g_menu_it_track_gold_rush_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_it_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_it_track_gold_rush_captions[1].x = -126;
        g_menu_it_track_gold_rush_captions[1].y = -18;
        g_menu_it_track_gold_rush_captions[1].font_index = 0;
        g_menu_it_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_it_track_gold_rush_captions[2].image_x = -142;
        g_menu_it_track_gold_rush_captions[2].image_y = -18;
        g_menu_it_track_gold_rush_captions[2].image_width = 16;
        g_menu_it_track_gold_rush_captions[2].image_height = 16;
        g_menu_it_track_gold_rush_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_it_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_it_track_gold_rush_captions[2].x = -126;
        g_menu_it_track_gold_rush_captions[2].y = -18;
        g_menu_it_track_gold_rush_captions[2].font_index = 4;
        g_menu_it_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_it_track_gold_rush_captions[3].image_x = -142;
        g_menu_it_track_gold_rush_captions[3].image_y = -18;
        g_menu_it_track_gold_rush_captions[3].image_width = 16;
        g_menu_it_track_gold_rush_captions[3].image_height = 16;
        g_menu_it_track_gold_rush_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_it_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_it_track_gold_rush_captions[3].x = -126;
        g_menu_it_track_gold_rush_captions[3].y = -18;
        g_menu_it_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_it_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_it_track_snake_island_captions[0].x = -126;
        g_menu_it_track_snake_island_captions[0].y = 1;
        g_menu_it_track_snake_island_captions[0].font_index = 1;
        g_menu_it_track_snake_island_captions[1].image_pixels = 0;
        g_menu_it_track_snake_island_captions[1].image_x = -142;
        g_menu_it_track_snake_island_captions[1].image_y = 1;
        g_menu_it_track_snake_island_captions[1].image_width = 16;
        g_menu_it_track_snake_island_captions[1].image_height = 16;
        g_menu_it_track_snake_island_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_it_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_it_track_snake_island_captions[1].x = -126;
        g_menu_it_track_snake_island_captions[1].y = 1;
        g_menu_it_track_snake_island_captions[1].font_index = 0;
        g_menu_it_track_snake_island_captions[2].image_pixels = 0;
        g_menu_it_track_snake_island_captions[2].image_x = -142;
        g_menu_it_track_snake_island_captions[2].image_y = 1;
        g_menu_it_track_snake_island_captions[2].image_width = 16;
        g_menu_it_track_snake_island_captions[2].image_height = 16;
        g_menu_it_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_it_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_it_track_snake_island_captions[2].x = -126;
        g_menu_it_track_snake_island_captions[2].y = 1;
        g_menu_it_track_snake_island_captions[2].font_index = 4;
        g_menu_it_track_snake_island_captions[3].image_pixels = 0;
        g_menu_it_track_snake_island_captions[3].image_x = -142;
        g_menu_it_track_snake_island_captions[3].image_y = 1;
        g_menu_it_track_snake_island_captions[3].image_width = 16;
        g_menu_it_track_snake_island_captions[3].image_height = 16;
        g_menu_it_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_it_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_it_track_snake_island_captions[3].x = -126;
        g_menu_it_track_snake_island_captions[3].y = 1;
        g_menu_it_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        /* record 0 */
        g_menu_it_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_it_track_lost_ruins_captions[0].x = -126;
        g_menu_it_track_lost_ruins_captions[0].y = 20;
        g_menu_it_track_lost_ruins_captions[0].font_index = 1;
        g_menu_it_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_it_track_lost_ruins_captions[1].image_x = -142;
        g_menu_it_track_lost_ruins_captions[1].image_y = 20;
        g_menu_it_track_lost_ruins_captions[1].image_width = 16;
        g_menu_it_track_lost_ruins_captions[1].image_height = 16;
        g_menu_it_track_lost_ruins_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_it_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_it_track_lost_ruins_captions[1].x = -126;
        g_menu_it_track_lost_ruins_captions[1].y = 20;
        g_menu_it_track_lost_ruins_captions[1].font_index = 0;
        g_menu_it_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_it_track_lost_ruins_captions[2].image_x = -142;
        g_menu_it_track_lost_ruins_captions[2].image_y = 20;
        g_menu_it_track_lost_ruins_captions[2].image_width = 16;
        g_menu_it_track_lost_ruins_captions[2].image_height = 16;
        g_menu_it_track_lost_ruins_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_it_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_it_track_lost_ruins_captions[2].x = -126;
        g_menu_it_track_lost_ruins_captions[2].y = 20;
        g_menu_it_track_lost_ruins_captions[2].font_index = 4;
        g_menu_it_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_it_track_lost_ruins_captions[3].image_x = -142;
        g_menu_it_track_lost_ruins_captions[3].image_y = 20;
        g_menu_it_track_lost_ruins_captions[3].image_width = 16;
        g_menu_it_track_lost_ruins_captions[3].image_height = 16;
        g_menu_it_track_lost_ruins_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_it_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_it_track_lost_ruins_captions[3].x = -126;
        g_menu_it_track_lost_ruins_captions[3].y = 20;
        g_menu_it_track_lost_ruins_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        /* record 0 */
        g_menu_it_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_it_track_yodel_peaks_captions[0].x = -126;
        g_menu_it_track_yodel_peaks_captions[0].y = 39;
        g_menu_it_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_it_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_it_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_it_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_it_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_it_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_it_track_yodel_peaks_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_it_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_it_track_yodel_peaks_captions[1].x = -126;
        g_menu_it_track_yodel_peaks_captions[1].y = 39;
        g_menu_it_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_it_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_it_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_it_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_it_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_it_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_it_track_yodel_peaks_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_it_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_it_track_yodel_peaks_captions[2].x = -126;
        g_menu_it_track_yodel_peaks_captions[2].y = 39;
        g_menu_it_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_it_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_it_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_it_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_it_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_it_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_it_track_yodel_peaks_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_it_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_it_track_yodel_peaks_captions[3].x = -126;
        g_menu_it_track_yodel_peaks_captions[3].y = 39;
        g_menu_it_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        g_menu_it_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_it_track_cape_thor_captions[0].x = -126;
        g_menu_it_track_cape_thor_captions[0].y = 58;
        g_menu_it_track_cape_thor_captions[1].image_y = 58;
        g_menu_it_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_it_track_cape_thor_captions[1].image_pitch = 128;
        g_menu_it_track_cape_thor_captions[1].image_width = 16;
        g_menu_it_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_it_track_cape_thor_captions[1].x = -126;
        g_menu_it_track_cape_thor_captions[1].image_height = 16;
        g_menu_it_track_cape_thor_captions[1].image_x = -142;
        g_menu_it_track_cape_thor_captions[0].font_index = 1;
        g_menu_it_track_cape_thor_captions[1].y = 58;
        g_menu_it_track_cape_thor_captions[2].image_height = 16;
        g_menu_it_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_it_track_cape_thor_captions[2].image_x = -142;
        g_menu_it_track_cape_thor_captions[2].image_y = 58;
        g_menu_it_track_cape_thor_captions[2].image_width = 16;
        g_menu_it_track_cape_thor_captions[1].font_index = 0;
        g_menu_it_track_cape_thor_captions[2].image_pitch = 128;
        g_menu_it_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_it_track_cape_thor_captions[2].x = -126;
        g_menu_it_track_cape_thor_captions[2].y = 58;
        g_menu_it_track_cape_thor_captions[2].font_index = 4;
        g_menu_it_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_it_track_cape_thor_captions[3].image_x = -142;
        g_menu_it_track_cape_thor_captions[3].image_y = 58;
        g_menu_it_track_cape_thor_captions[3].image_width = 16;
        g_menu_it_track_cape_thor_captions[3].image_height = 16;
        g_menu_it_track_cape_thor_captions[3].image_pitch = 128;
        g_menu_it_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_it_track_cape_thor_captions[3].x = -126;
        g_menu_it_track_cape_thor_captions[3].y = 58;
        g_menu_it_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        /* record 0 */
        g_menu_it_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_it_track_tokyo_bullet_captions[0].x = -126;
        g_menu_it_track_tokyo_bullet_captions[0].y = 77;
        g_menu_it_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_it_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_it_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_it_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_it_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_it_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_it_track_tokyo_bullet_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_it_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_it_track_tokyo_bullet_captions[1].x = -126;
        g_menu_it_track_tokyo_bullet_captions[1].y = 77;
        g_menu_it_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_it_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_it_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_it_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_it_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_it_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_it_track_tokyo_bullet_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_it_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_it_track_tokyo_bullet_captions[2].x = -126;
        g_menu_it_track_tokyo_bullet_captions[2].y = 77;
        g_menu_it_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_it_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_it_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_it_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_it_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_it_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_it_track_tokyo_bullet_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_it_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_it_track_tokyo_bullet_captions[3].x = -126;
        g_menu_it_track_tokyo_bullet_captions[3].y = 77;
        g_menu_it_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_it_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_it_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_it_best_times_track_captions[2].text = g_menu_track_display_names[7];
        g_menu_it_best_times_track_captions[2].x = -40;
        g_menu_it_best_times_track_captions[2].y = -67;
        g_menu_it_best_times_track_captions[2].font_index = 3;
        g_menu_it_best_times_track_captions[3].image_pixels = 0;
        g_menu_it_best_times_track_captions[3].image_x = -56;
        g_menu_it_best_times_track_captions[3].image_y = -67;
        g_menu_it_best_times_track_captions[3].image_width = 16;
        g_menu_it_best_times_track_captions[3].image_height = 16;
        g_menu_it_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_it_best_times_track_captions[3].text = g_menu_track_display_names[7];
        g_menu_it_best_times_track_captions[3].x = -40;
        g_menu_it_best_times_track_captions[3].y = -67;
        g_menu_it_best_times_track_captions[3].font_index = 2;
        g_menu_it_best_times_track_captions[4].image_pixels = 0;
        g_menu_it_best_times_track_captions[4].image_x = -56;
        g_menu_it_best_times_track_captions[4].image_y = -67;
        g_menu_it_best_times_track_captions[4].image_width = 16;
        g_menu_it_best_times_track_captions[4].image_height = 16;
        g_menu_it_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_it_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_it_best_times_track_captions[4].x = -40;
        g_menu_it_best_times_track_captions[4].y = -67;
        g_menu_it_best_times_track_captions[4].font_index = 3;
        g_menu_it_best_times_track_captions[5].image_pixels = 0;
        g_menu_it_best_times_track_captions[5].image_x = -56;
        g_menu_it_best_times_track_captions[5].image_y = -67;
        g_menu_it_best_times_track_captions[5].image_width = 16;
        g_menu_it_best_times_track_captions[5].image_height = 16;
        g_menu_it_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_it_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_it_best_times_track_captions[5].x = -40;
        g_menu_it_best_times_track_captions[5].y = -67;
        g_menu_it_best_times_track_captions[5].font_index = 2;
        g_menu_it_best_times_track_captions[6].image_pixels = 0;
        g_menu_it_best_times_track_captions[6].image_x = -56;
        g_menu_it_best_times_track_captions[6].image_y = -67;
        g_menu_it_best_times_track_captions[6].image_width = 16;
        g_menu_it_best_times_track_captions[6].image_height = 16;
        g_menu_it_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_it_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_it_best_times_track_captions[6].x = -40;
        g_menu_it_best_times_track_captions[6].y = -67;
        g_menu_it_best_times_track_captions[6].font_index = 3;
        g_menu_it_best_times_track_captions[7].image_pixels = 0;
        g_menu_it_best_times_track_captions[7].image_x = -56;
        g_menu_it_best_times_track_captions[7].image_y = -67;
        g_menu_it_best_times_track_captions[7].image_width = 16;
        g_menu_it_best_times_track_captions[7].image_height = 16;
        g_menu_it_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_it_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_it_best_times_track_captions[7].x = -40;
        g_menu_it_best_times_track_captions[7].y = -67;
        g_menu_it_best_times_track_captions[7].font_index = 2;
        g_menu_it_best_times_track_captions[8].image_pixels = 0;
        g_menu_it_best_times_track_captions[8].image_x = -56;
        g_menu_it_best_times_track_captions[8].image_y = -67;
        g_menu_it_best_times_track_captions[8].image_width = 16;
        g_menu_it_best_times_track_captions[8].image_height = 16;
        g_menu_it_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_it_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_it_best_times_track_captions[8].x = -40;
        g_menu_it_best_times_track_captions[8].y = -67;
        g_menu_it_best_times_track_captions[8].font_index = 3;
        g_menu_it_best_times_track_captions[9].image_pixels = 0;
        g_menu_it_best_times_track_captions[9].image_x = -56;
        g_menu_it_best_times_track_captions[9].image_y = -67;
        g_menu_it_best_times_track_captions[9].image_width = 16;
        g_menu_it_best_times_track_captions[9].image_height = 16;
        g_menu_it_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_it_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_it_best_times_track_captions[9].x = -40;
        g_menu_it_best_times_track_captions[9].y = -67;
        g_menu_it_best_times_track_captions[9].font_index = 2;
        g_menu_it_best_times_track_captions[10].image_pixels = 0;
        g_menu_it_best_times_track_captions[10].image_x = -56;
        g_menu_it_best_times_track_captions[10].image_y = -67;
        g_menu_it_best_times_track_captions[10].image_width = 16;
        g_menu_it_best_times_track_captions[10].image_height = 16;
        g_menu_it_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_it_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_it_best_times_track_captions[10].x = -40;
        g_menu_it_best_times_track_captions[10].y = -67;
        g_menu_it_best_times_track_captions[10].font_index = 3;
        g_menu_it_best_times_track_captions[11].image_pixels = 0;
        g_menu_it_best_times_track_captions[11].image_x = -56;
        g_menu_it_best_times_track_captions[11].image_y = -67;
        g_menu_it_best_times_track_captions[11].image_width = 16;
        g_menu_it_best_times_track_captions[11].image_height = 16;
        g_menu_it_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_it_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_it_best_times_track_captions[11].x = -40;
        g_menu_it_best_times_track_captions[11].y = -67;
        g_menu_it_best_times_track_captions[11].font_index = 2;
        g_menu_it_best_times_track_captions[12].image_pixels = 0;
        g_menu_it_best_times_track_captions[12].image_x = -56;
        g_menu_it_best_times_track_captions[12].image_y = -67;
        g_menu_it_best_times_track_captions[12].image_width = 16;
        g_menu_it_best_times_track_captions[12].image_height = 16;
        g_menu_it_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_it_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_it_best_times_track_captions[12].x = -40;
        g_menu_it_best_times_track_captions[12].y = -67;
        g_menu_it_best_times_track_captions[12].font_index = 3;
        g_menu_it_best_times_track_captions[13].image_pixels = 0;
        g_menu_it_best_times_track_captions[13].image_x = -56;
        g_menu_it_best_times_track_captions[13].image_y = -67;
        g_menu_it_best_times_track_captions[13].image_width = 16;
        g_menu_it_best_times_track_captions[13].image_height = 16;
        g_menu_it_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_it_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_it_best_times_track_captions[13].x = -40;
        g_menu_it_best_times_track_captions[13].y = -67;
        g_menu_it_best_times_track_captions[13].font_index = 2;
        g_menu_it_best_times_track_captions[14].image_pixels = 0;
        g_menu_it_best_times_track_captions[14].image_x = -56;
        g_menu_it_best_times_track_captions[14].image_y = -67;
        g_menu_it_best_times_track_captions[14].image_width = 16;
        g_menu_it_best_times_track_captions[14].image_height = 16;
        g_menu_it_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_it_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_it_best_times_track_captions[14].x = -40;
        g_menu_it_best_times_track_captions[14].y = -67;
        g_menu_it_best_times_track_captions[14].font_index = 3;
        g_menu_it_best_times_track_captions[15].image_pixels = 0;
        g_menu_it_best_times_track_captions[15].image_x = -56;
        g_menu_it_best_times_track_captions[15].image_y = -67;
        g_menu_it_best_times_track_captions[15].image_width = 16;
        g_menu_it_best_times_track_captions[15].image_height = 16;
        g_menu_it_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_it_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_it_best_times_track_captions[15].x = -40;
        g_menu_it_best_times_track_captions[15].y = -67;
        g_menu_it_best_times_track_captions[15].font_index = 2;
    }

    /* Track-label bank 3. */
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* record 0 */
        g_menu_es_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_es_track_moosejaw_falls_captions[0].x = -126;
        g_menu_es_track_moosejaw_falls_captions[0].y = -37;
        g_menu_es_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_es_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_es_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_es_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_es_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_es_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_es_track_moosejaw_falls_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_es_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_es_track_moosejaw_falls_captions[1].x = -126;
        g_menu_es_track_moosejaw_falls_captions[1].y = -37;
        g_menu_es_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_es_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_es_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_es_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_es_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_es_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_es_track_moosejaw_falls_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_es_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_es_track_moosejaw_falls_captions[2].x = -126;
        g_menu_es_track_moosejaw_falls_captions[2].y = -37;
        g_menu_es_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_es_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_es_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_es_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_es_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_es_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_es_track_moosejaw_falls_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_es_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_es_track_moosejaw_falls_captions[3].x = -126;
        g_menu_es_track_moosejaw_falls_captions[3].y = -37;
        g_menu_es_track_moosejaw_falls_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        g_menu_es_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_es_track_gold_rush_captions[0].x = -126;
        g_menu_es_track_gold_rush_captions[0].font_index = 1;
        g_menu_es_track_gold_rush_captions[1].image_width = 16;
        g_menu_es_track_gold_rush_captions[0].y = -18;
        g_menu_es_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_es_track_gold_rush_captions[1].image_x = -142;
        g_menu_es_track_gold_rush_captions[1].image_y = -18;
        g_menu_es_track_gold_rush_captions[1].y = -18;
        g_menu_es_track_gold_rush_captions[1].image_pitch = 128;
        g_menu_es_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_es_track_gold_rush_captions[1].x = -126;
        g_menu_es_track_gold_rush_captions[1].image_height = 16;
        g_menu_es_track_gold_rush_captions[1].font_index = 0;
        g_menu_es_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_es_track_gold_rush_captions[2].image_x = -142;
        g_menu_es_track_gold_rush_captions[2].image_width = 16;
        g_menu_es_track_gold_rush_captions[2].y = -18;
        g_menu_es_track_gold_rush_captions[2].image_height = 16;
        g_menu_es_track_gold_rush_captions[2].image_y = -18;
        g_menu_es_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_es_track_gold_rush_captions[2].image_pitch = 128;
        g_menu_es_track_gold_rush_captions[2].x = -126;
        g_menu_es_track_gold_rush_captions[3].y = -18;
        g_menu_es_track_gold_rush_captions[3].image_x = -142;
        g_menu_es_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_es_track_gold_rush_captions[3].image_y = -18;
        g_menu_es_track_gold_rush_captions[3].image_height = 16;
        g_menu_es_track_gold_rush_captions[2].font_index = 4;
        g_menu_es_track_gold_rush_captions[3].image_pitch = 128;
        g_menu_es_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_es_track_gold_rush_captions[3].x = -126;
        g_menu_es_track_gold_rush_captions[3].image_width = 16;
        g_menu_es_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_es_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_es_track_snake_island_captions[0].x = -126;
        g_menu_es_track_snake_island_captions[0].y = 1;
        g_menu_es_track_snake_island_captions[0].font_index = 1;
        g_menu_es_track_snake_island_captions[1].image_pixels = 0;
        g_menu_es_track_snake_island_captions[1].image_x = -142;
        g_menu_es_track_snake_island_captions[1].image_y = 1;
        g_menu_es_track_snake_island_captions[1].image_width = 16;
        g_menu_es_track_snake_island_captions[1].image_height = 16;
        g_menu_es_track_snake_island_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_es_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_es_track_snake_island_captions[1].x = -126;
        g_menu_es_track_snake_island_captions[1].y = 1;
        g_menu_es_track_snake_island_captions[1].font_index = 0;
        g_menu_es_track_snake_island_captions[2].image_pixels = 0;
        g_menu_es_track_snake_island_captions[2].image_x = -142;
        g_menu_es_track_snake_island_captions[2].image_y = 1;
        g_menu_es_track_snake_island_captions[2].image_width = 16;
        g_menu_es_track_snake_island_captions[2].image_height = 16;
        g_menu_es_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_es_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_es_track_snake_island_captions[2].x = -126;
        g_menu_es_track_snake_island_captions[2].y = 1;
        g_menu_es_track_snake_island_captions[2].font_index = 4;
        g_menu_es_track_snake_island_captions[3].image_pixels = 0;
        g_menu_es_track_snake_island_captions[3].image_x = -142;
        g_menu_es_track_snake_island_captions[3].image_y = 1;
        g_menu_es_track_snake_island_captions[3].image_width = 16;
        g_menu_es_track_snake_island_captions[3].image_height = 16;
        g_menu_es_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_es_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_es_track_snake_island_captions[3].x = -126;
        g_menu_es_track_snake_island_captions[3].y = 1;
        g_menu_es_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        /* record 0 */
        g_menu_es_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_es_track_lost_ruins_captions[0].x = -126;
        g_menu_es_track_lost_ruins_captions[0].y = 20;
        g_menu_es_track_lost_ruins_captions[0].font_index = 1;
        g_menu_es_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_es_track_lost_ruins_captions[1].image_x = -142;
        g_menu_es_track_lost_ruins_captions[1].image_y = 20;
        g_menu_es_track_lost_ruins_captions[1].image_width = 16;
        g_menu_es_track_lost_ruins_captions[1].image_height = 16;
        g_menu_es_track_lost_ruins_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_es_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_es_track_lost_ruins_captions[1].x = -126;
        g_menu_es_track_lost_ruins_captions[1].y = 20;
        g_menu_es_track_lost_ruins_captions[1].font_index = 0;
        g_menu_es_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_es_track_lost_ruins_captions[2].image_x = -142;
        g_menu_es_track_lost_ruins_captions[2].image_y = 20;
        g_menu_es_track_lost_ruins_captions[2].image_width = 16;
        g_menu_es_track_lost_ruins_captions[2].image_height = 16;
        g_menu_es_track_lost_ruins_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_es_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_es_track_lost_ruins_captions[2].x = -126;
        g_menu_es_track_lost_ruins_captions[2].y = 20;
        g_menu_es_track_lost_ruins_captions[2].font_index = 4;
        g_menu_es_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_es_track_lost_ruins_captions[3].image_x = -142;
        g_menu_es_track_lost_ruins_captions[3].image_y = 20;
        g_menu_es_track_lost_ruins_captions[3].image_width = 16;
        g_menu_es_track_lost_ruins_captions[3].image_height = 16;
        g_menu_es_track_lost_ruins_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_es_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_es_track_lost_ruins_captions[3].x = -126;
        g_menu_es_track_lost_ruins_captions[3].y = 20;
        g_menu_es_track_lost_ruins_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        /* record 0 */
        g_menu_es_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_es_track_yodel_peaks_captions[0].x = -126;
        g_menu_es_track_yodel_peaks_captions[0].y = 39;
        g_menu_es_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_es_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_es_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_es_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_es_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_es_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_es_track_yodel_peaks_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_es_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_es_track_yodel_peaks_captions[1].x = -126;
        g_menu_es_track_yodel_peaks_captions[1].y = 39;
        g_menu_es_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_es_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_es_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_es_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_es_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_es_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_es_track_yodel_peaks_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_es_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_es_track_yodel_peaks_captions[2].x = -126;
        g_menu_es_track_yodel_peaks_captions[2].y = 39;
        g_menu_es_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_es_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_es_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_es_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_es_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_es_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_es_track_yodel_peaks_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_es_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_es_track_yodel_peaks_captions[3].x = -126;
        g_menu_es_track_yodel_peaks_captions[3].y = 39;
        g_menu_es_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        /* record 0 */
        g_menu_es_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_es_track_cape_thor_captions[0].x = -126;
        g_menu_es_track_cape_thor_captions[0].y = 58;
        g_menu_es_track_cape_thor_captions[0].font_index = 1;
        g_menu_es_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_es_track_cape_thor_captions[1].image_x = -142;
        g_menu_es_track_cape_thor_captions[1].image_y = 58;
        g_menu_es_track_cape_thor_captions[1].image_width = 16;
        g_menu_es_track_cape_thor_captions[1].image_height = 16;
        g_menu_es_track_cape_thor_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_es_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_es_track_cape_thor_captions[1].x = -126;
        g_menu_es_track_cape_thor_captions[1].y = 58;
        g_menu_es_track_cape_thor_captions[1].font_index = 0;
        g_menu_es_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_es_track_cape_thor_captions[2].image_x = -142;
        g_menu_es_track_cape_thor_captions[2].image_y = 58;
        g_menu_es_track_cape_thor_captions[2].image_width = 16;
        g_menu_es_track_cape_thor_captions[2].image_height = 16;
        g_menu_es_track_cape_thor_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_es_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_es_track_cape_thor_captions[2].x = -126;
        g_menu_es_track_cape_thor_captions[2].y = 58;
        g_menu_es_track_cape_thor_captions[2].font_index = 4;
        g_menu_es_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_es_track_cape_thor_captions[3].image_x = -142;
        g_menu_es_track_cape_thor_captions[3].image_y = 58;
        g_menu_es_track_cape_thor_captions[3].image_width = 16;
        g_menu_es_track_cape_thor_captions[3].image_height = 16;
        g_menu_es_track_cape_thor_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_es_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_es_track_cape_thor_captions[3].x = -126;
        g_menu_es_track_cape_thor_captions[3].y = 58;
        g_menu_es_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        g_menu_es_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_es_track_tokyo_bullet_captions[0].x = -126;
        g_menu_es_track_tokyo_bullet_captions[0].y = 77;
        g_menu_es_track_tokyo_bullet_captions[1].x = -126;
        g_menu_es_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_es_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_es_track_tokyo_bullet_captions[1].image_pitch = 128;
        g_menu_es_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_es_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_es_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_es_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_es_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_es_track_tokyo_bullet_captions[1].y = 77;
        g_menu_es_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_es_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_es_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_es_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_es_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_es_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_es_track_tokyo_bullet_captions[2].image_pitch = 128;
        g_menu_es_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_es_track_tokyo_bullet_captions[2].x = -126;
        g_menu_es_track_tokyo_bullet_captions[2].y = 77;
        g_menu_es_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_es_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_es_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_es_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_es_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_es_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_es_track_tokyo_bullet_captions[3].image_pitch = 128;
        g_menu_es_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_es_track_tokyo_bullet_captions[3].x = -126;
        g_menu_es_track_tokyo_bullet_captions[3].y = 77;
        g_menu_es_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_es_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_es_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_es_best_times_track_captions[2].text = g_menu_track_display_names[0];
        g_menu_es_best_times_track_captions[2].x = -26;
        g_menu_es_best_times_track_captions[2].y = -67;
        g_menu_es_best_times_track_captions[2].font_index = 3;
        g_menu_es_best_times_track_captions[3].image_pixels = 0;
        g_menu_es_best_times_track_captions[3].image_x = -42;
        g_menu_es_best_times_track_captions[3].image_y = -67;
        g_menu_es_best_times_track_captions[3].image_width = 16;
        g_menu_es_best_times_track_captions[3].image_height = 16;
        g_menu_es_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_es_best_times_track_captions[3].text = g_menu_track_display_names[0];
        g_menu_es_best_times_track_captions[3].x = -26;
        g_menu_es_best_times_track_captions[3].y = -67;
        g_menu_es_best_times_track_captions[3].font_index = 2;
        g_menu_es_best_times_track_captions[4].image_pixels = 0;
        g_menu_es_best_times_track_captions[4].image_x = -42;
        g_menu_es_best_times_track_captions[4].image_y = -67;
        g_menu_es_best_times_track_captions[4].image_width = 16;
        g_menu_es_best_times_track_captions[4].image_height = 16;
        g_menu_es_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_es_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_es_best_times_track_captions[4].x = -26;
        g_menu_es_best_times_track_captions[4].y = -67;
        g_menu_es_best_times_track_captions[4].font_index = 3;
        g_menu_es_best_times_track_captions[5].image_pixels = 0;
        g_menu_es_best_times_track_captions[5].image_x = -42;
        g_menu_es_best_times_track_captions[5].image_y = -67;
        g_menu_es_best_times_track_captions[5].image_width = 16;
        g_menu_es_best_times_track_captions[5].image_height = 16;
        g_menu_es_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_es_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_es_best_times_track_captions[5].x = -26;
        g_menu_es_best_times_track_captions[5].y = -67;
        g_menu_es_best_times_track_captions[5].font_index = 2;
        g_menu_es_best_times_track_captions[6].image_pixels = 0;
        g_menu_es_best_times_track_captions[6].image_x = -42;
        g_menu_es_best_times_track_captions[6].image_y = -67;
        g_menu_es_best_times_track_captions[6].image_width = 16;
        g_menu_es_best_times_track_captions[6].image_height = 16;
        g_menu_es_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_es_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_es_best_times_track_captions[6].x = -26;
        g_menu_es_best_times_track_captions[6].y = -67;
        g_menu_es_best_times_track_captions[6].font_index = 3;
        g_menu_es_best_times_track_captions[7].image_pixels = 0;
        g_menu_es_best_times_track_captions[7].image_x = -42;
        g_menu_es_best_times_track_captions[7].image_y = -67;
        g_menu_es_best_times_track_captions[7].image_width = 16;
        g_menu_es_best_times_track_captions[7].image_height = 16;
        g_menu_es_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_es_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_es_best_times_track_captions[7].x = -26;
        g_menu_es_best_times_track_captions[7].y = -67;
        g_menu_es_best_times_track_captions[7].font_index = 2;
        g_menu_es_best_times_track_captions[8].image_pixels = 0;
        g_menu_es_best_times_track_captions[8].image_x = -42;
        g_menu_es_best_times_track_captions[8].image_y = -67;
        g_menu_es_best_times_track_captions[8].image_width = 16;
        g_menu_es_best_times_track_captions[8].image_height = 16;
        g_menu_es_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_es_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_es_best_times_track_captions[8].x = -26;
        g_menu_es_best_times_track_captions[8].y = -67;
        g_menu_es_best_times_track_captions[8].font_index = 3;
        g_menu_es_best_times_track_captions[9].image_pixels = 0;
        g_menu_es_best_times_track_captions[9].image_x = -42;
        g_menu_es_best_times_track_captions[9].image_y = -67;
        g_menu_es_best_times_track_captions[9].image_width = 16;
        g_menu_es_best_times_track_captions[9].image_height = 16;
        g_menu_es_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_es_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_es_best_times_track_captions[9].x = -26;
        g_menu_es_best_times_track_captions[9].y = -67;
        g_menu_es_best_times_track_captions[9].font_index = 2;
        g_menu_es_best_times_track_captions[10].image_pixels = 0;
        g_menu_es_best_times_track_captions[10].image_x = -42;
        g_menu_es_best_times_track_captions[10].image_y = -67;
        g_menu_es_best_times_track_captions[10].image_width = 16;
        g_menu_es_best_times_track_captions[10].image_height = 16;
        g_menu_es_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_es_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_es_best_times_track_captions[10].x = -26;
        g_menu_es_best_times_track_captions[10].y = -67;
        g_menu_es_best_times_track_captions[10].font_index = 3;
        g_menu_es_best_times_track_captions[11].image_pixels = 0;
        g_menu_es_best_times_track_captions[11].image_x = -42;
        g_menu_es_best_times_track_captions[11].image_y = -67;
        g_menu_es_best_times_track_captions[11].image_width = 16;
        g_menu_es_best_times_track_captions[11].image_height = 16;
        g_menu_es_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_es_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_es_best_times_track_captions[11].x = -26;
        g_menu_es_best_times_track_captions[11].y = -67;
        g_menu_es_best_times_track_captions[11].font_index = 2;
        g_menu_es_best_times_track_captions[12].image_pixels = 0;
        g_menu_es_best_times_track_captions[12].image_x = -42;
        g_menu_es_best_times_track_captions[12].image_y = -67;
        g_menu_es_best_times_track_captions[12].image_width = 16;
        g_menu_es_best_times_track_captions[12].image_height = 16;
        g_menu_es_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_es_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_es_best_times_track_captions[12].x = -26;
        g_menu_es_best_times_track_captions[12].y = -67;
        g_menu_es_best_times_track_captions[12].font_index = 3;
        g_menu_es_best_times_track_captions[13].image_pixels = 0;
        g_menu_es_best_times_track_captions[13].image_x = -42;
        g_menu_es_best_times_track_captions[13].image_y = -67;
        g_menu_es_best_times_track_captions[13].image_width = 16;
        g_menu_es_best_times_track_captions[13].image_height = 16;
        g_menu_es_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_es_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_es_best_times_track_captions[13].x = -26;
        g_menu_es_best_times_track_captions[13].y = -67;
        g_menu_es_best_times_track_captions[13].font_index = 2;
        g_menu_es_best_times_track_captions[14].image_pixels = 0;
        g_menu_es_best_times_track_captions[14].image_x = -42;
        g_menu_es_best_times_track_captions[14].image_y = -67;
        g_menu_es_best_times_track_captions[14].image_width = 16;
        g_menu_es_best_times_track_captions[14].image_height = 16;
        g_menu_es_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_es_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_es_best_times_track_captions[14].x = -26;
        g_menu_es_best_times_track_captions[14].y = -67;
        g_menu_es_best_times_track_captions[14].font_index = 3;
        g_menu_es_best_times_track_captions[15].image_pixels = 0;
        g_menu_es_best_times_track_captions[15].image_x = -42;
        g_menu_es_best_times_track_captions[15].image_y = -67;
        g_menu_es_best_times_track_captions[15].image_width = 16;
        g_menu_es_best_times_track_captions[15].image_height = 16;
        g_menu_es_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_es_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_es_best_times_track_captions[15].x = -26;
        g_menu_es_best_times_track_captions[15].y = -67;
        g_menu_es_best_times_track_captions[15].font_index = 2;
    }

    /* Track-label bank 4. */
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* record 0 */
        g_menu_sv_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_sv_track_moosejaw_falls_captions[0].x = -126;
        g_menu_sv_track_moosejaw_falls_captions[0].y = -37;
        g_menu_sv_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_sv_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_sv_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_sv_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_sv_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_sv_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_sv_track_moosejaw_falls_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_sv_track_moosejaw_falls_captions[1].x = -126;
        g_menu_sv_track_moosejaw_falls_captions[1].y = -37;
        g_menu_sv_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_sv_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_sv_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_sv_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_sv_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_sv_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_sv_track_moosejaw_falls_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_sv_track_moosejaw_falls_captions[2].x = -126;
        g_menu_sv_track_moosejaw_falls_captions[2].y = -37;
        g_menu_sv_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_sv_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_sv_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_sv_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_sv_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_sv_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_sv_track_moosejaw_falls_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_sv_track_moosejaw_falls_captions[3].x = -126;
        g_menu_sv_track_moosejaw_falls_captions[3].y = -37;
        g_menu_sv_track_moosejaw_falls_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        /* record 0 */
        g_menu_sv_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_sv_track_gold_rush_captions[0].x = -126;
        g_menu_sv_track_gold_rush_captions[0].y = -18;
        g_menu_sv_track_gold_rush_captions[0].font_index = 1;
        g_menu_sv_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_sv_track_gold_rush_captions[1].image_x = -142;
        g_menu_sv_track_gold_rush_captions[1].image_y = -18;
        g_menu_sv_track_gold_rush_captions[1].image_width = 16;
        g_menu_sv_track_gold_rush_captions[1].image_height = 16;
        g_menu_sv_track_gold_rush_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_sv_track_gold_rush_captions[1].x = -126;
        g_menu_sv_track_gold_rush_captions[1].y = -18;
        g_menu_sv_track_gold_rush_captions[1].font_index = 0;
        g_menu_sv_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_sv_track_gold_rush_captions[2].image_x = -142;
        g_menu_sv_track_gold_rush_captions[2].image_y = -18;
        g_menu_sv_track_gold_rush_captions[2].image_width = 16;
        g_menu_sv_track_gold_rush_captions[2].image_height = 16;
        g_menu_sv_track_gold_rush_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_sv_track_gold_rush_captions[2].x = -126;
        g_menu_sv_track_gold_rush_captions[2].y = -18;
        g_menu_sv_track_gold_rush_captions[2].font_index = 4;
        g_menu_sv_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_sv_track_gold_rush_captions[3].image_x = -142;
        g_menu_sv_track_gold_rush_captions[3].image_y = -18;
        g_menu_sv_track_gold_rush_captions[3].image_width = 16;
        g_menu_sv_track_gold_rush_captions[3].image_height = 16;
        g_menu_sv_track_gold_rush_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_sv_track_gold_rush_captions[3].x = -126;
        g_menu_sv_track_gold_rush_captions[3].y = -18;
        g_menu_sv_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_sv_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_sv_track_snake_island_captions[0].x = -126;
        g_menu_sv_track_snake_island_captions[0].y = 1;
        g_menu_sv_track_snake_island_captions[0].font_index = 1;
        g_menu_sv_track_snake_island_captions[1].image_pixels = 0;
        g_menu_sv_track_snake_island_captions[1].image_y = 1;
        g_menu_sv_track_snake_island_captions[1].image_width = 16;
        g_menu_sv_track_snake_island_captions[1].image_x = -142;
        g_menu_sv_track_snake_island_captions[1].image_height = 16;
        g_menu_sv_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_sv_track_snake_island_captions[1].image_pitch = 128;
        g_menu_sv_track_snake_island_captions[1].x = -126;
        g_menu_sv_track_snake_island_captions[1].y = 1;
        g_menu_sv_track_snake_island_captions[2].image_width = 16;
        g_menu_sv_track_snake_island_captions[2].image_pixels = 0;
        g_menu_sv_track_snake_island_captions[2].image_x = -142;
        g_menu_sv_track_snake_island_captions[2].image_y = 1;
        g_menu_sv_track_snake_island_captions[1].font_index = 0;
        g_menu_sv_track_snake_island_captions[2].image_height = 16;
        g_menu_sv_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_sv_track_snake_island_captions[2].x = -126;
        g_menu_sv_track_snake_island_captions[2].y = 1;
        g_menu_sv_track_snake_island_captions[2].font_index = 4;
        g_menu_sv_track_snake_island_captions[3].image_pixels = 0;
        g_menu_sv_track_snake_island_captions[3].image_x = -142;
        g_menu_sv_track_snake_island_captions[3].image_y = 1;
        g_menu_sv_track_snake_island_captions[3].image_width = 16;
        g_menu_sv_track_snake_island_captions[3].image_height = 16;
        g_menu_sv_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_sv_track_snake_island_captions[3].x = -126;
        g_menu_sv_track_snake_island_captions[3].y = 1;
        g_menu_sv_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        /* record 0 */
        g_menu_sv_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_sv_track_lost_ruins_captions[0].x = -126;
        g_menu_sv_track_lost_ruins_captions[0].y = 20;
        g_menu_sv_track_lost_ruins_captions[0].font_index = 1;
        g_menu_sv_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_sv_track_lost_ruins_captions[1].image_x = -142;
        g_menu_sv_track_lost_ruins_captions[1].image_y = 20;
        g_menu_sv_track_lost_ruins_captions[1].image_width = 16;
        g_menu_sv_track_lost_ruins_captions[1].image_height = 16;
        g_menu_sv_track_lost_ruins_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_sv_track_lost_ruins_captions[1].x = -126;
        g_menu_sv_track_lost_ruins_captions[1].y = 20;
        g_menu_sv_track_lost_ruins_captions[1].font_index = 0;
        g_menu_sv_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_sv_track_lost_ruins_captions[2].image_x = -142;
        g_menu_sv_track_lost_ruins_captions[2].image_y = 20;
        g_menu_sv_track_lost_ruins_captions[2].image_width = 16;
        g_menu_sv_track_lost_ruins_captions[2].image_height = 16;
        g_menu_sv_track_lost_ruins_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_sv_track_lost_ruins_captions[2].x = -126;
        g_menu_sv_track_lost_ruins_captions[2].y = 20;
        g_menu_sv_track_lost_ruins_captions[2].font_index = 4;
        g_menu_sv_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_sv_track_lost_ruins_captions[3].image_x = -142;
        g_menu_sv_track_lost_ruins_captions[3].image_y = 20;
        g_menu_sv_track_lost_ruins_captions[3].image_width = 16;
        g_menu_sv_track_lost_ruins_captions[3].image_height = 16;
        g_menu_sv_track_lost_ruins_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_sv_track_lost_ruins_captions[3].x = -126;
        g_menu_sv_track_lost_ruins_captions[3].y = 20;
        g_menu_sv_track_lost_ruins_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        /* record 0 */
        g_menu_sv_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_sv_track_yodel_peaks_captions[0].x = -126;
        g_menu_sv_track_yodel_peaks_captions[0].y = 39;
        g_menu_sv_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_sv_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_sv_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_sv_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_sv_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_sv_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_sv_track_yodel_peaks_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_sv_track_yodel_peaks_captions[1].x = -126;
        g_menu_sv_track_yodel_peaks_captions[1].y = 39;
        g_menu_sv_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_sv_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_sv_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_sv_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_sv_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_sv_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_sv_track_yodel_peaks_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_sv_track_yodel_peaks_captions[2].x = -126;
        g_menu_sv_track_yodel_peaks_captions[2].y = 39;
        g_menu_sv_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_sv_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_sv_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_sv_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_sv_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_sv_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_sv_track_yodel_peaks_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_sv_track_yodel_peaks_captions[3].x = -126;
        g_menu_sv_track_yodel_peaks_captions[3].y = 39;
        g_menu_sv_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        /* record 0 */
        g_menu_sv_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_sv_track_cape_thor_captions[0].x = -126;
        g_menu_sv_track_cape_thor_captions[0].y = 58;
        g_menu_sv_track_cape_thor_captions[0].font_index = 1;
        g_menu_sv_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_sv_track_cape_thor_captions[1].image_x = -142;
        g_menu_sv_track_cape_thor_captions[1].image_y = 58;
        g_menu_sv_track_cape_thor_captions[1].image_width = 16;
        g_menu_sv_track_cape_thor_captions[1].image_height = 16;
        g_menu_sv_track_cape_thor_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_sv_track_cape_thor_captions[1].x = -126;
        g_menu_sv_track_cape_thor_captions[1].y = 58;
        g_menu_sv_track_cape_thor_captions[1].font_index = 0;
        g_menu_sv_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_sv_track_cape_thor_captions[2].image_x = -142;
        g_menu_sv_track_cape_thor_captions[2].image_y = 58;
        g_menu_sv_track_cape_thor_captions[2].image_width = 16;
        g_menu_sv_track_cape_thor_captions[2].image_height = 16;
        g_menu_sv_track_cape_thor_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_sv_track_cape_thor_captions[2].x = -126;
        g_menu_sv_track_cape_thor_captions[2].y = 58;
        g_menu_sv_track_cape_thor_captions[2].font_index = 4;
        g_menu_sv_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_sv_track_cape_thor_captions[3].image_x = -142;
        g_menu_sv_track_cape_thor_captions[3].image_y = 58;
        g_menu_sv_track_cape_thor_captions[3].image_width = 16;
        g_menu_sv_track_cape_thor_captions[3].image_height = 16;
        g_menu_sv_track_cape_thor_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_sv_track_cape_thor_captions[3].x = -126;
        g_menu_sv_track_cape_thor_captions[3].y = 58;
        g_menu_sv_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        /* record 0 */
        g_menu_sv_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_sv_track_tokyo_bullet_captions[0].x = -126;
        g_menu_sv_track_tokyo_bullet_captions[0].y = 77;
        g_menu_sv_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_sv_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_sv_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_sv_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_sv_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_sv_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_sv_track_tokyo_bullet_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_sv_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_sv_track_tokyo_bullet_captions[1].x = -126;
        g_menu_sv_track_tokyo_bullet_captions[1].y = 77;
        g_menu_sv_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_sv_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_sv_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_sv_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_sv_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_sv_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_sv_track_tokyo_bullet_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_sv_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_sv_track_tokyo_bullet_captions[2].x = -126;
        g_menu_sv_track_tokyo_bullet_captions[2].y = 77;
        g_menu_sv_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_sv_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_sv_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_sv_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_sv_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_sv_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_sv_track_tokyo_bullet_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_sv_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_sv_track_tokyo_bullet_captions[3].x = -126;
        g_menu_sv_track_tokyo_bullet_captions[3].y = 77;
        g_menu_sv_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_sv_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_sv_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_sv_best_times_track_captions[2].text = g_menu_track_display_names[7];
        g_menu_sv_best_times_track_captions[2].x = -40;
        g_menu_sv_best_times_track_captions[2].y = -67;
        g_menu_sv_best_times_track_captions[2].font_index = 3;
        g_menu_sv_best_times_track_captions[3].image_pixels = 0;
        g_menu_sv_best_times_track_captions[3].image_x = -56;
        g_menu_sv_best_times_track_captions[3].image_y = -67;
        g_menu_sv_best_times_track_captions[3].image_width = 16;
        g_menu_sv_best_times_track_captions[3].image_height = 16;
        g_menu_sv_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_sv_best_times_track_captions[3].text = g_menu_track_display_names[7];
        g_menu_sv_best_times_track_captions[3].x = -40;
        g_menu_sv_best_times_track_captions[3].y = -67;
        g_menu_sv_best_times_track_captions[3].font_index = 2;
        g_menu_sv_best_times_track_captions[4].image_pixels = 0;
        g_menu_sv_best_times_track_captions[4].image_x = -56;
        g_menu_sv_best_times_track_captions[4].image_y = -67;
        g_menu_sv_best_times_track_captions[4].image_width = 16;
        g_menu_sv_best_times_track_captions[4].image_height = 16;
        g_menu_sv_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_sv_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_sv_best_times_track_captions[4].x = -40;
        g_menu_sv_best_times_track_captions[4].y = -67;
        g_menu_sv_best_times_track_captions[4].font_index = 3;
        g_menu_sv_best_times_track_captions[5].image_pixels = 0;
        g_menu_sv_best_times_track_captions[5].image_x = -56;
        g_menu_sv_best_times_track_captions[5].image_y = -67;
        g_menu_sv_best_times_track_captions[5].image_width = 16;
        g_menu_sv_best_times_track_captions[5].image_height = 16;
        g_menu_sv_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_sv_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_sv_best_times_track_captions[5].x = -40;
        g_menu_sv_best_times_track_captions[5].y = -67;
        g_menu_sv_best_times_track_captions[5].font_index = 2;
        g_menu_sv_best_times_track_captions[6].image_pixels = 0;
        g_menu_sv_best_times_track_captions[6].image_x = -56;
        g_menu_sv_best_times_track_captions[6].image_y = -67;
        g_menu_sv_best_times_track_captions[6].image_width = 16;
        g_menu_sv_best_times_track_captions[6].image_height = 16;
        g_menu_sv_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_sv_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_sv_best_times_track_captions[6].x = -40;
        g_menu_sv_best_times_track_captions[6].y = -67;
        g_menu_sv_best_times_track_captions[6].font_index = 3;
        g_menu_sv_best_times_track_captions[7].image_pixels = 0;
        g_menu_sv_best_times_track_captions[7].image_x = -56;
        g_menu_sv_best_times_track_captions[7].image_y = -67;
        g_menu_sv_best_times_track_captions[7].image_width = 16;
        g_menu_sv_best_times_track_captions[7].image_height = 16;
        g_menu_sv_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_sv_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_sv_best_times_track_captions[7].x = -40;
        g_menu_sv_best_times_track_captions[7].y = -67;
        g_menu_sv_best_times_track_captions[7].font_index = 2;
        g_menu_sv_best_times_track_captions[8].image_pixels = 0;
        g_menu_sv_best_times_track_captions[8].image_x = -56;
        g_menu_sv_best_times_track_captions[8].image_y = -67;
        g_menu_sv_best_times_track_captions[8].image_width = 16;
        g_menu_sv_best_times_track_captions[8].image_height = 16;
        g_menu_sv_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_sv_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_sv_best_times_track_captions[8].x = -40;
        g_menu_sv_best_times_track_captions[8].y = -67;
        g_menu_sv_best_times_track_captions[8].font_index = 3;
        g_menu_sv_best_times_track_captions[9].image_pixels = 0;
        g_menu_sv_best_times_track_captions[9].image_x = -56;
        g_menu_sv_best_times_track_captions[9].image_y = -67;
        g_menu_sv_best_times_track_captions[9].image_width = 16;
        g_menu_sv_best_times_track_captions[9].image_height = 16;
        g_menu_sv_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_sv_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_sv_best_times_track_captions[9].x = -40;
        g_menu_sv_best_times_track_captions[9].y = -67;
        g_menu_sv_best_times_track_captions[9].font_index = 2;
        g_menu_sv_best_times_track_captions[10].image_pixels = 0;
        g_menu_sv_best_times_track_captions[10].image_x = -56;
        g_menu_sv_best_times_track_captions[10].image_y = -67;
        g_menu_sv_best_times_track_captions[10].image_width = 16;
        g_menu_sv_best_times_track_captions[10].image_height = 16;
        g_menu_sv_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_sv_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_sv_best_times_track_captions[10].x = -40;
        g_menu_sv_best_times_track_captions[10].y = -67;
        g_menu_sv_best_times_track_captions[10].font_index = 3;
        g_menu_sv_best_times_track_captions[11].image_pixels = 0;
        g_menu_sv_best_times_track_captions[11].image_x = -56;
        g_menu_sv_best_times_track_captions[11].image_y = -67;
        g_menu_sv_best_times_track_captions[11].image_width = 16;
        g_menu_sv_best_times_track_captions[11].image_height = 16;
        g_menu_sv_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_sv_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_sv_best_times_track_captions[11].x = -40;
        g_menu_sv_best_times_track_captions[11].y = -67;
        g_menu_sv_best_times_track_captions[11].font_index = 2;
        g_menu_sv_best_times_track_captions[12].image_pixels = 0;
        g_menu_sv_best_times_track_captions[12].image_x = -56;
        g_menu_sv_best_times_track_captions[12].image_y = -67;
        g_menu_sv_best_times_track_captions[12].image_width = 16;
        g_menu_sv_best_times_track_captions[12].image_height = 16;
        g_menu_sv_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_sv_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_sv_best_times_track_captions[12].x = -40;
        g_menu_sv_best_times_track_captions[12].y = -67;
        g_menu_sv_best_times_track_captions[12].font_index = 3;
        g_menu_sv_best_times_track_captions[13].image_pixels = 0;
        g_menu_sv_best_times_track_captions[13].image_x = -56;
        g_menu_sv_best_times_track_captions[13].image_y = -67;
        g_menu_sv_best_times_track_captions[13].image_width = 16;
        g_menu_sv_best_times_track_captions[13].image_height = 16;
        g_menu_sv_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_sv_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_sv_best_times_track_captions[13].x = -40;
        g_menu_sv_best_times_track_captions[13].y = -67;
        g_menu_sv_best_times_track_captions[13].font_index = 2;
        g_menu_sv_best_times_track_captions[14].image_pixels = 0;
        g_menu_sv_best_times_track_captions[14].image_x = -56;
        g_menu_sv_best_times_track_captions[14].image_y = -67;
        g_menu_sv_best_times_track_captions[14].image_width = 16;
        g_menu_sv_best_times_track_captions[14].image_height = 16;
        g_menu_sv_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_sv_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_sv_best_times_track_captions[14].x = -40;
        g_menu_sv_best_times_track_captions[14].y = -67;
        g_menu_sv_best_times_track_captions[14].font_index = 3;
        g_menu_sv_best_times_track_captions[15].image_pixels = 0;
        g_menu_sv_best_times_track_captions[15].image_x = -56;
        g_menu_sv_best_times_track_captions[15].image_y = -67;
        g_menu_sv_best_times_track_captions[15].image_width = 16;
        g_menu_sv_best_times_track_captions[15].image_height = 16;
        g_menu_sv_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_sv_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_sv_best_times_track_captions[15].x = -40;
        g_menu_sv_best_times_track_captions[15].y = -67;
        g_menu_sv_best_times_track_captions[15].font_index = 2;
    }

    /* Track-label bank 5. */
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 1) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 1);
        /* record 0 */
        g_menu_fr_track_moosejaw_falls_captions[0].text = g_menu_track_display_names[7];
        g_menu_fr_track_moosejaw_falls_captions[0].x = -126;
        g_menu_fr_track_moosejaw_falls_captions[0].y = -37;
        g_menu_fr_track_moosejaw_falls_captions[0].font_index = 1;
        g_menu_fr_track_moosejaw_falls_captions[1].image_pixels = 0;
        g_menu_fr_track_moosejaw_falls_captions[1].image_x = -142;
        g_menu_fr_track_moosejaw_falls_captions[1].image_y = -37;
        g_menu_fr_track_moosejaw_falls_captions[1].image_width = 16;
        g_menu_fr_track_moosejaw_falls_captions[1].image_height = 16;
        g_menu_fr_track_moosejaw_falls_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_moosejaw_falls_captions[1].text = g_menu_track_display_names[7];
        g_menu_fr_track_moosejaw_falls_captions[1].x = -126;
        g_menu_fr_track_moosejaw_falls_captions[1].y = -37;
        g_menu_fr_track_moosejaw_falls_captions[1].font_index = 0;
        g_menu_fr_track_moosejaw_falls_captions[2].image_pixels = 0;
        g_menu_fr_track_moosejaw_falls_captions[2].image_x = -142;
        g_menu_fr_track_moosejaw_falls_captions[2].image_y = -37;
        g_menu_fr_track_moosejaw_falls_captions[2].image_width = 16;
        g_menu_fr_track_moosejaw_falls_captions[2].image_height = 16;
        g_menu_fr_track_moosejaw_falls_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_moosejaw_falls_captions[2].text = g_menu_track_display_names[7];
        g_menu_fr_track_moosejaw_falls_captions[2].x = -126;
        g_menu_fr_track_moosejaw_falls_captions[2].y = -37;
        g_menu_fr_track_moosejaw_falls_captions[2].font_index = 4;
        g_menu_fr_track_moosejaw_falls_captions[3].image_pixels = 0;
        g_menu_fr_track_moosejaw_falls_captions[3].image_x = -142;
        g_menu_fr_track_moosejaw_falls_captions[3].image_y = -37;
        g_menu_fr_track_moosejaw_falls_captions[3].image_width = 16;
        g_menu_fr_track_moosejaw_falls_captions[3].image_height = 16;
        g_menu_fr_track_moosejaw_falls_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_moosejaw_falls_captions[3].text = g_menu_track_display_names[7];
        g_menu_fr_track_moosejaw_falls_captions[3].x = -126;
        g_menu_fr_track_moosejaw_falls_captions[3].y = -37;
        g_menu_fr_track_moosejaw_falls_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 2) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 2);
        /* record 0 */
        g_menu_fr_track_gold_rush_captions[0].text = g_menu_track_display_names[1];
        g_menu_fr_track_gold_rush_captions[0].x = -126;
        g_menu_fr_track_gold_rush_captions[0].y = -18;
        g_menu_fr_track_gold_rush_captions[0].font_index = 1;
        g_menu_fr_track_gold_rush_captions[1].image_pixels = 0;
        g_menu_fr_track_gold_rush_captions[1].image_x = -142;
        g_menu_fr_track_gold_rush_captions[1].image_y = -18;
        g_menu_fr_track_gold_rush_captions[1].image_width = 16;
        g_menu_fr_track_gold_rush_captions[1].image_height = 16;
        g_menu_fr_track_gold_rush_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_gold_rush_captions[1].text = g_menu_track_display_names[1];
        g_menu_fr_track_gold_rush_captions[1].x = -126;
        g_menu_fr_track_gold_rush_captions[1].y = -18;
        g_menu_fr_track_gold_rush_captions[1].font_index = 0;
        g_menu_fr_track_gold_rush_captions[2].image_pixels = 0;
        g_menu_fr_track_gold_rush_captions[2].image_x = -142;
        g_menu_fr_track_gold_rush_captions[2].image_y = -18;
        g_menu_fr_track_gold_rush_captions[2].image_width = 16;
        g_menu_fr_track_gold_rush_captions[2].image_height = 16;
        g_menu_fr_track_gold_rush_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_gold_rush_captions[2].text = g_menu_track_display_names[1];
        g_menu_fr_track_gold_rush_captions[2].x = -126;
        g_menu_fr_track_gold_rush_captions[2].y = -18;
        g_menu_fr_track_gold_rush_captions[2].font_index = 4;
        g_menu_fr_track_gold_rush_captions[3].image_pixels = 0;
        g_menu_fr_track_gold_rush_captions[3].image_x = -142;
        g_menu_fr_track_gold_rush_captions[3].image_y = -18;
        g_menu_fr_track_gold_rush_captions[3].image_width = 16;
        g_menu_fr_track_gold_rush_captions[3].image_height = 16;
        g_menu_fr_track_gold_rush_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_gold_rush_captions[3].text = g_menu_track_display_names[1];
        g_menu_fr_track_gold_rush_captions[3].x = -126;
        g_menu_fr_track_gold_rush_captions[3].y = -18;
        g_menu_fr_track_gold_rush_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 4) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 4);
        /* record 0 */
        g_menu_fr_track_snake_island_captions[0].text = g_menu_track_display_names[2];
        g_menu_fr_track_snake_island_captions[0].x = -126;
        g_menu_fr_track_snake_island_captions[0].y = 1;
        g_menu_fr_track_snake_island_captions[0].font_index = 1;
        g_menu_fr_track_snake_island_captions[1].image_pixels = 0;
        g_menu_fr_track_snake_island_captions[1].image_x = -142;
        g_menu_fr_track_snake_island_captions[1].image_y = 1;
        g_menu_fr_track_snake_island_captions[1].image_width = 16;
        g_menu_fr_track_snake_island_captions[1].image_height = 16;
        g_menu_fr_track_snake_island_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_snake_island_captions[1].text = g_menu_track_display_names[2];
        g_menu_fr_track_snake_island_captions[1].x = -126;
        g_menu_fr_track_snake_island_captions[1].y = 1;
        g_menu_fr_track_snake_island_captions[1].font_index = 0;
        g_menu_fr_track_snake_island_captions[2].image_pixels = 0;
        g_menu_fr_track_snake_island_captions[2].image_x = -142;
        g_menu_fr_track_snake_island_captions[2].image_y = 1;
        g_menu_fr_track_snake_island_captions[2].image_width = 16;
        g_menu_fr_track_snake_island_captions[2].image_height = 16;
        g_menu_fr_track_snake_island_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_snake_island_captions[2].text = g_menu_track_display_names[2];
        g_menu_fr_track_snake_island_captions[2].x = -126;
        g_menu_fr_track_snake_island_captions[2].y = 1;
        g_menu_fr_track_snake_island_captions[2].font_index = 4;
        g_menu_fr_track_snake_island_captions[3].image_pixels = 0;
        g_menu_fr_track_snake_island_captions[3].image_x = -142;
        g_menu_fr_track_snake_island_captions[3].image_y = 1;
        g_menu_fr_track_snake_island_captions[3].image_width = 16;
        g_menu_fr_track_snake_island_captions[3].image_height = 16;
        g_menu_fr_track_snake_island_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_snake_island_captions[3].text = g_menu_track_display_names[2];
        g_menu_fr_track_snake_island_captions[3].x = -126;
        g_menu_fr_track_snake_island_captions[3].y = 1;
        g_menu_fr_track_snake_island_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 8) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 8);
        g_menu_fr_track_lost_ruins_captions[0].text = g_menu_track_display_names[3];
        g_menu_fr_track_lost_ruins_captions[0].x = -126;
        g_menu_fr_track_lost_ruins_captions[0].font_index = 1;
        g_menu_fr_track_lost_ruins_captions[0].y = 20;
        g_menu_fr_track_lost_ruins_captions[2].image_pixels = 0;
        g_menu_fr_track_lost_ruins_captions[1].image_width = 16;
        g_menu_fr_track_lost_ruins_captions[1].image_y = 20;
        g_menu_fr_track_lost_ruins_captions[1].image_pixels = 0;
        g_menu_fr_track_lost_ruins_captions[1].image_x = -142;
        g_menu_fr_track_lost_ruins_captions[1].image_height = 16;
        g_menu_fr_track_lost_ruins_captions[1].image_pitch = 128;
        g_menu_fr_track_lost_ruins_captions[1].text = g_menu_track_display_names[3];
        g_menu_fr_track_lost_ruins_captions[1].x = -126;
        g_menu_fr_track_lost_ruins_captions[1].y = 20;
        g_menu_fr_track_lost_ruins_captions[2].image_width = 16;
        g_menu_fr_track_lost_ruins_captions[2].image_x = -142;
        g_menu_fr_track_lost_ruins_captions[2].image_y = 20;
        g_menu_fr_track_lost_ruins_captions[1].font_index = 0;
        g_menu_fr_track_lost_ruins_captions[2].image_height = 16;
        g_menu_fr_track_lost_ruins_captions[2].image_pitch = 128;
        g_menu_fr_track_lost_ruins_captions[2].text = g_menu_track_display_names[3];
        g_menu_fr_track_lost_ruins_captions[2].x = -126;
        g_menu_fr_track_lost_ruins_captions[2].y = 20;
        g_menu_fr_track_lost_ruins_captions[3].image_width = 16;
        g_menu_fr_track_lost_ruins_captions[3].image_x = -142;
        g_menu_fr_track_lost_ruins_captions[3].image_pixels = 0;
        g_menu_fr_track_lost_ruins_captions[3].image_y = 20;
        g_menu_fr_track_lost_ruins_captions[3].image_height = 16;
        g_menu_fr_track_lost_ruins_captions[2].font_index = 4;
        g_menu_fr_track_lost_ruins_captions[3].image_pitch = 128;
        g_menu_fr_track_lost_ruins_captions[3].text = g_menu_track_display_names[3];
        g_menu_fr_track_lost_ruins_captions[3].x = -126;
        g_menu_fr_track_lost_ruins_captions[3].y = 20;
        g_menu_fr_track_lost_ruins_captions[3].font_index = 4;

    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 16) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 16);
        /* record 0 */
        g_menu_fr_track_yodel_peaks_captions[0].text = g_menu_track_display_names[4];
        g_menu_fr_track_yodel_peaks_captions[0].x = -126;
        g_menu_fr_track_yodel_peaks_captions[0].y = 39;
        g_menu_fr_track_yodel_peaks_captions[0].font_index = 1;
        g_menu_fr_track_yodel_peaks_captions[1].image_pixels = 0;
        g_menu_fr_track_yodel_peaks_captions[1].image_x = -142;
        g_menu_fr_track_yodel_peaks_captions[1].image_y = 39;
        g_menu_fr_track_yodel_peaks_captions[1].image_width = 16;
        g_menu_fr_track_yodel_peaks_captions[1].image_height = 16;
        g_menu_fr_track_yodel_peaks_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_yodel_peaks_captions[1].text = g_menu_track_display_names[4];
        g_menu_fr_track_yodel_peaks_captions[1].x = -126;
        g_menu_fr_track_yodel_peaks_captions[1].y = 39;
        g_menu_fr_track_yodel_peaks_captions[1].font_index = 0;
        g_menu_fr_track_yodel_peaks_captions[2].image_pixels = 0;
        g_menu_fr_track_yodel_peaks_captions[2].image_x = -142;
        g_menu_fr_track_yodel_peaks_captions[2].image_y = 39;
        g_menu_fr_track_yodel_peaks_captions[2].image_width = 16;
        g_menu_fr_track_yodel_peaks_captions[2].image_height = 16;
        g_menu_fr_track_yodel_peaks_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_yodel_peaks_captions[2].text = g_menu_track_display_names[4];
        g_menu_fr_track_yodel_peaks_captions[2].x = -126;
        g_menu_fr_track_yodel_peaks_captions[2].y = 39;
        g_menu_fr_track_yodel_peaks_captions[2].font_index = 4;
        g_menu_fr_track_yodel_peaks_captions[3].image_pixels = 0;
        g_menu_fr_track_yodel_peaks_captions[3].image_x = -142;
        g_menu_fr_track_yodel_peaks_captions[3].image_y = 39;
        g_menu_fr_track_yodel_peaks_captions[3].image_width = 16;
        g_menu_fr_track_yodel_peaks_captions[3].image_height = 16;
        g_menu_fr_track_yodel_peaks_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_yodel_peaks_captions[3].text = g_menu_track_display_names[4];
        g_menu_fr_track_yodel_peaks_captions[3].x = -126;
        g_menu_fr_track_yodel_peaks_captions[3].y = 39;
        g_menu_fr_track_yodel_peaks_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 32) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 32);
        /* record 0 */
        g_menu_fr_track_cape_thor_captions[0].text = g_menu_track_display_names[5];
        g_menu_fr_track_cape_thor_captions[0].x = -126;
        g_menu_fr_track_cape_thor_captions[0].y = 58;
        g_menu_fr_track_cape_thor_captions[0].font_index = 1;
        g_menu_fr_track_cape_thor_captions[1].image_pixels = 0;
        g_menu_fr_track_cape_thor_captions[1].image_x = -142;
        g_menu_fr_track_cape_thor_captions[1].image_y = 58;
        g_menu_fr_track_cape_thor_captions[1].image_width = 16;
        g_menu_fr_track_cape_thor_captions[1].image_height = 16;
        g_menu_fr_track_cape_thor_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_cape_thor_captions[1].text = g_menu_track_display_names[5];
        g_menu_fr_track_cape_thor_captions[1].x = -126;
        g_menu_fr_track_cape_thor_captions[1].y = 58;
        g_menu_fr_track_cape_thor_captions[1].font_index = 0;
        g_menu_fr_track_cape_thor_captions[2].image_pixels = 0;
        g_menu_fr_track_cape_thor_captions[2].image_x = -142;
        g_menu_fr_track_cape_thor_captions[2].image_y = 58;
        g_menu_fr_track_cape_thor_captions[2].image_width = 16;
        g_menu_fr_track_cape_thor_captions[2].image_height = 16;
        g_menu_fr_track_cape_thor_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_cape_thor_captions[2].text = g_menu_track_display_names[5];
        g_menu_fr_track_cape_thor_captions[2].x = -126;
        g_menu_fr_track_cape_thor_captions[2].y = 58;
        g_menu_fr_track_cape_thor_captions[2].font_index = 4;
        g_menu_fr_track_cape_thor_captions[3].image_pixels = 0;
        g_menu_fr_track_cape_thor_captions[3].image_x = -142;
        g_menu_fr_track_cape_thor_captions[3].image_y = 58;
        g_menu_fr_track_cape_thor_captions[3].image_width = 16;
        g_menu_fr_track_cape_thor_captions[3].image_height = 16;
        g_menu_fr_track_cape_thor_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_cape_thor_captions[3].text = g_menu_track_display_names[5];
        g_menu_fr_track_cape_thor_captions[3].x = -126;
        g_menu_fr_track_cape_thor_captions[3].y = 58;
        g_menu_fr_track_cape_thor_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 64) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 64);
        /* record 0 */
        g_menu_fr_track_tokyo_bullet_captions[0].text = g_menu_track_display_names[6];
        g_menu_fr_track_tokyo_bullet_captions[0].x = -126;
        g_menu_fr_track_tokyo_bullet_captions[0].y = 77;
        g_menu_fr_track_tokyo_bullet_captions[0].font_index = 1;
        g_menu_fr_track_tokyo_bullet_captions[1].image_pixels = 0;
        g_menu_fr_track_tokyo_bullet_captions[1].image_x = -142;
        g_menu_fr_track_tokyo_bullet_captions[1].image_y = 77;
        g_menu_fr_track_tokyo_bullet_captions[1].image_width = 16;
        g_menu_fr_track_tokyo_bullet_captions[1].image_height = 16;
        g_menu_fr_track_tokyo_bullet_captions[1].image_pitch = 128;
        /* record 1 */
        g_menu_fr_track_tokyo_bullet_captions[1].text = g_menu_track_display_names[6];
        g_menu_fr_track_tokyo_bullet_captions[1].x = -126;
        g_menu_fr_track_tokyo_bullet_captions[1].y = 77;
        g_menu_fr_track_tokyo_bullet_captions[1].font_index = 0;
        g_menu_fr_track_tokyo_bullet_captions[2].image_pixels = 0;
        g_menu_fr_track_tokyo_bullet_captions[2].image_x = -142;
        g_menu_fr_track_tokyo_bullet_captions[2].image_y = 77;
        g_menu_fr_track_tokyo_bullet_captions[2].image_width = 16;
        g_menu_fr_track_tokyo_bullet_captions[2].image_height = 16;
        g_menu_fr_track_tokyo_bullet_captions[2].image_pitch = 128;
        /* record 2 */
        g_menu_fr_track_tokyo_bullet_captions[2].text = g_menu_track_display_names[6];
        g_menu_fr_track_tokyo_bullet_captions[2].x = -126;
        g_menu_fr_track_tokyo_bullet_captions[2].y = 77;
        g_menu_fr_track_tokyo_bullet_captions[2].font_index = 4;
        g_menu_fr_track_tokyo_bullet_captions[3].image_pixels = 0;
        g_menu_fr_track_tokyo_bullet_captions[3].image_x = -142;
        g_menu_fr_track_tokyo_bullet_captions[3].image_y = 77;
        g_menu_fr_track_tokyo_bullet_captions[3].image_width = 16;
        g_menu_fr_track_tokyo_bullet_captions[3].image_height = 16;
        g_menu_fr_track_tokyo_bullet_captions[3].image_pitch = 128;
        /* record 3 */
        g_menu_fr_track_tokyo_bullet_captions[3].text = g_menu_track_display_names[6];
        g_menu_fr_track_tokyo_bullet_captions[3].x = -126;
        g_menu_fr_track_tokyo_bullet_captions[3].y = 77;
        g_menu_fr_track_tokyo_bullet_captions[3].font_index = 4;
    }
    initialized_groups = g_menu_fr_track_label_loaded_groups;
    if ((initialized_groups & 128) == 0) {
        g_menu_fr_track_label_loaded_groups = (unsigned char)(initialized_groups | 128);
        /* record 0 */
        g_menu_fr_best_times_track_captions[2].text = g_menu_track_display_names[0];
        g_menu_fr_best_times_track_captions[2].x = -27;
        g_menu_fr_best_times_track_captions[2].y = -67;
        g_menu_fr_best_times_track_captions[2].font_index = 3;
        g_menu_fr_best_times_track_captions[3].image_pixels = 0;
        g_menu_fr_best_times_track_captions[3].image_x = -43;
        g_menu_fr_best_times_track_captions[3].image_y = -67;
        g_menu_fr_best_times_track_captions[3].image_width = 16;
        g_menu_fr_best_times_track_captions[3].image_height = 16;
        g_menu_fr_best_times_track_captions[3].image_pitch = 128;
        /* record 1 */
        g_menu_fr_best_times_track_captions[3].text = g_menu_track_display_names[0];
        g_menu_fr_best_times_track_captions[3].x = -27;
        g_menu_fr_best_times_track_captions[3].y = -67;
        g_menu_fr_best_times_track_captions[3].font_index = 2;
        g_menu_fr_best_times_track_captions[4].image_pixels = 0;
        g_menu_fr_best_times_track_captions[4].image_x = -43;
        g_menu_fr_best_times_track_captions[4].image_y = -67;
        g_menu_fr_best_times_track_captions[4].image_width = 16;
        g_menu_fr_best_times_track_captions[4].image_height = 16;
        g_menu_fr_best_times_track_captions[4].image_pitch = 128;
        /* record 2 */
        g_menu_fr_best_times_track_captions[4].text = g_menu_track_display_names[1];
        g_menu_fr_best_times_track_captions[4].x = -27;
        g_menu_fr_best_times_track_captions[4].y = -67;
        g_menu_fr_best_times_track_captions[4].font_index = 3;
        g_menu_fr_best_times_track_captions[5].image_pixels = 0;
        g_menu_fr_best_times_track_captions[5].image_x = -43;
        g_menu_fr_best_times_track_captions[5].image_y = -67;
        g_menu_fr_best_times_track_captions[5].image_width = 16;
        g_menu_fr_best_times_track_captions[5].image_height = 16;
        g_menu_fr_best_times_track_captions[5].image_pitch = 128;
        /* record 3 */
        g_menu_fr_best_times_track_captions[5].text = g_menu_track_display_names[1];
        g_menu_fr_best_times_track_captions[5].x = -27;
        g_menu_fr_best_times_track_captions[5].y = -67;
        g_menu_fr_best_times_track_captions[5].font_index = 2;
        g_menu_fr_best_times_track_captions[6].image_pixels = 0;
        g_menu_fr_best_times_track_captions[6].image_x = -43;
        g_menu_fr_best_times_track_captions[6].image_y = -67;
        g_menu_fr_best_times_track_captions[6].image_width = 16;
        g_menu_fr_best_times_track_captions[6].image_height = 16;
        g_menu_fr_best_times_track_captions[6].image_pitch = 128;
        /* record 4 */
        g_menu_fr_best_times_track_captions[6].text = g_menu_track_display_names[2];
        g_menu_fr_best_times_track_captions[6].x = -27;
        g_menu_fr_best_times_track_captions[6].y = -67;
        g_menu_fr_best_times_track_captions[6].font_index = 3;
        g_menu_fr_best_times_track_captions[7].image_pixels = 0;
        g_menu_fr_best_times_track_captions[7].image_x = -43;
        g_menu_fr_best_times_track_captions[7].image_y = -67;
        g_menu_fr_best_times_track_captions[7].image_width = 16;
        g_menu_fr_best_times_track_captions[7].image_height = 16;
        g_menu_fr_best_times_track_captions[7].image_pitch = 128;
        /* record 5 */
        g_menu_fr_best_times_track_captions[7].text = g_menu_track_display_names[2];
        g_menu_fr_best_times_track_captions[7].x = -27;
        g_menu_fr_best_times_track_captions[7].y = -67;
        g_menu_fr_best_times_track_captions[7].font_index = 2;
        g_menu_fr_best_times_track_captions[8].image_pixels = 0;
        g_menu_fr_best_times_track_captions[8].image_x = -43;
        g_menu_fr_best_times_track_captions[8].image_y = -67;
        g_menu_fr_best_times_track_captions[8].image_width = 16;
        g_menu_fr_best_times_track_captions[8].image_height = 16;
        g_menu_fr_best_times_track_captions[8].image_pitch = 128;
        /* record 6 */
        g_menu_fr_best_times_track_captions[8].text = g_menu_track_display_names[3];
        g_menu_fr_best_times_track_captions[8].x = -27;
        g_menu_fr_best_times_track_captions[8].y = -67;
        g_menu_fr_best_times_track_captions[8].font_index = 3;
        g_menu_fr_best_times_track_captions[9].image_pixels = 0;
        g_menu_fr_best_times_track_captions[9].image_x = -43;
        g_menu_fr_best_times_track_captions[9].image_y = -67;
        g_menu_fr_best_times_track_captions[9].image_width = 16;
        g_menu_fr_best_times_track_captions[9].image_height = 16;
        g_menu_fr_best_times_track_captions[9].image_pitch = 128;
        /* record 7 */
        g_menu_fr_best_times_track_captions[9].text = g_menu_track_display_names[3];
        g_menu_fr_best_times_track_captions[9].x = -27;
        g_menu_fr_best_times_track_captions[9].y = -67;
        g_menu_fr_best_times_track_captions[9].font_index = 2;
        g_menu_fr_best_times_track_captions[10].image_pixels = 0;
        g_menu_fr_best_times_track_captions[10].image_x = -43;
        g_menu_fr_best_times_track_captions[10].image_y = -67;
        g_menu_fr_best_times_track_captions[10].image_width = 16;
        g_menu_fr_best_times_track_captions[10].image_height = 16;
        g_menu_fr_best_times_track_captions[10].image_pitch = 128;
        /* record 8 */
        g_menu_fr_best_times_track_captions[10].text = g_menu_track_display_names[4];
        g_menu_fr_best_times_track_captions[10].x = -27;
        g_menu_fr_best_times_track_captions[10].y = -67;
        g_menu_fr_best_times_track_captions[10].font_index = 3;
        g_menu_fr_best_times_track_captions[11].image_pixels = 0;
        g_menu_fr_best_times_track_captions[11].image_x = -43;
        g_menu_fr_best_times_track_captions[11].image_y = -67;
        g_menu_fr_best_times_track_captions[11].image_width = 16;
        g_menu_fr_best_times_track_captions[11].image_height = 16;
        g_menu_fr_best_times_track_captions[11].image_pitch = 128;
        /* record 9 */
        g_menu_fr_best_times_track_captions[11].text = g_menu_track_display_names[4];
        g_menu_fr_best_times_track_captions[11].x = -27;
        g_menu_fr_best_times_track_captions[11].y = -67;
        g_menu_fr_best_times_track_captions[11].font_index = 2;
        g_menu_fr_best_times_track_captions[12].image_pixels = 0;
        g_menu_fr_best_times_track_captions[12].image_x = -43;
        g_menu_fr_best_times_track_captions[12].image_y = -67;
        g_menu_fr_best_times_track_captions[12].image_width = 16;
        g_menu_fr_best_times_track_captions[12].image_height = 16;
        g_menu_fr_best_times_track_captions[12].image_pitch = 128;
        /* record 10 */
        g_menu_fr_best_times_track_captions[12].text = g_menu_track_display_names[5];
        g_menu_fr_best_times_track_captions[12].x = -27;
        g_menu_fr_best_times_track_captions[12].y = -67;
        g_menu_fr_best_times_track_captions[12].font_index = 3;
        g_menu_fr_best_times_track_captions[13].image_pixels = 0;
        g_menu_fr_best_times_track_captions[13].image_x = -43;
        g_menu_fr_best_times_track_captions[13].image_y = -67;
        g_menu_fr_best_times_track_captions[13].image_width = 16;
        g_menu_fr_best_times_track_captions[13].image_height = 16;
        g_menu_fr_best_times_track_captions[13].image_pitch = 128;
        /* record 11 */
        g_menu_fr_best_times_track_captions[13].text = g_menu_track_display_names[5];
        g_menu_fr_best_times_track_captions[13].x = -27;
        g_menu_fr_best_times_track_captions[13].y = -67;
        g_menu_fr_best_times_track_captions[13].font_index = 2;
        g_menu_fr_best_times_track_captions[14].image_pixels = 0;
        g_menu_fr_best_times_track_captions[14].image_x = -43;
        g_menu_fr_best_times_track_captions[14].image_y = -67;
        g_menu_fr_best_times_track_captions[14].image_width = 16;
        g_menu_fr_best_times_track_captions[14].image_height = 16;
        g_menu_fr_best_times_track_captions[14].image_pitch = 128;
        /* record 12 */
        g_menu_fr_best_times_track_captions[14].text = g_menu_track_display_names[6];
        g_menu_fr_best_times_track_captions[14].x = -27;
        g_menu_fr_best_times_track_captions[14].y = -67;
        g_menu_fr_best_times_track_captions[14].font_index = 3;
        g_menu_fr_best_times_track_captions[15].image_pixels = 0;
        g_menu_fr_best_times_track_captions[15].image_x = -43;
        g_menu_fr_best_times_track_captions[15].image_y = -67;
        g_menu_fr_best_times_track_captions[15].image_width = 16;
        g_menu_fr_best_times_track_captions[15].image_height = 16;
        g_menu_fr_best_times_track_captions[15].image_pitch = 128;
        /* record 13 */
        g_menu_fr_best_times_track_captions[15].text = g_menu_track_display_names[6];
        g_menu_fr_best_times_track_captions[15].x = -27;
        g_menu_fr_best_times_track_captions[15].y = -67;
        g_menu_fr_best_times_track_captions[15].font_index = 2;
    }

    /* Original menu ordering, including the default object at slot 21. */
    g_FtInitialMenuObjectTable[0] = FT_INITIAL_MENU_OBJECT0_ADDRESS;
    g_FtInitialMenuObjectTable[1] = FT_INITIAL_MENU_OBJECT1_ADDRESS;
    g_FtInitialMenuObjectTable[2] = FT_INITIAL_MENU_OBJECT2_ADDRESS;
    g_FtInitialMenuObjectTable[3] = FT_INITIAL_MENU_OBJECT3_ADDRESS;
    g_FtInitialMenuObjectTable[4] = FT_INITIAL_MENU_OBJECT4_ADDRESS;
    g_FtInitialMenuObjectTable[5] = FT_INITIAL_MENU_OBJECT5_ADDRESS;
    g_FtInitialMenuObjectTable[6] = FT_INITIAL_MENU_OBJECT6_ADDRESS;
    g_FtInitialMenuObjectTable[7] = FT_INITIAL_MENU_OBJECT7_ADDRESS;
    g_FtInitialMenuObjectTable[8] = FT_INITIAL_MENU_OBJECT8_ADDRESS;
    g_FtInitialMenuObjectTable[9] = FT_INITIAL_MENU_OBJECT9_ADDRESS;
    g_FtInitialMenuObjectTable[10] = FT_INITIAL_MENU_OBJECT10_ADDRESS;
    g_FtInitialMenuObjectTable[11] = FT_INITIAL_MENU_OBJECT11_ADDRESS;
    g_FtInitialMenuObjectTable[12] = FT_INITIAL_MENU_OBJECT12_ADDRESS;
    g_FtInitialMenuObjectTable[13] = FT_INITIAL_MENU_OBJECT13_ADDRESS;
    g_FtInitialMenuObjectTable[14] = FT_INITIAL_MENU_OBJECT14_ADDRESS;
    g_FtInitialMenuObjectTable[15] = FT_INITIAL_MENU_OBJECT15_ADDRESS;
    g_FtInitialMenuObjectTable[16] = FT_INITIAL_MENU_OBJECT16_ADDRESS;
    g_FtInitialMenuObjectTable[17] = FT_INITIAL_MENU_OBJECT17_ADDRESS;
    g_FtInitialMenuObjectTable[18] = FT_INITIAL_MENU_OBJECT18_ADDRESS;
    g_FtInitialMenuObjectTable[19] = FT_INITIAL_MENU_OBJECT19_ADDRESS;
    g_FtInitialMenuObjectTable[20] = FT_INITIAL_MENU_OBJECT20_ADDRESS;
    g_FtInitialMenuObjectTable[21] = FT_DEFAULT_MENU_OBJECT_ADDRESS;
    g_FtInitialMenuObjectTable[22] = FT_INITIAL_MENU_OBJECT22_ADDRESS;
    g_FtInitialMenuObjectTable[23] = FT_INITIAL_MENU_OBJECT23_ADDRESS;
    g_FtInitialMenuObjectTable[24] = FT_INITIAL_MENU_OBJECT24_ADDRESS;
    ft_app_initialize_input_defaults();

    bank_byte_offset = 0;
    do {
        menu_object_address = U32_AT(FT_INITIAL_MENU_OBJECT_TABLE_BYTES + bank_byte_offset);
        bank_byte_offset += 4;
        U32_AT((unsigned char *)FT_MENU_SELECTION_INDICES - 4 + bank_byte_offset) = U32_AT(menu_object_address + 20);
    } while (bank_byte_offset < 100);

    for (configuration_word_index = 0; configuration_word_index < 210; ++configuration_word_index) {
        g_FtConfigurationWords[configuration_word_index] = g_FtDefaultConfigurationWords[configuration_word_index];
    }
    if (ft_file_check_readable_file("fun_win.btz") != 0) {
        ft_file_read_exact_file_slice_at_offset("fun_win.btz", &configuration_version, 4, 0);
        if (configuration_version == 31) {
            ft_file_read_exact_file_slice_at_offset("fun_win.btz", (void *)FT_SERIALIZED_INPUT_CONFIGURATION_ADDRESS, 1431, 0);
        }
    }

    g_FtComplementaryInputMode = 3 - g_FtInputMode;
    if ((long)g_FtPersistentInputSelection < (long)g_FtInputSelectionUpperBound) {
        g_FtInputSelectionUpperBound = g_FtPersistentInputSelection;
    }

    bank_byte_offset = 0;
    do {
        /* A pointer cursor keeps the original register allocation; an integer
         * cursor holding the table address makes MSVC 4.2 hoist it. */
        selection_cursor = FT_MENU_SELECTION_INDICES;
        entry_byte_offset = bank_byte_offset;
        do {
            menu_object_address = U32_AT(FT_ORIGINAL_MENU_OBJECT_TABLE_BYTES + entry_byte_offset);
            {
                /* Preserve the source snapshot across the table write. */
                const unsigned long saved_selection_index = *selection_cursor;
                U32_AT(FT_MENU_OBJECT_POINTER_BANK_BYTES + entry_byte_offset) = menu_object_address;
                selection_cursor += 1;
                entry_byte_offset += 4;
                U32_AT(menu_object_address + 20) = saved_selection_index;
            }
        } while (selection_cursor < (FT_MENU_SELECTION_INDICES + 25));
        menu_object_address = U32_AT(FT_MENU_OBJECT_POINTER_BANK_BYTES + bank_byte_offset);
        U32_AT(menu_object_address + 20) = 0;
        bank_byte_offset += 100;
        /* Keep this lookup separate from the inner-loop entry_byte_offset counter. */
        menu_object_address = U32_AT(U32_AT(FT_MENU_OBJECT_POINTER_BANK_BYTES + (bank_byte_offset - 40)) + 16);
        U32_AT(menu_object_address + 8) = g_FtPersistentInputSelection;
    } while (bank_byte_offset < 600);

    g_menu_screens_by_language[1] = FT_MENU_OBJECT_BANK_STORAGE1_ADDRESS;
    g_menu_screens_by_language[2] = FT_MENU_OBJECT_BANK_STORAGE2_ADDRESS;
    g_menu_screens_by_language[0] = FT_MENU_OBJECT_BANK_STORAGE0_ADDRESS;
    g_menu_screens_by_language[3] = FT_MENU_OBJECT_BANK_STORAGE3_ADDRESS;

    g_menu_display_width = ((FtDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndex].width;
    g_menu_display_height = ((FtDisplayDimensions *)g_display_dimensions)[g_FtDisplayModeIndex].height;
    g_menu_screens_by_language[4] = FT_MENU_OBJECT_BANK_STORAGE4_ADDRESS;
    g_menu_screens_by_language[5] = FT_MENU_OBJECT_BANK_STORAGE5_ADDRESS;
    /* Typed pointer stores: a second integer copy of the same address makes
     * MSVC 4.2 hoist it into EBX/EDX for the whole routine; the original
     * keeps the immediates in place. */
    *(struct FtMenuObjectRecord **)&g_FtRendererDefaultObject = &g_menu_language_page;
    g_FtRendererTransitionCallbacks = FT_RENDERER_DEFAULT_TRANSITION_CALLBACKS_ADDRESS;
    g_input_state_byte_table_base = FT_INPUT_STATE_BYTES_ADDRESS;
    g_menu_assignable_keys = FT_RENDERER_DEFAULT_AUXILIARY_TABLE_ADDRESS;
    g_menu_transitions = FT_RENDERER_DEFAULT_TRANSITIONS_ADDRESS;
    g_menu_transition_count = 25;
    g_FtRendererSharedStatePointer = g_FtRendererSharedState;
    *(struct FtMenuObjectRecord ***)&g_menu_screens = g_menu_en_screens;
    g_menu_font_table = FT_SYSTEM_FONT_HANDLES_ADDRESS;
    g_menu_view_scale = 1;
    g_menu_is_coordinate_scaling = 0;
    g_menu_is_entry_selection_kept = 1;

    ft_app_initialize_renderer_interaction_state();
    return FT_DEFAULT_MENU_OBJECT_ADDRESS;
}

#undef U32_AT
#undef g_display_dimensions
#undef g_FtInitialMenuObjectTable
#undef g_FtDefaultConfigurationWords
#undef g_FtConfigurationWords
#undef g_FtRendererSharedState
#undef g_FtRendererDefaultObject
#undef g_FtRendererTransitionCallbacks
#undef g_input_state_byte_table_base
#undef g_FtRendererSharedStatePointer
#undef g_FtDisplayModeIndex
#undef g_FtComplementaryInputMode
#undef g_FtInputMode
#undef g_FtInputSelectionUpperBound
#undef g_FtPersistentInputSelection
#undef FT_INITIAL_MENU_OBJECT0_ADDRESS
#undef FT_INITIAL_MENU_OBJECT1_ADDRESS
#undef FT_INITIAL_MENU_OBJECT2_ADDRESS
#undef FT_INITIAL_MENU_OBJECT3_ADDRESS
#undef FT_INITIAL_MENU_OBJECT4_ADDRESS
#undef FT_INITIAL_MENU_OBJECT5_ADDRESS
#undef FT_INITIAL_MENU_OBJECT6_ADDRESS
#undef FT_INITIAL_MENU_OBJECT7_ADDRESS
#undef FT_INITIAL_MENU_OBJECT8_ADDRESS
#undef FT_INITIAL_MENU_OBJECT9_ADDRESS
#undef FT_INITIAL_MENU_OBJECT10_ADDRESS
#undef FT_INITIAL_MENU_OBJECT11_ADDRESS
#undef FT_INITIAL_MENU_OBJECT12_ADDRESS
#undef FT_INITIAL_MENU_OBJECT13_ADDRESS
#undef FT_INITIAL_MENU_OBJECT14_ADDRESS
#undef FT_INITIAL_MENU_OBJECT15_ADDRESS
#undef FT_INITIAL_MENU_OBJECT16_ADDRESS
#undef FT_INITIAL_MENU_OBJECT17_ADDRESS
#undef FT_INITIAL_MENU_OBJECT18_ADDRESS
#undef FT_INITIAL_MENU_OBJECT19_ADDRESS
#undef FT_INITIAL_MENU_OBJECT20_ADDRESS
#undef FT_DEFAULT_MENU_OBJECT_ADDRESS
#undef FT_INITIAL_MENU_OBJECT22_ADDRESS
#undef FT_INITIAL_MENU_OBJECT23_ADDRESS
#undef FT_INITIAL_MENU_OBJECT24_ADDRESS
#undef FT_INITIAL_MENU_OBJECT_TABLE_BYTES
#undef FT_MENU_SELECTION_INDICES
#undef FT_SERIALIZED_INPUT_CONFIGURATION_ADDRESS
#undef FT_ORIGINAL_MENU_OBJECT_TABLE_BYTES
#undef FT_MENU_OBJECT_POINTER_BANK_BYTES
#undef FT_MENU_OBJECT_BANK_STORAGE1_ADDRESS
#undef FT_MENU_OBJECT_BANK_STORAGE2_ADDRESS
#undef FT_MENU_OBJECT_BANK_STORAGE0_ADDRESS
#undef FT_MENU_OBJECT_BANK_STORAGE3_ADDRESS
#undef FT_MENU_OBJECT_BANK_STORAGE4_ADDRESS
#undef FT_MENU_OBJECT_BANK_STORAGE5_ADDRESS
#undef FT_RENDERER_DEFAULT_TRANSITION_CALLBACKS_ADDRESS
#undef FT_INPUT_STATE_BYTES_ADDRESS
#undef FT_RENDERER_DEFAULT_AUXILIARY_TABLE_ADDRESS
#undef FT_RENDERER_DEFAULT_TRANSITIONS_ADDRESS
#undef FT_SYSTEM_FONT_HANDLES_ADDRESS

/*
 * Advance the active render sequence and submit its software-render state.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "reconstruction/absolute_symbols.h"

/*
 * Processes runtime input for the main menu and related menu states.
 *
 * Probable original compilation unit: 0x004095F0-0x00409ED0
 * Compiler profile: MSVC 4.2 /O2
 */
void *memcpy(void *, const void *, unsigned int);
void *memset(void *, int, unsigned int);

extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;
extern FtAddress32 g_menu_credits_second_sprite;
extern long g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
/* Storage owners referenced by address (no original number left in code).
 * MSVC 4.2 allocates registers from the count of names declared before a
 * routine: each new name here is balanced by a removed unused one or by a
 * parameter of FtRaceResultsCompilationContext (see the unit manifest). */
extern FtAddress32 g_menu_language_pages[6][FT_MENU_PAGE_COUNT];
extern FtAddress32 g_menu_intro_video_files;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
/* This declaration order restores the menu-gate loads and the secondary-list
 * owner reload under MSVC 4.2 /O2 /G5; all neighboring bodies stay unchanged. */

extern unsigned char * g_gfx_software_framebuffer;
extern unsigned short g_menu_snapshot_player_mode;

extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern long g_menu_network_ready_state;
extern long g_menu_voice_first_handle;
extern long g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern long g_menu_applied_cd_volume;
extern long g_net_active_direct_play_player_count;
extern int g_menu_snapshot_entry_index;
extern long g_menu_resource_page_command_seen;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;

extern long g_menu_is_first_frontend_entry;
/* 0x004BE560 is the frontend decoder time, a double (fld/fstp qword in
 * 0x00402BB0); 0x004BE56C is its frame counter. The double store gives the
 * original scheduling of the framebuffer clear. */
extern double g_menu_intro_frame_time;
extern long g_menu_page_entry_frame_count;
extern long g_menu_intro_frame_index;
extern int32_t g_app_system_font_handles[8];
extern FtCdpDecoder g_menu_intro_decoder;
extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern FtAddress32 g_menu_blend_palette;
extern long g_menu_selector_spin_time;

extern long g_menu_is_loaded;
extern long g_menu_is_track_picture_dirty;
extern FtAddress32 g_menu_title_sprite;
extern long g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern long g_menu_is_key_conflict_shown;

extern void __cdecl ft_app_process_keyboard_cheat_codes(void);                 /* 00409ED0 */
extern void __cdecl ft_render_graphics_backend_dispatch30(int value);       /* 00456D70 */
extern unsigned char *__cdecl ft_audio_resolve_sound_voice_handle(int handle);    /* 00457BD0 */
extern void __cdecl ft_audio_clear_direct_sound_output_buffer_forwarder(void);    /* 00457A40 */
 /* 00403D10 */
extern int __cdecl ft_render_measure_lft_text_width(const char *text, int font); /* 00456600 */
extern long __cdecl ft_render_lft_text(const char *text, long font, long x, long y); /* 00456790 */
extern void __cdecl ft_gfx_present_software_framebuffer(void);               /* 00403D70 */
extern int __cdecl ft_file_get_file_size_by_path(const char *path);         /* 00457760 */
extern long __cdecl ft_file_read_exact_file_slice_at_offset(const char *path, void *dst, unsigned long size, long offset); /* 00457550 */
extern long __cdecl ft_gfx_start_non_positional_sound(unsigned long block_index, unsigned long resource_index,
    unsigned long attenuated_value, unsigned long field_14); /* 00403D10 */
extern void __cdecl ft_gfx_initialize_cdp_decoder_from_file_data(void *state);  /* 004124C0 */
extern void __cdecl ft_audio_release_sound_resource_allocation_by_index(int a, int b, int c); /* 00458EB0 */
extern void __cdecl ft_app_initialize_menu_canada_scene_resources(void);                 /* 0040C930 */
extern void __cdecl ft_app_set_menu_input_lock_time(int value);  /* 00410CB0 */


#define g_menu_needs_redraw (*(int *)&g_menu_needs_redraw)
#define g_menu_available_car_count (*(int *)&g_menu_available_car_count)
#define g_menu_is_track_picture_refresh_requested (*(int *)&g_menu_is_track_picture_refresh_requested)
/* Origine : 0x004095F0 ProcessMainMenuInputAndState. */
/*
 *
 * Two byte-sized inputs are observed in the original ABI. `input_code` is used
 * when matching entries in the current menu/list records. `command` is the
 * navigation/action byte (notably 0xFA, 0xFD, 0x06 and 0x03).
 *
 * Names are functional reconstruction names derived from local usage and existing ledgers.
 *
 * Parameters:
 *   input_code: byte matched against menu entry keys.
 *   command: signed navigation or action command byte.
 * Returns: 0x441 when input was consumed by the menu state, otherwise 0.
 */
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
    unsigned char *voice;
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
            return 0x441;
        }
        g_menu_credits_time = 0.0;
    }

    /* A second timer terminates an audio/voice sequence. */
    if (0.0 < g_menu_voice_timer) {
        if (g_menu_voice_timer < 1278.0) {
            (*(long *)&g_menu_voice_timer) = 0;
            ((((long *)&g_menu_voice_timer))[1]) = 0x4093F800;
            ft_render_graphics_backend_dispatch30((*(long *)&g_menu_white_palette));

            voice = ft_audio_resolve_sound_voice_handle(g_menu_voice_first_handle);
            (*(unsigned char **)&g_menu_last_voice) = voice;
            if (voice != NULL) {
                *(int *)(voice + 0x10) = 0;
            }

            voice = ft_audio_resolve_sound_voice_handle(g_menu_voice_second_handle);
            (*(unsigned char **)&g_menu_last_voice) = voice;
            if (voice != NULL) {
                *(int *)(voice + 0x10) = 0;
            }
            ft_audio_clear_direct_sound_output_buffer_forwarder();
            return 0x441;
        }
    }

    cmd = command;

    /* Some menu contexts swallow the cmd immediately. */
    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_NETWORK_SESSION]) == (*(unsigned char **)&g_menu_snapshot_page)) {
        if (cmd == (signed char)0xFA && g_menu_network_session.role == 4) {
            return 0x441;
        }
        if (cmd == (signed char)0xFA && g_menu_network_session.role == 3) {
            return 0x441;
        }
        if (cmd != 6 || g_menu_network_session.role != 3 || g_net_active_direct_play_player_count <= 0) {
            return 0x441;
        }
    }

    abs_command = cmd < 0 ? -(int)cmd : (int)cmd;
    if (abs_command != 0) {
        g_menu_needs_redraw = 1;
    } else {
        if (g_menu_snapshot_player_mode != 0) {
            g_menu_needs_redraw = 1;
        }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]) == (*(unsigned char **)&g_menu_snapshot_page)) {
        if (g_menu_snapshot_entry_index == 0) {
            if (*(int *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_RACE_OPTIONS]) + 0x10) + 8) == 0) {
                if (abs_command == 3) {
                    ft_gfx_start_non_positional_sound(0, 2, 0xFDE8, 0x55F0);
                    return 0x441;
                }
            }
        }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_LANGUAGE]) != (*(unsigned char **)&g_menu_snapshot_page)) {
        switch (abs_command) {
        case 1: ft_gfx_start_non_positional_sound(0, 1, 0xC350, 0x55F0); break;
        case 2: ft_gfx_start_non_positional_sound(0, 1, 0xC350, 0x55F0); break;
        case 3: ft_gfx_start_non_positional_sound(0, 1, 0xC350, 0x55F0); break;
        case 4: ft_gfx_start_non_positional_sound(0, 1, 0xC350, 0x55F0); break;
        case 5: ft_gfx_start_non_positional_sound(0, 1, 0xC350, 0x55F0); break;
        case 6: ft_gfx_start_non_positional_sound(0, 0, 0xC350, 0x55F0); break;
        }
    }

    /* Paired state toggles. */
    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_OPTIONS]) == (*(unsigned char **)&g_menu_snapshot_page) && g_menu_snapshot_entry_index == 2 &&
        (g_settings_menu.player_controls[1] == 1 || g_settings_menu.player_controls[1] == 2)) {
        if (g_settings_menu.player_controls[0] == 0 && cmd == 3) {
            g_settings_menu.player_controls[0] = 2;
        } else if (g_settings_menu.player_controls[0] == 3 && cmd == (signed char)0xFD) {
            g_settings_menu.player_controls[0] = 1;
        }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_OPTIONS]) == (*(unsigned char **)&g_menu_snapshot_page) && g_menu_snapshot_entry_index == 2 &&
        (g_settings_menu.player_controls[0] == 1 || g_settings_menu.player_controls[0] == 2)) {
        if (g_settings_menu.player_controls[1] == 0 && cmd == 3) {
            g_settings_menu.player_controls[1] = 2;
        } else if (g_settings_menu.player_controls[1] == 3 && cmd == (signed char)0xFD) {
            g_settings_menu.player_controls[1] = 1;
        }
    }

    /* Resource-selection/menu page. */
    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_LANGUAGE]) == (*(unsigned char **)&g_menu_snapshot_page)) {
        if (cmd != 0) {
            g_menu_resource_page_command_seen = 1;
        }

        if ((g_settings_menu.language == 0 && cmd == 3) ||
            (g_settings_menu.language == 2 && cmd == (signed char)0xFD)) {
            g_settings_menu.language = 1;
        }

        if (cmd == 6 && g_menu_voice_timer == 0.0) {
            /* Rebuild option list, excluding a small local set. */
            {
            g_settings_menu.language = 5;
            g_menu_language_index = 5;
            (*(int *)&g_menu_screens) = (*(int *)&g_menu_screens_by_language[5]);
            candidate_output = (int *)g_menu_available_car_indices;
            /* Pages françaises (langue 5). */
            memcpy(g_menu_pages, g_menu_language_pages[5], sizeof(g_menu_pages));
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

            *(int *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]) + 0x10) + 8) = g_menu_available_car_count - 1;
            *(int *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]) + 0x10) + 8) = g_menu_available_car_count - 1;

            width = *(int *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]) + 0x10) + 8);
            if (width < g_settings_menu.player_cars[0]) g_settings_menu.player_cars[0] = width;
            width = *(int *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]) + 0x10) + 8);
            if (width < g_settings_menu.player_cars[1]) g_settings_menu.player_cars[1] = width;

            if (g_menu_is_first_frontend_entry != 0) {
                /* Reset the frontend decoder time (double) and frame counter,
                 * then clear the 320x200 8-bit framebuffer (16000 DWORDs). */
                g_menu_intro_frame_time = 0.0;
                g_menu_intro_frame_index = 0;
                g_menu_voice_timer = 0.01;
                memset(g_gfx_software_framebuffer, 0, 0xFA00);

                {
                    int text_width;
                    text_width = ft_render_measure_lft_text_width(
                        *(const char **)(((unsigned char *)&g_menu_texts_by_language) + 0xB8u + g_menu_language_index * 200),
                        g_app_system_font_handles[7]);
                    ft_render_lft_text(
                        *(const char **)(((unsigned char *)&g_menu_texts_by_language) + 0xB8u + g_menu_language_index * 200),
                        g_app_system_font_handles[7], 160 - (text_width / 2), 94);
                    ft_gfx_present_software_framebuffer();
                }

                /* Original loop uses a byte offset 0,4,...,20. */
                for (i = 0; i < 24; i += 4) {
                    const char *path = *(const char **)((unsigned char *)&g_menu_intro_video_files + i);
                    void *allocation;
                    file_size = ft_file_get_file_size_by_path(path);
                    allocation = operator new((unsigned int)file_size);
                    path = *(const char **)((unsigned char *)&g_menu_intro_video_files + i);
                    /* Les six animations CDP d'introduction, 4 octets par entrée (i avance de 4). */
                    *(void **)((unsigned char *)g_menu_intro_videos + i) = allocation;
                    ft_file_read_exact_file_slice_at_offset(path, allocation, file_size, 0);
                }

                memset(g_gfx_software_framebuffer, 0, 0xFA00);
                ft_gfx_present_software_framebuffer();
                g_menu_intro_decoder.file_data = g_menu_intro_videos[0];
                g_menu_intro_decoder.output_pixels = (int)g_gfx_software_framebuffer;
                ft_gfx_initialize_cdp_decoder_from_file_data(&g_menu_intro_decoder);
            } else {
                g_menu_ripple_in_time = 0.01;
                ft_audio_release_sound_resource_allocation_by_index(0, 0, 3);
                ft_app_initialize_menu_canada_scene_resources();
            }
        }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_MAIN]) == (*(unsigned char **)&g_menu_snapshot_page) && cmd == (signed char)0xFA) {
        return 0x441;
    }
    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_MAIN]) == (*(unsigned char **)&g_menu_snapshot_page) && cmd == 6) {
        *(unsigned short *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_GAME_MODE]) + 0x10) + 0x1A) = 1;
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_MULTIPLAYER]) == (*(unsigned char **)&g_menu_snapshot_page) && cmd == 6) {
        int toggled = *(int *)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_MULTIPLAYER]) + 0x14);
        toggled ^= 1;
        *(unsigned short *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_GAME_MODE]) + 0x10) + 0x1A) = (unsigned short)toggled;
        if (*(unsigned short *)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_GAME_MODE]) + 0x10) + 0x1A) == 0 &&
            *(int *)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_GAME_MODE]) + 0x14) == 0) {
            *(int *)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_GAME_MODE]) + 0x14) = 1;
        }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_TRACK]) == (*(unsigned char **)&g_menu_snapshot_page) && (abs_command == 1 || abs_command == 2)) {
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
    {
    unsigned char *list_record;
    list_record = (*(unsigned char **)&g_menu_snapshot_page);
    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]) == list_record && g_menu_snapshot_player_mode == 3) {
        int count;
        int selected_index;
        i = 0;
        if ((count = *(int *)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]) + 0x0C)) > i) {
            selected_index = *(int *)((*(unsigned char **)&g_menu_snapshot_page) + 0x14);
            do {
                if (selected_index != i) {
                    /* Evaluating this capture keeps the key pointer in EAX
                     * under MSVC 4.2, removing the extra [EBP+0] byte. The
                     * default-only switch emits no dispatch instruction. */
                    switch ((int)(list_record = *(unsigned char **)(
                        *(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]) + 0x10) + i * 28 + 0x16))) {
                    default:
                        if (**(unsigned char **)(list_record + 4) == input_code) {
                            g_menu_is_key_conflict_shown = 1;
                            ft_app_set_menu_input_lock_time(0x44C);
                            ft_gfx_start_non_positional_sound(0, 2, 0xFDE8, 0x55F0);
                            return 0x441;
                        }
                    }
                }
                if (**(unsigned char **)(*(unsigned char **)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]) + 0x10) + i * 28 + 0x16) + 4) == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(0x44C);
                    ft_gfx_start_non_positional_sound(0, 2, 0xFDE8, 0x55F0);
                    return 0x441;
                }
                ++i;
            } while (count > i);
        }
    }
    }

    if ((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]) == (*(unsigned char **)&g_menu_snapshot_page) && g_menu_snapshot_player_mode == 3) {
        int count;
        int selected_index;
        i = 0;
        if ((count = *(int *)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]) + 0x0C)) > i) {
            selected_index = *(int *)((*(unsigned char **)&g_menu_snapshot_page) + 0x14);
            do {
                if (selected_index != i && **(unsigned char **)(*(unsigned char **)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_KEYS]) + 0x10) + i * 28 + 0x16) + 4) == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(0x44C);
                    ft_gfx_start_non_positional_sound(0, 2, 0xFDE8, 0x55F0);
                    return 0x441;
                }
                if (**(unsigned char **)(*(unsigned char **)(*(unsigned char **)((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_KEYS]) + 0x10) + i * 28 + 0x16) + 4) == input_code) {
                    g_menu_is_key_conflict_shown = 1;
                    ft_app_set_menu_input_lock_time(0x44C);
                    ft_gfx_start_non_positional_sound(0, 2, 0xFDE8, 0x55F0);
                    return 0x441;
                }
                ++i;
            } while (count > i);
        }
    }

    {
        unsigned char *current_tail = (*(unsigned char **)&g_menu_snapshot_page);
        if (((*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR]) == current_tail || (*(unsigned char * *)&g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]) == current_tail) &&
            (abs_command == 3 || abs_command == 4)) {
            g_menu_car_spin_time = 1;
            ft_app_set_menu_input_lock_time(0x190);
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

extern FtAddress32 g_keyboard_cheat_code_table[7];
extern int32_t g_keyboard_cheat_toggle_flags[10];
extern int32_t g_menu_needs_redraw;
extern int32_t g_menu_available_car_indices[11];
extern int32_t g_menu_is_track_picture_refresh_requested;
extern int32_t g_menu_available_car_count;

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

char *ft_platform_find_and_consume_keyboard_cheat_code(char *cheat_code);
int32_t ft_gfx_start_non_positional_sound(
    uint32_t block_index,
    uint32_t resource_index,
    uint32_t attenuated_value,
    uint32_t field_14);
static __inline FtCheatTargetState *FtCheatTargetStateFromRecord(
    FtAddress32 record)
{
    FtCheatTargetRecord *target_record;

    target_record = (FtCheatTargetRecord *)(uintptr_t)record;
    return (FtCheatTargetState *)(uintptr_t)target_record->target_state_10;
}

/* Origine : 0x00409ED0 ProcessKeyboardCheatCodes. */
void ft_app_process_keyboard_cheat_codes(void)
{
    int32_t byte_offset;
    int32_t index;
    int32_t toggle;

    byte_offset = 0;
    do {
        if (ft_platform_find_and_consume_keyboard_cheat_code(
                (char *)(uintptr_t)*(FtAddress32 *)(
                    (uint8_t *)FT_CHEAT_CODE_TABLE + byte_offset)) != 0) {
            toggle = *(int32_t *)(
                (uint8_t *)FT_CHEAT_TOGGLE_FLAGS + byte_offset);
            toggle ^= 1;
            *(int32_t *)((uint8_t *)FT_CHEAT_TOGGLE_FLAGS + byte_offset) =
                toggle;
            ft_gfx_start_non_positional_sound(0, 0, 0x0000FDE8u, 0x000055F0u);
        }
        byte_offset += 4;
    } while (byte_offset < 28);

    toggle = FT_CHEAT_TOGGLE_FLAGS[1];
    if (toggle != 0) {
        FtCheatTargetStateFromRecord(FT_CHEAT_TARGET_RECORD_C)->selection_08 = 3;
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
        FtCheatTargetStateFromRecord(FT_CHEAT_TARGET_RECORD_A)->selection_08 = 10;
        FtCheatTargetStateFromRecord(FT_CHEAT_TARGET_RECORD_B)->selection_08 =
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

/* Menu objects of the language banks 0x00480BD0-0x0048D968 (caption
 * elements, item arrays, value fields, object records and pointer
 * tables), built by ft_app_initialize_track_label_record_banks (0x00404A40), the
 * only code that references them. */
extern uint8_t g_menu_key_commands[256];
extern FtMenuItem g_menu_en_quit_confirmation_items[2];
extern FtMenuItem g_menu_en_restore_settings_confirmation_items[2];
extern FtMenuItem g_menu_en_reset_ghost_confirmation_items[2];
extern FtMenuItem g_menu_en_player1_joystick_calibration_items[1];
extern FtMenuItem g_menu_en_player2_joystick_calibration_items[1];
extern FtMenuItem g_menu_en_player1_pedals_calibration_items[1];
extern FtMenuItem g_menu_en_player2_pedals_calibration_items[1];
extern FtMenuItem g_menu_en_player1_keys_items[8];
extern FtMenuItem g_menu_en_player2_keys_items[8];
extern FtMenuItem g_menu_en_race_options_items[3];
extern FtMenuItem g_menu_en_display_options_items[6];
extern FtMenuItem g_menu_en_sound_options_items[3];
extern FtMenuItem g_menu_en_player1_options_items[7];
extern FtMenuItem g_menu_en_player2_options_items[7];
extern FtMenuItem g_menu_en_network_session_items[1];


/* Menu banks 0x0047EAE0-0x004920EF: this object's initialized data. It lies
 * between the code literals of reset_menu_input_and_selection_state
 * (0x0047EA54-0x0047EADF) and update_and_render_main_menu's (0x004920F0),
 * the objects linked before and after this one, and only this object's
 * code (ft_app_initialize_track_label_record_banks, 0x00404A40) references it. */
/* Origine : 0x0047EAE0 g_FtMenuTextElements_0047EAE0. */
FtMenuTextElement g_menu_en_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "YES", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "YES", -20, 15, 0 }
};

/* Origine : 0x0047EB10 g_FtMenuTextElements_0047EB10. */
FtMenuTextElement g_menu_en_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 0 }
};

/* Origine : 0x0047EB40 g_FtInitialMenuObject22Items. */
FtMenuItem g_menu_en_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_en_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EB78 g_FtInitialMenuObject23Items. */
FtMenuItem g_menu_en_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_en_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EBB0 g_FtInitialMenuObject24Items. */
FtMenuItem g_menu_en_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_en_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0047EBE8 g_FtInitialMenuObject17Items. */
FtMenuItem g_menu_en_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC08 g_FtInitialMenuObject18Items. */
FtMenuItem g_menu_en_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC28 g_FtInitialMenuObject19Items. */
FtMenuItem g_menu_en_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC48 g_FtInitialMenuObject20Items. */
FtMenuItem g_menu_en_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0047EC68 g_FtMenuTextElements_0047EC68. */
FtMenuTextElement g_menu_en_player1_keys_turn_left_captions[2] = {
    { 0, -143, -74, 16, 16, 128, "TURN LEFT", -127, -74, 1 },
    { 0, -143, -74, 16, 16, 128, "TURN LEFT", -127, -74, 0 }
};

/* Origine : 0x0047EC98 g_FtMenuTextElements_0047EC98. */
FtMenuTextElement g_menu_en_player1_keys_turn_right_captions[2] = {
    { 0, -143, -55, 16, 16, 128, "TURN RIGHT", -127, -55, 1 },
    { 0, -143, -55, 16, 16, 128, "TURN RIGHT", -127, -55, 0 }
};

/* Origine : 0x0047ECC8 g_FtMenuTextElements_0047ECC8. */
FtMenuTextElement g_menu_en_player1_keys_accelerate_captions[2] = {
    { 0, -143, -36, 16, 16, 128, "ACC.", -127, -36, 1 },
    { 0, -143, -36, 16, 16, 128, "ACC.", -127, -36, 0 }
};

/* Origine : 0x0047ECF8 g_FtMenuTextElements_0047ECF8. */
FtMenuTextElement g_menu_en_player1_keys_brake_captions[2] = {
    { 0, -143, -17, 16, 16, 128, "BRAKE", -127, -17, 1 },
    { 0, -143, -17, 16, 16, 128, "BRAKE", -127, -17, 0 }
};

/* Origine : 0x0047ED28 g_FtMenuTextElements_0047ED28. */
FtMenuTextElement g_menu_en_player1_keys_gear_up_captions[2] = {
    { 0, -143, 2, 16, 16, 128, "GEAR UP", -127, 2, 1 },
    { 0, -143, 2, 16, 16, 128, "GEAR UP", -127, 2, 0 }
};

/* Origine : 0x0047ED58 g_FtMenuTextElements_0047ED58. */
FtMenuTextElement g_menu_en_player1_keys_gear_down_captions[2] = {
    { 0, -143, 21, 16, 16, 128, "GEAR DOWN", -127, 21, 1 },
    { 0, -143, 21, 16, 16, 128, "GEAR DOWN", -127, 21, 0 }
};

/* Origine : 0x0047ED88 g_FtMenuTextElements_0047ED88. */
FtMenuTextElement g_menu_en_player1_keys_boost_captions[2] = {
    { 0, -143, 40, 16, 16, 128, "BOOST", -127, 40, 1 },
    { 0, -143, 40, 16, 16, 128, "BOOST", -127, 40, 0 }
};

/* Origine : 0x0047EDB8 g_FtMenuTextElements_0047EDB8. */
FtMenuTextElement g_menu_en_player1_keys_rear_view_captions[2] = {
    { 0, -143, 59, 16, 16, 128, "REAR VIEW", -127, 59, 1 },
    { 0, -143, 59, 16, 16, 128, "REAR VIEW", -127, 59, 0 }
};

/* Origine : 0x0047EDE8 g_FtMenuValueField_0047EDE8. */
FtMenuValueField g_menu_en_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 16, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE00 g_FtMenuValueField_0047EE00. */
FtMenuValueField g_menu_en_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 16, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE18 g_FtMenuValueField_0047EE18. */
FtMenuValueField g_menu_en_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 16, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE30 g_FtMenuValueField_0047EE30. */
FtMenuValueField g_menu_en_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 16, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE48 g_FtMenuValueField_0047EE48. */
FtMenuValueField g_menu_en_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 16, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE60 g_FtMenuValueField_0047EE60. */
FtMenuValueField g_menu_en_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 16, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE78 g_FtMenuValueField_0047EE78. */
FtMenuValueField g_menu_en_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 16, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EE90 g_FtMenuValueField_0047EE90. */
FtMenuValueField g_menu_en_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 16, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047EEA8 g_FtInitialMenuObject13Items. */
FtMenuItem g_menu_en_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_en_player1_keys_turn_left_captions, 0, 0, &g_menu_en_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_turn_right_captions, 0, 0, &g_menu_en_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_accelerate_captions, 0, 0, &g_menu_en_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_brake_captions, 0, 0, &g_menu_en_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_gear_up_captions, 0, 0, &g_menu_en_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_gear_down_captions, 0, 0, &g_menu_en_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_boost_captions, 0, 0, &g_menu_en_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_en_player1_keys_rear_view_captions, 0, 0, &g_menu_en_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0047EF88 g_FtMenuTextElements_0047EF88. */
FtMenuTextElement g_menu_en_player2_keys_turn_left_captions[2] = {
    { 0, -143, -74, 16, 16, 128, "TURN LEFT", -127, -74, 1 },
    { 0, -143, -74, 16, 16, 128, "TURN LEFT", -127, -74, 0 }
};

/* Origine : 0x0047EFB8 g_FtMenuTextElements_0047EFB8. */
FtMenuTextElement g_menu_en_player2_keys_turn_right_captions[2] = {
    { 0, -143, -55, 16, 16, 128, "TURN RIGHT", -127, -55, 1 },
    { 0, -143, -55, 16, 16, 128, "TURN RIGHT", -127, -55, 0 }
};

/* Origine : 0x0047EFE8 g_FtMenuTextElements_0047EFE8. */
FtMenuTextElement g_menu_en_player2_keys_accelerate_captions[2] = {
    { 0, -143, -36, 16, 16, 128, "ACC.", -127, -36, 1 },
    { 0, -143, -36, 16, 16, 128, "ACC.", -127, -36, 0 }
};

/* Origine : 0x0047F018 g_FtMenuTextElements_0047F018. */
FtMenuTextElement g_menu_en_player2_keys_brake_captions[2] = {
    { 0, -143, -17, 16, 16, 128, "BRAKE", -127, -17, 1 },
    { 0, -143, -17, 16, 16, 128, "BRAKE", -127, -17, 0 }
};

/* Origine : 0x0047F048 g_FtMenuTextElements_0047F048. */
FtMenuTextElement g_menu_en_player2_keys_gear_up_captions[2] = {
    { 0, -143, 2, 16, 16, 128, "GEAR UP", -127, 2, 1 },
    { 0, -143, 2, 16, 16, 128, "GEAR UP", -127, 2, 0 }
};

/* Origine : 0x0047F078 g_FtMenuTextElements_0047F078. */
FtMenuTextElement g_menu_en_player2_keys_gear_down_captions[2] = {
    { 0, -143, 21, 16, 16, 128, "GEAR DOWN", -127, 21, 1 },
    { 0, -143, 21, 16, 16, 128, "GEAR DOWN", -127, 21, 0 }
};

/* Origine : 0x0047F0A8 g_FtMenuTextElements_0047F0A8. */
FtMenuTextElement g_menu_en_player2_keys_boost_captions[2] = {
    { 0, -143, 40, 16, 16, 128, "BOOST", -127, 40, 1 },
    { 0, -143, 40, 16, 16, 128, "BOOST", -127, 40, 0 }
};

/* Origine : 0x0047F0D8 g_FtMenuTextElements_0047F0D8. */
FtMenuTextElement g_menu_en_player2_keys_rear_view_captions[2] = {
    { 0, -143, 59, 16, 16, 128, "REAR VIEW", -127, 59, 1 },
    { 0, -143, 59, 16, 16, 128, "REAR VIEW", -127, 59, 0 }
};

/* Origine : 0x0047F108 g_FtMenuValueField_0047F108. */
FtMenuValueField g_menu_en_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 16, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F120 g_FtMenuValueField_0047F120. */
FtMenuValueField g_menu_en_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 16, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F138 g_FtMenuValueField_0047F138. */
FtMenuValueField g_menu_en_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 16, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F150 g_FtMenuValueField_0047F150. */
FtMenuValueField g_menu_en_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 16, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F168 g_FtMenuValueField_0047F168. */
FtMenuValueField g_menu_en_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 16, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F180 g_FtMenuValueField_0047F180. */
FtMenuValueField g_menu_en_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 16, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F198 g_FtMenuValueField_0047F198. */
FtMenuValueField g_menu_en_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 16, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F1B0 g_FtMenuValueField_0047F1B0. */
FtMenuValueField g_menu_en_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 16, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0047F1C8 g_FtInitialMenuObject14Items. */
FtMenuItem g_menu_en_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_en_player2_keys_turn_left_captions, 0, 0, &g_menu_en_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_turn_right_captions, 0, 0, &g_menu_en_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_accelerate_captions, 0, 0, &g_menu_en_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_brake_captions, 0, 0, &g_menu_en_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_gear_up_captions, 0, 0, &g_menu_en_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_gear_down_captions, 0, 0, &g_menu_en_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_boost_captions, 0, 0, &g_menu_en_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_en_player2_keys_rear_view_captions, 0, 0, &g_menu_en_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0047F2A8 g_FtMenuTextElements_0047F2A8. */
FtMenuTextElement g_menu_en_race_options_difficulty_captions[10] = {
    { 0, -125, -28, 16, 16, 128, "DIFFICULTY", -109, -28, 1 },
    { 0, -125, -28, 16, 16, 128, "DIFFICULTY", -109, -28, 0 },
    { 0, 20, -28, 16, 16, 128, "NOVICE", 36, -28, 3 },
    { 0, 20, -28, 16, 16, 128, "NOVICE", 36, -28, 2 },
    { 0, 20, -28, 16, 16, 128, "AMATEUR", 36, -28, 3 },
    { 0, 20, -28, 16, 16, 128, "AMATEUR", 36, -28, 2 },
    { 0, 20, -28, 16, 16, 128, "PRO", 36, -28, 3 },
    { 0, 20, -28, 16, 16, 128, "PRO", 36, -28, 2 },
    { 0, 20, -28, 16, 16, 128, "MIRROR", 36, -28, 3 },
    { 0, 20, -28, 16, 16, 128, "MIRROR", 36, -28, 2 }
};

/* Origine : 0x0047F398 g_FtMenuTextElements_0047F398. */
FtMenuTextElement g_menu_en_race_options_ghost_car_captions[6] = {
    { 0, -125, -9, 16, 16, 128, "GHOST CAR", -109, -9, 1 },
    { 0, -125, -9, 16, 16, 128, "GHOST CAR", -109, -9, 0 },
    { 0, 36, -9, 16, 16, 128, "OFF", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "OFF", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "ON", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "ON", 36, -9, 2 }
};

/* Origine : 0x0047F428 g_FtMenuTextElements_0047F428. */
FtMenuTextElement g_menu_en_race_options_obstacles_captions[6] = {
    { 0, -125, 10, 16, 16, 128, "OBSTACLES", -109, 10, 1 },
    { 0, -125, 10, 16, 16, 128, "OBSTACLES", -109, 10, 0 },
    { 0, 36, 10, 16, 16, 128, "OFF", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "OFF", 36, 10, 2 },
    { 0, 36, 10, 16, 16, 128, "ON", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "ON", 36, 10, 2 }
};

/* Origine : 0x0047F4B8 g_FtInitialMenuObject15Items. */
FtMenuItem g_menu_en_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_en_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_en_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_en_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0047F510 g_FtMenuTextElements_0047F510. */
FtMenuTextElement g_menu_en_display_options_resolution_captions[8] = {
    { 0, -147, -28, 16, 16, 128, "RESOLUTION", -131, -28, 1 },
    { 0, -147, -28, 16, 16, 128, "RESOLUTION", -131, -28, 0 },
    { 0, 28, -28, 16, 16, 128, "320X200", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "320X200", 28, -28, 2 },
    { 0, 28, -28, 16, 16, 128, "640X480", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "640X480", 28, -28, 2 },
    { 0, 28, -28, 16, 16, 128, "800X600", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "800X600", 28, -28, 2 }
};

/* Origine : 0x0047F5D0 g_FtMenuTextElements_0047F5D0. */
FtMenuTextElement g_menu_en_display_options_screen_size_captions[10] = {
    { 0, -147, -9, 16, 16, 128, "SCREEN SIZE", -131, -9, 1 },
    { 0, -147, -9, 16, 16, 128, "SCREEN SIZE", -131, -9, 0 },
    { 0, 28, -9, 16, 16, 128, "TINY", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "TINY", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "SMALL", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "SMALL", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "MEDIUM", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "MEDIUM", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "FULL", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "FULL", 28, -9, 2 }
};

/* Origine : 0x0047F6C0 g_FtMenuTextElements_0047F6C0. */
FtMenuTextElement g_menu_en_display_options_mip_mapping_captions[6] = {
    { 0, -147, 10, 16, 16, 128, "MIP MAPPING", -131, 10, 1 },
    { 0, -147, 10, 16, 16, 128, "MIP MAPPING", -131, 10, 0 },
    { 0, 28, 10, 16, 16, 128, "OFF", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "OFF", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "ON", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "ON", 28, 10, 2 }
};

/* Origine : 0x0047F750 g_FtMenuTextElements_0047F750. */
FtMenuTextElement g_menu_en_display_options_perspective_polygons_captions[6] = {
    { 0, -147, 29, 16, 16, 128, "PERSP. POLY", -131, 29, 1 },
    { 0, -147, 29, 16, 16, 128, "PERSP. POLY", -131, 29, 0 },
    { 0, 28, 29, 16, 16, 128, "OFF", 28, 29, 3 },
    { 0, 28, 29, 16, 16, 128, "OFF", 28, 29, 2 },
    { 0, 28, 29, 16, 16, 128, "ON", 28, 29, 3 },
    { 0, 28, 29, 16, 16, 128, "ON", 28, 29, 2 }
};

/* Origine : 0x0047F7E0 g_FtMenuTextElements_0047F7E0. */
FtMenuTextElement g_menu_en_display_options_skid_marks_captions[6] = {
    { 0, -147, 48, 16, 16, 128, "SKID MARKS", -131, 48, 1 },
    { 0, -147, 48, 16, 16, 128, "SKID MARKS", -131, 48, 0 },
    { 0, 28, 48, 16, 16, 128, "OFF", 28, 48, 3 },
    { 0, 28, 48, 16, 16, 128, "OFF", 28, 48, 2 },
    { 0, 28, 48, 16, 16, 128, "ON", 28, 48, 3 },
    { 0, 28, 48, 16, 16, 128, "ON", 28, 48, 2 }
};

/* Origine : 0x0047F870 g_FtMenuTextElements_0047F870. */
FtMenuTextElement g_menu_en_display_options_smoke_captions[6] = {
    { 0, -147, 67, 16, 16, 128, "SMOKE", -131, 67, 1 },
    { 0, -147, 67, 16, 16, 128, "SMOKE", -131, 67, 0 },
    { 0, 28, 67, 16, 16, 128, "OFF", 28, 67, 3 },
    { 0, 28, 67, 16, 16, 128, "OFF", 28, 67, 2 },
    { 0, 28, 67, 16, 16, 128, "ON", 28, 67, 3 },
    { 0, 28, 67, 16, 16, 128, "ON", 28, 67, 2 }
};

/* Origine : 0x0047F900 g_FtInitialMenuObject9Items. */
FtMenuItem g_menu_en_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_en_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_en_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_en_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_en_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_en_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_en_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0047F9A8 g_FtMenuTextElements_0047F9A8. */
FtMenuTextElement g_menu_en_sound_options_cd_music_captions[6] = {
    { 0, -133, -28, 16, 16, 128, "CD MUSIC", -117, -28, 1 },
    { 0, -133, -28, 16, 16, 128, "CD MUSIC", -117, -28, 0 },
    { 0, 35, -28, 16, 16, 128, "OFF", 35, -28, 3 },
    { 0, 35, -28, 16, 16, 128, "OFF", 35, -28, 2 },
    { 0, 35, -28, 16, 16, 128, "ON", 35, -28, 3 },
    { 0, 35, -28, 16, 16, 128, "ON", 35, -28, 2 }
};

/* Origine : 0x0047FA38 g_FtMenuTextElements_0047FA38. */
FtMenuTextElement g_menu_en_sound_options_sfx_volume_captions[24] = {
    { 0, -133, -9, 16, 16, 128, "SFX VOLUME", -117, -9, 1 },
    { 0, -133, -9, 16, 16, 128, "SFX VOLUME", -117, -9, 0 },
    { 0, 35, -9, 16, 16, 128, "0", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "0", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "1", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "1", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "2", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "2", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "3", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "3", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "4", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "4", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "5", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "5", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "6", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "6", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "7", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "7", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "8", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "8", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "9", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "9", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "10", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "10", 35, -9, 2 }
};

/* Origine : 0x0047FC78 g_FtMenuTextElements_0047FC78. */
FtMenuTextElement g_menu_en_sound_options_cd_track_captions[56] = {
    { 0, -133, 10, 16, 16, 128, "CD TRACK", -117, 10, 1 },
    { 0, -133, 10, 16, 16, 128, "CD TRACK", -117, 10, 0 },
    { 0, 35, 10, 16, 16, 128, "RANDOM", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "RANDOM", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "DEFAULT", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "DEFAULT", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "1", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "1", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "2", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "2", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "3", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "3", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "4", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "4", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "5", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "5", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "6", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "6", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "7", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "7", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "8", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "8", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "9", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "9", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "10", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "10", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "11", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "11", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "12", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "12", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "13", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "13", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "14", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "14", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "15", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "15", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "16", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "16", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "17", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "17", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "18", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "18", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "19", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "19", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "20", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "20", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "21", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "21", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "22", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "22", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "23", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "23", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "24", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "24", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "25", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "25", 35, 10, 2 }
};

/* Origine : 0x004801B8 g_FtInitialMenuObject10Items. */
FtMenuItem g_menu_en_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_en_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_en_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_en_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480210 g_FtMenuTextElements_00480210. */
FtMenuTextElement g_menu_en_player1_options_name_captions[2] = {
    { 0, -137, -36, 16, 16, 128, "NAME", -121, -36, 1 },
    { 0, -137, -36, 16, 16, 128, "NAME", -121, -36, 0 }
};

/* Origine : 0x00480240 g_FtMenuTextElements_00480240. */
FtMenuTextElement g_menu_en_player1_options_gearbox_captions[6] = {
    { 0, -137, -17, 16, 16, 128, "GEARBOX", -121, -17, 1 },
    { 0, -137, -17, 16, 16, 128, "GEARBOX", -121, -17, 0 },
    { 0, -137, -17, 16, 16, 128, "MANUAL", 14, -17, 3 },
    { 0, -137, -17, 16, 16, 128, "MANUAL", 14, -17, 2 },
    { 0, -137, -17, 16, 16, 128, "AUTO", 14, -17, 3 },
    { 0, -137, -17, 16, 16, 128, "AUTO", 14, -17, 2 }
};

/* Origine : 0x004802D0 g_FtMenuTextElements_004802D0. */
FtMenuTextElement g_menu_en_player1_options_controls_captions[10] = {
    { 0, -137, 2, 16, 16, 128, "CONTROLS", -121, 2, 1 },
    { 0, -137, 2, 16, 16, 128, "CONTROLS", -121, 2, 0 },
    { 0, -137, 2, 16, 16, 128, "KEYBOARD", 14, 2, 3 },
    { 0, -137, 2, 16, 16, 128, "KEYBOARD", 14, 2, 2 },
    { 0, -137, 2, 16, 16, 128, "JOYSTICK", 14, 2, 3 },
    { 0, -137, 2, 16, 16, 128, "JOYSTICK", 14, 2, 2 },
    { 0, -137, 2, 16, 16, 128, "PEDALS", 14, 2, 3 },
    { 0, -137, 2, 16, 16, 128, "PEDALS", 14, 2, 2 },
    { 0, -137, 2, 16, 16, 128, "JOYPAD", 14, 2, 3 },
    { 0, -137, 2, 16, 16, 128, "JOYPAD", 14, 2, 2 }
};

/* Origine : 0x004803C0 g_FtMenuTextElements_004803C0. */
FtMenuTextElement g_menu_en_player1_options_auto_accelerate_captions[6] = {
    { 0, -137, 21, 16, 16, 128, "AUTO ACC", -121, 21, 1 },
    { 0, -137, 21, 16, 16, 128, "AUTO ACC", -121, 21, 0 },
    { 0, -137, 21, 16, 16, 128, "OFF", 14, 21, 3 },
    { 0, -137, 21, 16, 16, 128, "OFF", 14, 21, 2 },
    { 0, -137, 21, 16, 16, 128, "ON", 14, 21, 3 },
    { 0, -137, 21, 16, 16, 128, "ON", 14, 21, 2 }
};

/* Origine : 0x00480450 g_FtMenuTextElements_00480450. */
FtMenuTextElement g_menu_en_player1_options_keyboard_configuration_captions[2] = {
    { 0, -137, 40, 16, 16, 128, "KEYBOARD CONFIG", -121, 40, 1 },
    { 0, -137, 40, 16, 16, 128, "KEYBOARD CONFIG", -121, 40, 0 }
};

/* Origine : 0x00480480 g_FtMenuTextElements_00480480. */
FtMenuTextElement g_menu_en_player1_options_joystick_calibration_captions[2] = {
    { 0, -137, 59, 16, 16, 128, "JOYSTICK CALIB", -121, 59, 1 },
    { 0, -137, 59, 16, 16, 128, "JOYSTICK CALIB", -121, 59, 0 }
};

/* Origine : 0x004804B0 g_FtMenuTextElements_004804B0. */
FtMenuTextElement g_menu_en_player1_options_pedals_calibration_captions[2] = {
    { 0, -137, 78, 16, 16, 128, "PEDALS CALIB", -121, 78, 1 },
    { 0, -137, 78, 16, 16, 128, "PEDALS CALIB", -121, 78, 0 }
};

/* Origine : 0x004804E0 g_FtMenuValueField_004804E0. */
FtMenuValueField g_menu_en_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 14, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x004804F8 g_FtInitialMenuObject11Items. */
FtMenuItem g_menu_en_player1_options_items[7] = {
    { 0, 0, 0, g_menu_en_player1_options_name_captions, 0, 0, &g_menu_en_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_en_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_en_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_en_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004805C0 g_FtMenuTextElements_004805C0. */
FtMenuTextElement g_menu_en_player2_options_name_captions[2] = {
    { 0, -137, -36, 16, 16, 128, "NAME", -121, -36, 1 },
    { 0, -137, -36, 16, 16, 128, "NAME", -121, -36, 0 }
};

/* Origine : 0x004805F0 g_FtMenuTextElements_004805F0. */
FtMenuTextElement g_menu_en_player2_options_gearbox_captions[6] = {
    { 0, -137, -17, 16, 16, 128, "GEARBOX", -121, -17, 1 },
    { 0, -137, -17, 16, 16, 128, "GEARBOX", -121, -17, 0 },
    { 0, -2, -17, 16, 16, 128, "MANUAL", 14, -17, 3 },
    { 0, -2, -17, 16, 16, 128, "MANUAL", 14, -17, 2 },
    { 0, -2, -17, 16, 16, 128, "AUTO", 14, -17, 3 },
    { 0, -2, -17, 16, 16, 128, "AUTO", 14, -17, 2 }
};

/* Origine : 0x00480680 g_FtMenuTextElements_00480680. */
FtMenuTextElement g_menu_en_player2_options_controls_captions[10] = {
    { 0, -137, 2, 16, 16, 128, "CONTROLS", -121, 2, 1 },
    { 0, -137, 2, 16, 16, 128, "CONTROLS", -121, 2, 0 },
    { 0, -2, 2, 16, 16, 128, "KEYBOARD", 14, 2, 3 },
    { 0, -2, 2, 16, 16, 128, "KEYBOARD", 14, 2, 2 },
    { 0, -2, 2, 16, 16, 128, "JOYSTICK", 14, 2, 3 },
    { 0, -2, 2, 16, 16, 128, "JOYSTICK", 14, 2, 2 },
    { 0, -2, 2, 16, 16, 128, "PEDALS", 14, 2, 3 },
    { 0, -2, 2, 16, 16, 128, "PEDALS", 14, 2, 2 },
    { 0, -2, 2, 16, 16, 128, "JOYPAD", 14, 2, 3 },
    { 0, -2, 2, 16, 16, 128, "JOYPAD", 14, 2, 2 }
};

/* Origine : 0x00480770 g_FtMenuTextElements_00480770. */
FtMenuTextElement g_menu_en_player2_options_auto_accelerate_captions[6] = {
    { 0, -137, 21, 16, 16, 128, "AUTO ACC", -121, 21, 1 },
    { 0, -137, 21, 16, 16, 128, "AUTO ACC", -121, 21, 0 },
    { 0, -137, 21, 16, 16, 128, "OFF", 14, 21, 3 },
    { 0, -137, 21, 16, 16, 128, "OFF", 14, 21, 2 },
    { 0, -137, 21, 16, 16, 128, "ON", 14, 21, 3 },
    { 0, -137, 21, 16, 16, 128, "ON", 14, 21, 2 }
};

/* Origine : 0x00480800 g_FtMenuTextElements_00480800. */
FtMenuTextElement g_menu_en_player2_options_keyboard_configuration_captions[2] = {
    { 0, -137, 40, 16, 16, 128, "KEYBOARD CONFIG", -121, 40, 1 },
    { 0, -137, 40, 16, 16, 128, "KEYBOARD CONFIG", -121, 40, 0 }
};

/* Origine : 0x00480830 g_FtMenuTextElements_00480830. */
FtMenuTextElement g_menu_en_player2_options_joystick_calibration_captions[2] = {
    { 0, -137, 59, 16, 16, 128, "JOYSTICK CALIB", -121, 59, 1 },
    { 0, -137, 59, 16, 16, 128, "JOYSTICK CALIB", -121, 59, 0 }
};

/* Origine : 0x00480860 g_FtMenuTextElements_00480860. */
FtMenuTextElement g_menu_en_player2_options_pedals_calibration_captions[2] = {
    { 0, -137, 78, 16, 16, 128, "PEDALS CALIB", -121, 78, 1 },
    { 0, -137, 78, 16, 16, 128, "PEDALS CALIB", -121, 78, 0 }
};

/* Origine : 0x00480890 g_FtMenuValueField_00480890. */
FtMenuValueField g_menu_en_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 14, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x004808A8 g_FtInitialMenuObject12Items. */
FtMenuItem g_menu_en_player2_options_items[7] = {
    { 0, 0, 0, g_menu_en_player2_options_name_captions, 0, 0, &g_menu_en_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_en_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_en_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_en_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480970 g_FtInitialMenuObject8Items. */
FtMenuItem g_menu_en_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480990 g_FtMenuTextElements_00480990. */
FtMenuTextElement g_menu_en_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004809F0 g_FtMenuTextElements_004809F0. */
FtMenuTextElement g_menu_en_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00480A50 g_FtMenuTextElements_00480A50. */
FtMenuTextElement g_menu_en_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00480AB0 g_FtMenuTextElements_00480AB0. */
FtMenuTextElement g_menu_en_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00480B10 g_FtMenuTextElements_00480B10. */
FtMenuTextElement g_menu_en_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00480B70 g_FtMenuTextElements_00480B70. */
FtMenuTextElement g_menu_en_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
/* Origine : 0x00480BD0 g_FtMenuTextElements_00480BD0. */
FtMenuTextElement g_menu_en_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00480C30 g_FtInitialMenuObject6Items. */
FtMenuItem g_menu_en_track_items[7] = {
    { 0, 0, 0, g_menu_en_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480CF8 g_FtInitialMenuObject4Items. */
FtMenuItem g_menu_en_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480D18 g_FtInitialMenuObject5Items. */
FtMenuItem g_menu_en_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480D38 g_FtMenuTextElements_00480D38. */
FtMenuTextElement g_menu_en_game_mode_championship_captions[4] = {
    { 0, -90, -28, 16, 16, 128, "CHAMPIONSHIP", -74, -28, 1 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONSHIP", -74, -28, 0 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONSHIP", -74, -28, 4 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONSHIP", -74, -28, 4 }
};

/* Origine : 0x00480D98 g_FtMenuTextElements_00480D98. */
FtMenuTextElement g_menu_en_game_mode_single_race_captions[2] = {
    { 0, -90, -9, 16, 16, 128, "SINGLE RACE", -74, -9, 1 },
    { 0, -90, -9, 16, 16, 128, "SINGLE RACE", -74, -9, 0 }
};

/* Origine : 0x00480DC8 g_FtMenuTextElements_00480DC8. */
FtMenuTextElement g_menu_en_game_mode_time_trial_captions[4] = {
    { 0, -90, 10, 16, 16, 128, "TIME TRIAL", -74, 10, 1 },
    { 0, -90, 10, 16, 16, 128, "TIME TRIAL", -74, 10, 0 },
    { 0, -90, 10, 16, 16, 128, "TIME TRIAL", -74, 10, 4 },
    { 0, -90, 10, 16, 16, 128, "TIME TRIAL", -74, 10, 4 }
};

/* Origine : 0x00480E28 g_FtMenuTextElements_00480E28. */
FtMenuTextElement g_menu_en_game_mode_pursuit_mode_captions[4] = {
    { 0, -90, 29, 16, 16, 128, "PURSUE MODE", -74, 29, 1 },
    { 0, -90, 29, 16, 16, 128, "PURSUE MODE", -74, 29, 0 },
    { 0, -90, 29, 16, 16, 128, "PURSUE MODE", -74, 29, 4 },
    { 0, -90, 29, 16, 16, 128, "PURSUE MODE", -74, 29, 4 }
};

/* Origine : 0x00480E88 g_FtInitialMenuObject3Items. */
FtMenuItem g_menu_en_game_mode_items[4] = {
    { 0, 0, 0, g_menu_en_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00480EF8 g_FtInitialMenuObject7Items. */
FtMenuItem g_menu_en_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00480F30 g_FtMenuTextElements_00480F30. */
FtMenuTextElement g_menu_en_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "SPLITSCREEN", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "SPLITSCREEN", -76, -28, 0 }
};

/* Origine : 0x00480F60 g_FtMenuTextElements_00480F60. */
FtMenuTextElement g_menu_en_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "NETWORK GAME", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "NETWORK GAME", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "NETWORK GAME", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "NETWORK GAME", -76, -9, 4 }
};

/* Origine : 0x00480FC0 g_FtInitialMenuObject2Items. */
FtMenuItem g_menu_en_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_en_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x00480FF8 g_FtMenuTextElements_00480FF8. */
FtMenuTextElement g_menu_en_best_times_track_captions[16] = {
    { 0, -149, -67, 16, 16, 128, "TRACK", -133, -67, 1 },
    { 0, -149, -67, 16, 16, 128, "TRACK", -133, -67, 0 },
    { 0, -56, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00481178 g_FtMenuTextElements_00481178. */
FtMenuTextElement g_menu_en_best_times_time_captions[6] = {
    { 0, -149, -48, 16, 16, 128, "TIME", -133, -48, 1 },
    { 0, -149, -48, 16, 16, 128, "TIME", -133, -48, 0 },
    { 0, -56, -48, 16, 16, 128, "TOTAL", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "TOTAL", -40, -48, 2 },
    { 0, -56, -48, 16, 16, 128, "LAP", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "LAP", -40, -48, 2 }
};

/* Origine : 0x00481208 g_FtInitialMenuObject16Items. */
FtMenuItem g_menu_en_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_en_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_en_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00481240 g_FtMenuTextElements_00481240. */
FtMenuTextElement g_menu_en_options_race_options_captions[2] = {
    { 0, -109, -36, 16, 16, 128, "GAME OPTIONS", -93, -36, 1 },
    { 0, -109, -36, 16, 16, 128, "GAME OPTIONS", -93, -36, 0 }
};

/* Origine : 0x00481270 g_FtMenuTextElements_00481270. */
FtMenuTextElement g_menu_en_options_display_options_captions[2] = {
    { 0, -109, -17, 16, 16, 128, "GFX OPTIONS", -93, -17, 1 },
    { 0, -109, -17, 16, 16, 128, "GFX OPTIONS", -93, -17, 0 }
};

/* Origine : 0x004812A0 g_FtMenuTextElements_004812A0. */
FtMenuTextElement g_menu_en_options_sound_options_captions[2] = {
    { 0, -109, 2, 16, 16, 128, "SOUND OPTIONS", -93, 2, 1 },
    { 0, -109, 2, 16, 16, 128, "SOUND OPTIONS", -93, 2, 0 }
};

/* Origine : 0x004812D0 g_FtMenuTextElements_004812D0. */
FtMenuTextElement g_menu_en_options_player1_options_captions[2] = {
    { 0, -109, 21, 16, 16, 128, "PLAYER 1 OPTIONS", -93, 21, 1 },
    { 0, -109, 21, 16, 16, 128, "PLAYER 1 OPTIONS", -93, 21, 0 }
};

/* Origine : 0x00481300 g_FtMenuTextElements_00481300. */
FtMenuTextElement g_menu_en_options_player2_options_captions[2] = {
    { 0, -109, 40, 16, 16, 128, "PLAYER 2 OPTIONS", -93, 40, 1 },
    { 0, -109, 40, 16, 16, 128, "PLAYER 2 OPTIONS", -93, 40, 0 }
};

/* Origine : 0x00481330 g_FtMenuTextElements_00481330. */
FtMenuTextElement g_menu_en_options_restore_settings_captions[2] = {
    { 0, -109, 59, 16, 16, 128, "RESTORE SETTINGS", -93, 59, 1 },
    { 0, -109, 59, 16, 16, 128, "RESTORE SETTINGS", -93, 59, 0 }
};

/* Origine : 0x00481360 g_FtMenuTextElements_00481360. */
FtMenuTextElement g_menu_en_options_reset_ghost_car_captions[2] = {
    { 0, -109, 78, 16, 16, 128, "RESET GHOST CAR", -93, 78, 1 },
    { 0, -109, 78, 16, 16, 128, "RESET GHOST CAR", -93, 78, 0 }
};

/* Origine : 0x00481390 g_FtInitialMenuObject1Items. */
FtMenuItem g_menu_en_options_items[7] = {
    { 0, 0, 0, g_menu_en_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00481458 g_FtMenuTextElements_00481458. */
FtMenuTextElement g_menu_en_main_single_player_captions[2] = {
    { 0, -93, -28, 16, 16, 128, "SINGLE PLAYER", -77, -28, 1 },
    { 0, -93, -28, 16, 16, 128, "SINGLE PLAYER", -77, -28, 0 }
};

/* Origine : 0x00481488 g_FtMenuTextElements_00481488. */
FtMenuTextElement g_menu_en_main_multi_player_captions[4] = {
    { 0, -93, -9, 16, 16, 128, "MULTI PLAYER", -77, -9, 1 },
    { 0, -93, -9, 16, 16, 128, "MULTI PLAYER", -77, -9, 0 },
    { 0, -93, -9, 16, 16, 128, "MULTI PLAYER", -77, -9, 4 },
    { 0, -93, -9, 16, 16, 128, "MULTI PLAYER", -77, -9, 4 }
};

/* Origine : 0x004814E8 g_FtMenuTextElements_004814E8. */
FtMenuTextElement g_menu_en_main_options_captions[2] = {
    { 0, -93, 10, 16, 16, 128, "OPTIONS", -77, 10, 1 },
    { 0, -93, 10, 16, 16, 128, "OPTIONS", -77, 10, 0 }
};

/* Origine : 0x00481518 g_FtMenuTextElements_00481518. */
FtMenuTextElement g_menu_en_main_best_times_captions[2] = {
    { 0, -93, 29, 16, 16, 128, "BEST TIMES", -77, 29, 1 },
    { 0, -93, 29, 16, 16, 128, "BEST TIMES", -77, 29, 0 }
};

/* Origine : 0x00481548 g_FtMenuTextElements_00481548. */
FtMenuTextElement g_menu_en_main_quit_captions[2] = {
    { 0, -93, 48, 16, 16, 128, "QUIT", -77, 48, 1 },
    { 0, -93, 48, 16, 16, 128, "QUIT", -77, 48, 0 }
};

/* Origine : 0x00481578 g_FtInitialMenuObject0Items. */
FtMenuItem g_menu_en_main_items[5] = {
    { 0, 0, 0, g_menu_en_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_en_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00481608 g_FtDefaultMenuObjectItems. */
FtMenuItem g_menu_language_items[1] = {
    { (int32_t *)&g_settings_menu.language, 0, 4, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481628 g_FtInitialMenuObject22. */
FtMenuObjectRecord g_menu_en_quit_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_quit_confirmation_items, 0 };
/* Origine : 0x00481640 g_FtInitialMenuObject23. */
FtMenuObjectRecord g_menu_en_restore_settings_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_restore_settings_confirmation_items, 0 };
/* Origine : 0x00481658 g_FtInitialMenuObject24. */
FtMenuObjectRecord g_menu_en_reset_ghost_confirmation = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_reset_ghost_confirmation_items, 0 };
/* Origine : 0x00481670 g_FtInitialMenuObject17. */
FtMenuObjectRecord g_menu_en_player1_joystick_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player1_joystick_calibration_items, 0 };
/* Origine : 0x00481688 g_FtInitialMenuObject18. */
FtMenuObjectRecord g_menu_en_player2_joystick_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player2_joystick_calibration_items, 0 };
/* Origine : 0x004816A0 g_FtInitialMenuObject19. */
FtMenuObjectRecord g_menu_en_player1_pedals_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player1_pedals_calibration_items, 0 };
/* Origine : 0x004816B8 g_FtInitialMenuObject20. */
FtMenuObjectRecord g_menu_en_player2_pedals_calibration = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player2_pedals_calibration_items, 0 };
/* Origine : 0x004816D0 g_FtInitialMenuObject13. */
FtMenuObjectRecord g_menu_en_player1_keys = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_en_player1_keys_items, 0 };
/* Origine : 0x004816E8 g_FtInitialMenuObject14. */
FtMenuObjectRecord g_menu_en_player2_keys = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_en_player2_keys_items, 0 };
/* Origine : 0x00481700 g_FtInitialMenuObject15. */
FtMenuObjectRecord g_menu_en_race_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_en_race_options_items, 0 };
/* Origine : 0x00481718 g_FtInitialMenuObject9. */
FtMenuObjectRecord g_menu_en_display_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_en_display_options_items, 0 };
/* Origine : 0x00481730 g_FtInitialMenuObject10. */
FtMenuObjectRecord g_menu_en_sound_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_en_sound_options_items, 1 };
/* Origine : 0x00481748 g_FtInitialMenuObject11. */
FtMenuObjectRecord g_menu_en_player1_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_en_player1_options_items, 0 };
/* Origine : 0x00481760 g_FtInitialMenuObject12. */
FtMenuObjectRecord g_menu_en_player2_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_en_player2_options_items, 0 };
/* Origine : 0x00481778 g_FtInitialMenuObject8. */
FtMenuObjectRecord g_menu_en_network_session = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_network_session_items, 0 };
/* Origine : 0x00481790 g_FtInitialMenuObject6. */
FtMenuObjectRecord g_menu_en_track = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_en_track_items, 0 };
/* Origine : 0x004817A8 g_FtInitialMenuObject5. */
FtMenuObjectRecord g_menu_en_player2_car = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player2_car_items, 0 };
/* Origine : 0x004817C0 g_FtInitialMenuObject4. */
FtMenuObjectRecord g_menu_en_player1_car = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_en_player1_car_items, 0 };
/* Origine : 0x004817D8 g_FtInitialMenuObject3. */
FtMenuObjectRecord g_menu_en_game_mode = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_en_game_mode_items, 0 };
/* Origine : 0x004817F0 g_FtInitialMenuObject7. */
FtMenuObjectRecord g_menu_en_network_role = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_network_role_items, 0 };
/* Origine : 0x00481808 g_FtInitialMenuObject2. */
FtMenuObjectRecord g_menu_en_multiplayer = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_multiplayer_items, 0 };
/* Origine : 0x00481820 g_FtInitialMenuObject16. */
FtMenuObjectRecord g_menu_en_best_times = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_en_best_times_items, 0 };
/* Origine : 0x00481838 g_FtInitialMenuObject1. */
FtMenuObjectRecord g_menu_en_options = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_en_options_items, 0 };
/* Origine : 0x00481850 g_FtInitialMenuObject0. */
FtMenuObjectRecord g_menu_en_main = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_en_main_items, 0 };
/* Origine : 0x00481868 g_FtDefaultMenuObject. */
FtMenuObjectRecord g_menu_language_page = { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_language_items, 0 };

/* Bank 0 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */
/* Origine : 0x00481880 g_FtMenuObjectBankStorage0. */
FtMenuObjectRecord *g_menu_en_screens[128] = {
    &g_menu_en_multiplayer,
    &g_menu_en_main,
    &g_menu_en_best_times,
    0,
    &g_menu_en_options,
    &g_menu_en_network_role,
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
    &g_menu_en_game_mode,
    0,
    0,
    0,
    &g_menu_en_display_options,
    &g_menu_en_sound_options,
    &g_menu_en_player1_options,
    &g_menu_en_player2_options,
    &g_menu_en_race_options,
    /* entries 25..127 (0x004818E4) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_en_player1_keys, &g_menu_en_player2_keys, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_en_player1_car,
    &g_menu_en_player2_car, 0, 0, 0, 0, &g_menu_en_player1_joystick_calibration, &g_menu_en_player2_joystick_calibration, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_en_player1_pedals_calibration, &g_menu_en_player2_pedals_calibration, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_en_track,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_en_network_session,
    0, 0, 0, &g_menu_en_quit_confirmation, &g_menu_en_restore_settings_confirmation, &g_menu_en_reset_ghost_confirmation, 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/* Bank 1: 0x00481A80-0x004849E8. */
/* Origine : 0x00481A80 g_FtMenuTextElements_00481A80. */
FtMenuTextElement g_menu_de_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "JA", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "JA", -20, 15, 0 }
};

/* Origine : 0x00481AB0 g_FtMenuTextElements_00481AB0. */
FtMenuTextElement g_menu_de_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NEIN", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NEIN", -20, 34, 0 }
};

/* Origine : 0x00481AE0 g_FtMenuObjectBank1Record0Items. */
FtMenuItem g_menu_de_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_de_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00481B18 g_FtMenuObjectBank1Record1Items. */
FtMenuItem g_menu_de_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_de_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00481B50 g_FtMenuObjectBank1Record2Items. */
FtMenuItem g_menu_de_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_de_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00481B88 g_FtMenuObjectBank1Record3Items. */
FtMenuItem g_menu_de_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481BA8 g_FtMenuObjectBank1Record4Items. */
FtMenuItem g_menu_de_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481BC8 g_FtMenuObjectBank1Record5Items. */
FtMenuItem g_menu_de_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481BE8 g_FtMenuObjectBank1Record6Items. */
FtMenuItem g_menu_de_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00481C08 g_FtMenuTextElements_00481C08. */
FtMenuTextElement g_menu_de_player1_keys_turn_left_captions[2] = {
    { 0, -154, -74, 16, 16, 128, "LINKS", -138, -74, 1 },
    { 0, -154, -74, 16, 16, 128, "LINKS", -138, -74, 0 }
};

/* Origine : 0x00481C38 g_FtMenuTextElements_00481C38. */
FtMenuTextElement g_menu_de_player1_keys_turn_right_captions[2] = {
    { 0, -154, -55, 16, 16, 128, "RECHTS", -138, -55, 1 },
    { 0, -154, -55, 16, 16, 128, "RECHTS", -138, -55, 0 }
};

/* Origine : 0x00481C68 g_FtMenuTextElements_00481C68. */
FtMenuTextElement g_menu_de_player1_keys_accelerate_captions[2] = {
    { 0, -154, -36, 16, 16, 128, "GAS", -138, -36, 1 },
    { 0, -154, -36, 16, 16, 128, "GAS", -138, -36, 0 }
};

/* Origine : 0x00481C98 g_FtMenuTextElements_00481C98. */
FtMenuTextElement g_menu_de_player1_keys_brake_captions[2] = {
    { 0, -154, -17, 16, 16, 128, "BREMSE", -138, -17, 1 },
    { 0, -154, -17, 16, 16, 128, "BREMSE", -138, -17, 0 }
};

/* Origine : 0x00481CC8 g_FtMenuTextElements_00481CC8. */
FtMenuTextElement g_menu_de_player1_keys_gear_up_captions[2] = {
    { 0, -154, 2, 16, 16, 128, "GANG RAUF", -138, 2, 1 },
    { 0, -154, 2, 16, 16, 128, "GANG RAUF", -138, 2, 0 }
};

/* Origine : 0x00481CF8 g_FtMenuTextElements_00481CF8. */
FtMenuTextElement g_menu_de_player1_keys_gear_down_captions[2] = {
    { 0, -154, 21, 16, 16, 128, "GANG RUNTER", -138, 21, 1 },
    { 0, -154, 21, 16, 16, 128, "GANG RUNTER", -138, 21, 0 }
};

/* Origine : 0x00481D28 g_FtMenuTextElements_00481D28. */
FtMenuTextElement g_menu_de_player1_keys_boost_captions[2] = {
    { 0, -154, 40, 16, 16, 128, "BOOST", -138, 40, 1 },
    { 0, -154, 40, 16, 16, 128, "BOOST", -138, 40, 0 }
};

/* Origine : 0x00481D58 g_FtMenuTextElements_00481D58. */
FtMenuTextElement g_menu_de_player1_keys_rear_view_captions[2] = {
    { 0, -154, 59, 16, 16, 128, "HECKANSICHT", -138, 59, 1 },
    { 0, -154, 59, 16, 16, 128, "HECKANSICHT", -138, 59, 0 }
};

/* Origine : 0x00481D88 g_FtMenuValueField_00481D88. */
FtMenuValueField g_menu_de_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 28, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481DA0 g_FtMenuValueField_00481DA0. */
FtMenuValueField g_menu_de_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 28, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481DB8 g_FtMenuValueField_00481DB8. */
FtMenuValueField g_menu_de_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 28, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481DD0 g_FtMenuValueField_00481DD0. */
FtMenuValueField g_menu_de_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 28, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481DE8 g_FtMenuValueField_00481DE8. */
FtMenuValueField g_menu_de_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 28, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481E00 g_FtMenuValueField_00481E00. */
FtMenuValueField g_menu_de_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 28, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481E18 g_FtMenuValueField_00481E18. */
FtMenuValueField g_menu_de_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 28, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481E30 g_FtMenuValueField_00481E30. */
FtMenuValueField g_menu_de_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 28, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00481E48 g_FtMenuObjectBank1Record7Items. */
FtMenuItem g_menu_de_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_de_player1_keys_turn_left_captions, 0, 0, &g_menu_de_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_turn_right_captions, 0, 0, &g_menu_de_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_accelerate_captions, 0, 0, &g_menu_de_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_brake_captions, 0, 0, &g_menu_de_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_gear_up_captions, 0, 0, &g_menu_de_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_gear_down_captions, 0, 0, &g_menu_de_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_boost_captions, 0, 0, &g_menu_de_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_de_player1_keys_rear_view_captions, 0, 0, &g_menu_de_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x00481F28 g_FtMenuTextElements_00481F28. */
FtMenuTextElement g_menu_de_player2_keys_turn_left_captions[2] = {
    { 0, -154, -74, 16, 16, 128, "LINKS", -138, -74, 1 },
    { 0, -154, -74, 16, 16, 128, "LINKS", -138, -74, 0 }
};

/* Origine : 0x00481F58 g_FtMenuTextElements_00481F58. */
FtMenuTextElement g_menu_de_player2_keys_turn_right_captions[2] = {
    { 0, -154, -55, 16, 16, 128, "RECHTS", -138, -55, 1 },
    { 0, -154, -55, 16, 16, 128, "RECHTS", -138, -55, 0 }
};

/* Origine : 0x00481F88 g_FtMenuTextElements_00481F88. */
FtMenuTextElement g_menu_de_player2_keys_accelerate_captions[2] = {
    { 0, -154, -36, 16, 16, 128, "GAS", -138, -36, 1 },
    { 0, -154, -36, 16, 16, 128, "GAS", -138, -36, 0 }
};

/* Origine : 0x00481FB8 g_FtMenuTextElements_00481FB8. */
FtMenuTextElement g_menu_de_player2_keys_brake_captions[2] = {
    { 0, -154, -17, 16, 16, 128, "BREMSE", -138, -17, 1 },
    { 0, -154, -17, 16, 16, 128, "BREMSE", -138, -17, 0 }
};

/* Origine : 0x00481FE8 g_FtMenuTextElements_00481FE8. */
FtMenuTextElement g_menu_de_player2_keys_gear_up_captions[2] = {
    { 0, -154, 2, 16, 16, 128, "GANG RAUF", -138, 2, 1 },
    { 0, -154, 2, 16, 16, 128, "GANG RAUF", -138, 2, 0 }
};

/* Origine : 0x00482018 g_FtMenuTextElements_00482018. */
FtMenuTextElement g_menu_de_player2_keys_gear_down_captions[2] = {
    { 0, -154, 21, 16, 16, 128, "GANG RUNTER", -138, 21, 1 },
    { 0, -154, 21, 16, 16, 128, "GANG RUNTER", -138, 21, 0 }
};

/* Origine : 0x00482048 g_FtMenuTextElements_00482048. */
FtMenuTextElement g_menu_de_player2_keys_boost_captions[2] = {
    { 0, -154, 40, 16, 16, 128, "BOOST", -138, 40, 1 },
    { 0, -154, 40, 16, 16, 128, "BOOST", -138, 40, 0 }
};

/* Origine : 0x00482078 g_FtMenuTextElements_00482078. */
FtMenuTextElement g_menu_de_player2_keys_rear_view_captions[2] = {
    { 0, -154, 59, 16, 16, 128, "HECKANSICHT", -138, 59, 1 },
    { 0, -154, 59, 16, 16, 128, "HECKANSICHT", -138, 59, 0 }
};

/* Origine : 0x004820A8 g_FtMenuValueField_004820A8. */
FtMenuValueField g_menu_de_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 28, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004820C0 g_FtMenuValueField_004820C0. */
FtMenuValueField g_menu_de_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 28, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004820D8 g_FtMenuValueField_004820D8. */
FtMenuValueField g_menu_de_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 28, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004820F0 g_FtMenuValueField_004820F0. */
FtMenuValueField g_menu_de_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 28, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00482108 g_FtMenuValueField_00482108. */
FtMenuValueField g_menu_de_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 28, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00482120 g_FtMenuValueField_00482120. */
FtMenuValueField g_menu_de_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 28, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00482138 g_FtMenuValueField_00482138. */
FtMenuValueField g_menu_de_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 28, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00482150 g_FtMenuValueField_00482150. */
FtMenuValueField g_menu_de_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 28, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00482168 g_FtMenuObjectBank1Record8Items. */
FtMenuItem g_menu_de_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_de_player2_keys_turn_left_captions, 0, 0, &g_menu_de_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_turn_right_captions, 0, 0, &g_menu_de_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_accelerate_captions, 0, 0, &g_menu_de_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_brake_captions, 0, 0, &g_menu_de_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_gear_up_captions, 0, 0, &g_menu_de_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_gear_down_captions, 0, 0, &g_menu_de_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_boost_captions, 0, 0, &g_menu_de_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_de_player2_keys_rear_view_captions, 0, 0, &g_menu_de_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x00482248 g_FtMenuTextElements_00482248. */
FtMenuTextElement g_menu_de_race_options_difficulty_captions[10] = {
    { 0, -152, -28, 16, 16, 128, "STUFE", -136, -28, 1 },
    { 0, -152, -28, 16, 16, 128, "STUFE", -136, -28, 0 },
    { 0, 4, -28, 16, 16, 128, "ANFbNGER", 20, -28, 3 },
    { 0, 4, -28, 16, 16, 128, "ANFbNGER", 20, -28, 2 },
    { 0, 4, -28, 16, 16, 128, "AMATEUR", 20, -28, 3 },
    { 0, 4, -28, 16, 16, 128, "AMATEUR", 20, -28, 2 },
    { 0, 4, -28, 16, 16, 128, "PROFI", 20, -28, 3 },
    { 0, 4, -28, 16, 16, 128, "PROFI", 20, -28, 2 },
    { 0, 4, -28, 16, 16, 128, "GESPIEGELT", 20, -28, 3 },
    { 0, 4, -28, 16, 16, 128, "GESPIEGELT", 20, -28, 2 }
};

/* Origine : 0x00482338 g_FtMenuTextElements_00482338. */
FtMenuTextElement g_menu_de_race_options_ghost_car_captions[6] = {
    { 0, -152, -9, 16, 16, 128, "GEIST", -136, -9, 1 },
    { 0, -152, -9, 16, 16, 128, "GEIST", -136, -9, 0 },
    { 0, 20, -9, 16, 16, 128, "AUS", 20, -9, 3 },
    { 0, 20, -9, 16, 16, 128, "AUS", 20, -9, 2 },
    { 0, 20, -9, 16, 16, 128, "AN", 20, -9, 3 },
    { 0, 20, -9, 16, 16, 128, "AN", 20, -9, 2 }
};

/* Origine : 0x004823C8 g_FtMenuTextElements_004823C8. */
FtMenuTextElement g_menu_de_race_options_obstacles_captions[6] = {
    { 0, -152, 10, 16, 16, 128, "HINDERNISSE", -136, 10, 1 },
    { 0, -152, 10, 16, 16, 128, "HINDERNISSE", -136, 10, 0 },
    { 0, 20, 10, 16, 16, 128, "AUS", 20, 10, 3 },
    { 0, 20, 10, 16, 16, 128, "AUS", 20, 10, 2 },
    { 0, 20, 10, 16, 16, 128, "AN", 20, 10, 3 },
    { 0, 20, 10, 16, 16, 128, "AN", 20, 10, 2 }
};

/* Origine : 0x00482458 g_FtMenuObjectBank1Record9Items. */
FtMenuItem g_menu_de_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_de_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_de_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_de_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004824B0 g_FtMenuTextElements_004824B0. */
FtMenuTextElement g_menu_de_display_options_resolution_captions[8] = {
    { 0, -155, -28, 16, 16, 128, "AUFLcSUNG", -139, -28, 1 },
    { 0, -155, -28, 16, 16, 128, "AUFLcSUNG", -139, -28, 0 },
    { 0, 36, -28, 16, 16, 128, "320X200", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "320X200", 36, -28, 2 },
    { 0, 36, -28, 16, 16, 128, "640X480", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "640X480", 36, -28, 2 },
    { 0, 36, -28, 16, 16, 128, "800X600", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "800X600", 36, -28, 2 }
};

/* Origine : 0x00482570 g_FtMenuTextElements_00482570. */
FtMenuTextElement g_menu_de_display_options_screen_size_captions[10] = {
    { 0, -155, -9, 16, 16, 128, "BILDGRcSSE", -139, -9, 1 },
    { 0, -155, -9, 16, 16, 128, "BILDGRcSSE", -139, -9, 0 },
    { 0, 36, -9, 16, 16, 128, "WINZIG", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "WINZIG", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "KLEIN", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "KLEIN", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "MITTEL", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "MITTEL", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "VOLLBILD", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "VOLLBILD", 36, -9, 2 }
};

/* Origine : 0x00482660 g_FtMenuTextElements_00482660. */
FtMenuTextElement g_menu_de_display_options_mip_mapping_captions[6] = {
    { 0, -155, 10, 16, 16, 128, "MIP-MAPPING", -139, 10, 1 },
    { 0, -155, 10, 16, 16, 128, "MIP-MAPPING", -139, 10, 0 },
    { 0, 36, 10, 16, 16, 128, "AUS", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "AUS", 36, 10, 2 },
    { 0, 36, 10, 16, 16, 128, "AN", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "AN", 36, 10, 2 }
};

/* Origine : 0x004826F0 g_FtMenuTextElements_004826F0. */
FtMenuTextElement g_menu_de_display_options_perspective_polygons_captions[6] = {
    { 0, -155, 29, 16, 16, 128, "PERSP.KORR.", -139, 29, 1 },
    { 0, -155, 29, 16, 16, 128, "PERSP.KORR.", -139, 29, 0 },
    { 0, 36, 29, 16, 16, 128, "AUS", 36, 29, 3 },
    { 0, 36, 29, 16, 16, 128, "AUS", 36, 29, 2 },
    { 0, 36, 29, 16, 16, 128, "AN", 36, 29, 3 },
    { 0, 36, 29, 16, 16, 128, "AN", 36, 29, 2 }
};

/* Origine : 0x00482780 g_FtMenuTextElements_00482780. */
FtMenuTextElement g_menu_de_display_options_skid_marks_captions[6] = {
    { 0, -155, 48, 16, 16, 128, "REIFENSPUREN", -139, 48, 1 },
    { 0, -155, 48, 16, 16, 128, "REIFENSPUREN", -139, 48, 0 },
    { 0, 36, 48, 16, 16, 128, "AUS", 36, 48, 3 },
    { 0, 36, 48, 16, 16, 128, "AUS", 36, 48, 2 },
    { 0, 36, 48, 16, 16, 128, "AN", 36, 48, 3 },
    { 0, 36, 48, 16, 16, 128, "AN", 36, 48, 2 }
};

/* Origine : 0x00482810 g_FtMenuTextElements_00482810. */
FtMenuTextElement g_menu_de_display_options_smoke_captions[6] = {
    { 0, -155, 67, 16, 16, 128, "RAUCH", -139, 67, 1 },
    { 0, -155, 67, 16, 16, 128, "RAUCH", -139, 67, 0 },
    { 0, 36, 67, 16, 16, 128, "AUS", 36, 67, 3 },
    { 0, 36, 67, 16, 16, 128, "AUS", 36, 67, 2 },
    { 0, 36, 67, 16, 16, 128, "AN", 36, 67, 3 },
    { 0, 36, 67, 16, 16, 128, "AN", 36, 67, 2 }
};

/* Origine : 0x004828A0 g_FtMenuObjectBank1Record10Items. */
FtMenuItem g_menu_de_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_de_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_de_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_de_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_de_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_de_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_de_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00482948 g_FtMenuTextElements_00482948. */
FtMenuTextElement g_menu_de_sound_options_cd_music_captions[6] = {
    { 0, -148, -28, 16, 16, 128, "CD-MUSIK", -132, -28, 1 },
    { 0, -148, -28, 16, 16, 128, "CD-MUSIK", -132, -28, 0 },
    { 0, 32, -28, 16, 16, 128, "AUS", 32, -28, 3 },
    { 0, 32, -28, 16, 16, 128, "AUS", 32, -28, 2 },
    { 0, 32, -28, 16, 16, 128, "AN", 32, -28, 3 },
    { 0, 32, -28, 16, 16, 128, "AN", 32, -28, 2 }
};

/* Origine : 0x004829D8 g_FtMenuTextElements_004829D8. */
FtMenuTextElement g_menu_de_sound_options_sfx_volume_captions[24] = {
    { 0, -148, -9, 16, 16, 128, "SFX-LAUTST.", -132, -9, 1 },
    { 0, -148, -9, 16, 16, 128, "SFX-LAUTST.", -132, -9, 0 },
    { 0, 32, -9, 16, 16, 128, "0", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "0", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "1", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "1", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "2", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "2", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "3", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "3", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "4", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "4", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "5", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "5", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "6", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "6", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "7", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "7", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "8", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "8", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "9", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "9", 32, -9, 2 },
    { 0, 32, -9, 16, 16, 128, "10", 32, -9, 3 },
    { 0, 32, -9, 16, 16, 128, "10", 32, -9, 2 }
};

/* Origine : 0x00482C18 g_FtMenuTextElements_00482C18. */
FtMenuTextElement g_menu_de_sound_options_cd_track_captions[56] = {
    { 0, -148, 10, 16, 16, 128, "CD TITEL", -132, 10, 1 },
    { 0, -148, 10, 16, 16, 128, "CD TITEL", -132, 10, 0 },
    { 0, 32, 10, 16, 16, 128, "ZUFbLLIG", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "ZUFbLLIG", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "STANDARD", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "STANDARD", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "1", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "1", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "2", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "2", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "3", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "3", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "4", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "4", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "5", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "5", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "6", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "6", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "7", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "7", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "8", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "8", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "9", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "9", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "10", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "10", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "11", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "11", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "12", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "12", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "13", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "13", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "14", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "14", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "15", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "15", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "16", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "16", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "17", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "17", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "18", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "18", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "19", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "19", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "20", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "20", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "21", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "21", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "22", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "22", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "23", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "23", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "24", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "24", 32, 10, 2 },
    { 0, 32, 10, 16, 16, 128, "25", 32, 10, 3 },
    { 0, 32, 10, 16, 16, 128, "25", 32, 10, 2 }
};

/* Origine : 0x00483158 g_FtMenuObjectBank1Record11Items. */
FtMenuItem g_menu_de_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_de_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_de_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_de_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004831B0 g_FtMenuTextElements_004831B0. */
FtMenuTextElement g_menu_de_player1_options_name_captions[2] = {
    { 0, -143, -36, 16, 16, 128, "NAME", -127, -36, 1 },
    { 0, -143, -36, 16, 16, 128, "NAME", -127, -36, 0 }
};

/* Origine : 0x004831E0 g_FtMenuTextElements_004831E0. */
FtMenuTextElement g_menu_de_player1_options_gearbox_captions[6] = {
    { 0, -143, -17, 16, 16, 128, "SCHALTUNG", -127, -17, 1 },
    { 0, -143, -17, 16, 16, 128, "SCHALTUNG", -127, -17, 0 },
    { 0, -143, -17, 16, 16, 128, "MANUELL", 20, -17, 3 },
    { 0, -143, -17, 16, 16, 128, "MANUELL", 20, -17, 2 },
    { 0, -143, -17, 16, 16, 128, "AUTOMATIK", 20, -17, 3 },
    { 0, -143, -17, 16, 16, 128, "AUTOMATIK", 20, -17, 2 }
};

/* Origine : 0x00483270 g_FtMenuTextElements_00483270. */
FtMenuTextElement g_menu_de_player1_options_controls_captions[10] = {
    { 0, -143, 2, 16, 16, 128, "STEUERUNG", -127, 2, 1 },
    { 0, -143, 2, 16, 16, 128, "STEUERUNG", -127, 2, 0 },
    { 0, -143, 2, 16, 16, 128, "TASTATUR", 20, 2, 3 },
    { 0, -143, 2, 16, 16, 128, "TASTATUR", 20, 2, 2 },
    { 0, -143, 2, 16, 16, 128, "JOYSTICK", 20, 2, 3 },
    { 0, -143, 2, 16, 16, 128, "JOYSTICK", 20, 2, 2 },
    { 0, -143, 2, 16, 16, 128, "LENKRAD", 20, 2, 3 },
    { 0, -143, 2, 16, 16, 128, "LENKRAD", 20, 2, 2 },
    { 0, -143, 2, 16, 16, 128, "JOYPAD", 20, 2, 3 },
    { 0, -143, 2, 16, 16, 128, "JOYPAD", 20, 2, 2 }
};

/* Origine : 0x00483360 g_FtMenuTextElements_00483360. */
FtMenuTextElement g_menu_de_player1_options_auto_accelerate_captions[6] = {
    { 0, -143, 21, 16, 16, 128, "DAUERGAS", -127, 21, 1 },
    { 0, -143, 21, 16, 16, 128, "DAUERGAS", -127, 21, 0 },
    { 0, -143, 21, 16, 16, 128, "AUS", 20, 21, 3 },
    { 0, -143, 21, 16, 16, 128, "AUS", 20, 21, 2 },
    { 0, -143, 21, 16, 16, 128, "AN", 20, 21, 3 },
    { 0, -143, 21, 16, 16, 128, "AN", 20, 21, 2 }
};

/* Origine : 0x004833F0 g_FtMenuTextElements_004833F0. */
FtMenuTextElement g_menu_de_player1_options_keyboard_configuration_captions[2] = {
    { 0, -143, 40, 16, 16, 128, "TASTATURBELEGUNG", -127, 40, 1 },
    { 0, -143, 40, 16, 16, 128, "TASTATURBELEGUNG", -127, 40, 0 }
};

/* Origine : 0x00483420 g_FtMenuTextElements_00483420. */
FtMenuTextElement g_menu_de_player1_options_joystick_calibration_captions[2] = {
    { 0, -143, 59, 16, 16, 128, "STICK-KALIBRIERUNG", -127, 59, 1 },
    { 0, -143, 59, 16, 16, 128, "STICK-KALIBRIERUNG", -127, 59, 0 }
};

/* Origine : 0x00483450 g_FtMenuTextElements_00483450. */
FtMenuTextElement g_menu_de_player1_options_pedals_calibration_captions[2] = {
    { 0, -143, 78, 16, 16, 128, "LENKRAD-KALIBRIERUNG", -127, 78, 1 },
    { 0, -143, 78, 16, 16, 128, "LENKRAD-KALIBRIERUNG", -127, 78, 0 }
};

/* Origine : 0x00483480 g_FtMenuValueField_00483480. */
FtMenuValueField g_menu_de_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 20, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x00483498 g_FtMenuObjectBank1Record12Items. */
FtMenuItem g_menu_de_player1_options_items[7] = {
    { 0, 0, 0, g_menu_de_player1_options_name_captions, 0, 0, &g_menu_de_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_de_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_de_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_de_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00483560 g_FtMenuTextElements_00483560. */
FtMenuTextElement g_menu_de_player2_options_name_captions[2] = {
    { 0, -143, -36, 16, 16, 128, "NAME", -127, -36, 1 },
    { 0, -143, -36, 16, 16, 128, "NAME", -127, -36, 0 }
};

/* Origine : 0x00483590 g_FtMenuTextElements_00483590. */
FtMenuTextElement g_menu_de_player2_options_gearbox_captions[6] = {
    { 0, -143, -17, 16, 16, 128, "SCHALTUNG", -127, -17, 1 },
    { 0, -143, -17, 16, 16, 128, "SCHALTUNG", -127, -17, 0 },
    { 0, 4, -17, 16, 16, 128, "MANUELL", 20, -17, 3 },
    { 0, 4, -17, 16, 16, 128, "MANUELL", 20, -17, 2 },
    { 0, 4, -17, 16, 16, 128, "AUTOMATIK", 20, -17, 3 },
    { 0, 4, -17, 16, 16, 128, "AUTOMATIK", 20, -17, 2 }
};

/* Origine : 0x00483620 g_FtMenuTextElements_00483620. */
FtMenuTextElement g_menu_de_player2_options_controls_captions[10] = {
    { 0, -143, 2, 16, 16, 128, "STEUERUNG", -127, 2, 1 },
    { 0, -143, 2, 16, 16, 128, "STEUERUNG", -127, 2, 0 },
    { 0, 4, 2, 16, 16, 128, "TASTATUR", 20, 2, 3 },
    { 0, 4, 2, 16, 16, 128, "TASTATUR", 20, 2, 2 },
    { 0, 4, 2, 16, 16, 128, "JOYSTICK", 20, 2, 3 },
    { 0, 4, 2, 16, 16, 128, "JOYSTICK", 20, 2, 2 },
    { 0, 4, 2, 16, 16, 128, "LENKRAD", 20, 2, 3 },
    { 0, 4, 2, 16, 16, 128, "LENKRAD", 20, 2, 2 },
    { 0, 4, 2, 16, 16, 128, "JOYPAD", 20, 2, 3 },
    { 0, 4, 2, 16, 16, 128, "JOYPAD", 20, 2, 2 }
};

/* Origine : 0x00483710 g_FtMenuTextElements_00483710. */
FtMenuTextElement g_menu_de_player2_options_auto_accelerate_captions[6] = {
    { 0, -143, 21, 16, 16, 128, "DAUERGAS", -127, 21, 1 },
    { 0, -143, 21, 16, 16, 128, "DAUERGAS", -127, 21, 0 },
    { 0, -143, 21, 16, 16, 128, "AUS", 20, 21, 3 },
    { 0, -143, 21, 16, 16, 128, "AUS", 20, 21, 2 },
    { 0, -143, 21, 16, 16, 128, "AN", 20, 21, 3 },
    { 0, -143, 21, 16, 16, 128, "AN", 20, 21, 2 }
};

/* Origine : 0x004837A0 g_FtMenuTextElements_004837A0. */
FtMenuTextElement g_menu_de_player2_options_keyboard_configuration_captions[2] = {
    { 0, -143, 40, 16, 16, 128, "TASTATURBELEGUNG", -127, 40, 1 },
    { 0, -143, 40, 16, 16, 128, "TASTATURBELEGUNG", -127, 40, 0 }
};

/* Origine : 0x004837D0 g_FtMenuTextElements_004837D0. */
FtMenuTextElement g_menu_de_player2_options_joystick_calibration_captions[2] = {
    { 0, -143, 59, 16, 16, 128, "STICK-KALIBRIERUNG", -127, 59, 1 },
    { 0, -143, 59, 16, 16, 128, "STICK-KALIBRIERUNG", -127, 59, 0 }
};

/* Origine : 0x00483800 g_FtMenuTextElements_00483800. */
FtMenuTextElement g_menu_de_player2_options_pedals_calibration_captions[2] = {
    { 0, -143, 78, 16, 16, 128, "LENKRAD-KALIBRIERUNG", -127, 78, 1 },
    { 0, -143, 78, 16, 16, 128, "LENKRAD-KALIBRIERUNG", -127, 78, 0 }
};

/* Origine : 0x00483830 g_FtMenuValueField_00483830. */
FtMenuValueField g_menu_de_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 20, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x00483848 g_FtMenuObjectBank1Record13Items. */
FtMenuItem g_menu_de_player2_options_items[7] = {
    { 0, 0, 0, g_menu_de_player2_options_name_captions, 0, 0, &g_menu_de_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_de_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_de_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_de_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00483910 g_FtMenuObjectBank1Record14Items. */
FtMenuItem g_menu_de_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00483930 g_FtMenuTextElements_00483930. */
FtMenuTextElement g_menu_de_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483990 g_FtMenuTextElements_00483990. */
FtMenuTextElement g_menu_de_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004839F0 g_FtMenuTextElements_004839F0. */
FtMenuTextElement g_menu_de_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483A50 g_FtMenuTextElements_00483A50. */
FtMenuTextElement g_menu_de_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483AB0 g_FtMenuTextElements_00483AB0. */
FtMenuTextElement g_menu_de_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483B10 g_FtMenuTextElements_00483B10. */
FtMenuTextElement g_menu_de_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483B70 g_FtMenuTextElements_00483B70. */
FtMenuTextElement g_menu_de_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00483BD0 g_FtMenuObjectBank1Record15Items. */
FtMenuItem g_menu_de_track_items[7] = {
    { 0, 0, 0, g_menu_de_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00483C98 g_FtMenuObjectBank1Record17Items. */
FtMenuItem g_menu_de_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00483CB8 g_FtMenuObjectBank1Record16Items. */
FtMenuItem g_menu_de_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00483CD8 g_FtMenuTextElements_00483CD8. */
FtMenuTextElement g_menu_de_game_mode_championship_captions[4] = {
    { 0, -90, -28, 16, 16, 128, "MEISTERSCHAFT", -74, -28, 1 },
    { 0, -90, -28, 16, 16, 128, "MEISTERSCHAFT", -74, -28, 0 },
    { 0, -90, -28, 16, 16, 128, "MEISTERSCHAFT", -74, -28, 4 },
    { 0, -90, -28, 16, 16, 128, "MEISTERSCHAFT", -74, -28, 4 }
};

/* Origine : 0x00483D38 g_FtMenuTextElements_00483D38. */
FtMenuTextElement g_menu_de_game_mode_single_race_captions[2] = {
    { 0, -90, -9, 16, 16, 128, "EINZELRENNEN", -74, -9, 1 },
    { 0, -90, -9, 16, 16, 128, "EINZELRENNEN", -74, -9, 0 }
};

/* Origine : 0x00483D68 g_FtMenuTextElements_00483D68. */
FtMenuTextElement g_menu_de_game_mode_time_trial_captions[4] = {
    { 0, -90, 10, 16, 16, 128, "ZEITRENNEN", -74, 10, 1 },
    { 0, -90, 10, 16, 16, 128, "ZEITRENNEN", -74, 10, 0 },
    { 0, -90, 10, 16, 16, 128, "ZEITRENNEN", -74, 10, 4 },
    { 0, -90, 10, 16, 16, 128, "ZEITRENNEN", -74, 10, 4 }
};

/* Origine : 0x00483DC8 g_FtMenuTextElements_00483DC8. */
FtMenuTextElement g_menu_de_game_mode_pursuit_mode_captions[4] = {
    { 0, -90, 29, 16, 16, 128, "VERFOLGERMODUS", -74, 29, 1 },
    { 0, -90, 29, 16, 16, 128, "VERFOLGERMODUS", -74, 29, 0 },
    { 0, -90, 29, 16, 16, 128, "VERFOLGERMODUS", -74, 29, 4 },
    { 0, -90, 29, 16, 16, 128, "VERFOLGERMODUS", -74, 29, 4 }
};

/* Origine : 0x00483E28 g_FtMenuObjectBank1Record18Items. */
FtMenuItem g_menu_de_game_mode_items[4] = {
    { 0, 0, 0, g_menu_de_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00483E98 g_FtMenuObjectBank1Record19Items. */
FtMenuItem g_menu_de_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00483ED0 g_FtMenuTextElements_00483ED0. */
FtMenuTextElement g_menu_de_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "SPLIT-SCREEN", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "SPLIT-SCREEN", -76, -28, 0 }
};

/* Origine : 0x00483F00 g_FtMenuTextElements_00483F00. */
FtMenuTextElement g_menu_de_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "NETZWERKSPIEL", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "NETZWERKSPIEL", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "NETZWERKSPIEL", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "NETZWERKSPIEL", -76, -9, 4 }
};

/* Origine : 0x00483F60 g_FtMenuObjectBank1Record20Items. */
FtMenuItem g_menu_de_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_de_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x00483F98 g_FtMenuTextElements_00483F98. */
FtMenuTextElement g_menu_de_best_times_track_captions[16] = {
    { 0, -150, -67, 16, 16, 128, "STRECKE", -134, -67, 1 },
    { 0, -150, -67, 16, 16, 128, "STRECKE", -134, -67, 0 },
    { 0, -34, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00484118 g_FtMenuTextElements_00484118. */
FtMenuTextElement g_menu_de_best_times_time_captions[6] = {
    { 0, -150, -48, 16, 16, 128, "ZEIT", -134, -48, 1 },
    { 0, -150, -48, 16, 16, 128, "ZEIT", -134, -48, 0 },
    { 0, -34, -48, 16, 16, 128, "GESAMT", -18, -48, 3 },
    { 0, -34, -48, 16, 16, 128, "GESAMT", -18, -48, 2 },
    { 0, -34, -48, 16, 16, 128, "RUNDE", -18, -48, 3 },
    { 0, -34, -48, 16, 16, 128, "RUNDE", -18, -48, 2 }
};

/* Origine : 0x004841A8 g_FtMenuObjectBank1Record21Items. */
FtMenuItem g_menu_de_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_de_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_de_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004841E0 g_FtMenuTextElements_004841E0. */
FtMenuTextElement g_menu_de_options_race_options_captions[2] = {
    { 0, -139, -36, 16, 16, 128, "SPIEL-OPTIONEN", -123, -36, 1 },
    { 0, -139, -36, 16, 16, 128, "SPIEL-OPTIONEN", -123, -36, 0 }
};

/* Origine : 0x00484210 g_FtMenuTextElements_00484210. */
FtMenuTextElement g_menu_de_options_display_options_captions[2] = {
    { 0, -139, -17, 16, 16, 128, "GRAFIK-OPTIONEN", -123, -17, 1 },
    { 0, -139, -17, 16, 16, 128, "GRAFIK-OPTIONEN", -123, -17, 0 }
};

/* Origine : 0x00484240 g_FtMenuTextElements_00484240. */
FtMenuTextElement g_menu_de_options_sound_options_captions[2] = {
    { 0, -139, 2, 16, 16, 128, "SOUND-OPTIONEN", -123, 2, 1 },
    { 0, -139, 2, 16, 16, 128, "SOUND-OPTIONEN", -123, 2, 0 }
};

/* Origine : 0x00484270 g_FtMenuTextElements_00484270. */
FtMenuTextElement g_menu_de_options_player1_options_captions[2] = {
    { 0, -139, 21, 16, 16, 128, "SPIELER 1 OPTIONEN", -123, 21, 1 },
    { 0, -139, 21, 16, 16, 128, "SPIELER 1 OPTIONEN", -123, 21, 0 }
};

/* Origine : 0x004842A0 g_FtMenuTextElements_004842A0. */
FtMenuTextElement g_menu_de_options_player2_options_captions[2] = {
    { 0, -139, 40, 16, 16, 128, "SPIELER 2 OPTIONEN", -123, 40, 1 },
    { 0, -139, 40, 16, 16, 128, "SPIELER 2 OPTIONEN", -123, 40, 0 }
};

/* Origine : 0x004842D0 g_FtMenuTextElements_004842D0. */
FtMenuTextElement g_menu_de_options_restore_settings_captions[2] = {
    { 0, -139, 59, 16, 16, 128, "EINSTELLUNGEN LcSCHEN", -123, 59, 1 },
    { 0, -139, 59, 16, 16, 128, "EINSTELLUNGEN LcSCHEN", -123, 59, 0 }
};

/* Origine : 0x00484300 g_FtMenuTextElements_00484300. */
FtMenuTextElement g_menu_de_options_reset_ghost_car_captions[2] = {
    { 0, -139, 78, 16, 16, 128, "GEISTERWAGEN-RESET", -123, 78, 1 },
    { 0, -139, 78, 16, 16, 128, "GEISTERWAGEN-RESET", -123, 78, 0 }
};

/* Origine : 0x00484330 g_FtMenuObjectBank1Record22Items. */
FtMenuItem g_menu_de_options_items[7] = {
    { 0, 0, 0, g_menu_de_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004843F8 g_FtMenuTextElements_004843F8. */
FtMenuTextElement g_menu_de_main_single_player_captions[2] = {
    { 0, -93, -28, 16, 16, 128, "EINZELSPIELER", -77, -28, 1 },
    { 0, -93, -28, 16, 16, 128, "EINZELSPIELER", -77, -28, 0 }
};

/* Origine : 0x00484428 g_FtMenuTextElements_00484428. */
FtMenuTextElement g_menu_de_main_multi_player_captions[4] = {
    { 0, -93, -9, 16, 16, 128, "MEHRSPIELER", -77, -9, 1 },
    { 0, -93, -9, 16, 16, 128, "MEHRSPIELER", -77, -9, 0 },
    { 0, -93, -9, 16, 16, 128, "MEHRSPIELER", -77, -9, 4 },
    { 0, -93, -9, 16, 16, 128, "MEHRSPIELER", -77, -9, 4 }
};

/* Origine : 0x00484488 g_FtMenuTextElements_00484488. */
FtMenuTextElement g_menu_de_main_options_captions[2] = {
    { 0, -93, 10, 16, 16, 128, "OPTIONEN", -77, 10, 1 },
    { 0, -93, 10, 16, 16, 128, "OPTIONEN", -77, 10, 0 }
};

/* Origine : 0x004844B8 g_FtMenuTextElements_004844B8. */
FtMenuTextElement g_menu_de_main_best_times_captions[2] = {
    { 0, -93, 29, 16, 16, 128, "REKORDE", -77, 29, 1 },
    { 0, -93, 29, 16, 16, 128, "REKORDE", -77, 29, 0 }
};

/* Origine : 0x004844E8 g_FtMenuTextElements_004844E8. */
FtMenuTextElement g_menu_de_main_quit_captions[2] = {
    { 0, -93, 48, 16, 16, 128, "BEENDEN", -77, 48, 1 },
    { 0, -93, 48, 16, 16, 128, "BEENDEN", -77, 48, 0 }
};

/* Origine : 0x00484518 g_FtMenuObjectBank1Record23Items. */
FtMenuItem g_menu_de_main_items[5] = {
    { 0, 0, 0, g_menu_de_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_de_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004845A8 g_FtMenuObjectBank1Records. */
FtMenuObjectRecord g_menu_de_pages[24] = {
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_quit_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_restore_settings_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_reset_ghost_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player1_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player2_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player1_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player2_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_de_player1_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_de_player2_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_de_race_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_de_display_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_de_sound_options_items, 1 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_de_player1_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_de_player2_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_network_session_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_de_track_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player2_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_de_player1_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_de_game_mode_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_network_role_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_multiplayer_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_de_best_times_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_de_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_de_main_items, 0 }
};

/* Bank 1 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */
/* Origine : 0x004847E8 g_FtMenuObjectBankStorage1. */
FtMenuObjectRecord *g_menu_de_screens[128] = {
    &g_menu_de_pages[20],
    &g_menu_de_pages[23],
    &g_menu_de_pages[21],
    0,
    &g_menu_de_pages[22],
    &g_menu_de_pages[19],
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
    &g_menu_de_pages[18],
    0,
    0,
    0,
    &g_menu_de_pages[10],
    &g_menu_de_pages[11],
    &g_menu_de_pages[12],
    &g_menu_de_pages[13],
    &g_menu_de_pages[9],
    /* entries 25..127 (0x0048484C) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_de_pages[7], &g_menu_de_pages[8], 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_de_pages[17],
    &g_menu_de_pages[16], 0, 0, 0, 0, &g_menu_de_pages[3], &g_menu_de_pages[4], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_de_pages[5], &g_menu_de_pages[6], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_de_pages[15],
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_de_pages[14],
    0, 0, 0, &g_menu_de_pages[0], &g_menu_de_pages[1], &g_menu_de_pages[2], 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/* Bank 2: 0x004849E8-0x00487950. */
/* Origine : 0x004849E8 g_FtMenuTextElements_004849E8. */
FtMenuTextElement g_menu_it_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "SI", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "SI", -20, 15, 0 }
};

/* Origine : 0x00484A18 g_FtMenuTextElements_00484A18. */
FtMenuTextElement g_menu_it_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 0 }
};

/* Origine : 0x00484A48 g_FtMenuObjectBank2Record0Items. */
FtMenuItem g_menu_it_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_it_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00484A80 g_FtMenuObjectBank2Record1Items. */
FtMenuItem g_menu_it_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_it_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00484AB8 g_FtMenuObjectBank2Record2Items. */
FtMenuItem g_menu_it_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_it_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00484AF0 g_FtMenuObjectBank2Record3Items. */
FtMenuItem g_menu_it_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00484B10 g_FtMenuObjectBank2Record4Items. */
FtMenuItem g_menu_it_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00484B30 g_FtMenuObjectBank2Record5Items. */
FtMenuItem g_menu_it_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00484B50 g_FtMenuObjectBank2Record6Items. */
FtMenuItem g_menu_it_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00484B70 g_FtMenuTextElements_00484B70. */
FtMenuTextElement g_menu_it_player1_keys_turn_left_captions[2] = {
    { 0, -159, -74, 16, 16, 128, "GIRA A SIN.", -143, -74, 1 },
    { 0, -159, -74, 16, 16, 128, "GIRA A SIN.", -143, -74, 0 }
};

/* Origine : 0x00484BA0 g_FtMenuTextElements_00484BA0. */
FtMenuTextElement g_menu_it_player1_keys_turn_right_captions[2] = {
    { 0, -159, -55, 16, 16, 128, "GIRA A DESTRA", -143, -55, 1 },
    { 0, -159, -55, 16, 16, 128, "GIRA A DESTRA", -143, -55, 0 }
};

/* Origine : 0x00484BD0 g_FtMenuTextElements_00484BD0. */
FtMenuTextElement g_menu_it_player1_keys_accelerate_captions[2] = {
    { 0, -159, -36, 16, 16, 128, "ACCELERA", -143, -36, 1 },
    { 0, -159, -36, 16, 16, 128, "ACCELERA", -143, -36, 0 }
};

/* Origine : 0x00484C00 g_FtMenuTextElements_00484C00. */
FtMenuTextElement g_menu_it_player1_keys_brake_captions[2] = {
    { 0, -159, -17, 16, 16, 128, "FRENA", -143, -17, 1 },
    { 0, -159, -17, 16, 16, 128, "FRENA", -143, -17, 0 }
};

/* Origine : 0x00484C30 g_FtMenuTextElements_00484C30. */
FtMenuTextElement g_menu_it_player1_keys_gear_up_captions[2] = {
    { 0, -159, 2, 16, 16, 128, "AUM. MARCIA", -143, 2, 1 },
    { 0, -159, 2, 16, 16, 128, "AUM. MARCIA", -143, 2, 0 }
};

/* Origine : 0x00484C60 g_FtMenuTextElements_00484C60. */
FtMenuTextElement g_menu_it_player1_keys_gear_down_captions[2] = {
    { 0, -159, 21, 16, 16, 128, "SCALA MARCIA", -143, 21, 1 },
    { 0, -159, 21, 16, 16, 128, "SCALA MARCIA", -143, 21, 0 }
};

/* Origine : 0x00484C90 g_FtMenuTextElements_00484C90. */
FtMenuTextElement g_menu_it_player1_keys_boost_captions[2] = {
    { 0, -159, 40, 16, 16, 128, "TURBO", -143, 40, 1 },
    { 0, -159, 40, 16, 16, 128, "TURBO", -143, 40, 0 }
};

/* Origine : 0x00484CC0 g_FtMenuTextElements_00484CC0. */
FtMenuTextElement g_menu_it_player1_keys_rear_view_captions[2] = {
    { 0, -159, 59, 16, 16, 128, "VIS. POST.", -143, 59, 1 },
    { 0, -159, 59, 16, 16, 128, "VIS. POST.", -143, 59, 0 }
};

/* Origine : 0x00484CF0 g_FtMenuValueField_00484CF0. */
FtMenuValueField g_menu_it_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 32, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D08 g_FtMenuValueField_00484D08. */
FtMenuValueField g_menu_it_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 32, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D20 g_FtMenuValueField_00484D20. */
FtMenuValueField g_menu_it_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 32, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D38 g_FtMenuValueField_00484D38. */
FtMenuValueField g_menu_it_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 32, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D50 g_FtMenuValueField_00484D50. */
FtMenuValueField g_menu_it_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 32, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D68 g_FtMenuValueField_00484D68. */
FtMenuValueField g_menu_it_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 32, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D80 g_FtMenuValueField_00484D80. */
FtMenuValueField g_menu_it_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 32, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484D98 g_FtMenuValueField_00484D98. */
FtMenuValueField g_menu_it_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 32, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00484DB0 g_FtMenuObjectBank2Record7Items. */
FtMenuItem g_menu_it_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_it_player1_keys_turn_left_captions, 0, 0, &g_menu_it_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_turn_right_captions, 0, 0, &g_menu_it_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_accelerate_captions, 0, 0, &g_menu_it_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_brake_captions, 0, 0, &g_menu_it_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_gear_up_captions, 0, 0, &g_menu_it_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_gear_down_captions, 0, 0, &g_menu_it_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_boost_captions, 0, 0, &g_menu_it_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_it_player1_keys_rear_view_captions, 0, 0, &g_menu_it_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x00484E90 g_FtMenuTextElements_00484E90. */
FtMenuTextElement g_menu_it_player2_keys_turn_left_captions[2] = {
    { 0, -159, -74, 16, 16, 128, "GIRA A SIN.", -143, -74, 1 },
    { 0, -159, -74, 16, 16, 128, "GIRA A SIN.", -143, -74, 0 }
};

/* Origine : 0x00484EC0 g_FtMenuTextElements_00484EC0. */
FtMenuTextElement g_menu_it_player2_keys_turn_right_captions[2] = {
    { 0, -159, -55, 16, 16, 128, "GIRA A DESTRA", -143, -55, 1 },
    { 0, -159, -55, 16, 16, 128, "GIRA A DESTRA", -143, -55, 0 }
};

/* Origine : 0x00484EF0 g_FtMenuTextElements_00484EF0. */
FtMenuTextElement g_menu_it_player2_keys_accelerate_captions[2] = {
    { 0, -159, -36, 16, 16, 128, "ACCELERA", -143, -36, 1 },
    { 0, -159, -36, 16, 16, 128, "ACCELERA", -143, -36, 0 }
};

/* Origine : 0x00484F20 g_FtMenuTextElements_00484F20. */
FtMenuTextElement g_menu_it_player2_keys_brake_captions[2] = {
    { 0, -159, -17, 16, 16, 128, "FRENA", -143, -17, 1 },
    { 0, -159, -17, 16, 16, 128, "FRENA", -143, -17, 0 }
};

/* Origine : 0x00484F50 g_FtMenuTextElements_00484F50. */
FtMenuTextElement g_menu_it_player2_keys_gear_up_captions[2] = {
    { 0, -159, 2, 16, 16, 128, "AUM. MARCIA", -143, 2, 1 },
    { 0, -159, 2, 16, 16, 128, "AUM. MARCIA", -143, 2, 0 }
};

/* Origine : 0x00484F80 g_FtMenuTextElements_00484F80. */
FtMenuTextElement g_menu_it_player2_keys_gear_down_captions[2] = {
    { 0, -159, 21, 16, 16, 128, "SCALA MARCIA", -143, 21, 1 },
    { 0, -159, 21, 16, 16, 128, "SCALA MARCIA", -143, 21, 0 }
};

/* Origine : 0x00484FB0 g_FtMenuTextElements_00484FB0. */
FtMenuTextElement g_menu_it_player2_keys_boost_captions[2] = {
    { 0, -159, 40, 16, 16, 128, "TURBO", -143, 40, 1 },
    { 0, -159, 40, 16, 16, 128, "TURBO", -143, 40, 0 }
};

/* Origine : 0x00484FE0 g_FtMenuTextElements_00484FE0. */
FtMenuTextElement g_menu_it_player2_keys_rear_view_captions[2] = {
    { 0, -159, 59, 16, 16, 128, "VIS. POST.", -143, 59, 1 },
    { 0, -159, 59, 16, 16, 128, "VIS. POST.", -143, 59, 0 }
};

/* Origine : 0x00485010 g_FtMenuValueField_00485010. */
FtMenuValueField g_menu_it_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 32, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00485028 g_FtMenuValueField_00485028. */
FtMenuValueField g_menu_it_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 32, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00485040 g_FtMenuValueField_00485040. */
FtMenuValueField g_menu_it_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 32, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00485058 g_FtMenuValueField_00485058. */
FtMenuValueField g_menu_it_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 32, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00485070 g_FtMenuValueField_00485070. */
FtMenuValueField g_menu_it_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 32, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00485088 g_FtMenuValueField_00485088. */
FtMenuValueField g_menu_it_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 32, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004850A0 g_FtMenuValueField_004850A0. */
FtMenuValueField g_menu_it_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 32, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004850B8 g_FtMenuValueField_004850B8. */
FtMenuValueField g_menu_it_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 32, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x004850D0 g_FtMenuObjectBank2Record8Items. */
FtMenuItem g_menu_it_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_it_player2_keys_turn_left_captions, 0, 0, &g_menu_it_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_turn_right_captions, 0, 0, &g_menu_it_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_accelerate_captions, 0, 0, &g_menu_it_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_brake_captions, 0, 0, &g_menu_it_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_gear_up_captions, 0, 0, &g_menu_it_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_gear_down_captions, 0, 0, &g_menu_it_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_boost_captions, 0, 0, &g_menu_it_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_it_player2_keys_rear_view_captions, 0, 0, &g_menu_it_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x004851B0 g_FtMenuTextElements_004851B0. */
FtMenuTextElement g_menu_it_race_options_difficulty_captions[10] = {
    { 0, -155, -28, 16, 16, 128, "DIFFICOLTA", -139, -28, 1 },
    { 0, -155, -28, 16, 16, 128, "DIFFICOLTA", -139, -28, 0 },
    { 0, -12, -28, 16, 16, 128, "PRINCIPIANTE", 4, -28, 3 },
    { 0, -12, -28, 16, 16, 128, "PRINCIPIANTE", 4, -28, 2 },
    { 0, -12, -28, 16, 16, 128, "DILETTANTE", 4, -28, 3 },
    { 0, -12, -28, 16, 16, 128, "DILETTANTE", 4, -28, 2 },
    { 0, -12, -28, 16, 16, 128, "PRO", 4, -28, 3 },
    { 0, -12, -28, 16, 16, 128, "PRO", 4, -28, 2 },
    { 0, -12, -28, 16, 16, 128, "SPECCHIO", 4, -28, 3 },
    { 0, -12, -28, 16, 16, 128, "SPECCHIO", 4, -28, 2 }
};

/* Origine : 0x004852A0 g_FtMenuTextElements_004852A0. */
FtMenuTextElement g_menu_it_race_options_ghost_car_captions[6] = {
    { 0, -155, -9, 16, 16, 128, "FANTASMA", -139, -9, 1 },
    { 0, -155, -9, 16, 16, 128, "FANTASMA", -139, -9, 0 },
    { 0, 4, -9, 16, 16, 128, "NO", 4, -9, 3 },
    { 0, 4, -9, 16, 16, 128, "NO", 4, -9, 2 },
    { 0, 4, -9, 16, 16, 128, "SI", 4, -9, 3 },
    { 0, 4, -9, 16, 16, 128, "SI", 4, -9, 2 }
};

/* Origine : 0x00485330 g_FtMenuTextElements_00485330. */
FtMenuTextElement g_menu_it_race_options_obstacles_captions[6] = {
    { 0, -155, 10, 16, 16, 128, "OSTACOLI", -139, 10, 1 },
    { 0, -155, 10, 16, 16, 128, "OSTACOLI", -139, 10, 0 },
    { 0, 4, 10, 16, 16, 128, "NO", 4, 10, 3 },
    { 0, 4, 10, 16, 16, 128, "NO", 4, 10, 2 },
    { 0, 4, 10, 16, 16, 128, "SI", 4, 10, 3 },
    { 0, 4, 10, 16, 16, 128, "SI", 4, 10, 2 }
};

/* Origine : 0x004853C0 g_FtMenuObjectBank2Record9Items. */
FtMenuItem g_menu_it_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_it_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_it_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_it_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00485418 g_FtMenuTextElements_00485418. */
FtMenuTextElement g_menu_it_display_options_resolution_captions[8] = {
    { 0, -156, -28, 16, 16, 128, "RISOLUZIONE", -140, -28, 1 },
    { 0, -156, -28, 16, 16, 128, "RISOLUZIONE", -140, -28, 0 },
    { 0, 37, -28, 16, 16, 128, "320X200", 37, -28, 3 },
    { 0, 37, -28, 16, 16, 128, "320X200", 37, -28, 2 },
    { 0, 37, -28, 16, 16, 128, "640X480", 37, -28, 3 },
    { 0, 37, -28, 16, 16, 128, "640X480", 37, -28, 2 },
    { 0, 37, -28, 16, 16, 128, "800X600", 37, -28, 3 },
    { 0, 37, -28, 16, 16, 128, "800X600", 37, -28, 2 }
};

/* Origine : 0x004854D8 g_FtMenuTextElements_004854D8. */
FtMenuTextElement g_menu_it_display_options_screen_size_captions[10] = {
    { 0, -156, -9, 16, 16, 128, "DIM. VIDEATA", -140, -9, 1 },
    { 0, -156, -9, 16, 16, 128, "DIM. VIDEATA", -140, -9, 0 },
    { 0, 37, -9, 16, 16, 128, "MINI", 37, -9, 3 },
    { 0, 37, -9, 16, 16, 128, "MINI", 37, -9, 2 },
    { 0, 37, -9, 16, 16, 128, "PICCOLA", 37, -9, 3 },
    { 0, 37, -9, 16, 16, 128, "PICCOLA", 37, -9, 2 },
    { 0, 37, -9, 16, 16, 128, "MEDIA", 37, -9, 3 },
    { 0, 37, -9, 16, 16, 128, "MEDIA", 37, -9, 2 },
    { 0, 37, -9, 16, 16, 128, "GRANDE", 37, -9, 3 },
    { 0, 37, -9, 16, 16, 128, "GRANDE", 37, -9, 2 }
};

/* Origine : 0x004855C8 g_FtMenuTextElements_004855C8. */
FtMenuTextElement g_menu_it_display_options_mip_mapping_captions[6] = {
    { 0, -156, 10, 16, 16, 128, "MIP MAPPING", -140, 10, 1 },
    { 0, -156, 10, 16, 16, 128, "MIP MAPPING", -140, 10, 0 },
    { 0, 37, 10, 16, 16, 128, "NO", 37, 10, 3 },
    { 0, 37, 10, 16, 16, 128, "NO", 37, 10, 2 },
    { 0, 37, 10, 16, 16, 128, "SI", 37, 10, 3 },
    { 0, 37, 10, 16, 16, 128, "SI", 37, 10, 2 }
};

/* Origine : 0x00485658 g_FtMenuTextElements_00485658. */
FtMenuTextElement g_menu_it_display_options_perspective_polygons_captions[6] = {
    { 0, -156, 29, 16, 16, 128, "PROSP. POLIG.", -140, 29, 1 },
    { 0, -156, 29, 16, 16, 128, "PROSP. POLIG.", -140, 29, 0 },
    { 0, 37, 29, 16, 16, 128, "NO", 37, 29, 3 },
    { 0, 37, 29, 16, 16, 128, "NO", 37, 29, 2 },
    { 0, 37, 29, 16, 16, 128, "SI", 37, 29, 3 },
    { 0, 37, 29, 16, 16, 128, "SI", 37, 29, 2 }
};

/* Origine : 0x004856E8 g_FtMenuTextElements_004856E8. */
FtMenuTextElement g_menu_it_display_options_skid_marks_captions[6] = {
    { 0, -156, 48, 16, 16, 128, "SEGNI", -140, 48, 1 },
    { 0, -156, 48, 16, 16, 128, "SEGNI", -140, 48, 0 },
    { 0, 37, 48, 16, 16, 128, "NO", 37, 48, 3 },
    { 0, 37, 48, 16, 16, 128, "NO", 37, 48, 2 },
    { 0, 37, 48, 16, 16, 128, "SI", 37, 48, 3 },
    { 0, 37, 48, 16, 16, 128, "SI", 37, 48, 2 }
};

/* Origine : 0x00485778 g_FtMenuTextElements_00485778. */
FtMenuTextElement g_menu_it_display_options_smoke_captions[6] = {
    { 0, -156, 67, 16, 16, 128, "FUMO", -140, 67, 1 },
    { 0, -156, 67, 16, 16, 128, "FUMO", -140, 67, 0 },
    { 0, 37, 67, 16, 16, 128, "NO", 37, 67, 3 },
    { 0, 37, 67, 16, 16, 128, "NO", 37, 67, 2 },
    { 0, 37, 67, 16, 16, 128, "SI", 37, 67, 3 },
    { 0, 37, 67, 16, 16, 128, "SI", 37, 67, 2 }
};

/* Origine : 0x00485808 g_FtMenuObjectBank2Record10Items. */
FtMenuItem g_menu_it_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_it_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_it_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_it_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_it_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_it_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_it_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004858B0 g_FtMenuTextElements_004858B0. */
FtMenuTextElement g_menu_it_sound_options_cd_music_captions[6] = {
    { 0, -154, -28, 16, 16, 128, "MUSICA CD", -138, -28, 1 },
    { 0, -154, -28, 16, 16, 128, "MUSICA CD", -138, -28, 0 },
    { 0, 14, -28, 16, 16, 128, "NO", 14, -28, 3 },
    { 0, 14, -28, 16, 16, 128, "NO", 14, -28, 2 },
    { 0, 14, -28, 16, 16, 128, "SI", 14, -28, 3 },
    { 0, 14, -28, 16, 16, 128, "SI", 14, -28, 2 }
};

/* Origine : 0x00485940 g_FtMenuTextElements_00485940. */
FtMenuTextElement g_menu_it_sound_options_sfx_volume_captions[24] = {
    { 0, -154, -9, 16, 16, 128, "VOLUME SFX", -138, -9, 1 },
    { 0, -154, -9, 16, 16, 128, "VOLUME SFX", -138, -9, 0 },
    { 0, 14, -9, 16, 16, 128, "0", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "0", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "1", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "1", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "2", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "2", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "3", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "3", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "4", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "4", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "5", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "5", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "6", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "6", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "7", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "7", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "8", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "8", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "9", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "9", 14, -9, 2 },
    { 0, 14, -9, 16, 16, 128, "10", 14, -9, 3 },
    { 0, 14, -9, 16, 16, 128, "10", 14, -9, 2 }
};

/* Origine : 0x00485B80 g_FtMenuTextElements_00485B80. */
FtMenuTextElement g_menu_it_sound_options_cd_track_captions[56] = {
    { 0, -154, 10, 16, 16, 128, "BRANO CD", -138, 10, 1 },
    { 0, -154, 10, 16, 16, 128, "BRANO CD", -138, 10, 0 },
    { 0, 14, 10, 16, 16, 128, "A CASO", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "A CASO", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "PREDEFINITO", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "PREDEFINITO", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "1", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "1", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "2", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "2", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "3", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "3", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "4", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "4", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "5", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "5", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "6", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "6", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "7", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "7", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "8", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "8", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "9", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "9", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "10", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "10", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "11", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "11", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "12", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "12", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "13", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "13", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "14", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "14", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "15", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "15", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "16", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "16", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "17", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "17", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "18", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "18", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "19", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "19", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "20", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "20", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "21", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "21", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "22", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "22", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "23", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "23", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "24", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "24", 14, 10, 2 },
    { 0, 14, 10, 16, 16, 128, "25", 14, 10, 3 },
    { 0, 14, 10, 16, 16, 128, "25", 14, 10, 2 }
};

/* Origine : 0x004860C0 g_FtMenuObjectBank2Record11Items. */
FtMenuItem g_menu_it_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_it_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_it_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_it_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00486118 g_FtMenuTextElements_00486118. */
FtMenuTextElement g_menu_it_player1_options_name_captions[2] = {
    { 0, -150, -36, 16, 16, 128, "NOME", -134, -36, 1 },
    { 0, -150, -36, 16, 16, 128, "NOME", -134, -36, 0 }
};

/* Origine : 0x00486148 g_FtMenuTextElements_00486148. */
FtMenuTextElement g_menu_it_player1_options_gearbox_captions[6] = {
    { 0, -150, -17, 16, 16, 128, "CAMBIO", -134, -17, 1 },
    { 0, -150, -17, 16, 16, 128, "CAMBIO", -134, -17, 0 },
    { 0, -150, -17, 16, 16, 128, "MANUALE", 4, -17, 3 },
    { 0, -150, -17, 16, 16, 128, "MANUALE", 4, -17, 2 },
    { 0, -150, -17, 16, 16, 128, "AUTOMATICO", 4, -17, 3 },
    { 0, -150, -17, 16, 16, 128, "AUTOMATICO", 4, -17, 2 }
};

/* Origine : 0x004861D8 g_FtMenuTextElements_004861D8. */
FtMenuTextElement g_menu_it_player1_options_controls_captions[10] = {
    { 0, -150, 2, 16, 16, 128, "COMANDI", -134, 2, 1 },
    { 0, -150, 2, 16, 16, 128, "COMANDI", -134, 2, 0 },
    { 0, -150, 2, 16, 16, 128, "TASTIERA", 4, 2, 3 },
    { 0, -150, 2, 16, 16, 128, "TASTIERA", 4, 2, 2 },
    { 0, -150, 2, 16, 16, 128, "JOYSTICK", 4, 2, 3 },
    { 0, -150, 2, 16, 16, 128, "JOYSTICK", 4, 2, 2 },
    { 0, -150, 2, 16, 16, 128, "PEDALI", 4, 2, 3 },
    { 0, -150, 2, 16, 16, 128, "PEDALI", 4, 2, 2 },
    { 0, -150, 2, 16, 16, 128, "PULSANTIERA", 4, 2, 3 },
    { 0, -150, 2, 16, 16, 128, "PULSANTIERA", 4, 2, 2 }
};

/* Origine : 0x004862C8 g_FtMenuTextElements_004862C8. */
FtMenuTextElement g_menu_it_player1_options_auto_accelerate_captions[6] = {
    { 0, -150, 21, 16, 16, 128, "ACC. AUTO", -134, 21, 1 },
    { 0, -150, 21, 16, 16, 128, "ACC. AUTO", -134, 21, 0 },
    { 0, -150, 21, 16, 16, 128, "NO", 4, 21, 3 },
    { 0, -150, 21, 16, 16, 128, "NO", 4, 21, 2 },
    { 0, -150, 21, 16, 16, 128, "SI", 4, 21, 3 },
    { 0, -150, 21, 16, 16, 128, "SI", 4, 21, 2 }
};

/* Origine : 0x00486358 g_FtMenuTextElements_00486358. */
FtMenuTextElement g_menu_it_player1_options_keyboard_configuration_captions[2] = {
    { 0, -150, 40, 16, 16, 128, "CONFIG. TASTIERA", -134, 40, 1 },
    { 0, -150, 40, 16, 16, 128, "CONFIG. TASTIERA", -134, 40, 0 }
};

/* Origine : 0x00486388 g_FtMenuTextElements_00486388. */
FtMenuTextElement g_menu_it_player1_options_joystick_calibration_captions[2] = {
    { 0, -150, 59, 16, 16, 128, "CALIB. JOYSTICK", -134, 59, 1 },
    { 0, -150, 59, 16, 16, 128, "CALIB. JOYSTICK", -134, 59, 0 }
};

/* Origine : 0x004863B8 g_FtMenuTextElements_004863B8. */
FtMenuTextElement g_menu_it_player1_options_pedals_calibration_captions[2] = {
    { 0, -150, 78, 16, 16, 128, "CALIB. PEDALI", -134, 78, 1 },
    { 0, -150, 78, 16, 16, 128, "CALIB. PEDALI", -134, 78, 0 }
};

/* Origine : 0x004863E8 g_FtMenuValueField_004863E8. */
FtMenuValueField g_menu_it_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 4, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x00486400 g_FtMenuObjectBank2Record12Items. */
FtMenuItem g_menu_it_player1_options_items[7] = {
    { 0, 0, 0, g_menu_it_player1_options_name_captions, 0, 0, &g_menu_it_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_it_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_it_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_it_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004864C8 g_FtMenuTextElements_004864C8. */
FtMenuTextElement g_menu_it_player2_options_name_captions[2] = {
    { 0, -150, -36, 16, 16, 128, "NOME", -134, -36, 1 },
    { 0, -150, -36, 16, 16, 128, "NOME", -134, -36, 0 }
};

/* Origine : 0x004864F8 g_FtMenuTextElements_004864F8. */
FtMenuTextElement g_menu_it_player2_options_gearbox_captions[6] = {
    { 0, -150, -17, 16, 16, 128, "CAMBIO", -134, -17, 1 },
    { 0, -150, -17, 16, 16, 128, "CAMBIO", -134, -17, 0 },
    { 0, -12, -17, 16, 16, 128, "MANUALE", 4, -17, 3 },
    { 0, -12, -17, 16, 16, 128, "MANUALE", 4, -17, 2 },
    { 0, -12, -17, 16, 16, 128, "AUTOMATICO", 4, -17, 3 },
    { 0, -12, -17, 16, 16, 128, "AUTOMATICO", 4, -17, 2 }
};

/* Origine : 0x00486588 g_FtMenuTextElements_00486588. */
FtMenuTextElement g_menu_it_player2_options_controls_captions[10] = {
    { 0, -150, 2, 16, 16, 128, "COMANDI", -134, 2, 1 },
    { 0, -150, 2, 16, 16, 128, "COMANDI", -134, 2, 0 },
    { 0, -12, 2, 16, 16, 128, "TASTIERA", 4, 2, 3 },
    { 0, -12, 2, 16, 16, 128, "TASTIERA", 4, 2, 2 },
    { 0, -12, 2, 16, 16, 128, "JOYSTICK", 4, 2, 3 },
    { 0, -12, 2, 16, 16, 128, "JOYSTICK", 4, 2, 2 },
    { 0, -12, 2, 16, 16, 128, "PEDALI", 4, 2, 3 },
    { 0, -12, 2, 16, 16, 128, "PEDALI", 4, 2, 2 },
    { 0, -12, 2, 16, 16, 128, "PULSANTIERA", 4, 2, 3 },
    { 0, -12, 2, 16, 16, 128, "PULSANTIERA", 4, 2, 2 }
};

/* Origine : 0x00486678 g_FtMenuTextElements_00486678. */
FtMenuTextElement g_menu_it_player2_options_auto_accelerate_captions[6] = {
    { 0, -150, 21, 16, 16, 128, "ACC. AUTO", -134, 21, 1 },
    { 0, -150, 21, 16, 16, 128, "ACC. AUTO", -134, 21, 0 },
    { 0, -150, 21, 16, 16, 128, "NO", 4, 21, 3 },
    { 0, -150, 21, 16, 16, 128, "NO", 4, 21, 2 },
    { 0, -150, 21, 16, 16, 128, "SI", 4, 21, 3 },
    { 0, -150, 21, 16, 16, 128, "SI", 4, 21, 2 }
};

/* Origine : 0x00486708 g_FtMenuTextElements_00486708. */
FtMenuTextElement g_menu_it_player2_options_keyboard_configuration_captions[2] = {
    { 0, -150, 40, 16, 16, 128, "CONFIG. TASTIERA", -134, 40, 1 },
    { 0, -150, 40, 16, 16, 128, "CONFIG. TASTIERA", -134, 40, 0 }
};

/* Origine : 0x00486738 g_FtMenuTextElements_00486738. */
FtMenuTextElement g_menu_it_player2_options_joystick_calibration_captions[2] = {
    { 0, -150, 59, 16, 16, 128, "CALIB. JOYSTICK", -134, 59, 1 },
    { 0, -150, 59, 16, 16, 128, "CALIB. JOYSTICK", -134, 59, 0 }
};

/* Origine : 0x00486768 g_FtMenuTextElements_00486768. */
FtMenuTextElement g_menu_it_player2_options_pedals_calibration_captions[2] = {
    { 0, -150, 78, 16, 16, 128, "CALIB. PEDALI", -134, 78, 1 },
    { 0, -150, 78, 16, 16, 128, "CALIB. PEDALI", -134, 78, 0 }
};

/* Origine : 0x00486798 g_FtMenuValueField_00486798. */
FtMenuValueField g_menu_it_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 4, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x004867B0 g_FtMenuObjectBank2Record13Items. */
FtMenuItem g_menu_it_player2_options_items[7] = {
    { 0, 0, 0, g_menu_it_player2_options_name_captions, 0, 0, &g_menu_it_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_it_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_it_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_it_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00486878 g_FtMenuObjectBank2Record14Items. */
FtMenuItem g_menu_it_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00486898 g_FtMenuTextElements_00486898. */
FtMenuTextElement g_menu_it_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004868F8 g_FtMenuTextElements_004868F8. */
FtMenuTextElement g_menu_it_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00486958 g_FtMenuTextElements_00486958. */
FtMenuTextElement g_menu_it_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004869B8 g_FtMenuTextElements_004869B8. */
FtMenuTextElement g_menu_it_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00486A18 g_FtMenuTextElements_00486A18. */
FtMenuTextElement g_menu_it_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00486A78 g_FtMenuTextElements_00486A78. */
FtMenuTextElement g_menu_it_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00486AD8 g_FtMenuTextElements_00486AD8. */
FtMenuTextElement g_menu_it_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00486B38 g_FtMenuObjectBank2Record15Items. */
FtMenuItem g_menu_it_track_items[7] = {
    { 0, 0, 0, g_menu_it_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00486C00 g_FtMenuObjectBank2Record17Items. */
FtMenuItem g_menu_it_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00486C20 g_FtMenuObjectBank2Record16Items. */
FtMenuItem g_menu_it_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00486C40 g_FtMenuTextElements_00486C40. */
FtMenuTextElement g_menu_it_game_mode_championship_captions[4] = {
    { 0, -134, -28, 16, 16, 128, "CAMPIONATO", -118, -28, 1 },
    { 0, -134, -28, 16, 16, 128, "CAMPIONATO", -118, -28, 0 },
    { 0, -134, -28, 16, 16, 128, "CAMPIONATO", -118, -28, 4 },
    { 0, -134, -28, 16, 16, 128, "CAMPIONATO", -118, -28, 4 }
};

/* Origine : 0x00486CA0 g_FtMenuTextElements_00486CA0. */
FtMenuTextElement g_menu_it_game_mode_single_race_captions[2] = {
    { 0, -134, -9, 16, 16, 128, "GARA SINGOLA", -118, -9, 1 },
    { 0, -134, -9, 16, 16, 128, "GARA SINGOLA", -118, -9, 0 }
};

/* Origine : 0x00486CD0 g_FtMenuTextElements_00486CD0. */
FtMenuTextElement g_menu_it_game_mode_time_trial_captions[4] = {
    { 0, -134, 10, 16, 16, 128, "PROVE CRONOMETRATE", -118, 10, 1 },
    { 0, -134, 10, 16, 16, 128, "PROVE CRONOMETRATE", -118, 10, 0 },
    { 0, -134, 10, 16, 16, 128, "PROVE CRONOMETRATE", -118, 10, 4 },
    { 0, -134, 10, 16, 16, 128, "PROVE CRONOMETRATE", -118, 10, 4 }
};

/* Origine : 0x00486D30 g_FtMenuTextElements_00486D30. */
FtMenuTextElement g_menu_it_game_mode_pursuit_mode_captions[4] = {
    { 0, -134, 29, 16, 16, 128, "MODALITA INSEGUIMENTO", -118, 29, 1 },
    { 0, -134, 29, 16, 16, 128, "MODALITA INSEGUIMENTO", -118, 29, 0 },
    { 0, -134, 29, 16, 16, 128, "MODALITA INSEGUIMENTO", -118, 29, 4 },
    { 0, -134, 29, 16, 16, 128, "MODALITA INSEGUIMENTO", -118, 29, 4 }
};

/* Origine : 0x00486D90 g_FtMenuObjectBank2Record18Items. */
FtMenuItem g_menu_it_game_mode_items[4] = {
    { 0, 0, 0, g_menu_it_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00486E00 g_FtMenuObjectBank2Record19Items. */
FtMenuItem g_menu_it_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00486E38 g_FtMenuTextElements_00486E38. */
FtMenuTextElement g_menu_it_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "VIDEATA DIVISA", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "VIDEATA DIVISA", -76, -28, 0 }
};

/* Origine : 0x00486E68 g_FtMenuTextElements_00486E68. */
FtMenuTextElement g_menu_it_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "PARTITA IN RETE", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "PARTITA IN RETE", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "PARTITA IN RETE", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "PARTITA IN RETE", -76, -9, 4 }
};

/* Origine : 0x00486EC8 g_FtMenuObjectBank2Record20Items. */
FtMenuItem g_menu_it_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_it_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x00486F00 g_FtMenuTextElements_00486F00. */
FtMenuTextElement g_menu_it_best_times_track_captions[16] = {
    { 0, -149, -67, 16, 16, 128, "PISTA", -133, -67, 1 },
    { 0, -149, -67, 16, 16, 128, "PISTA", -133, -67, 0 },
    { 0, -56, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00487080 g_FtMenuTextElements_00487080. */
FtMenuTextElement g_menu_it_best_times_time_captions[6] = {
    { 0, -149, -48, 16, 16, 128, "TEMPO", -133, -48, 1 },
    { 0, -149, -48, 16, 16, 128, "TEMPO", -133, -48, 0 },
    { 0, -56, -48, 16, 16, 128, "TOTALE", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "TOTALE", -40, -48, 2 },
    { 0, -56, -48, 16, 16, 128, "GIRO", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "GIRO", -40, -48, 2 }
};

/* Origine : 0x00487110 g_FtMenuObjectBank2Record21Items. */
FtMenuItem g_menu_it_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_it_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_it_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00487148 g_FtMenuTextElements_00487148. */
FtMenuTextElement g_menu_it_options_race_options_captions[2] = {
    { 0, -141, -36, 16, 16, 128, "OPZIONI DI GIOCO", -125, -36, 1 },
    { 0, -141, -36, 16, 16, 128, "OPZIONI DI GIOCO", -125, -36, 0 }
};

/* Origine : 0x00487178 g_FtMenuTextElements_00487178. */
FtMenuTextElement g_menu_it_options_display_options_captions[2] = {
    { 0, -141, -17, 16, 16, 128, "OPZIONI GFX", -125, -17, 1 },
    { 0, -141, -17, 16, 16, 128, "OPZIONI GFX", -125, -17, 0 }
};

/* Origine : 0x004871A8 g_FtMenuTextElements_004871A8. */
FtMenuTextElement g_menu_it_options_sound_options_captions[2] = {
    { 0, -141, 2, 16, 16, 128, "OPZIONI SONORE", -125, 2, 1 },
    { 0, -141, 2, 16, 16, 128, "OPZIONI SONORE", -125, 2, 0 }
};

/* Origine : 0x004871D8 g_FtMenuTextElements_004871D8. */
FtMenuTextElement g_menu_it_options_player1_options_captions[2] = {
    { 0, -141, 21, 16, 16, 128, "OPZIONI GIOCATORE 1", -125, 21, 1 },
    { 0, -141, 21, 16, 16, 128, "OPZIONI GIOCATORE 1", -125, 21, 0 }
};

/* Origine : 0x00487208 g_FtMenuTextElements_00487208. */
FtMenuTextElement g_menu_it_options_player2_options_captions[2] = {
    { 0, -141, 40, 16, 16, 128, "OPZIONI GIOCATORE 2", -125, 40, 1 },
    { 0, -141, 40, 16, 16, 128, "OPZIONI GIOCATORE 2", -125, 40, 0 }
};

/* Origine : 0x00487238 g_FtMenuTextElements_00487238. */
FtMenuTextElement g_menu_it_options_restore_settings_captions[2] = {
    { 0, -141, 59, 16, 16, 128, "RIPRISTINA IMPOSTAZIONI", -125, 59, 1 },
    { 0, -141, 59, 16, 16, 128, "RIPRISTINA IMPOSTAZIONI", -125, 59, 0 }
};

/* Origine : 0x00487268 g_FtMenuTextElements_00487268. */
FtMenuTextElement g_menu_it_options_reset_ghost_car_captions[2] = {
    { 0, -141, 78, 16, 16, 128, "RES. VETTURA FANTASMA", -125, 78, 1 },
    { 0, -141, 78, 16, 16, 128, "RES. VETTURA FANTASMA", -125, 78, 0 }
};

/* Origine : 0x00487298 g_FtMenuObjectBank2Record22Items. */
FtMenuItem g_menu_it_options_items[7] = {
    { 0, 0, 0, g_menu_it_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00487360 g_FtMenuTextElements_00487360. */
FtMenuTextElement g_menu_it_main_single_player_captions[2] = {
    { 0, -109, -28, 16, 16, 128, "GIOCATORE SINGOLO", -93, -28, 1 },
    { 0, -109, -28, 16, 16, 128, "GIOCATORE SINGOLO", -93, -28, 0 }
};

/* Origine : 0x00487390 g_FtMenuTextElements_00487390. */
FtMenuTextElement g_menu_it_main_multi_player_captions[4] = {
    { 0, -109, -9, 16, 16, 128, "MULTIGIOCATORE", -93, -9, 1 },
    { 0, -109, -9, 16, 16, 128, "MULTIGIOCATORE", -93, -9, 0 },
    { 0, -109, -9, 16, 16, 128, "MULTIGIOCATORE", -93, -9, 4 },
    { 0, -109, -9, 16, 16, 128, "MULTIGIOCATORE", -93, -9, 4 }
};

/* Origine : 0x004873F0 g_FtMenuTextElements_004873F0. */
FtMenuTextElement g_menu_it_main_options_captions[2] = {
    { 0, -109, 10, 16, 16, 128, "OPZIONI", -93, 10, 1 },
    { 0, -109, 10, 16, 16, 128, "OPZIONI", -93, 10, 0 }
};

/* Origine : 0x00487420 g_FtMenuTextElements_00487420. */
FtMenuTextElement g_menu_it_main_best_times_captions[2] = {
    { 0, -109, 29, 16, 16, 128, "TEMPI MIGLIORI", -93, 29, 1 },
    { 0, -109, 29, 16, 16, 128, "TEMPI MIGLIORI", -93, 29, 0 }
};

/* Origine : 0x00487450 g_FtMenuTextElements_00487450. */
FtMenuTextElement g_menu_it_main_quit_captions[2] = {
    { 0, -109, 48, 16, 16, 128, "ESCI", -93, 48, 1 },
    { 0, -109, 48, 16, 16, 128, "ESCI", -93, 48, 0 }
};

/* Origine : 0x00487480 g_FtMenuObjectBank2Record23Items. */
FtMenuItem g_menu_it_main_items[5] = {
    { 0, 0, 0, g_menu_it_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_it_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00487510 g_FtMenuObjectBank2Records. */
FtMenuObjectRecord g_menu_it_pages[24] = {
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_quit_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_restore_settings_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_reset_ghost_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player1_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player2_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player1_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player2_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_it_player1_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_it_player2_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_it_race_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_it_display_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_it_sound_options_items, 1 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_it_player1_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_it_player2_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_network_session_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_it_track_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player2_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_it_player1_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_it_game_mode_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_network_role_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_multiplayer_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_it_best_times_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_it_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_it_main_items, 0 }
};

/* Bank 2 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */
/* Origine : 0x00487750 g_FtMenuObjectBankStorage2. */
FtMenuObjectRecord *g_menu_it_screens[128] = {
    &g_menu_it_pages[20],
    &g_menu_it_pages[23],
    &g_menu_it_pages[21],
    0,
    &g_menu_it_pages[22],
    &g_menu_it_pages[19],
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
    &g_menu_it_pages[18],
    0,
    0,
    0,
    &g_menu_it_pages[10],
    &g_menu_it_pages[11],
    &g_menu_it_pages[12],
    &g_menu_it_pages[13],
    &g_menu_it_pages[9],
    /* entries 25..127 (0x004877B4) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_it_pages[7], &g_menu_it_pages[8], 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_it_pages[17],
    &g_menu_it_pages[16], 0, 0, 0, 0, &g_menu_it_pages[3], &g_menu_it_pages[4], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_it_pages[5], &g_menu_it_pages[6], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_it_pages[15],
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_it_pages[14],
    0, 0, 0, &g_menu_it_pages[0], &g_menu_it_pages[1], &g_menu_it_pages[2], 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/* Bank 3: 0x00487950-0x0048A8B8. */
/* Origine : 0x00487950 g_FtMenuTextElements_00487950. */
FtMenuTextElement g_menu_es_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "SI", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "SI", -20, 15, 0 }
};

/* Origine : 0x00487980 g_FtMenuTextElements_00487980. */
FtMenuTextElement g_menu_es_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NO", -20, 34, 0 }
};

/* Origine : 0x004879B0 g_FtMenuObjectBank3Record0Items. */
FtMenuItem g_menu_es_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_es_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x004879E8 g_FtMenuObjectBank3Record1Items. */
FtMenuItem g_menu_es_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_es_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00487A20 g_FtMenuObjectBank3Record2Items. */
FtMenuItem g_menu_es_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_es_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x00487A58 g_FtMenuObjectBank3Record3Items. */
FtMenuItem g_menu_es_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00487A78 g_FtMenuObjectBank3Record4Items. */
FtMenuItem g_menu_es_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00487A98 g_FtMenuObjectBank3Record5Items. */
FtMenuItem g_menu_es_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00487AB8 g_FtMenuObjectBank3Record6Items. */
FtMenuItem g_menu_es_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00487AD8 g_FtMenuTextElements_00487AD8. */
FtMenuTextElement g_menu_es_player1_keys_turn_left_captions[2] = {
    { 0, -157, -74, 16, 16, 128, "IZQUIERDA", -141, -74, 1 },
    { 0, -157, -74, 16, 16, 128, "IZQUIERDA", -141, -74, 0 }
};

/* Origine : 0x00487B08 g_FtMenuTextElements_00487B08. */
FtMenuTextElement g_menu_es_player1_keys_turn_right_captions[2] = {
    { 0, -157, -55, 16, 16, 128, "DERECHA", -141, -55, 1 },
    { 0, -157, -55, 16, 16, 128, "DERECHA", -141, -55, 0 }
};

/* Origine : 0x00487B38 g_FtMenuTextElements_00487B38. */
FtMenuTextElement g_menu_es_player1_keys_accelerate_captions[2] = {
    { 0, -157, -36, 16, 16, 128, "ACELERAR", -141, -36, 1 },
    { 0, -157, -36, 16, 16, 128, "ACELERAR", -141, -36, 0 }
};

/* Origine : 0x00487B68 g_FtMenuTextElements_00487B68. */
FtMenuTextElement g_menu_es_player1_keys_brake_captions[2] = {
    { 0, -157, -17, 16, 16, 128, "FRENO", -141, -17, 1 },
    { 0, -157, -17, 16, 16, 128, "FRENO", -141, -17, 0 }
};

/* Origine : 0x00487B98 g_FtMenuTextElements_00487B98. */
FtMenuTextElement g_menu_es_player1_keys_gear_up_captions[2] = {
    { 0, -157, 2, 16, 16, 128, "SUBIR MARCHA", -141, 2, 1 },
    { 0, -157, 2, 16, 16, 128, "SUBIR MARCHA", -141, 2, 0 }
};

/* Origine : 0x00487BC8 g_FtMenuTextElements_00487BC8. */
FtMenuTextElement g_menu_es_player1_keys_gear_down_captions[2] = {
    { 0, -157, 21, 16, 16, 128, "BAJAR MAR.", -141, 21, 1 },
    { 0, -157, 21, 16, 16, 128, "BAJAR MAR.", -141, 21, 0 }
};

/* Origine : 0x00487BF8 g_FtMenuTextElements_00487BF8. */
FtMenuTextElement g_menu_es_player1_keys_boost_captions[2] = {
    { 0, -157, 40, 16, 16, 128, "TURBO", -141, 40, 1 },
    { 0, -157, 40, 16, 16, 128, "TURBO", -141, 40, 0 }
};

/* Origine : 0x00487C28 g_FtMenuTextElements_00487C28. */
FtMenuTextElement g_menu_es_player1_keys_rear_view_captions[2] = {
    { 0, -157, 59, 16, 16, 128, "VISTA TRAS.", -141, 59, 1 },
    { 0, -157, 59, 16, 16, 128, "VISTA TRAS.", -141, 59, 0 }
};

/* Origine : 0x00487C58 g_FtMenuValueField_00487C58. */
FtMenuValueField g_menu_es_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 32, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487C70 g_FtMenuValueField_00487C70. */
FtMenuValueField g_menu_es_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 32, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487C88 g_FtMenuValueField_00487C88. */
FtMenuValueField g_menu_es_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 32, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487CA0 g_FtMenuValueField_00487CA0. */
FtMenuValueField g_menu_es_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 32, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487CB8 g_FtMenuValueField_00487CB8. */
FtMenuValueField g_menu_es_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 32, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487CD0 g_FtMenuValueField_00487CD0. */
FtMenuValueField g_menu_es_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 32, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487CE8 g_FtMenuValueField_00487CE8. */
FtMenuValueField g_menu_es_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 32, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487D00 g_FtMenuValueField_00487D00. */
FtMenuValueField g_menu_es_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 32, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487D18 g_FtMenuObjectBank3Record7Items. */
FtMenuItem g_menu_es_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_es_player1_keys_turn_left_captions, 0, 0, &g_menu_es_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_turn_right_captions, 0, 0, &g_menu_es_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_accelerate_captions, 0, 0, &g_menu_es_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_brake_captions, 0, 0, &g_menu_es_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_gear_up_captions, 0, 0, &g_menu_es_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_gear_down_captions, 0, 0, &g_menu_es_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_boost_captions, 0, 0, &g_menu_es_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_es_player1_keys_rear_view_captions, 0, 0, &g_menu_es_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x00487DF8 g_FtMenuTextElements_00487DF8. */
FtMenuTextElement g_menu_es_player2_keys_turn_left_captions[2] = {
    { 0, -157, -74, 16, 16, 128, "IZQUIERDA", -141, -74, 1 },
    { 0, -157, -74, 16, 16, 128, "IZQUIERDA", -141, -74, 0 }
};

/* Origine : 0x00487E28 g_FtMenuTextElements_00487E28. */
FtMenuTextElement g_menu_es_player2_keys_turn_right_captions[2] = {
    { 0, -157, -55, 16, 16, 128, "DERECHA", -141, -55, 1 },
    { 0, -157, -55, 16, 16, 128, "DERECHA", -141, -55, 0 }
};

/* Origine : 0x00487E58 g_FtMenuTextElements_00487E58. */
FtMenuTextElement g_menu_es_player2_keys_accelerate_captions[2] = {
    { 0, -157, -36, 16, 16, 128, "ACELERAR", -141, -36, 1 },
    { 0, -157, -36, 16, 16, 128, "ACELERAR", -141, -36, 0 }
};

/* Origine : 0x00487E88 g_FtMenuTextElements_00487E88. */
FtMenuTextElement g_menu_es_player2_keys_brake_captions[2] = {
    { 0, -157, -17, 16, 16, 128, "FRENO", -141, -17, 1 },
    { 0, -157, -17, 16, 16, 128, "FRENO", -141, -17, 0 }
};

/* Origine : 0x00487EB8 g_FtMenuTextElements_00487EB8. */
FtMenuTextElement g_menu_es_player2_keys_gear_up_captions[2] = {
    { 0, -157, 2, 16, 16, 128, "SUBIR MARCHA", -141, 2, 1 },
    { 0, -157, 2, 16, 16, 128, "SUBIR MARCHA", -141, 2, 0 }
};

/* Origine : 0x00487EE8 g_FtMenuTextElements_00487EE8. */
FtMenuTextElement g_menu_es_player2_keys_gear_down_captions[2] = {
    { 0, -157, 21, 16, 16, 128, "BAJAR MAR.", -141, 21, 1 },
    { 0, -157, 21, 16, 16, 128, "BAJAR MAR.", -141, 21, 0 }
};

/* Origine : 0x00487F18 g_FtMenuTextElements_00487F18. */
FtMenuTextElement g_menu_es_player2_keys_boost_captions[2] = {
    { 0, -157, 40, 16, 16, 128, "TURBO", -141, 40, 1 },
    { 0, -157, 40, 16, 16, 128, "TURBO", -141, 40, 0 }
};

/* Origine : 0x00487F48 g_FtMenuTextElements_00487F48. */
FtMenuTextElement g_menu_es_player2_keys_rear_view_captions[2] = {
    { 0, -157, 59, 16, 16, 128, "VISTA TRAS.", -141, 59, 1 },
    { 0, -157, 59, 16, 16, 128, "VISTA TRAS.", -141, 59, 0 }
};

/* Origine : 0x00487F78 g_FtMenuValueField_00487F78. */
FtMenuValueField g_menu_es_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 32, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487F90 g_FtMenuValueField_00487F90. */
FtMenuValueField g_menu_es_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 32, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487FA8 g_FtMenuValueField_00487FA8. */
FtMenuValueField g_menu_es_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 32, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487FC0 g_FtMenuValueField_00487FC0. */
FtMenuValueField g_menu_es_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 32, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487FD8 g_FtMenuValueField_00487FD8. */
FtMenuValueField g_menu_es_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 32, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00487FF0 g_FtMenuValueField_00487FF0. */
FtMenuValueField g_menu_es_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 32, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00488008 g_FtMenuValueField_00488008. */
FtMenuValueField g_menu_es_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 32, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00488020 g_FtMenuValueField_00488020. */
FtMenuValueField g_menu_es_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 32, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x00488038 g_FtMenuObjectBank3Record8Items. */
FtMenuItem g_menu_es_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_es_player2_keys_turn_left_captions, 0, 0, &g_menu_es_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_turn_right_captions, 0, 0, &g_menu_es_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_accelerate_captions, 0, 0, &g_menu_es_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_brake_captions, 0, 0, &g_menu_es_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_gear_up_captions, 0, 0, &g_menu_es_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_gear_down_captions, 0, 0, &g_menu_es_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_boost_captions, 0, 0, &g_menu_es_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_es_player2_keys_rear_view_captions, 0, 0, &g_menu_es_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x00488118 g_FtMenuTextElements_00488118. */
FtMenuTextElement g_menu_es_race_options_difficulty_captions[10] = {
    { 0, -138, -28, 16, 16, 128, "DIFICULTAD", -122, -28, 1 },
    { 0, -138, -28, 16, 16, 128, "DIFICULTAD", -122, -28, 0 },
    { 0, 24, -28, 16, 16, 128, "NOVATO", 40, -28, 3 },
    { 0, 24, -28, 16, 16, 128, "NOVATO", 40, -28, 2 },
    { 0, 24, -28, 16, 16, 128, "AMATEUR", 40, -28, 3 },
    { 0, 24, -28, 16, 16, 128, "AMATEUR", 40, -28, 2 },
    { 0, 24, -28, 16, 16, 128, "PRO", 40, -28, 3 },
    { 0, 24, -28, 16, 16, 128, "PRO", 40, -28, 2 },
    { 0, 24, -28, 16, 16, 128, "ESPEJO", 40, -28, 3 },
    { 0, 24, -28, 16, 16, 128, "ESPEJO", 40, -28, 2 }
};

/* Origine : 0x00488208 g_FtMenuTextElements_00488208. */
FtMenuTextElement g_menu_es_race_options_ghost_car_captions[6] = {
    { 0, -138, -9, 16, 16, 128, "FANTASMA", -122, -9, 1 },
    { 0, -138, -9, 16, 16, 128, "FANTASMA", -122, -9, 0 },
    { 0, 40, -9, 16, 16, 128, "NO", 40, -9, 3 },
    { 0, 40, -9, 16, 16, 128, "NO", 40, -9, 2 },
    { 0, 40, -9, 16, 16, 128, "SI", 40, -9, 3 },
    { 0, 40, -9, 16, 16, 128, "SI", 40, -9, 2 }
};

/* Origine : 0x00488298 g_FtMenuTextElements_00488298. */
FtMenuTextElement g_menu_es_race_options_obstacles_captions[6] = {
    { 0, -138, 10, 16, 16, 128, "OBSTACULOS", -122, 10, 1 },
    { 0, -138, 10, 16, 16, 128, "OBSTACULOS", -122, 10, 0 },
    { 0, 40, 10, 16, 16, 128, "NO", 40, 10, 3 },
    { 0, 40, 10, 16, 16, 128, "NO", 40, 10, 2 },
    { 0, 40, 10, 16, 16, 128, "SI", 40, 10, 3 },
    { 0, 40, 10, 16, 16, 128, "SI", 40, 10, 2 }
};

/* Origine : 0x00488328 g_FtMenuObjectBank3Record9Items. */
FtMenuItem g_menu_es_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_es_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_es_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_es_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00488380 g_FtMenuTextElements_00488380. */
FtMenuTextElement g_menu_es_display_options_resolution_captions[8] = {
    { 0, -147, -28, 16, 16, 128, "RESOLUCION", -131, -28, 1 },
    { 0, -147, -28, 16, 16, 128, "RESOLUCION", -131, -28, 0 },
    { 0, 28, -28, 16, 16, 128, "320X200", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "320X200", 28, -28, 2 },
    { 0, 28, -28, 16, 16, 128, "640X480", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "640X480", 28, -28, 2 },
    { 0, 28, -28, 16, 16, 128, "800X600", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "800X600", 28, -28, 2 }
};

/* Origine : 0x00488440 g_FtMenuTextElements_00488440. */
FtMenuTextElement g_menu_es_display_options_screen_size_captions[10] = {
    { 0, -147, -9, 16, 16, 128, "PANTALLA", -131, -9, 1 },
    { 0, -147, -9, 16, 16, 128, "PANTALLA", -131, -9, 0 },
    { 0, 28, -9, 16, 16, 128, "DIMINUTA", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "DIMINUTA", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "PEQUEfA", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "PEQUEfA", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "MEDIO", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "MEDIO", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "ENTERA", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "ENTERA", 28, -9, 2 }
};

/* Origine : 0x00488530 g_FtMenuTextElements_00488530. */
FtMenuTextElement g_menu_es_display_options_mip_mapping_captions[6] = {
    { 0, -147, 10, 16, 16, 128, "MIP MAPPING", -131, 10, 1 },
    { 0, -147, 10, 16, 16, 128, "MIP MAPPING", -131, 10, 0 },
    { 0, 28, 10, 16, 16, 128, "OFF", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "OFF", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "ON", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "ON", 28, 10, 2 }
};

/* Origine : 0x004885C0 g_FtMenuTextElements_004885C0. */
FtMenuTextElement g_menu_es_display_options_perspective_polygons_captions[6] = {
    { 0, -147, 29, 16, 16, 128, "PERSP. POLY", -131, 29, 1 },
    { 0, -147, 29, 16, 16, 128, "PERSP. POLY", -131, 29, 0 },
    { 0, 28, 29, 16, 16, 128, "OFF", 28, 29, 3 },
    { 0, 28, 29, 16, 16, 128, "OFF", 28, 29, 2 },
    { 0, 28, 29, 16, 16, 128, "ON", 28, 29, 3 },
    { 0, 28, 29, 16, 16, 128, "ON", 28, 29, 2 }
};

/* Origine : 0x00488650 g_FtMenuTextElements_00488650. */
FtMenuTextElement g_menu_es_display_options_skid_marks_captions[6] = {
    { 0, -147, 48, 16, 16, 128, "MARCAS", -131, 48, 1 },
    { 0, -147, 48, 16, 16, 128, "MARCAS", -131, 48, 0 },
    { 0, 28, 48, 16, 16, 128, "OFF", 28, 48, 3 },
    { 0, 28, 48, 16, 16, 128, "OFF", 28, 48, 2 },
    { 0, 28, 48, 16, 16, 128, "ON", 28, 48, 3 },
    { 0, 28, 48, 16, 16, 128, "ON", 28, 48, 2 }
};

/* Origine : 0x004886E0 g_FtMenuTextElements_004886E0. */
FtMenuTextElement g_menu_es_display_options_smoke_captions[6] = {
    { 0, -147, 67, 16, 16, 128, "HUMO", -131, 67, 1 },
    { 0, -147, 67, 16, 16, 128, "HUMO", -131, 67, 0 },
    { 0, 28, 67, 16, 16, 128, "NO", 28, 67, 3 },
    { 0, 28, 67, 16, 16, 128, "NO", 28, 67, 2 },
    { 0, 28, 67, 16, 16, 128, "SI", 28, 67, 3 },
    { 0, 28, 67, 16, 16, 128, "SI", 28, 67, 2 }
};

/* Origine : 0x00488770 g_FtMenuObjectBank3Record10Items. */
FtMenuItem g_menu_es_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_es_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_es_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_es_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_es_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_es_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_es_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00488818 g_FtMenuTextElements_00488818. */
FtMenuTextElement g_menu_es_sound_options_cd_music_captions[6] = {
    { 0, -158, -28, 16, 16, 128, "MUSICA CD", -142, -28, 1 },
    { 0, -158, -28, 16, 16, 128, "MUSICA CD", -142, -28, 0 },
    { 0, 30, -28, 16, 16, 128, "NO", 30, -28, 3 },
    { 0, 30, -28, 16, 16, 128, "NO", 30, -28, 2 },
    { 0, 30, -28, 16, 16, 128, "SI", 30, -28, 3 },
    { 0, 30, -28, 16, 16, 128, "SI", 30, -28, 2 }
};

/* Origine : 0x004888A8 g_FtMenuTextElements_004888A8. */
FtMenuTextElement g_menu_es_sound_options_sfx_volume_captions[24] = {
    { 0, -158, -9, 16, 16, 128, "VOL. EFECTOS", -142, -9, 1 },
    { 0, -158, -9, 16, 16, 128, "VOL. EFECTOS", -142, -9, 0 },
    { 0, 30, -9, 16, 16, 128, "0", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "0", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "1", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "1", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "2", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "2", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "3", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "3", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "4", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "4", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "5", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "5", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "6", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "6", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "7", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "7", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "8", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "8", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "9", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "9", 30, -9, 2 },
    { 0, 30, -9, 16, 16, 128, "10", 30, -9, 3 },
    { 0, 30, -9, 16, 16, 128, "10", 30, -9, 2 }
};

/* Origine : 0x00488AE8 g_FtMenuTextElements_00488AE8. */
FtMenuTextElement g_menu_es_sound_options_cd_track_captions[56] = {
    { 0, -158, 10, 16, 16, 128, "PISTA CD", -142, 10, 1 },
    { 0, -158, 10, 16, 16, 128, "PISTA CD", -142, 10, 0 },
    { 0, 30, 10, 16, 16, 128, "ALEATORIA", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "ALEATORIA", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "POR DEF.", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "POR DEF.", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "1", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "1", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "2", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "2", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "3", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "3", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "4", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "4", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "5", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "5", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "6", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "6", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "7", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "7", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "8", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "8", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "9", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "9", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "10", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "10", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "11", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "11", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "12", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "12", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "13", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "13", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "14", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "14", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "15", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "15", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "16", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "16", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "17", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "17", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "18", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "18", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "19", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "19", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "20", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "20", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "21", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "21", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "22", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "22", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "23", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "23", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "24", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "24", 30, 10, 2 },
    { 0, 30, 10, 16, 16, 128, "25", 30, 10, 3 },
    { 0, 30, 10, 16, 16, 128, "25", 30, 10, 2 }
};

/* Origine : 0x00489028 g_FtMenuObjectBank3Record11Items. */
FtMenuItem g_menu_es_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_es_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_es_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_es_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00489080 g_FtMenuTextElements_00489080. */
FtMenuTextElement g_menu_es_player1_options_name_captions[2] = {
    { 0, -138, -36, 16, 16, 128, "NOMBRE", -122, -36, 1 },
    { 0, -138, -36, 16, 16, 128, "NOMBRE", -122, -36, 0 }
};

/* Origine : 0x004890B0 g_FtMenuTextElements_004890B0. */
FtMenuTextElement g_menu_es_player1_options_gearbox_captions[6] = {
    { 0, -138, -17, 16, 16, 128, "CAMBIO", -122, -17, 1 },
    { 0, -138, -17, 16, 16, 128, "CAMBIO", -122, -17, 0 },
    { 0, -138, -17, 16, 16, 128, "MANUAL", 25, -17, 3 },
    { 0, -138, -17, 16, 16, 128, "MANUAL", 25, -17, 2 },
    { 0, -138, -17, 16, 16, 128, "AUTO", 25, -17, 3 },
    { 0, -138, -17, 16, 16, 128, "AUTO", 25, -17, 2 }
};

/* Origine : 0x00489140 g_FtMenuTextElements_00489140. */
FtMenuTextElement g_menu_es_player1_options_controls_captions[10] = {
    { 0, -138, 2, 16, 16, 128, "CONTROLES", -122, 2, 1 },
    { 0, -138, 2, 16, 16, 128, "CONTROLES", -122, 2, 0 },
    { 0, -138, 2, 16, 16, 128, "TECLADO", 25, 2, 3 },
    { 0, -138, 2, 16, 16, 128, "TECLADO", 25, 2, 2 },
    { 0, -138, 2, 16, 16, 128, "JOYSTICK", 25, 2, 3 },
    { 0, -138, 2, 16, 16, 128, "JOYSTICK", 25, 2, 2 },
    { 0, -138, 2, 16, 16, 128, "PEDALES", 25, 2, 3 },
    { 0, -138, 2, 16, 16, 128, "PEDALES", 25, 2, 2 },
    { 0, -138, 2, 16, 16, 128, "JOYPAD", 25, 2, 3 },
    { 0, -138, 2, 16, 16, 128, "JOYPAD", 25, 2, 2 }
};

/* Origine : 0x00489230 g_FtMenuTextElements_00489230. */
FtMenuTextElement g_menu_es_player1_options_auto_accelerate_captions[6] = {
    { 0, -138, 21, 16, 16, 128, "AUTO ACC", -122, 21, 1 },
    { 0, -138, 21, 16, 16, 128, "AUTO ACC", -122, 21, 0 },
    { 0, -138, 21, 16, 16, 128, "NO", 25, 21, 3 },
    { 0, -138, 21, 16, 16, 128, "NO", 25, 21, 2 },
    { 0, -138, 21, 16, 16, 128, "SI", 25, 21, 3 },
    { 0, -138, 21, 16, 16, 128, "SI", 25, 21, 2 }
};

/* Origine : 0x004892C0 g_FtMenuTextElements_004892C0. */
FtMenuTextElement g_menu_es_player1_options_keyboard_configuration_captions[2] = {
    { 0, -138, 40, 16, 16, 128, "CONFIG TECLADO", -122, 40, 1 },
    { 0, -138, 40, 16, 16, 128, "CONFIG TECLADO", -122, 40, 0 }
};

/* Origine : 0x004892F0 g_FtMenuTextElements_004892F0. */
FtMenuTextElement g_menu_es_player1_options_joystick_calibration_captions[2] = {
    { 0, -138, 59, 16, 16, 128, "CALIB JOYSTICK", -122, 59, 1 },
    { 0, -138, 59, 16, 16, 128, "CALIB JOYSTICK", -122, 59, 0 }
};

/* Origine : 0x00489320 g_FtMenuTextElements_00489320. */
FtMenuTextElement g_menu_es_player1_options_pedals_calibration_captions[2] = {
    { 0, -138, 78, 16, 16, 128, "CALIB PEDALES", -122, 78, 1 },
    { 0, -138, 78, 16, 16, 128, "CALIB PEDALES", -122, 78, 0 }
};

/* Origine : 0x00489350 g_FtMenuValueField_00489350. */
FtMenuValueField g_menu_es_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 25, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x00489368 g_FtMenuObjectBank3Record12Items. */
FtMenuItem g_menu_es_player1_options_items[7] = {
    { 0, 0, 0, g_menu_es_player1_options_name_captions, 0, 0, &g_menu_es_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_es_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_es_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_es_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00489430 g_FtMenuTextElements_00489430. */
FtMenuTextElement g_menu_es_player2_options_name_captions[2] = {
    { 0, -138, -36, 16, 16, 128, "NOMBRE", -122, -36, 1 },
    { 0, -138, -36, 16, 16, 128, "NOMBRE", -122, -36, 0 }
};

/* Origine : 0x00489460 g_FtMenuTextElements_00489460. */
FtMenuTextElement g_menu_es_player2_options_gearbox_captions[6] = {
    { 0, -138, -17, 16, 16, 128, "CAMBIO", -122, -17, 1 },
    { 0, -138, -17, 16, 16, 128, "CAMBIO", -122, -17, 0 },
    { 0, 9, -17, 16, 16, 128, "MANUAL", 25, -17, 3 },
    { 0, 9, -17, 16, 16, 128, "MANUAL", 25, -17, 2 },
    { 0, 9, -17, 16, 16, 128, "AUTO", 25, -17, 3 },
    { 0, 9, -17, 16, 16, 128, "AUTO", 25, -17, 2 }
};

/* Origine : 0x004894F0 g_FtMenuTextElements_004894F0. */
FtMenuTextElement g_menu_es_player2_options_controls_captions[10] = {
    { 0, -138, 2, 16, 16, 128, "CONTROLES", -122, 2, 1 },
    { 0, -138, 2, 16, 16, 128, "CONTROLES", -122, 2, 0 },
    { 0, 9, 2, 16, 16, 128, "TECLADO", 25, 2, 3 },
    { 0, 9, 2, 16, 16, 128, "TECLADO", 25, 2, 2 },
    { 0, 9, 2, 16, 16, 128, "JOYSTICK", 25, 2, 3 },
    { 0, 9, 2, 16, 16, 128, "JOYSTICK", 25, 2, 2 },
    { 0, 9, 2, 16, 16, 128, "PEDALES", 25, 2, 3 },
    { 0, 9, 2, 16, 16, 128, "PEDALES", 25, 2, 2 },
    { 0, 9, 2, 16, 16, 128, "JOYPAD", 25, 2, 3 },
    { 0, 9, 2, 16, 16, 128, "JOYPAD", 25, 2, 2 }
};

/* Origine : 0x004895E0 g_FtMenuTextElements_004895E0. */
FtMenuTextElement g_menu_es_player2_options_auto_accelerate_captions[6] = {
    { 0, -138, 21, 16, 16, 128, "AUTO ACC", -122, 21, 1 },
    { 0, -138, 21, 16, 16, 128, "AUTO ACC", -122, 21, 0 },
    { 0, -138, 21, 16, 16, 128, "OFF", 25, 21, 3 },
    { 0, -138, 21, 16, 16, 128, "OFF", 25, 21, 2 },
    { 0, -138, 21, 16, 16, 128, "ON", 25, 21, 3 },
    { 0, -138, 21, 16, 16, 128, "ON", 25, 21, 2 }
};

/* Origine : 0x00489670 g_FtMenuTextElements_00489670. */
FtMenuTextElement g_menu_es_player2_options_keyboard_configuration_captions[2] = {
    { 0, -138, 40, 16, 16, 128, "CONFIG TECLADO", -122, 40, 1 },
    { 0, -138, 40, 16, 16, 128, "CONFIG TECLADO", -122, 40, 0 }
};

/* Origine : 0x004896A0 g_FtMenuTextElements_004896A0. */
FtMenuTextElement g_menu_es_player2_options_joystick_calibration_captions[2] = {
    { 0, -138, 59, 16, 16, 128, "CALIB JOYSTICK", -122, 59, 1 },
    { 0, -138, 59, 16, 16, 128, "CALIB JOYSTICK", -122, 59, 0 }
};

/* Origine : 0x004896D0 g_FtMenuTextElements_004896D0. */
FtMenuTextElement g_menu_es_player2_options_pedals_calibration_captions[2] = {
    { 0, -138, 78, 16, 16, 128, "CALIB PEDALES", -122, 78, 1 },
    { 0, -138, 78, 16, 16, 128, "CALIB PEDALES", -122, 78, 0 }
};

/* Origine : 0x00489700 g_FtMenuValueField_00489700. */
FtMenuValueField g_menu_es_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 25, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x00489718 g_FtMenuObjectBank3Record13Items. */
FtMenuItem g_menu_es_player2_options_items[7] = {
    { 0, 0, 0, g_menu_es_player2_options_name_captions, 0, 0, &g_menu_es_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_es_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_es_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_es_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x004897E0 g_FtMenuObjectBank3Record14Items. */
FtMenuItem g_menu_es_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00489800 g_FtMenuTextElements_00489800. */
FtMenuTextElement g_menu_es_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489860 g_FtMenuTextElements_00489860. */
FtMenuTextElement g_menu_es_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004898C0 g_FtMenuTextElements_004898C0. */
FtMenuTextElement g_menu_es_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489920 g_FtMenuTextElements_00489920. */
FtMenuTextElement g_menu_es_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489980 g_FtMenuTextElements_00489980. */
FtMenuTextElement g_menu_es_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x004899E0 g_FtMenuTextElements_004899E0. */
FtMenuTextElement g_menu_es_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489A40 g_FtMenuTextElements_00489A40. */
FtMenuTextElement g_menu_es_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489AA0 g_FtMenuObjectBank3Record15Items. */
FtMenuItem g_menu_es_track_items[7] = {
    { 0, 0, 0, g_menu_es_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00489B68 g_FtMenuObjectBank3Record17Items. */
FtMenuItem g_menu_es_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00489B88 g_FtMenuObjectBank3Record16Items. */
FtMenuItem g_menu_es_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00489BA8 g_FtMenuTextElements_00489BA8. */
FtMenuTextElement g_menu_es_game_mode_championship_captions[4] = {
    { 0, -90, -28, 16, 16, 128, "CAMPEONATO", -74, -28, 1 },
    { 0, -90, -28, 16, 16, 128, "CAMPEONATO", -74, -28, 0 },
    { 0, -90, -28, 16, 16, 128, "CAMPEONATO", -74, -28, 4 },
    { 0, -90, -28, 16, 16, 128, "CAMPEONATO", -74, -28, 4 }
};

/* Origine : 0x00489C08 g_FtMenuTextElements_00489C08. */
FtMenuTextElement g_menu_es_game_mode_single_race_captions[2] = {
    { 0, -90, -9, 16, 16, 128, "CARRERA UNICA", -74, -9, 1 },
    { 0, -90, -9, 16, 16, 128, "CARRERA UNICA", -74, -9, 0 }
};

/* Origine : 0x00489C38 g_FtMenuTextElements_00489C38. */
FtMenuTextElement g_menu_es_game_mode_time_trial_captions[4] = {
    { 0, -90, 10, 16, 16, 128, "TIEMPO", -74, 10, 1 },
    { 0, -90, 10, 16, 16, 128, "TIEMPO", -74, 10, 0 },
    { 0, -90, 10, 16, 16, 128, "TIEMPO", -74, 10, 4 },
    { 0, -90, 10, 16, 16, 128, "TIEMPO", -74, 10, 4 }
};

/* Origine : 0x00489C98 g_FtMenuTextElements_00489C98. */
FtMenuTextElement g_menu_es_game_mode_pursuit_mode_captions[4] = {
    { 0, -90, 29, 16, 16, 128, "PERSECUCION", -74, 29, 1 },
    { 0, -90, 29, 16, 16, 128, "PERSECUCION", -74, 29, 0 },
    { 0, -90, 29, 16, 16, 128, "PERSECUCION", -74, 29, 4 },
    { 0, -90, 29, 16, 16, 128, "PERSECUCION", -74, 29, 4 }
};

/* Origine : 0x00489CF8 g_FtMenuObjectBank3Record18Items. */
FtMenuItem g_menu_es_game_mode_items[4] = {
    { 0, 0, 0, g_menu_es_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00489D68 g_FtMenuObjectBank3Record19Items. */
FtMenuItem g_menu_es_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x00489DA0 g_FtMenuTextElements_00489DA0. */
FtMenuTextElement g_menu_es_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "PARTIR PANTALLA", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "PARTIR PANTALLA", -76, -28, 0 }
};

/* Origine : 0x00489DD0 g_FtMenuTextElements_00489DD0. */
FtMenuTextElement g_menu_es_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "JUEGO EN RED", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "JUEGO EN RED", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "JUEGO EN RED", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "JUEGO EN RED", -76, -9, 4 }
};

/* Origine : 0x00489E30 g_FtMenuObjectBank3Record20Items. */
FtMenuItem g_menu_es_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_es_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x00489E68 g_FtMenuTextElements_00489E68. */
FtMenuTextElement g_menu_es_best_times_track_captions[16] = {
    { 0, -141, -67, 16, 16, 128, "PISTA", -125, -67, 1 },
    { 0, -141, -67, 16, 16, 128, "PISTA", -125, -67, 0 },
    { 0, -42, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x00489FE8 g_FtMenuTextElements_00489FE8. */
FtMenuTextElement g_menu_es_best_times_time_captions[6] = {
    { 0, -141, -48, 16, 16, 128, "TIEMPO", -125, -48, 1 },
    { 0, -141, -48, 16, 16, 128, "TIEMPO", -125, -48, 0 },
    { 0, -42, -48, 16, 16, 128, "TOTAL", -26, -48, 3 },
    { 0, -42, -48, 16, 16, 128, "TOTAL", -26, -48, 2 },
    { 0, -42, -48, 16, 16, 128, "VUELTA", -26, -48, 3 },
    { 0, -42, -48, 16, 16, 128, "VUELTA", -26, -48, 2 }
};

/* Origine : 0x0048A078 g_FtMenuObjectBank3Record21Items. */
FtMenuItem g_menu_es_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_es_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_es_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048A0B0 g_FtMenuTextElements_0048A0B0. */
FtMenuTextElement g_menu_es_options_race_options_captions[2] = {
    { 0, -136, -36, 16, 16, 128, "OPCIONES DE JUEGO", -120, -36, 1 },
    { 0, -136, -36, 16, 16, 128, "OPCIONES DE JUEGO", -120, -36, 0 }
};

/* Origine : 0x0048A0E0 g_FtMenuTextElements_0048A0E0. */
FtMenuTextElement g_menu_es_options_display_options_captions[2] = {
    { 0, -136, -17, 16, 16, 128, "OPCIONES GFX", -120, -17, 1 },
    { 0, -136, -17, 16, 16, 128, "OPCIONES GFX", -120, -17, 0 }
};

/* Origine : 0x0048A110 g_FtMenuTextElements_0048A110. */
FtMenuTextElement g_menu_es_options_sound_options_captions[2] = {
    { 0, -136, 2, 16, 16, 128, "OPCIONES DE SONIDO", -120, 2, 1 },
    { 0, -136, 2, 16, 16, 128, "OPCIONES DE SONIDO", -120, 2, 0 }
};

/* Origine : 0x0048A140 g_FtMenuTextElements_0048A140. */
FtMenuTextElement g_menu_es_options_player1_options_captions[2] = {
    { 0, -136, 21, 16, 16, 128, "OPCIONES JUGADOR 1", -120, 21, 1 },
    { 0, -136, 21, 16, 16, 128, "OPCIONES JUGADOR 1", -120, 21, 0 }
};

/* Origine : 0x0048A170 g_FtMenuTextElements_0048A170. */
FtMenuTextElement g_menu_es_options_player2_options_captions[2] = {
    { 0, -136, 40, 16, 16, 128, "OPCIONES JUGADOR 2", -120, 40, 1 },
    { 0, -136, 40, 16, 16, 128, "OPCIONES JUGADOR 2", -120, 40, 0 }
};

/* Origine : 0x0048A1A0 g_FtMenuTextElements_0048A1A0. */
FtMenuTextElement g_menu_es_options_restore_settings_captions[2] = {
    { 0, -136, 59, 16, 16, 128, "RECUPERAR VALORES", -120, 59, 1 },
    { 0, -136, 59, 16, 16, 128, "RECUPERAR VALORES", -120, 59, 0 }
};

/* Origine : 0x0048A1D0 g_FtMenuTextElements_0048A1D0. */
FtMenuTextElement g_menu_es_options_reset_ghost_car_captions[2] = {
    { 0, -136, 78, 16, 16, 128, "RESET COCHE FANTASMA", -120, 78, 1 },
    { 0, -136, 78, 16, 16, 128, "RESET COCHE FANTASMA", -120, 78, 0 }
};

/* Origine : 0x0048A200 g_FtMenuObjectBank3Record22Items. */
FtMenuItem g_menu_es_options_items[7] = {
    { 0, 0, 0, g_menu_es_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048A2C8 g_FtMenuTextElements_0048A2C8. */
FtMenuTextElement g_menu_es_main_single_player_captions[2] = {
    { 0, -93, -28, 16, 16, 128, "UN JUGADOR", -77, -28, 1 },
    { 0, -93, -28, 16, 16, 128, "UN JUGADOR", -77, -28, 0 }
};

/* Origine : 0x0048A2F8 g_FtMenuTextElements_0048A2F8. */
FtMenuTextElement g_menu_es_main_multi_player_captions[4] = {
    { 0, -93, -9, 16, 16, 128, "MULTIJUGADOR", -77, -9, 1 },
    { 0, -93, -9, 16, 16, 128, "MULTIJUGADOR", -77, -9, 0 },
    { 0, -93, -9, 16, 16, 128, "MULTIJUGADOR", -77, -9, 4 },
    { 0, -93, -9, 16, 16, 128, "MULTIJUGADOR", -77, -9, 4 }
};

/* Origine : 0x0048A358 g_FtMenuTextElements_0048A358. */
FtMenuTextElement g_menu_es_main_options_captions[2] = {
    { 0, -93, 10, 16, 16, 128, "OPCIONES", -77, 10, 1 },
    { 0, -93, 10, 16, 16, 128, "OPCIONES", -77, 10, 0 }
};

/* Origine : 0x0048A388 g_FtMenuTextElements_0048A388. */
FtMenuTextElement g_menu_es_main_best_times_captions[2] = {
    { 0, -93, 29, 16, 16, 128, "MEJORES TIEMPOS", -77, 29, 1 },
    { 0, -93, 29, 16, 16, 128, "MEJORES TIEMPOS", -77, 29, 0 }
};

/* Origine : 0x0048A3B8 g_FtMenuTextElements_0048A3B8. */
FtMenuTextElement g_menu_es_main_quit_captions[2] = {
    { 0, -93, 48, 16, 16, 128, "SALIR", -77, 48, 1 },
    { 0, -93, 48, 16, 16, 128, "SALIR", -77, 48, 0 }
};

/* Origine : 0x0048A3E8 g_FtMenuObjectBank3Record23Items. */
FtMenuItem g_menu_es_main_items[5] = {
    { 0, 0, 0, g_menu_es_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_es_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048A478 g_FtMenuObjectBank3Records. */
FtMenuObjectRecord g_menu_es_pages[24] = {
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_quit_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_restore_settings_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_reset_ghost_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player1_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player2_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player1_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player2_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_es_player1_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_es_player2_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_es_race_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_es_display_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_es_sound_options_items, 1 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_es_player1_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_es_player2_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_network_session_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_es_track_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player2_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_es_player1_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_es_game_mode_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_network_role_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_multiplayer_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_es_best_times_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_es_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_es_main_items, 0 }
};

/* Bank 3 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */
/* Origine : 0x0048A6B8 g_FtMenuObjectBankStorage3. */
FtMenuObjectRecord *g_menu_es_screens[128] = {
    &g_menu_es_pages[20],
    &g_menu_es_pages[23],
    &g_menu_es_pages[21],
    0,
    &g_menu_es_pages[22],
    &g_menu_es_pages[19],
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
    &g_menu_es_pages[18],
    0,
    0,
    0,
    &g_menu_es_pages[10],
    &g_menu_es_pages[11],
    &g_menu_es_pages[12],
    &g_menu_es_pages[13],
    &g_menu_es_pages[9],
    /* entries 25..127 (0x0048A71C) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_es_pages[7], &g_menu_es_pages[8], 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_es_pages[17],
    &g_menu_es_pages[16], 0, 0, 0, 0, &g_menu_es_pages[3], &g_menu_es_pages[4], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_es_pages[5], &g_menu_es_pages[6], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_es_pages[15],
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_es_pages[14],
    0, 0, 0, &g_menu_es_pages[0], &g_menu_es_pages[1], &g_menu_es_pages[2], 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/* Bank 4: 0x0048A8B8-0x0048D820. */
/* Origine : 0x0048A8B8 g_FtMenuTextElements_0048A8B8. */
FtMenuTextElement g_menu_sv_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "JA", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "JA", -20, 15, 0 }
};

/* Origine : 0x0048A8E8 g_FtMenuTextElements_0048A8E8. */
FtMenuTextElement g_menu_sv_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NEJ", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NEJ", -20, 34, 0 }
};

/* Origine : 0x0048A918 g_FtMenuObjectBank4Record0Items. */
FtMenuItem g_menu_sv_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_sv_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048A950 g_FtMenuObjectBank4Record1Items. */
FtMenuItem g_menu_sv_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_sv_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048A988 g_FtMenuObjectBank4Record2Items. */
FtMenuItem g_menu_sv_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_sv_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048A9C0 g_FtMenuObjectBank4Record3Items. */
FtMenuItem g_menu_sv_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048A9E0 g_FtMenuObjectBank4Record4Items. */
FtMenuItem g_menu_sv_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048AA00 g_FtMenuObjectBank4Record5Items. */
FtMenuItem g_menu_sv_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048AA20 g_FtMenuObjectBank4Record6Items. */
FtMenuItem g_menu_sv_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048AA40 g_FtMenuTextElements_0048AA40. */
FtMenuTextElement g_menu_sv_player1_keys_turn_left_captions[2] = {
    { 0, -149, -74, 16, 16, 128, "VbNSTER", -133, -74, 1 },
    { 0, -149, -74, 16, 16, 128, "VbNSTER", -133, -74, 0 }
};

/* Origine : 0x0048AA70 g_FtMenuTextElements_0048AA70. */
FtMenuTextElement g_menu_sv_player1_keys_turn_right_captions[2] = {
    { 0, -149, -55, 16, 16, 128, "HcGER", -133, -55, 1 },
    { 0, -149, -55, 16, 16, 128, "HcGER", -133, -55, 0 }
};

/* Origine : 0x0048AAA0 g_FtMenuTextElements_0048AAA0. */
FtMenuTextElement g_menu_sv_player1_keys_accelerate_captions[2] = {
    { 0, -149, -36, 16, 16, 128, "ACCELERERA", -133, -36, 1 },
    { 0, -149, -36, 16, 16, 128, "ACCELERERA", -133, -36, 0 }
};

/* Origine : 0x0048AAD0 g_FtMenuTextElements_0048AAD0. */
FtMenuTextElement g_menu_sv_player1_keys_brake_captions[2] = {
    { 0, -149, -17, 16, 16, 128, "BROMSA", -133, -17, 1 },
    { 0, -149, -17, 16, 16, 128, "BROMSA", -133, -17, 0 }
};

/* Origine : 0x0048AB00 g_FtMenuTextElements_0048AB00. */
FtMenuTextElement g_menu_sv_player1_keys_gear_up_captions[2] = {
    { 0, -149, 2, 16, 16, 128, "VbXLA UPP", -133, 2, 1 },
    { 0, -149, 2, 16, 16, 128, "VbXLA UPP", -133, 2, 0 }
};

/* Origine : 0x0048AB30 g_FtMenuTextElements_0048AB30. */
FtMenuTextElement g_menu_sv_player1_keys_gear_down_captions[2] = {
    { 0, -149, 21, 16, 16, 128, "VbXLA NER", -133, 21, 1 },
    { 0, -149, 21, 16, 16, 128, "VbXLA NER", -133, 21, 0 }
};

/* Origine : 0x0048AB60 g_FtMenuTextElements_0048AB60. */
FtMenuTextElement g_menu_sv_player1_keys_boost_captions[2] = {
    { 0, -149, 40, 16, 16, 128, "TURBO", -133, 40, 1 },
    { 0, -149, 40, 16, 16, 128, "TURBO", -133, 40, 0 }
};

/* Origine : 0x0048AB90 g_FtMenuTextElements_0048AB90. */
FtMenuTextElement g_menu_sv_player1_keys_rear_view_captions[2] = {
    { 0, -149, 59, 16, 16, 128, "BACKSPEGEL", -133, 59, 1 },
    { 0, -149, 59, 16, 16, 128, "BACKSPEGEL", -133, 59, 0 }
};

/* Origine : 0x0048ABC0 g_FtMenuValueField_0048ABC0. */
FtMenuValueField g_menu_sv_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 24, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048ABD8 g_FtMenuValueField_0048ABD8. */
FtMenuValueField g_menu_sv_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 24, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048ABF0 g_FtMenuValueField_0048ABF0. */
FtMenuValueField g_menu_sv_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 24, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC08 g_FtMenuValueField_0048AC08. */
FtMenuValueField g_menu_sv_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 24, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC20 g_FtMenuValueField_0048AC20. */
FtMenuValueField g_menu_sv_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 24, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC38 g_FtMenuValueField_0048AC38. */
FtMenuValueField g_menu_sv_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 24, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC50 g_FtMenuValueField_0048AC50. */
FtMenuValueField g_menu_sv_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 24, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC68 g_FtMenuValueField_0048AC68. */
FtMenuValueField g_menu_sv_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 24, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AC80 g_FtMenuObjectBank4Record7Items. */
FtMenuItem g_menu_sv_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_sv_player1_keys_turn_left_captions, 0, 0, &g_menu_sv_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_turn_right_captions, 0, 0, &g_menu_sv_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_accelerate_captions, 0, 0, &g_menu_sv_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_brake_captions, 0, 0, &g_menu_sv_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_gear_up_captions, 0, 0, &g_menu_sv_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_gear_down_captions, 0, 0, &g_menu_sv_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_boost_captions, 0, 0, &g_menu_sv_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player1_keys_rear_view_captions, 0, 0, &g_menu_sv_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0048AD60 g_FtMenuTextElements_0048AD60. */
FtMenuTextElement g_menu_sv_player2_keys_turn_left_captions[2] = {
    { 0, -149, -74, 16, 16, 128, "VbNSTER", -133, -74, 1 },
    { 0, -149, -74, 16, 16, 128, "VbNSTER", -133, -74, 0 }
};

/* Origine : 0x0048AD90 g_FtMenuTextElements_0048AD90. */
FtMenuTextElement g_menu_sv_player2_keys_turn_right_captions[2] = {
    { 0, -149, -55, 16, 16, 128, "HcGER", -133, -55, 1 },
    { 0, -149, -55, 16, 16, 128, "HcGER", -133, -55, 0 }
};

/* Origine : 0x0048ADC0 g_FtMenuTextElements_0048ADC0. */
FtMenuTextElement g_menu_sv_player2_keys_accelerate_captions[2] = {
    { 0, -149, -36, 16, 16, 128, "ACCELERERA", -133, -36, 1 },
    { 0, -149, -36, 16, 16, 128, "ACCELERERA", -133, -36, 0 }
};

/* Origine : 0x0048ADF0 g_FtMenuTextElements_0048ADF0. */
FtMenuTextElement g_menu_sv_player2_keys_brake_captions[2] = {
    { 0, -149, -17, 16, 16, 128, "BROMSA", -133, -17, 1 },
    { 0, -149, -17, 16, 16, 128, "BROMSA", -133, -17, 0 }
};

/* Origine : 0x0048AE20 g_FtMenuTextElements_0048AE20. */
FtMenuTextElement g_menu_sv_player2_keys_gear_up_captions[2] = {
    { 0, -149, 2, 16, 16, 128, "VbXLA UPP", -133, 2, 1 },
    { 0, -149, 2, 16, 16, 128, "VbXLA UPP", -133, 2, 0 }
};

/* Origine : 0x0048AE50 g_FtMenuTextElements_0048AE50. */
FtMenuTextElement g_menu_sv_player2_keys_gear_down_captions[2] = {
    { 0, -149, 21, 16, 16, 128, "VbXLA NER", -133, 21, 1 },
    { 0, -149, 21, 16, 16, 128, "VbXLA NER", -133, 21, 0 }
};

/* Origine : 0x0048AE80 g_FtMenuTextElements_0048AE80. */
FtMenuTextElement g_menu_sv_player2_keys_boost_captions[2] = {
    { 0, -149, 40, 16, 16, 128, "TURBO", -133, 40, 1 },
    { 0, -149, 40, 16, 16, 128, "TURBO", -133, 40, 0 }
};

/* Origine : 0x0048AEB0 g_FtMenuTextElements_0048AEB0. */
FtMenuTextElement g_menu_sv_player2_keys_rear_view_captions[2] = {
    { 0, -149, 59, 16, 16, 128, "BACKSPEGEL", -133, 59, 1 },
    { 0, -149, 59, 16, 16, 128, "BACKSPEGEL", -133, 59, 0 }
};

/* Origine : 0x0048AEE0 g_FtMenuValueField_0048AEE0. */
FtMenuValueField g_menu_sv_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 24, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AEF8 g_FtMenuValueField_0048AEF8. */
FtMenuValueField g_menu_sv_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 24, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF10 g_FtMenuValueField_0048AF10. */
FtMenuValueField g_menu_sv_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 24, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF28 g_FtMenuValueField_0048AF28. */
FtMenuValueField g_menu_sv_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 24, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF40 g_FtMenuValueField_0048AF40. */
FtMenuValueField g_menu_sv_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 24, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF58 g_FtMenuValueField_0048AF58. */
FtMenuValueField g_menu_sv_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 24, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF70 g_FtMenuValueField_0048AF70. */
FtMenuValueField g_menu_sv_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 24, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AF88 g_FtMenuValueField_0048AF88. */
FtMenuValueField g_menu_sv_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 24, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048AFA0 g_FtMenuObjectBank4Record8Items. */
FtMenuItem g_menu_sv_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_sv_player2_keys_turn_left_captions, 0, 0, &g_menu_sv_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_turn_right_captions, 0, 0, &g_menu_sv_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_accelerate_captions, 0, 0, &g_menu_sv_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_brake_captions, 0, 0, &g_menu_sv_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_gear_up_captions, 0, 0, &g_menu_sv_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_gear_down_captions, 0, 0, &g_menu_sv_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_boost_captions, 0, 0, &g_menu_sv_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_sv_player2_keys_rear_view_captions, 0, 0, &g_menu_sv_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0048B080 g_FtMenuTextElements_0048B080. */
FtMenuTextElement g_menu_sv_race_options_difficulty_captions[10] = {
    { 0, -120, -28, 16, 16, 128, "NIVa", -104, -28, 1 },
    { 0, -120, -28, 16, 16, 128, "NIVa", -104, -28, 0 },
    { 0, -8, -28, 16, 16, 128, "NYBcRJARE", 8, -28, 3 },
    { 0, -8, -28, 16, 16, 128, "NYBcRJARE", 8, -28, 2 },
    { 0, -8, -28, 16, 16, 128, "AMATcR", 8, -28, 3 },
    { 0, -8, -28, 16, 16, 128, "AMATcR", 8, -28, 2 },
    { 0, -8, -28, 16, 16, 128, "PROFF.", 8, -28, 3 },
    { 0, -8, -28, 16, 16, 128, "PROFF.", 8, -28, 2 },
    { 0, -8, -28, 16, 16, 128, "SPEGLAT", 8, -28, 3 },
    { 0, -8, -28, 16, 16, 128, "SPEGLAT", 8, -28, 2 }
};

/* Origine : 0x0048B170 g_FtMenuTextElements_0048B170. */
FtMenuTextElement g_menu_sv_race_options_ghost_car_captions[6] = {
    { 0, -120, -9, 16, 16, 128, "SPcKBIL", -104, -9, 1 },
    { 0, -120, -9, 16, 16, 128, "SPcKBIL", -104, -9, 0 },
    { 0, 8, -9, 16, 16, 128, "AV", 8, -9, 3 },
    { 0, 8, -9, 16, 16, 128, "AV", 8, -9, 2 },
    { 0, 8, -9, 16, 16, 128, "Pa", 8, -9, 3 },
    { 0, 8, -9, 16, 16, 128, "Pa", 8, -9, 2 }
};

/* Origine : 0x0048B200 g_FtMenuTextElements_0048B200. */
FtMenuTextElement g_menu_sv_race_options_obstacles_captions[6] = {
    { 0, -120, 10, 16, 16, 128, "HINDER", -104, 10, 1 },
    { 0, -120, 10, 16, 16, 128, "HINDER", -104, 10, 0 },
    { 0, 8, 10, 16, 16, 128, "AV", 8, 10, 3 },
    { 0, 8, 10, 16, 16, 128, "AV", 8, 10, 2 },
    { 0, 8, 10, 16, 16, 128, "Pa", 8, 10, 3 },
    { 0, 8, 10, 16, 16, 128, "Pa", 8, 10, 2 }
};

/* Origine : 0x0048B290 g_FtMenuObjectBank4Record9Items. */
FtMenuItem g_menu_sv_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_sv_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_sv_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_sv_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048B2E8 g_FtMenuTextElements_0048B2E8. */
FtMenuTextElement g_menu_sv_display_options_resolution_captions[8] = {
    { 0, -154, -28, 16, 16, 128, "UPPLcSNING", -138, -28, 1 },
    { 0, -154, -28, 16, 16, 128, "UPPLcSNING", -138, -28, 0 },
    { 0, 36, -28, 16, 16, 128, "320X200", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "320X200", 36, -28, 2 },
    { 0, 36, -28, 16, 16, 128, "640X480", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "640X480", 36, -28, 2 },
    { 0, 36, -28, 16, 16, 128, "800X600", 36, -28, 3 },
    { 0, 36, -28, 16, 16, 128, "800X600", 36, -28, 2 }
};

/* Origine : 0x0048B3A8 g_FtMenuTextElements_0048B3A8. */
FtMenuTextElement g_menu_sv_display_options_screen_size_captions[10] = {
    { 0, -154, -9, 16, 16, 128, "SKbRMSTORL.", -138, -9, 1 },
    { 0, -154, -9, 16, 16, 128, "SKbRMSTORL.", -138, -9, 0 },
    { 0, 36, -9, 16, 16, 128, "PYTTE", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "PYTTE", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "LITEN", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "LITEN", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "MEDIUM", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "MEDIUM", 36, -9, 2 },
    { 0, 36, -9, 16, 16, 128, "HELSKbRM", 36, -9, 3 },
    { 0, 36, -9, 16, 16, 128, "HELSKbRM", 36, -9, 2 }
};

/* Origine : 0x0048B498 g_FtMenuTextElements_0048B498. */
FtMenuTextElement g_menu_sv_display_options_mip_mapping_captions[6] = {
    { 0, -154, 10, 16, 16, 128, "MIP-MAPPNING", -138, 10, 1 },
    { 0, -154, 10, 16, 16, 128, "MIP-MAPPNING", -138, 10, 0 },
    { 0, 36, 10, 16, 16, 128, "AV", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "AV", 36, 10, 2 },
    { 0, 36, 10, 16, 16, 128, "Pa", 36, 10, 3 },
    { 0, 36, 10, 16, 16, 128, "Pa", 36, 10, 2 }
};

/* Origine : 0x0048B528 g_FtMenuTextElements_0048B528. */
FtMenuTextElement g_menu_sv_display_options_perspective_polygons_captions[6] = {
    { 0, -154, 29, 16, 16, 128, "PERSP. POLY", -138, 29, 1 },
    { 0, -154, 29, 16, 16, 128, "PERSP. POLY", -138, 29, 0 },
    { 0, 36, 29, 16, 16, 128, "AV", 36, 29, 3 },
    { 0, 36, 29, 16, 16, 128, "AV", 36, 29, 2 },
    { 0, 36, 29, 16, 16, 128, "Pa", 36, 29, 3 },
    { 0, 36, 29, 16, 16, 128, "Pa", 36, 29, 2 }
};

/* Origine : 0x0048B5B8 g_FtMenuTextElements_0048B5B8. */
FtMenuTextElement g_menu_sv_display_options_skid_marks_captions[6] = {
    { 0, -154, 48, 16, 16, 128, "SLADDSPaR", -138, 48, 1 },
    { 0, -154, 48, 16, 16, 128, "SLADDSPaR", -138, 48, 0 },
    { 0, 36, 48, 16, 16, 128, "AV", 36, 48, 3 },
    { 0, 36, 48, 16, 16, 128, "AV", 36, 48, 2 },
    { 0, 36, 48, 16, 16, 128, "Pa", 36, 48, 3 },
    { 0, 36, 48, 16, 16, 128, "Pa", 36, 48, 2 }
};

/* Origine : 0x0048B648 g_FtMenuTextElements_0048B648. */
FtMenuTextElement g_menu_sv_display_options_smoke_captions[6] = {
    { 0, -154, 67, 16, 16, 128, "RcK", -138, 67, 1 },
    { 0, -154, 67, 16, 16, 128, "RcK", -138, 67, 0 },
    { 0, 36, 67, 16, 16, 128, "AV", 36, 67, 3 },
    { 0, 36, 67, 16, 16, 128, "AV", 36, 67, 2 },
    { 0, 36, 67, 16, 16, 128, "Pa", 36, 67, 3 },
    { 0, 36, 67, 16, 16, 128, "Pa", 36, 67, 2 }
};

/* Origine : 0x0048B6D8 g_FtMenuObjectBank4Record10Items. */
FtMenuItem g_menu_sv_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_sv_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_sv_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_sv_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_sv_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_sv_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_sv_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048B780 g_FtMenuTextElements_0048B780. */
FtMenuTextElement g_menu_sv_sound_options_cd_music_captions[6] = {
    { 0, -147, -28, 16, 16, 128, "CD-MUSIK", -131, -28, 1 },
    { 0, -147, -28, 16, 16, 128, "CD-MUSIK", -131, -28, 0 },
    { 0, 42, -28, 16, 16, 128, "AV", 42, -28, 3 },
    { 0, 42, -28, 16, 16, 128, "AV", 42, -28, 2 },
    { 0, 42, -28, 16, 16, 128, "Pa", 42, -28, 3 },
    { 0, 42, -28, 16, 16, 128, "Pa", 42, -28, 2 }
};

/* Origine : 0x0048B810 g_FtMenuTextElements_0048B810. */
FtMenuTextElement g_menu_sv_sound_options_sfx_volume_captions[24] = {
    { 0, -147, -9, 16, 16, 128, "LJUDEFF.VOL.", -131, -9, 1 },
    { 0, -147, -9, 16, 16, 128, "LJUDEFF.VOL.", -131, -9, 0 },
    { 0, 42, -9, 16, 16, 128, "0", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "0", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "1", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "1", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "2", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "2", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "3", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "3", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "4", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "4", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "5", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "5", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "6", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "6", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "7", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "7", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "8", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "8", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "9", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "9", 42, -9, 2 },
    { 0, 42, -9, 16, 16, 128, "10", 42, -9, 3 },
    { 0, 42, -9, 16, 16, 128, "10", 42, -9, 2 }
};

/* Origine : 0x0048BA50 g_FtMenuTextElements_0048BA50. */
FtMenuTextElement g_menu_sv_sound_options_cd_track_captions[56] = {
    { 0, -147, 10, 16, 16, 128, "CD-SPaR", -131, 10, 1 },
    { 0, -147, 10, 16, 16, 128, "CD-SPaR", -131, 10, 0 },
    { 0, 42, 10, 16, 16, 128, "SLUMP", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "SLUMP", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "FcRVALT", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "FcRVALT", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "1", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "1", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "2", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "2", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "3", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "3", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "4", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "4", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "5", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "5", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "6", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "6", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "7", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "7", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "8", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "8", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "9", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "9", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "10", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "10", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "11", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "11", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "12", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "12", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "13", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "13", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "14", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "14", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "15", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "15", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "16", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "16", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "17", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "17", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "18", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "18", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "19", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "19", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "20", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "20", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "21", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "21", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "22", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "22", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "23", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "23", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "24", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "24", 42, 10, 2 },
    { 0, 42, 10, 16, 16, 128, "25", 42, 10, 3 },
    { 0, 42, 10, 16, 16, 128, "25", 42, 10, 2 }
};

/* Origine : 0x0048BF90 g_FtMenuObjectBank4Record11Items. */
FtMenuItem g_menu_sv_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_sv_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_sv_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_sv_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048BFE8 g_FtMenuTextElements_0048BFE8. */
FtMenuTextElement g_menu_sv_player1_options_name_captions[2] = {
    { 0, -144, -36, 16, 16, 128, "NAMN", -128, -36, 1 },
    { 0, -144, -36, 16, 16, 128, "NAMN", -128, -36, 0 }
};

/* Origine : 0x0048C018 g_FtMenuTextElements_0048C018. */
FtMenuTextElement g_menu_sv_player1_options_gearbox_captions[6] = {
    { 0, -144, -17, 16, 16, 128, "VbXELLaDA", -128, -17, 1 },
    { 0, -144, -17, 16, 16, 128, "VbXELLaDA", -128, -17, 0 },
    { 0, -144, -17, 16, 16, 128, "MANUELL", 18, -17, 3 },
    { 0, -144, -17, 16, 16, 128, "MANUELL", 18, -17, 2 },
    { 0, -144, -17, 16, 16, 128, "AUTOMAT", 18, -17, 3 },
    { 0, -144, -17, 16, 16, 128, "AUTOMAT", 18, -17, 2 }
};

/* Origine : 0x0048C0A8 g_FtMenuTextElements_0048C0A8. */
FtMenuTextElement g_menu_sv_player1_options_controls_captions[10] = {
    { 0, -144, 2, 16, 16, 128, "STYRDON", -128, 2, 1 },
    { 0, -144, 2, 16, 16, 128, "STYRDON", -128, 2, 0 },
    { 0, -144, 2, 16, 16, 128, "TANGENTER", 18, 2, 3 },
    { 0, -144, 2, 16, 16, 128, "TANGENTER", 18, 2, 2 },
    { 0, -144, 2, 16, 16, 128, "JOYSTICK", 18, 2, 3 },
    { 0, -144, 2, 16, 16, 128, "JOYSTICK", 18, 2, 2 },
    { 0, -144, 2, 16, 16, 128, "PEDALER", 18, 2, 3 },
    { 0, -144, 2, 16, 16, 128, "PEDALER", 18, 2, 2 },
    { 0, -144, 2, 16, 16, 128, "JOYPAD", 18, 2, 3 },
    { 0, -144, 2, 16, 16, 128, "JOYPAD", 18, 2, 2 }
};

/* Origine : 0x0048C198 g_FtMenuTextElements_0048C198. */
FtMenuTextElement g_menu_sv_player1_options_auto_accelerate_captions[6] = {
    { 0, -144, 21, 16, 16, 128, "AUTO-ACC.", -128, 21, 1 },
    { 0, -144, 21, 16, 16, 128, "AUTO-ACC.", -128, 21, 0 },
    { 0, -144, 21, 16, 16, 128, "AV", 18, 21, 3 },
    { 0, -144, 21, 16, 16, 128, "AV", 18, 21, 2 },
    { 0, -144, 21, 16, 16, 128, "Pa", 18, 21, 3 },
    { 0, -144, 21, 16, 16, 128, "Pa", 18, 21, 2 }
};

/* Origine : 0x0048C228 g_FtMenuTextElements_0048C228. */
FtMenuTextElement g_menu_sv_player1_options_keyboard_configuration_captions[2] = {
    { 0, -144, 40, 16, 16, 128, "TANGENTBORDSINST.", -128, 40, 1 },
    { 0, -144, 40, 16, 16, 128, "TANGENTBORDSINST.", -128, 40, 0 }
};

/* Origine : 0x0048C258 g_FtMenuTextElements_0048C258. */
FtMenuTextElement g_menu_sv_player1_options_joystick_calibration_captions[2] = {
    { 0, -144, 59, 16, 16, 128, "KALIBRERA JOYSTICK", -128, 59, 1 },
    { 0, -144, 59, 16, 16, 128, "KALIBRERA JOYSTICK", -128, 59, 0 }
};

/* Origine : 0x0048C288 g_FtMenuTextElements_0048C288. */
FtMenuTextElement g_menu_sv_player1_options_pedals_calibration_captions[2] = {
    { 0, -144, 78, 16, 16, 128, "KALIBRERA PEDALER", -128, 78, 1 },
    { 0, -144, 78, 16, 16, 128, "KALIBRERA PEDALER", -128, 78, 0 }
};

/* Origine : 0x0048C2B8 g_FtMenuValueField_0048C2B8. */
FtMenuValueField g_menu_sv_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 18, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x0048C2D0 g_FtMenuObjectBank4Record12Items. */
FtMenuItem g_menu_sv_player1_options_items[7] = {
    { 0, 0, 0, g_menu_sv_player1_options_name_captions, 0, 0, &g_menu_sv_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_sv_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_sv_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_sv_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048C398 g_FtMenuTextElements_0048C398. */
FtMenuTextElement g_menu_sv_player2_options_name_captions[2] = {
    { 0, -144, -36, 16, 16, 128, "NAMN", -128, -36, 1 },
    { 0, -144, -36, 16, 16, 128, "NAMN", -128, -36, 0 }
};

/* Origine : 0x0048C3C8 g_FtMenuTextElements_0048C3C8. */
FtMenuTextElement g_menu_sv_player2_options_gearbox_captions[6] = {
    { 0, -144, -17, 16, 16, 128, "VbXELLaDA", -128, -17, 1 },
    { 0, -144, -17, 16, 16, 128, "VbXELLaDA", -128, -17, 0 },
    { 0, 2, -17, 16, 16, 128, "MANUELL", 18, -17, 3 },
    { 0, 2, -17, 16, 16, 128, "MANUELL", 18, -17, 2 },
    { 0, 2, -17, 16, 16, 128, "AUTOMAT", 18, -17, 3 },
    { 0, 2, -17, 16, 16, 128, "AUTOMAT", 18, -17, 2 }
};

/* Origine : 0x0048C458 g_FtMenuTextElements_0048C458. */
FtMenuTextElement g_menu_sv_player2_options_controls_captions[10] = {
    { 0, -144, 2, 16, 16, 128, "STYRDON", -128, 2, 1 },
    { 0, -144, 2, 16, 16, 128, "STYRDON", -128, 2, 0 },
    { 0, 2, 2, 16, 16, 128, "TANGENTER", 18, 2, 3 },
    { 0, 2, 2, 16, 16, 128, "TANGENTER", 18, 2, 2 },
    { 0, 2, 2, 16, 16, 128, "JOYSTICK", 18, 2, 3 },
    { 0, 2, 2, 16, 16, 128, "JOYSTICK", 18, 2, 2 },
    { 0, 2, 2, 16, 16, 128, "PEDALER", 18, 2, 3 },
    { 0, 2, 2, 16, 16, 128, "PEDALER", 18, 2, 2 },
    { 0, 2, 2, 16, 16, 128, "JOYPAD", 18, 2, 3 },
    { 0, 2, 2, 16, 16, 128, "JOYPAD", 18, 2, 2 }
};

/* Origine : 0x0048C548 g_FtMenuTextElements_0048C548. */
FtMenuTextElement g_menu_sv_player2_options_auto_accelerate_captions[6] = {
    { 0, -144, 21, 16, 16, 128, "AUTO-ACC.", -128, 21, 1 },
    { 0, -144, 21, 16, 16, 128, "AUTO-ACC.", -128, 21, 0 },
    { 0, -144, 21, 16, 16, 128, "AV", 18, 21, 3 },
    { 0, -144, 21, 16, 16, 128, "AV", 18, 21, 2 },
    { 0, -144, 21, 16, 16, 128, "Pa", 18, 21, 3 },
    { 0, -144, 21, 16, 16, 128, "Pa", 18, 21, 2 }
};

/* Origine : 0x0048C5D8 g_FtMenuTextElements_0048C5D8. */
FtMenuTextElement g_menu_sv_player2_options_keyboard_configuration_captions[2] = {
    { 0, -144, 40, 16, 16, 128, "TANGENTBORDSINST.", -128, 40, 1 },
    { 0, -144, 40, 16, 16, 128, "TANGENTBORDSINST.", -128, 40, 0 }
};

/* Origine : 0x0048C608 g_FtMenuTextElements_0048C608. */
FtMenuTextElement g_menu_sv_player2_options_joystick_calibration_captions[2] = {
    { 0, -144, 59, 16, 16, 128, "KALIBRERA JOYSTICK", -128, 59, 1 },
    { 0, -144, 59, 16, 16, 128, "KALIBRERA JOYSTICK", -128, 59, 0 }
};

/* Origine : 0x0048C638 g_FtMenuTextElements_0048C638. */
FtMenuTextElement g_menu_sv_player2_options_pedals_calibration_captions[2] = {
    { 0, -144, 78, 16, 16, 128, "KALIBRERA PEDALER", -128, 78, 1 },
    { 0, -144, 78, 16, 16, 128, "KALIBRERA PEDALER", -128, 78, 0 }
};

/* Origine : 0x0048C668 g_FtMenuValueField_0048C668. */
FtMenuValueField g_menu_sv_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 18, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x0048C680 g_FtMenuObjectBank4Record13Items. */
FtMenuItem g_menu_sv_player2_options_items[7] = {
    { 0, 0, 0, g_menu_sv_player2_options_name_captions, 0, 0, &g_menu_sv_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_sv_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_sv_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_sv_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048C748 g_FtMenuObjectBank4Record14Items. */
FtMenuItem g_menu_sv_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048C768 g_FtMenuTextElements_0048C768. */
FtMenuTextElement g_menu_sv_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C7C8 g_FtMenuTextElements_0048C7C8. */
FtMenuTextElement g_menu_sv_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C828 g_FtMenuTextElements_0048C828. */
FtMenuTextElement g_menu_sv_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C888 g_FtMenuTextElements_0048C888. */
FtMenuTextElement g_menu_sv_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C8E8 g_FtMenuTextElements_0048C8E8. */
FtMenuTextElement g_menu_sv_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C948 g_FtMenuTextElements_0048C948. */
FtMenuTextElement g_menu_sv_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048C9A8 g_FtMenuTextElements_0048C9A8. */
FtMenuTextElement g_menu_sv_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048CA08 g_FtMenuObjectBank4Record15Items. */
FtMenuItem g_menu_sv_track_items[7] = {
    { 0, 0, 0, g_menu_sv_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048CAD0 g_FtMenuObjectBank4Record17Items. */
FtMenuItem g_menu_sv_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048CAF0 g_FtMenuObjectBank4Record16Items. */
FtMenuItem g_menu_sv_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048CB10 g_FtMenuTextElements_0048CB10. */
FtMenuTextElement g_menu_sv_game_mode_championship_captions[4] = {
    { 0, -90, -28, 16, 16, 128, "MbSTERSKAP", -74, -28, 1 },
    { 0, -90, -28, 16, 16, 128, "MbSTERSKAP", -74, -28, 0 },
    { 0, -90, -28, 16, 16, 128, "MbSTERSKAP", -74, -28, 4 },
    { 0, -90, -28, 16, 16, 128, "MbSTERSKAP", -74, -28, 4 }
};

/* Origine : 0x0048CB70 g_FtMenuTextElements_0048CB70. */
FtMenuTextElement g_menu_sv_game_mode_single_race_captions[2] = {
    { 0, -90, -9, 16, 16, 128, "SEPARAT LOPP", -74, -9, 1 },
    { 0, -90, -9, 16, 16, 128, "SEPARAT LOPP", -74, -9, 0 }
};

/* Origine : 0x0048CBA0 g_FtMenuTextElements_0048CBA0. */
FtMenuTextElement g_menu_sv_game_mode_time_trial_captions[4] = {
    { 0, -90, 10, 16, 16, 128, "TIDSMATCH", -74, 10, 1 },
    { 0, -90, 10, 16, 16, 128, "TIDSMATCH", -74, 10, 0 },
    { 0, -90, 10, 16, 16, 128, "TIDSMATCH", -74, 10, 4 },
    { 0, -90, 10, 16, 16, 128, "TIDSMATCH", -74, 10, 4 }
};

/* Origine : 0x0048CC00 g_FtMenuTextElements_0048CC00. */
FtMenuTextElement g_menu_sv_game_mode_pursuit_mode_captions[4] = {
    { 0, -90, 29, 16, 16, 128, "FcRFcLJELSE", -74, 29, 1 },
    { 0, -90, 29, 16, 16, 128, "FcRFcLJELSE", -74, 29, 0 },
    { 0, -90, 29, 16, 16, 128, "FcRFcLJELSE", -74, 29, 4 },
    { 0, -90, 29, 16, 16, 128, "FcRFcLJELSE", -74, 29, 4 }
};

/* Origine : 0x0048CC60 g_FtMenuObjectBank4Record18Items. */
FtMenuItem g_menu_sv_game_mode_items[4] = {
    { 0, 0, 0, g_menu_sv_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048CCD0 g_FtMenuObjectBank4Record19Items. */
FtMenuItem g_menu_sv_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048CD08 g_FtMenuTextElements_0048CD08. */
FtMenuTextElement g_menu_sv_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "DELAD SKbRM", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "DELAD SKbRM", -76, -28, 0 }
};

/* Origine : 0x0048CD38 g_FtMenuTextElements_0048CD38. */
FtMenuTextElement g_menu_sv_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "NbTVERKSSPEL", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "NbTVERKSSPEL", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "NbTVERKSSPEL", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "NbTVERKSSPEL", -76, -9, 4 }
};

/* Origine : 0x0048CD98 g_FtMenuObjectBank4Record20Items. */
FtMenuItem g_menu_sv_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_sv_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x0048CDD0 g_FtMenuTextElements_0048CDD0. */
FtMenuTextElement g_menu_sv_best_times_track_captions[16] = {
    { 0, -138, -67, 16, 16, 128, "BANA", -122, -67, 1 },
    { 0, -138, -67, 16, 16, 128, "BANA", -122, -67, 0 },
    { 0, -56, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048CF50 g_FtMenuTextElements_0048CF50. */
FtMenuTextElement g_menu_sv_best_times_time_captions[6] = {
    { 0, -138, -48, 16, 16, 128, "TID", -122, -48, 1 },
    { 0, -138, -48, 16, 16, 128, "TID", -122, -48, 0 },
    { 0, -56, -48, 16, 16, 128, "TOTAL", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "TOTAL", -40, -48, 2 },
    { 0, -56, -48, 16, 16, 128, "VARV", -40, -48, 3 },
    { 0, -56, -48, 16, 16, 128, "VARV", -40, -48, 2 }
};

/* Origine : 0x0048CFE0 g_FtMenuObjectBank4Record21Items. */
FtMenuItem g_menu_sv_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_sv_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_sv_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048D018 g_FtMenuTextElements_0048D018. */
FtMenuTextElement g_menu_sv_options_race_options_captions[2] = {
    { 0, -109, -36, 16, 16, 128, "SPELINST.", -93, -36, 1 },
    { 0, -109, -36, 16, 16, 128, "SPELINST.", -93, -36, 0 }
};

/* Origine : 0x0048D048 g_FtMenuTextElements_0048D048. */
FtMenuTextElement g_menu_sv_options_display_options_captions[2] = {
    { 0, -109, -17, 16, 16, 128, "GRAFIKINST.", -93, -17, 1 },
    { 0, -109, -17, 16, 16, 128, "GRAFIKINST.", -93, -17, 0 }
};

/* Origine : 0x0048D078 g_FtMenuTextElements_0048D078. */
FtMenuTextElement g_menu_sv_options_sound_options_captions[2] = {
    { 0, -109, 2, 16, 16, 128, "LJUDINST.", -93, 2, 1 },
    { 0, -109, 2, 16, 16, 128, "LJUDINST.", -93, 2, 0 }
};

/* Origine : 0x0048D0A8 g_FtMenuTextElements_0048D0A8. */
FtMenuTextElement g_menu_sv_options_player1_options_captions[2] = {
    { 0, -109, 21, 16, 16, 128, "SPELARE 1 INST.", -93, 21, 1 },
    { 0, -109, 21, 16, 16, 128, "SPELARE 1 INST.", -93, 21, 0 }
};

/* Origine : 0x0048D0D8 g_FtMenuTextElements_0048D0D8. */
FtMenuTextElement g_menu_sv_options_player2_options_captions[2] = {
    { 0, -109, 40, 16, 16, 128, "SPELARE 2 INST.", -93, 40, 1 },
    { 0, -109, 40, 16, 16, 128, "SPELARE 2 INST.", -93, 40, 0 }
};

/* Origine : 0x0048D108 g_FtMenuTextElements_0048D108. */
FtMenuTextElement g_menu_sv_options_restore_settings_captions[2] = {
    { 0, -109, 59, 16, 16, 128, "aTERSTbLL INST.", -93, 59, 1 },
    { 0, -109, 59, 16, 16, 128, "aTERSTbLL INST.", -93, 59, 0 }
};

/* Origine : 0x0048D138 g_FtMenuTextElements_0048D138. */
FtMenuTextElement g_menu_sv_options_reset_ghost_car_captions[2] = {
    { 0, -109, 78, 16, 16, 128, "aTERSTbLL SPcKBIL", -93, 78, 1 },
    { 0, -109, 78, 16, 16, 128, "aTERSTbLL SPcKBIL", -93, 78, 0 }
};

/* Origine : 0x0048D168 g_FtMenuObjectBank4Record22Items. */
FtMenuItem g_menu_sv_options_items[7] = {
    { 0, 0, 0, g_menu_sv_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048D230 g_FtMenuTextElements_0048D230. */
FtMenuTextElement g_menu_sv_main_single_player_captions[2] = {
    { 0, -93, -28, 16, 16, 128, "EN SPELARE", -77, -28, 1 },
    { 0, -93, -28, 16, 16, 128, "EN SPELARE", -77, -28, 0 }
};

/* Origine : 0x0048D260 g_FtMenuTextElements_0048D260. */
FtMenuTextElement g_menu_sv_main_multi_player_captions[4] = {
    { 0, -93, -9, 16, 16, 128, "FLERA SPELARE", -77, -9, 1 },
    { 0, -93, -9, 16, 16, 128, "FLERA SPELARE", -77, -9, 0 },
    { 0, -93, -9, 16, 16, 128, "FLERA SPELARE", -77, -9, 4 },
    { 0, -93, -9, 16, 16, 128, "FLERA SPELARE", -77, -9, 4 }
};

/* Origine : 0x0048D2C0 g_FtMenuTextElements_0048D2C0. */
FtMenuTextElement g_menu_sv_main_options_captions[2] = {
    { 0, -93, 10, 16, 16, 128, "INSTbLLNINGAR", -77, 10, 1 },
    { 0, -93, 10, 16, 16, 128, "INSTbLLNINGAR", -77, 10, 0 }
};

/* Origine : 0x0048D2F0 g_FtMenuTextElements_0048D2F0. */
FtMenuTextElement g_menu_sv_main_best_times_captions[2] = {
    { 0, -93, 29, 16, 16, 128, "BbSTA TIDER", -77, 29, 1 },
    { 0, -93, 29, 16, 16, 128, "BbSTA TIDER", -77, 29, 0 }
};

/* Origine : 0x0048D320 g_FtMenuTextElements_0048D320. */
FtMenuTextElement g_menu_sv_main_quit_captions[2] = {
    { 0, -93, 48, 16, 16, 128, "AVSLUTA", -77, 48, 1 },
    { 0, -93, 48, 16, 16, 128, "AVSLUTA", -77, 48, 0 }
};

/* Origine : 0x0048D350 g_FtMenuObjectBank4Record23Items. */
FtMenuItem g_menu_sv_main_items[5] = {
    { 0, 0, 0, g_menu_sv_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_sv_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048D3E0 g_FtMenuObjectBank4Records. */
FtMenuObjectRecord g_menu_sv_pages[24] = {
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_quit_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_restore_settings_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_reset_ghost_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player1_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player2_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player1_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player2_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_sv_player1_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_sv_player2_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_sv_race_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_sv_display_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_sv_sound_options_items, 1 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_sv_player1_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_sv_player2_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_network_session_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_sv_track_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player2_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_sv_player1_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_sv_game_mode_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_network_role_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_multiplayer_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_sv_best_times_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_sv_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_sv_main_items, 0 }
};

/* Bank 4 menu object pointer table, 128 entries. ft_app_move_renderer_selection
 * (0x00411580) indexes it with transition targets beyond entry 25, so the
 * whole table is one object (separate tails were padded apart by MSVC). */
/* Origine : 0x0048D620 g_FtMenuObjectBankStorage4. */
FtMenuObjectRecord *g_menu_sv_screens[128] = {
    &g_menu_sv_pages[20],
    &g_menu_sv_pages[23],
    &g_menu_sv_pages[21],
    0,
    &g_menu_sv_pages[22],
    &g_menu_sv_pages[19],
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
    &g_menu_sv_pages[18],
    0,
    0,
    0,
    &g_menu_sv_pages[10],
    &g_menu_sv_pages[11],
    &g_menu_sv_pages[12],
    &g_menu_sv_pages[13],
    &g_menu_sv_pages[9],
    /* entries 25..127 (0x0048D684) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_sv_pages[7], &g_menu_sv_pages[8], 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_sv_pages[17],
    &g_menu_sv_pages[16], 0, 0, 0, 0, &g_menu_sv_pages[3], &g_menu_sv_pages[4], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_sv_pages[5], &g_menu_sv_pages[6], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_sv_pages[15],
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_sv_pages[14],
    0, 0, 0, &g_menu_sv_pages[0], &g_menu_sv_pages[1], &g_menu_sv_pages[2], 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/* Bank 5: 0x0048D820-0x00490788. */
/* Origine : 0x0048D820 g_FtMenuTextElements_0048D820. */
FtMenuTextElement g_menu_fr_confirmation_yes_captions[2] = {
    { 0, -36, 15, 16, 16, 128, "OUI", -20, 15, 1 },
    { 0, -36, 15, 16, 16, 128, "OUI", -20, 15, 0 }
};

/* Origine : 0x0048D850 g_FtMenuTextElements_0048D850. */
FtMenuTextElement g_menu_fr_confirmation_no_captions[2] = {
    { 0, -36, 34, 16, 16, 128, "NON", -20, 34, 1 },
    { 0, -36, 34, 16, 16, 128, "NON", -20, 34, 0 }
};

/* Origine : 0x0048D880 g_FtMenuObjectBank5Record0Items. */
FtMenuItem g_menu_fr_quit_confirmation_items[2] = {
    { 0, 0, 0, g_menu_fr_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048D8B8 g_FtMenuObjectBank5Record1Items. */
FtMenuItem g_menu_fr_restore_settings_confirmation_items[2] = {
    { 0, 0, 0, g_menu_fr_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048D8F0 g_FtMenuObjectBank5Record2Items. */
FtMenuItem g_menu_fr_reset_ghost_confirmation_items[2] = {
    { 0, 0, 0, g_menu_fr_confirmation_yes_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_confirmation_no_captions, -1, 0, 0, 1 }
};

/* Origine : 0x0048D928 g_FtMenuObjectBank5Record3Items. */
FtMenuItem g_menu_fr_player1_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048D948 g_FtMenuObjectBank5Record4Items. */
FtMenuItem g_menu_fr_player2_joystick_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048D968 g_FtMenuObjectBank5Record5Items. */
FtMenuItem g_menu_fr_player1_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048D988 g_FtMenuObjectBank5Record6Items. */
FtMenuItem g_menu_fr_player2_pedals_calibration_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048D9A8 g_FtMenuTextElements_0048D9A8. */
FtMenuTextElement g_menu_fr_player1_keys_turn_left_captions[2] = {
    { 0, -151, -74, 16, 16, 128, "GAUCHE", -135, -74, 1 },
    { 0, -151, -74, 16, 16, 128, "GAUCHE", -135, -74, 0 }
};

/* Origine : 0x0048D9D8 g_FtMenuTextElements_0048D9D8. */
FtMenuTextElement g_menu_fr_player1_keys_turn_right_captions[2] = {
    { 0, -151, -55, 16, 16, 128, "DROITE", -135, -55, 1 },
    { 0, -151, -55, 16, 16, 128, "DROITE", -135, -55, 0 }
};

/* Origine : 0x0048DA08 g_FtMenuTextElements_0048DA08. */
FtMenuTextElement g_menu_fr_player1_keys_accelerate_captions[2] = {
    { 0, -151, -36, 16, 16, 128, "ACCELERER", -135, -36, 1 },
    { 0, -151, -36, 16, 16, 128, "ACCELERER", -135, -36, 0 }
};

/* Origine : 0x0048DA38 g_FtMenuTextElements_0048DA38. */
FtMenuTextElement g_menu_fr_player1_keys_brake_captions[2] = {
    { 0, -151, -17, 16, 16, 128, "FREINER", -135, -17, 1 },
    { 0, -151, -17, 16, 16, 128, "FREINER", -135, -17, 0 }
};

/* Origine : 0x0048DA68 g_FtMenuTextElements_0048DA68. */
FtMenuTextElement g_menu_fr_player1_keys_gear_up_captions[2] = {
    { 0, -151, 2, 16, 16, 128, "VITESSE SUP.", -135, 2, 1 },
    { 0, -151, 2, 16, 16, 128, "VITESSE SUP.", -135, 2, 0 }
};

/* Origine : 0x0048DA98 g_FtMenuTextElements_0048DA98. */
FtMenuTextElement g_menu_fr_player1_keys_gear_down_captions[2] = {
    { 0, -151, 21, 16, 16, 128, "VITESSE INF.", -135, 21, 1 },
    { 0, -151, 21, 16, 16, 128, "VITESSE INF.", -135, 21, 0 }
};

/* Origine : 0x0048DAC8 g_FtMenuTextElements_0048DAC8. */
FtMenuTextElement g_menu_fr_player1_keys_boost_captions[2] = {
    { 0, -151, 40, 16, 16, 128, "TURBO", -135, 40, 1 },
    { 0, -151, 40, 16, 16, 128, "TURBO", -135, 40, 0 }
};

/* Origine : 0x0048DAF8 g_FtMenuTextElements_0048DAF8. */
FtMenuTextElement g_menu_fr_player1_keys_rear_view_captions[2] = {
    { 0, -151, 59, 16, 16, 128, "VUE ARRIERE", -135, 59, 1 },
    { 0, -151, 59, 16, 16, 128, "VUE ARRIERE", -135, 59, 0 }
};

/* Origine : 0x0048DB28 g_FtMenuValueField_0048DB28. */
FtMenuValueField g_menu_fr_player1_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][0], 28, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DB40 g_FtMenuValueField_0048DB40. */
FtMenuValueField g_menu_fr_player1_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][1], 28, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DB58 g_FtMenuValueField_0048DB58. */
FtMenuValueField g_menu_fr_player1_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][2], 28, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DB70 g_FtMenuValueField_0048DB70. */
FtMenuValueField g_menu_fr_player1_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][3], 28, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DB88 g_FtMenuValueField_0048DB88. */
FtMenuValueField g_menu_fr_player1_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][4], 28, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DBA0 g_FtMenuValueField_0048DBA0. */
FtMenuValueField g_menu_fr_player1_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][5], 28, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DBB8 g_FtMenuValueField_0048DBB8. */
FtMenuValueField g_menu_fr_player1_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][6], 28, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DBD0 g_FtMenuValueField_0048DBD0. */
FtMenuValueField g_menu_fr_player1_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[0][7], 28, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DBE8 g_FtMenuObjectBank5Record7Items. */
FtMenuItem g_menu_fr_player1_keys_items[8] = {
    { 0, 0, 0, g_menu_fr_player1_keys_turn_left_captions, 0, 0, &g_menu_fr_player1_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_turn_right_captions, 0, 0, &g_menu_fr_player1_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_accelerate_captions, 0, 0, &g_menu_fr_player1_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_brake_captions, 0, 0, &g_menu_fr_player1_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_gear_up_captions, 0, 0, &g_menu_fr_player1_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_gear_down_captions, 0, 0, &g_menu_fr_player1_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_boost_captions, 0, 0, &g_menu_fr_player1_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player1_keys_rear_view_captions, 0, 0, &g_menu_fr_player1_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0048DCC8 g_FtMenuTextElements_0048DCC8. */
FtMenuTextElement g_menu_fr_player2_keys_turn_left_captions[2] = {
    { 0, -151, -74, 16, 16, 128, "GAUCHE", -135, -74, 1 },
    { 0, -151, -74, 16, 16, 128, "GAUCHE", -135, -74, 0 }
};

/* Origine : 0x0048DCF8 g_FtMenuTextElements_0048DCF8. */
FtMenuTextElement g_menu_fr_player2_keys_turn_right_captions[2] = {
    { 0, -151, -55, 16, 16, 128, "DROITE", -135, -55, 1 },
    { 0, -151, -55, 16, 16, 128, "DROITE", -135, -55, 0 }
};

/* Origine : 0x0048DD28 g_FtMenuTextElements_0048DD28. */
FtMenuTextElement g_menu_fr_player2_keys_accelerate_captions[2] = {
    { 0, -151, -36, 16, 16, 128, "ACCELERER", -135, -36, 1 },
    { 0, -151, -36, 16, 16, 128, "ACCELERER", -135, -36, 0 }
};

/* Origine : 0x0048DD58 g_FtMenuTextElements_0048DD58. */
FtMenuTextElement g_menu_fr_player2_keys_brake_captions[2] = {
    { 0, -151, -17, 16, 16, 128, "FREINER", -135, -17, 1 },
    { 0, -151, -17, 16, 16, 128, "FREINER", -135, -17, 0 }
};

/* Origine : 0x0048DD88 g_FtMenuTextElements_0048DD88. */
FtMenuTextElement g_menu_fr_player2_keys_gear_up_captions[2] = {
    { 0, -151, 2, 16, 16, 128, "VITESSE SUP.", -135, 2, 1 },
    { 0, -151, 2, 16, 16, 128, "VITESSE SUP.", -135, 2, 0 }
};

/* Origine : 0x0048DDB8 g_FtMenuTextElements_0048DDB8. */
FtMenuTextElement g_menu_fr_player2_keys_gear_down_captions[2] = {
    { 0, -151, 21, 16, 16, 128, "VITESSE INF.", -135, 21, 1 },
    { 0, -151, 21, 16, 16, 128, "VITESSE INF.", -135, 21, 0 }
};

/* Origine : 0x0048DDE8 g_FtMenuTextElements_0048DDE8. */
FtMenuTextElement g_menu_fr_player2_keys_boost_captions[2] = {
    { 0, -151, 40, 16, 16, 128, "TURBO", -135, 40, 1 },
    { 0, -151, 40, 16, 16, 128, "TURBO", -135, 40, 0 }
};

/* Origine : 0x0048DE18 g_FtMenuTextElements_0048DE18. */
FtMenuTextElement g_menu_fr_player2_keys_rear_view_captions[2] = {
    { 0, -151, 59, 16, 16, 128, "VUE ARRIERE", -135, 59, 1 },
    { 0, -151, 59, 16, 16, 128, "VUE ARRIERE", -135, 59, 0 }
};

/* Origine : 0x0048DE48 g_FtMenuValueField_0048DE48. */
FtMenuValueField g_menu_fr_player2_keys_turn_left_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][0], 28, -74, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DE60 g_FtMenuValueField_0048DE60. */
FtMenuValueField g_menu_fr_player2_keys_turn_right_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][1], 28, -55, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DE78 g_FtMenuValueField_0048DE78. */
FtMenuValueField g_menu_fr_player2_keys_accelerate_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][2], 28, -36, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DE90 g_FtMenuValueField_0048DE90. */
FtMenuValueField g_menu_fr_player2_keys_brake_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][3], 28, -17, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DEA8 g_FtMenuValueField_0048DEA8. */
FtMenuValueField g_menu_fr_player2_keys_gear_up_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][4], 28, 2, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DEC0 g_FtMenuValueField_0048DEC0. */
FtMenuValueField g_menu_fr_player2_keys_gear_down_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][5], 28, 21, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DED8 g_FtMenuValueField_0048DED8. */
FtMenuValueField g_menu_fr_player2_keys_boost_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][6], 28, 40, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DEF0 g_FtMenuValueField_0048DEF0. */
FtMenuValueField g_menu_fr_player2_keys_rear_view_value_field =
    { 0, (unsigned char *)&g_settings_menu.key_bindings[1][7], 28, 59, 3, 2, 1, '|', 0, 3, 0 };

/* Origine : 0x0048DF08 g_FtMenuObjectBank5Record8Items. */
FtMenuItem g_menu_fr_player2_keys_items[8] = {
    { 0, 0, 0, g_menu_fr_player2_keys_turn_left_captions, 0, 0, &g_menu_fr_player2_keys_turn_left_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_turn_right_captions, 0, 0, &g_menu_fr_player2_keys_turn_right_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_accelerate_captions, 0, 0, &g_menu_fr_player2_keys_accelerate_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_brake_captions, 0, 0, &g_menu_fr_player2_keys_brake_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_gear_up_captions, 0, 0, &g_menu_fr_player2_keys_gear_up_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_gear_down_captions, 0, 0, &g_menu_fr_player2_keys_gear_down_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_boost_captions, 0, 0, &g_menu_fr_player2_keys_boost_value_field, 1 },
    { 0, 0, 0, g_menu_fr_player2_keys_rear_view_captions, 0, 0, &g_menu_fr_player2_keys_rear_view_value_field, 1 }
};

/* Origine : 0x0048DFE8 g_FtMenuTextElements_0048DFE8. */
FtMenuTextElement g_menu_fr_race_options_difficulty_captions[10] = {
    { 0, -127, -28, 16, 16, 128, "DIFFICULTE", -111, -28, 1 },
    { 0, -127, -28, 16, 16, 128, "DIFFICULTE", -111, -28, 0 },
    { 0, 18, -28, 16, 16, 128, "DEBUTANT", 34, -28, 3 },
    { 0, 18, -28, 16, 16, 128, "DEBUTANT", 34, -28, 2 },
    { 0, 18, -28, 16, 16, 128, "AMATEUR", 34, -28, 3 },
    { 0, 18, -28, 16, 16, 128, "AMATEUR", 34, -28, 2 },
    { 0, 18, -28, 16, 16, 128, "PRO", 34, -28, 3 },
    { 0, 18, -28, 16, 16, 128, "PRO", 34, -28, 2 },
    { 0, 18, -28, 16, 16, 128, "MIRROIR", 34, -28, 3 },
    { 0, 18, -28, 16, 16, 128, "MIRROIR", 34, -28, 2 }
};

/* Origine : 0x0048E0D8 g_FtMenuTextElements_0048E0D8. */
FtMenuTextElement g_menu_fr_race_options_ghost_car_captions[6] = {
    { 0, -127, -9, 16, 16, 128, "FANTOME", -111, -9, 1 },
    { 0, -127, -9, 16, 16, 128, "FANTOME", -111, -9, 0 },
    { 0, 34, -9, 16, 16, 128, "NON", 34, -9, 3 },
    { 0, 34, -9, 16, 16, 128, "NON", 34, -9, 2 },
    { 0, 34, -9, 16, 16, 128, "OUI", 34, -9, 3 },
    { 0, 34, -9, 16, 16, 128, "OUI", 34, -9, 2 }
};

/* Origine : 0x0048E168 g_FtMenuTextElements_0048E168. */
FtMenuTextElement g_menu_fr_race_options_obstacles_captions[6] = {
    { 0, -127, 10, 16, 16, 128, "OBSTACLES", -111, 10, 1 },
    { 0, -127, 10, 16, 16, 128, "OBSTACLES", -111, 10, 0 },
    { 0, 34, 10, 16, 16, 128, "NON", 34, 10, 3 },
    { 0, 34, 10, 16, 16, 128, "NON", 34, 10, 2 },
    { 0, 34, 10, 16, 16, 128, "OUI", 34, 10, 3 },
    { 0, 34, 10, 16, 16, 128, "OUI", 34, 10, 2 }
};

/* Origine : 0x0048E1F8 g_FtMenuObjectBank5Record9Items. */
FtMenuItem g_menu_fr_race_options_items[3] = {
    { (int32_t *)&g_settings_menu.difficulty, 0, 0, g_menu_fr_race_options_difficulty_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_ghost_car_enabled, 0, 1, g_menu_fr_race_options_ghost_car_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_obstacles, 0, 1, g_menu_fr_race_options_obstacles_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048E250 g_FtMenuTextElements_0048E250. */
FtMenuTextElement g_menu_fr_display_options_resolution_captions[8] = {
    { 0, -149, -28, 16, 16, 128, "RESOLUTION", -133, -28, 1 },
    { 0, -149, -28, 16, 16, 128, "RESOLUTION", -133, -28, 0 },
    { 0, 35, -28, 16, 16, 128, "320X200", 35, -28, 3 },
    { 0, 35, -28, 16, 16, 128, "320X200", 35, -28, 2 },
    { 0, 35, -28, 16, 16, 128, "640X480", 35, -28, 3 },
    { 0, 35, -28, 16, 16, 128, "640X480", 35, -28, 2 },
    { 0, 35, -28, 16, 16, 128, "800X600", 35, -28, 3 },
    { 0, 35, -28, 16, 16, 128, "800X600", 35, -28, 2 }
};

/* Origine : 0x0048E310 g_FtMenuTextElements_0048E310. */
FtMenuTextElement g_menu_fr_display_options_screen_size_captions[10] = {
    { 0, -149, -9, 16, 16, 128, "TAILLE ECRAN", -133, -9, 1 },
    { 0, -149, -9, 16, 16, 128, "TAILLE ECRAN", -133, -9, 0 },
    { 0, 35, -9, 16, 16, 128, "VIGNETTE", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "VIGNETTE", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "PETIT", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "PETIT", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "MOYEN", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "MOYEN", 35, -9, 2 },
    { 0, 35, -9, 16, 16, 128, "GRAND", 35, -9, 3 },
    { 0, 35, -9, 16, 16, 128, "GRAND", 35, -9, 2 }
};

/* Origine : 0x0048E400 g_FtMenuTextElements_0048E400. */
FtMenuTextElement g_menu_fr_display_options_mip_mapping_captions[6] = {
    { 0, -149, 10, 16, 16, 128, "LISSAGE", -133, 10, 1 },
    { 0, -149, 10, 16, 16, 128, "LISSAGE", -133, 10, 0 },
    { 0, 35, 10, 16, 16, 128, "NON", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "NON", 35, 10, 2 },
    { 0, 35, 10, 16, 16, 128, "OUI", 35, 10, 3 },
    { 0, 35, 10, 16, 16, 128, "OUI", 35, 10, 2 }
};

/* Origine : 0x0048E490 g_FtMenuTextElements_0048E490. */
FtMenuTextElement g_menu_fr_display_options_perspective_polygons_captions[6] = {
    { 0, -149, 29, 16, 16, 128, "POLY. PERSP.", -133, 29, 1 },
    { 0, -149, 29, 16, 16, 128, "POLY. PERSP.", -133, 29, 0 },
    { 0, 35, 29, 16, 16, 128, "NON", 35, 29, 3 },
    { 0, 35, 29, 16, 16, 128, "NON", 35, 29, 2 },
    { 0, 35, 29, 16, 16, 128, "OUI", 35, 29, 3 },
    { 0, 35, 29, 16, 16, 128, "OUI", 35, 29, 2 }
};

/* Origine : 0x0048E520 g_FtMenuTextElements_0048E520. */
FtMenuTextElement g_menu_fr_display_options_skid_marks_captions[6] = {
    { 0, -149, 48, 16, 16, 128, "TRACES", -133, 48, 1 },
    { 0, -149, 48, 16, 16, 128, "TRACES", -133, 48, 0 },
    { 0, 35, 48, 16, 16, 128, "NON", 35, 48, 3 },
    { 0, 35, 48, 16, 16, 128, "NON", 35, 48, 2 },
    { 0, 35, 48, 16, 16, 128, "OUI", 35, 48, 3 },
    { 0, 35, 48, 16, 16, 128, "OUI", 35, 48, 2 }
};

/* Origine : 0x0048E5B0 g_FtMenuTextElements_0048E5B0. */
FtMenuTextElement g_menu_fr_display_options_smoke_captions[6] = {
    { 0, -149, 67, 16, 16, 128, "FUMEE", -133, 67, 1 },
    { 0, -149, 67, 16, 16, 128, "FUMEE", -133, 67, 0 },
    { 0, 35, 67, 16, 16, 128, "NON", 35, 67, 3 },
    { 0, 35, 67, 16, 16, 128, "NON", 35, 67, 2 },
    { 0, 35, 67, 16, 16, 128, "OUI", 35, 67, 3 },
    { 0, 35, 67, 16, 16, 128, "OUI", 35, 67, 2 }
};

/* Origine : 0x0048E640 g_FtMenuObjectBank5Record10Items. */
FtMenuItem g_menu_fr_display_options_items[6] = {
    { (int32_t *)&g_settings_menu.resolution, 0, 2, g_menu_fr_display_options_resolution_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.screen_size, 0, 3, g_menu_fr_display_options_screen_size_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.is_mip_mapping_enabled, 0, 1, g_menu_fr_display_options_mip_mapping_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_perspective_polygons, 0, 1, g_menu_fr_display_options_perspective_polygons_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_skid_marks, 0, 1, g_menu_fr_display_options_skid_marks_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.has_smoke, 0, 1, g_menu_fr_display_options_smoke_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048E6E8 g_FtMenuTextElements_0048E6E8. */
FtMenuTextElement g_menu_fr_sound_options_cd_music_captions[6] = {
    { 0, -143, -28, 16, 16, 128, "MUSIQUE CD", -127, -28, 1 },
    { 0, -143, -28, 16, 16, 128, "MUSIQUE CD", -127, -28, 0 },
    { 0, 28, -28, 16, 16, 128, "NON", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "NON", 28, -28, 2 },
    { 0, 28, -28, 16, 16, 128, "OUI", 28, -28, 3 },
    { 0, 28, -28, 16, 16, 128, "OUI", 28, -28, 2 }
};

/* Origine : 0x0048E778 g_FtMenuTextElements_0048E778. */
FtMenuTextElement g_menu_fr_sound_options_sfx_volume_captions[24] = {
    { 0, -143, -9, 16, 16, 128, "VOL. EFFETS", -127, -9, 1 },
    { 0, -143, -9, 16, 16, 128, "VOL. EFFETS", -127, -9, 0 },
    { 0, 28, -9, 16, 16, 128, "0", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "0", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "1", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "1", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "2", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "2", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "3", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "3", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "4", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "4", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "5", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "5", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "6", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "6", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "7", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "7", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "8", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "8", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "9", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "9", 28, -9, 2 },
    { 0, 28, -9, 16, 16, 128, "10", 28, -9, 3 },
    { 0, 28, -9, 16, 16, 128, "10", 28, -9, 2 }
};

/* Origine : 0x0048E9B8 g_FtMenuTextElements_0048E9B8. */
FtMenuTextElement g_menu_fr_sound_options_cd_track_captions[56] = {
    { 0, -143, 10, 16, 16, 128, "PISTE CD", -127, 10, 1 },
    { 0, -143, 10, 16, 16, 128, "PISTE CD", -127, 10, 0 },
    { 0, 28, 10, 16, 16, 128, "ALEATOIRE", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "ALEATOIRE", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "DEFAUT", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "DEFAUT", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "1", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "1", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "2", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "2", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "3", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "3", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "4", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "4", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "5", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "5", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "6", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "6", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "7", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "7", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "8", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "8", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "9", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "9", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "10", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "10", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "11", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "11", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "12", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "12", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "13", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "13", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "14", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "14", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "15", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "15", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "16", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "16", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "17", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "17", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "18", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "18", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "19", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "19", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "20", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "20", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "21", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "21", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "22", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "22", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "23", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "23", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "24", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "24", 28, 10, 2 },
    { 0, 28, 10, 16, 16, 128, "25", 28, 10, 3 },
    { 0, 28, 10, 16, 16, 128, "25", 28, 10, 2 }
};

/* Origine : 0x0048EEF8 g_FtMenuObjectBank5Record11Items. */
FtMenuItem g_menu_fr_sound_options_items[3] = {
    { (int32_t *)&g_settings_menu.is_cd_music_enabled, 0, 1, g_menu_fr_sound_options_cd_music_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.sfx_volume, 0, 10, g_menu_fr_sound_options_sfx_volume_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.cd_track, -1, 7, g_menu_fr_sound_options_cd_track_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048EF50 g_FtMenuTextElements_0048EF50. */
FtMenuTextElement g_menu_fr_player1_options_name_captions[2] = {
    { 0, -146, -36, 16, 16, 128, "NOM", -130, -36, 1 },
    { 0, -146, -36, 16, 16, 128, "NOM", -130, -36, 0 }
};

/* Origine : 0x0048EF80 g_FtMenuTextElements_0048EF80. */
FtMenuTextElement g_menu_fr_player1_options_gearbox_captions[6] = {
    { 0, -146, -17, 16, 16, 128, "BOITE DE VIT.", -130, -17, 1 },
    { 0, -146, -17, 16, 16, 128, "BOITE DE VIT.", -130, -17, 0 },
    { 0, -146, -17, 16, 16, 128, "MANUEL", 31, -17, 3 },
    { 0, -146, -17, 16, 16, 128, "MANUEL", 31, -17, 2 },
    { 0, -146, -17, 16, 16, 128, "AUTO", 31, -17, 3 },
    { 0, -146, -17, 16, 16, 128, "AUTO", 31, -17, 2 }
};

/* Origine : 0x0048F010 g_FtMenuTextElements_0048F010. */
FtMenuTextElement g_menu_fr_player1_options_controls_captions[10] = {
    { 0, -146, 2, 16, 16, 128, "CONTROLES", -130, 2, 1 },
    { 0, -146, 2, 16, 16, 128, "CONTROLES", -130, 2, 0 },
    { 0, -146, 2, 16, 16, 128, "CLAVIER", 31, 2, 3 },
    { 0, -146, 2, 16, 16, 128, "CLAVIER", 31, 2, 2 },
    { 0, -146, 2, 16, 16, 128, "JOYSTICK", 31, 2, 3 },
    { 0, -146, 2, 16, 16, 128, "JOYSTICK", 31, 2, 2 },
    { 0, -146, 2, 16, 16, 128, "VOLANT", 31, 2, 3 },
    { 0, -146, 2, 16, 16, 128, "VOLANT", 31, 2, 2 },
    { 0, -146, 2, 16, 16, 128, "JOYPAD", 31, 2, 3 },
    { 0, -146, 2, 16, 16, 128, "JOYPAD", 31, 2, 2 }
};

/* Origine : 0x0048F100 g_FtMenuTextElements_0048F100. */
FtMenuTextElement g_menu_fr_player1_options_auto_accelerate_captions[6] = {
    { 0, -146, 21, 16, 16, 128, "ACC. AUTO", -130, 21, 1 },
    { 0, -146, 21, 16, 16, 128, "ACC. AUTO", -130, 21, 0 },
    { 0, -146, 21, 16, 16, 128, "NON", 31, 21, 3 },
    { 0, -146, 21, 16, 16, 128, "NON", 31, 21, 2 },
    { 0, -146, 21, 16, 16, 128, "OUI", 31, 21, 3 },
    { 0, -146, 21, 16, 16, 128, "OUI", 31, 21, 2 }
};

/* Origine : 0x0048F190 g_FtMenuTextElements_0048F190. */
FtMenuTextElement g_menu_fr_player1_options_keyboard_configuration_captions[2] = {
    { 0, -146, 40, 16, 16, 128, "CONFIG CLAVIER", -130, 40, 1 },
    { 0, -146, 40, 16, 16, 128, "CONFIG CLAVIER", -130, 40, 0 }
};

/* Origine : 0x0048F1C0 g_FtMenuTextElements_0048F1C0. */
FtMenuTextElement g_menu_fr_player1_options_joystick_calibration_captions[2] = {
    { 0, -146, 59, 16, 16, 128, "CALIBRER JOYSTICK", -130, 59, 1 },
    { 0, -146, 59, 16, 16, 128, "CALIBRER JOYSTICK", -130, 59, 0 }
};

/* Origine : 0x0048F1F0 g_FtMenuTextElements_0048F1F0. */
FtMenuTextElement g_menu_fr_player1_options_pedals_calibration_captions[2] = {
    { 0, -146, 78, 16, 16, 128, "CALIBRER VOLANT", -130, 78, 1 },
    { 0, -146, 78, 16, 16, 128, "CALIBRER VOLANT", -130, 78, 0 }
};

/* Origine : 0x0048F220 g_FtMenuValueField_0048F220. */
FtMenuValueField g_menu_fr_player1_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.participant_names[0][0], 31, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x0048F238 g_FtMenuObjectBank5Record12Items. */
FtMenuItem g_menu_fr_player1_options_items[7] = {
    { 0, 0, 0, g_menu_fr_player1_options_name_captions, 0, 0, &g_menu_fr_player1_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.participant_gearboxes[0], 0, 1, g_menu_fr_player1_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[0], 0, 3, g_menu_fr_player1_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[0], 0, 1, g_menu_fr_player1_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player1_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player1_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player1_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048F300 g_FtMenuTextElements_0048F300. */
FtMenuTextElement g_menu_fr_player2_options_name_captions[2] = {
    { 0, -146, -36, 16, 16, 128, "NOM", -130, -36, 1 },
    { 0, -146, -36, 16, 16, 128, "NOM", -130, -36, 0 }
};

/* Origine : 0x0048F330 g_FtMenuTextElements_0048F330. */
FtMenuTextElement g_menu_fr_player2_options_gearbox_captions[6] = {
    { 0, -146, -17, 16, 16, 128, "BOITE DE VIT.", -130, -17, 1 },
    { 0, -146, -17, 16, 16, 128, "BOITE DE VIT.", -130, -17, 0 },
    { 0, 15, -17, 16, 16, 128, "MANUEL", 31, -17, 3 },
    { 0, 15, -17, 16, 16, 128, "MANUEL", 31, -17, 2 },
    { 0, 15, -17, 16, 16, 128, "AUTO", 31, -17, 3 },
    { 0, 15, -17, 16, 16, 128, "AUTO", 31, -17, 2 }
};

/* Origine : 0x0048F3C0 g_FtMenuTextElements_0048F3C0. */
FtMenuTextElement g_menu_fr_player2_options_controls_captions[10] = {
    { 0, -146, 2, 16, 16, 128, "CONTROLES", -130, 2, 1 },
    { 0, -146, 2, 16, 16, 128, "CONTROLES", -130, 2, 0 },
    { 0, 15, 2, 16, 16, 128, "CLAVIER", 31, 2, 3 },
    { 0, 15, 2, 16, 16, 128, "CLAVIER", 31, 2, 2 },
    { 0, 15, 2, 16, 16, 128, "JOYSTICK", 31, 2, 3 },
    { 0, 15, 2, 16, 16, 128, "JOYSTICK", 31, 2, 2 },
    { 0, 15, 2, 16, 16, 128, "VOLANT", 31, 2, 3 },
    { 0, 15, 2, 16, 16, 128, "VOLANT", 31, 2, 2 },
    { 0, 15, 2, 16, 16, 128, "JOYPAD", 31, 2, 3 },
    { 0, 15, 2, 16, 16, 128, "JOYPAD", 31, 2, 2 }
};

/* Origine : 0x0048F4B0 g_FtMenuTextElements_0048F4B0. */
FtMenuTextElement g_menu_fr_player2_options_auto_accelerate_captions[6] = {
    { 0, -146, 21, 16, 16, 128, "ACC. AUTO", -130, 21, 1 },
    { 0, -146, 21, 16, 16, 128, "ACC. AUTO", -130, 21, 0 },
    { 0, -146, 21, 16, 16, 128, "NON", 31, 21, 3 },
    { 0, -146, 21, 16, 16, 128, "NON", 31, 21, 2 },
    { 0, -146, 21, 16, 16, 128, "OUI", 31, 21, 3 },
    { 0, -146, 21, 16, 16, 128, "OUI", 31, 21, 2 }
};

/* Origine : 0x0048F540 g_FtMenuTextElements_0048F540. */
FtMenuTextElement g_menu_fr_player2_options_keyboard_configuration_captions[2] = {
    { 0, -146, 40, 16, 16, 128, "CONFIG CLAVIER", -130, 40, 1 },
    { 0, -146, 40, 16, 16, 128, "CONFIG CLAVIER", -130, 40, 0 }
};

/* Origine : 0x0048F570 g_FtMenuTextElements_0048F570. */
FtMenuTextElement g_menu_fr_player2_options_joystick_calibration_captions[2] = {
    { 0, -146, 59, 16, 16, 128, "CALIBRER JOYSTICK", -130, 59, 1 },
    { 0, -146, 59, 16, 16, 128, "CALIBRER JOYSTICK", -130, 59, 0 }
};

/* Origine : 0x0048F5A0 g_FtMenuTextElements_0048F5A0. */
FtMenuTextElement g_menu_fr_player2_options_pedals_calibration_captions[2] = {
    { 0, -146, 78, 16, 16, 128, "CALIBRER VOLANT", -130, 78, 1 },
    { 0, -146, 78, 16, 16, 128, "CALIBRER VOLANT", -130, 78, 0 }
};

/* Origine : 0x0048F5D0 g_FtMenuValueField_0048F5D0. */
FtMenuValueField g_menu_fr_player2_options_name_value_field =
    { 0, (unsigned char *)&g_settings_menu.player2_name[0], 31, -36, 3, 2, 4, '|', 0, 1, 0 };

/* Origine : 0x0048F5E8 g_FtMenuObjectBank5Record13Items. */
FtMenuItem g_menu_fr_player2_options_items[7] = {
    { 0, 0, 0, g_menu_fr_player2_options_name_captions, 0, 0, &g_menu_fr_player2_options_name_value_field, 1 },
    { (int32_t *)&g_settings_menu.player2_gearbox, 0, 1, g_menu_fr_player2_options_gearbox_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_controls[1], 0, 3, g_menu_fr_player2_options_controls_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.player_auto_accelerate[1], 0, 1, g_menu_fr_player2_options_auto_accelerate_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player2_options_keyboard_configuration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player2_options_joystick_calibration_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_player2_options_pedals_calibration_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048F6B0 g_FtMenuObjectBank5Record14Items. */
FtMenuItem g_menu_fr_network_session_items[1] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048F6D0 g_FtMenuTextElements_0048F6D0. */
FtMenuTextElement g_menu_fr_track_moosejaw_falls_captions[4] = {
    { 0, -142, -37, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F730 g_FtMenuTextElements_0048F730. */
FtMenuTextElement g_menu_fr_track_gold_rush_captions[4] = {
    { 0, -142, -18, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F790 g_FtMenuTextElements_0048F790. */
FtMenuTextElement g_menu_fr_track_snake_island_captions[4] = {
    { 0, -142, 1, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F7F0 g_FtMenuTextElements_0048F7F0. */
FtMenuTextElement g_menu_fr_track_lost_ruins_captions[4] = {
    { 0, -142, 20, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F850 g_FtMenuTextElements_0048F850. */
FtMenuTextElement g_menu_fr_track_yodel_peaks_captions[4] = {
    { 0, -142, 39, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F8B0 g_FtMenuTextElements_0048F8B0. */
FtMenuTextElement g_menu_fr_track_cape_thor_captions[4] = {
    { 0, -142, 58, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F910 g_FtMenuTextElements_0048F910. */
FtMenuTextElement g_menu_fr_track_tokyo_bullet_captions[4] = {
    { 0, -142, 77, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048F970 g_FtMenuObjectBank5Record15Items. */
FtMenuItem g_menu_fr_track_items[7] = {
    { 0, 0, 0, g_menu_fr_track_moosejaw_falls_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_gold_rush_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_snake_island_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_lost_ruins_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_yodel_peaks_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_cape_thor_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_track_tokyo_bullet_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048FA38 g_FtMenuObjectBank5Record17Items. */
FtMenuItem g_menu_fr_player1_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[0], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048FA58 g_FtMenuObjectBank5Record16Items. */
FtMenuItem g_menu_fr_player2_car_items[1] = {
    { (int32_t *)&g_settings_menu.player_cars[1], 0, 10, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048FA78 g_FtMenuTextElements_0048FA78. */
FtMenuTextElement g_menu_fr_game_mode_championship_captions[4] = {
    { 0, -90, -28, 16, 16, 128, "CHAMPIONNAT", -74, -28, 1 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONNAT", -74, -28, 0 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONNAT", -74, -28, 4 },
    { 0, -90, -28, 16, 16, 128, "CHAMPIONNAT", -74, -28, 4 }
};

/* Origine : 0x0048FAD8 g_FtMenuTextElements_0048FAD8. */
FtMenuTextElement g_menu_fr_game_mode_single_race_captions[2] = {
    { 0, -90, -9, 16, 16, 128, "COURSE UNIQUE", -74, -9, 1 },
    { 0, -90, -9, 16, 16, 128, "COURSE UNIQUE", -74, -9, 0 }
};

/* Origine : 0x0048FB08 g_FtMenuTextElements_0048FB08. */
FtMenuTextElement g_menu_fr_game_mode_time_trial_captions[4] = {
    { 0, -90, 10, 16, 16, 128, "TEMPS LIMITE", -74, 10, 1 },
    { 0, -90, 10, 16, 16, 128, "TEMPS LIMITE", -74, 10, 0 },
    { 0, -90, 10, 16, 16, 128, "TEMPS LIMITE", -74, 10, 4 },
    { 0, -90, 10, 16, 16, 128, "TEMPS LIMITE", -74, 10, 4 }
};

/* Origine : 0x0048FB68 g_FtMenuTextElements_0048FB68. */
FtMenuTextElement g_menu_fr_game_mode_pursuit_mode_captions[4] = {
    { 0, -90, 29, 16, 16, 128, "MODE POURSUITE", -74, 29, 1 },
    { 0, -90, 29, 16, 16, 128, "MODE POURSUITE", -74, 29, 0 },
    { 0, -90, 29, 16, 16, 128, "MODE POURSUITE", -74, 29, 4 },
    { 0, -90, 29, 16, 16, 128, "MODE POURSUITE", -74, 29, 4 }
};

/* Origine : 0x0048FBC8 g_FtMenuObjectBank5Record18Items. */
FtMenuItem g_menu_fr_game_mode_items[4] = {
    { 0, 0, 0, g_menu_fr_game_mode_championship_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_game_mode_single_race_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_game_mode_time_trial_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_game_mode_pursuit_mode_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048FC38 g_FtMenuObjectBank5Record19Items. */
FtMenuItem g_menu_fr_network_role_items[2] = {
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 }
};

/* Origine : 0x0048FC70 g_FtMenuTextElements_0048FC70. */
FtMenuTextElement g_menu_fr_multiplayer_splitscreen_captions[2] = {
    { 0, -92, -28, 16, 16, 128, "ECRAN DIVISE", -76, -28, 1 },
    { 0, -92, -28, 16, 16, 128, "ECRAN DIVISE", -76, -28, 0 }
};

/* Origine : 0x0048FCA0 g_FtMenuTextElements_0048FCA0. */
FtMenuTextElement g_menu_fr_multiplayer_network_game_captions[4] = {
    { 0, -92, -9, 16, 16, 128, "JEU EN RESEAU", -76, -9, 1 },
    { 0, -92, -9, 16, 16, 128, "JEU EN RESEAU", -76, -9, 0 },
    { 0, -92, -9, 16, 16, 128, "JEU EN RESEAU", -76, -9, 4 },
    { 0, -92, -9, 16, 16, 128, "JEU EN RESEAU", -76, -9, 4 }
};

/* Origine : 0x0048FD00 g_FtMenuObjectBank5Record20Items. */
FtMenuItem g_menu_fr_multiplayer_items[2] = {
    { 0, 0, 0, g_menu_fr_multiplayer_splitscreen_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_multiplayer_network_game_captions, 3, 0, 0, 1 }
};

/* Origine : 0x0048FD38 g_FtMenuTextElements_0048FD38. */
FtMenuTextElement g_menu_fr_best_times_track_captions[16] = {
    { 0, -149, -67, 16, 16, 128, "CIRCUIT", -133, -67, 1 },
    { 0, -149, -67, 16, 16, 128, "CIRCUIT", -133, -67, 0 },
    { 0, -43, -67, 16, 16, 128, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Origine : 0x0048FEB8 g_FtMenuTextElements_0048FEB8. */
FtMenuTextElement g_menu_fr_best_times_time_captions[6] = {
    { 0, -149, -48, 16, 16, 128, "TEMPS", -133, -48, 1 },
    { 0, -149, -48, 16, 16, 128, "TEMPS", -133, -48, 0 },
    { 0, -43, -48, 16, 16, 128, "TOTAL", -27, -48, 3 },
    { 0, -43, -48, 16, 16, 128, "TOTAL", -27, -48, 2 },
    { 0, -43, -48, 16, 16, 128, "TOUR", -27, -48, 3 },
    { 0, -43, -48, 16, 16, 128, "TOUR", -27, -48, 2 }
};

/* Origine : 0x0048FF48 g_FtMenuObjectBank5Record21Items. */
FtMenuItem g_menu_fr_best_times_items[2] = {
    { (int32_t *)&g_settings_menu.records_view_track, 0, 6, g_menu_fr_best_times_track_captions, 0, 0, 0, 1 },
    { (int32_t *)&g_settings_menu.records_view_kind, 0, 1, g_menu_fr_best_times_time_captions, 0, 0, 0, 1 }
};

/* Origine : 0x0048FF80 g_FtMenuTextElements_0048FF80. */
FtMenuTextElement g_menu_fr_options_race_options_captions[2] = {
    { 0, -148, -36, 16, 16, 128, "OPTIONS DE JEU", -132, -36, 1 },
    { 0, -148, -36, 16, 16, 128, "OPTIONS DE JEU", -132, -36, 0 }
};

/* Origine : 0x0048FFB0 g_FtMenuTextElements_0048FFB0. */
FtMenuTextElement g_menu_fr_options_display_options_captions[2] = {
    { 0, -148, -17, 16, 16, 128, "OPTIONS D'AFFICHAGE", -132, -17, 1 },
    { 0, -148, -17, 16, 16, 128, "OPTIONS D'AFFICHAGE", -132, -17, 0 }
};

/* Origine : 0x0048FFE0 g_FtMenuTextElements_0048FFE0. */
FtMenuTextElement g_menu_fr_options_sound_options_captions[2] = {
    { 0, -148, 2, 16, 16, 128, "OPTIONS SONORES", -132, 2, 1 },
    { 0, -148, 2, 16, 16, 128, "OPTIONS SONORES", -132, 2, 0 }
};

/* Origine : 0x00490010 g_FtMenuTextElements_00490010. */
FtMenuTextElement g_menu_fr_options_player1_options_captions[2] = {
    { 0, -148, 21, 16, 16, 128, "OPTIONS JOUEUR 1", -132, 21, 1 },
    { 0, -148, 21, 16, 16, 128, "OPTIONS JOUEUR 1", -132, 21, 0 }
};

/* Origine : 0x00490040 g_FtMenuTextElements_00490040. */
FtMenuTextElement g_menu_fr_options_player2_options_captions[2] = {
    { 0, -148, 40, 16, 16, 128, "OPTIONS JOUEUR 2", -132, 40, 1 },
    { 0, -148, 40, 16, 16, 128, "OPTIONS JOUEUR 2", -132, 40, 0 }
};

/* Origine : 0x00490070 g_FtMenuTextElements_00490070. */
FtMenuTextElement g_menu_fr_options_restore_settings_captions[2] = {
    { 0, -148, 59, 16, 16, 128, "RESTAURER PARAMETRES", -132, 59, 1 },
    { 0, -148, 59, 16, 16, 128, "RESTAURER PARAMETRES", -132, 59, 0 }
};

/* Origine : 0x004900A0 g_FtMenuTextElements_004900A0. */
FtMenuTextElement g_menu_fr_options_reset_ghost_car_captions[2] = {
    { 0, -148, 78, 16, 16, 128, "REINIT. VOITURE FANTOME", -132, 78, 1 },
    { 0, -148, 78, 16, 16, 128, "REINIT. VOITURE FANTOME", -132, 78, 0 }
};

/* Origine : 0x004900D0 g_FtMenuObjectBank5Record22Items. */
FtMenuItem g_menu_fr_options_items[7] = {
    { 0, 0, 0, g_menu_fr_options_race_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_display_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_sound_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_player1_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_player2_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_restore_settings_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_options_reset_ghost_car_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00490198 g_FtMenuTextElements_00490198. */
FtMenuTextElement g_menu_fr_main_single_player_captions[2] = {
    { 0, -93, -28, 16, 16, 128, "JEU EN SOLO", -77, -28, 1 },
    { 0, -93, -28, 16, 16, 128, "JEU EN SOLO", -77, -28, 0 }
};

/* Origine : 0x004901C8 g_FtMenuTextElements_004901C8. */
FtMenuTextElement g_menu_fr_main_multi_player_captions[4] = {
    { 0, -93, -9, 16, 16, 128, "MULTI JOUEURS", -77, -9, 1 },
    { 0, -93, -9, 16, 16, 128, "MULTI JOUEURS", -77, -9, 0 },
    { 0, -93, -9, 16, 16, 128, "MULTI JOUEURS", -77, -9, 4 },
    { 0, -93, -9, 16, 16, 128, "MULTI JOUEURS", -77, -9, 4 }
};

/* Origine : 0x00490228 g_FtMenuTextElements_00490228. */
FtMenuTextElement g_menu_fr_main_options_captions[2] = {
    { 0, -93, 10, 16, 16, 128, "OPTIONS", -77, 10, 1 },
    { 0, -93, 10, 16, 16, 128, "OPTIONS", -77, 10, 0 }
};

/* Origine : 0x00490258 g_FtMenuTextElements_00490258. */
FtMenuTextElement g_menu_fr_main_best_times_captions[2] = {
    { 0, -93, 29, 16, 16, 128, "MEILLEURS TEMPS", -77, 29, 1 },
    { 0, -93, 29, 16, 16, 128, "MEILLEURS TEMPS", -77, 29, 0 }
};

/* Origine : 0x00490288 g_FtMenuTextElements_00490288. */
FtMenuTextElement g_menu_fr_main_quit_captions[2] = {
    { 0, -93, 48, 16, 16, 128, "QUITTER", -77, 48, 1 },
    { 0, -93, 48, 16, 16, 128, "QUITTER", -77, 48, 0 }
};

/* Origine : 0x004902B8 g_FtMenuObjectBank5Record23Items. */
FtMenuItem g_menu_fr_main_items[5] = {
    { 0, 0, 0, g_menu_fr_main_single_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_main_multi_player_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_main_options_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_main_best_times_captions, 0, 0, 0, 1 },
    { 0, 0, 0, g_menu_fr_main_quit_captions, 0, 0, 0, 1 }
};

/* Origine : 0x00490348 g_FtMenuObjectBank5Records. */
FtMenuObjectRecord g_menu_fr_pages[24] = {
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_quit_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_restore_settings_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_reset_ghost_confirmation_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player1_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player2_joystick_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player1_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player2_pedals_calibration_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_fr_player1_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 8, g_menu_fr_player2_keys_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_fr_race_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 6, g_menu_fr_display_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 3, g_menu_fr_sound_options_items, 1 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_fr_player1_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_fr_player2_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_network_session_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_fr_track_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player2_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 1, g_menu_fr_player1_car_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 4, g_menu_fr_game_mode_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_network_role_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_multiplayer_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 2, g_menu_fr_best_times_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 7, g_menu_fr_options_items, 0 },
    { ft_app_update_and_render_main_menu, ft_app_process_main_menu_input_and_state, g_menu_key_commands, 5, g_menu_fr_main_items, 0 }
};

/* Origine : 0x00490588 g_FtMenuObjectBankStorage5. */
FtMenuObjectRecord *g_menu_fr_screens[128] = {
    &g_menu_fr_pages[20],
    &g_menu_fr_pages[23],
    &g_menu_fr_pages[21],
    0,
    &g_menu_fr_pages[22],
    &g_menu_fr_pages[19],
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
    &g_menu_fr_pages[18],
    0,
    0,
    0,
    &g_menu_fr_pages[10],
    &g_menu_fr_pages[11],
    &g_menu_fr_pages[12],
    &g_menu_fr_pages[13],
    &g_menu_fr_pages[9],
    /* entries 25..127 (0x004905EC) */
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_fr_pages[7], &g_menu_fr_pages[8], 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_fr_pages[17],
    &g_menu_fr_pages[16], 0, 0, 0, 0, &g_menu_fr_pages[3], &g_menu_fr_pages[4], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, &g_menu_fr_pages[5], &g_menu_fr_pages[6], 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_fr_pages[15],
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, &g_menu_fr_pages[14],
    0, 0, 0, &g_menu_fr_pages[0], &g_menu_fr_pages[1], &g_menu_fr_pages[2], 0, 0,
    0, 0, 0, 0, 0, 0, 0
};

/** Tables d'origine des pages : 25 pages par langue, 6 langues, dans l'ordre de FtMenuPage. */
/* Origine : 0x00490788 g_FtObservedDataBlock_00404A40_00490788. */
FtAddress32 g_menu_default_language_pages[150] = {
    (FtAddress32)&g_menu_en_main,
    (FtAddress32)&g_menu_en_options,
    (FtAddress32)&g_menu_en_multiplayer,
    (FtAddress32)&g_menu_en_game_mode,
    (FtAddress32)&g_menu_en_player1_car,
    (FtAddress32)&g_menu_en_player2_car,
    (FtAddress32)&g_menu_en_track,
    (FtAddress32)&g_menu_en_network_role,
    (FtAddress32)&g_menu_en_network_session,
    (FtAddress32)&g_menu_en_display_options,
    (FtAddress32)&g_menu_en_sound_options,
    (FtAddress32)&g_menu_en_player1_options,
    (FtAddress32)&g_menu_en_player2_options,
    (FtAddress32)&g_menu_en_player1_keys,
    (FtAddress32)&g_menu_en_player2_keys,
    (FtAddress32)&g_menu_en_race_options,
    (FtAddress32)&g_menu_en_best_times,
    (FtAddress32)&g_menu_en_player1_joystick_calibration,
    (FtAddress32)&g_menu_en_player2_joystick_calibration,
    (FtAddress32)&g_menu_en_player1_pedals_calibration,
    (FtAddress32)&g_menu_en_player2_pedals_calibration,
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_en_quit_confirmation,
    (FtAddress32)&g_menu_en_restore_settings_confirmation,
    (FtAddress32)&g_menu_en_reset_ghost_confirmation,
    (FtAddress32)&g_menu_de_pages[23],
    (FtAddress32)&g_menu_de_pages[22],
    (FtAddress32)&g_menu_de_pages[20],
    (FtAddress32)&g_menu_de_pages[18],
    (FtAddress32)&g_menu_de_pages[17],
    (FtAddress32)&g_menu_de_pages[16],
    (FtAddress32)&g_menu_de_pages[15],
    (FtAddress32)&g_menu_de_pages[19],
    (FtAddress32)&g_menu_de_pages[14],
    (FtAddress32)&g_menu_de_pages[10],
    (FtAddress32)&g_menu_de_pages[11],
    (FtAddress32)&g_menu_de_pages[12],
    (FtAddress32)&g_menu_de_pages[13],
    (FtAddress32)&g_menu_de_pages[7],
    (FtAddress32)&g_menu_de_pages[8],
    (FtAddress32)&g_menu_de_pages[9],
    (FtAddress32)&g_menu_de_pages[21],
    (FtAddress32)&g_menu_de_pages[3],
    (FtAddress32)&g_menu_de_pages[4],
    (FtAddress32)&g_menu_de_pages[5],
    (FtAddress32)&g_menu_de_pages[6],
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_de_pages[0],
    (FtAddress32)&g_menu_de_pages[1],
    (FtAddress32)&g_menu_de_pages[2],
    (FtAddress32)&g_menu_it_pages[23],
    (FtAddress32)&g_menu_it_pages[22],
    (FtAddress32)&g_menu_it_pages[20],
    (FtAddress32)&g_menu_it_pages[18],
    (FtAddress32)&g_menu_it_pages[17],
    (FtAddress32)&g_menu_it_pages[16],
    (FtAddress32)&g_menu_it_pages[15],
    (FtAddress32)&g_menu_it_pages[19],
    (FtAddress32)&g_menu_it_pages[14],
    (FtAddress32)&g_menu_it_pages[10],
    (FtAddress32)&g_menu_it_pages[11],
    (FtAddress32)&g_menu_it_pages[12],
    (FtAddress32)&g_menu_it_pages[13],
    (FtAddress32)&g_menu_it_pages[7],
    (FtAddress32)&g_menu_it_pages[8],
    (FtAddress32)&g_menu_it_pages[9],
    (FtAddress32)&g_menu_it_pages[21],
    (FtAddress32)&g_menu_it_pages[3],
    (FtAddress32)&g_menu_it_pages[4],
    (FtAddress32)&g_menu_it_pages[5],
    (FtAddress32)&g_menu_it_pages[6],
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_it_pages[0],
    (FtAddress32)&g_menu_it_pages[1],
    (FtAddress32)&g_menu_it_pages[2],
    (FtAddress32)&g_menu_es_pages[23],
    (FtAddress32)&g_menu_es_pages[22],
    (FtAddress32)&g_menu_es_pages[20],
    (FtAddress32)&g_menu_es_pages[18],
    (FtAddress32)&g_menu_es_pages[17],
    (FtAddress32)&g_menu_es_pages[16],
    (FtAddress32)&g_menu_es_pages[15],
    (FtAddress32)&g_menu_es_pages[19],
    (FtAddress32)&g_menu_es_pages[14],
    (FtAddress32)&g_menu_es_pages[10],
    (FtAddress32)&g_menu_es_pages[11],
    (FtAddress32)&g_menu_es_pages[12],
    (FtAddress32)&g_menu_es_pages[13],
    (FtAddress32)&g_menu_es_pages[7],
    (FtAddress32)&g_menu_es_pages[8],
    (FtAddress32)&g_menu_es_pages[9],
    (FtAddress32)&g_menu_es_pages[21],
    (FtAddress32)&g_menu_es_pages[3],
    (FtAddress32)&g_menu_es_pages[4],
    (FtAddress32)&g_menu_es_pages[5],
    (FtAddress32)&g_menu_es_pages[6],
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_es_pages[0],
    (FtAddress32)&g_menu_es_pages[1],
    (FtAddress32)&g_menu_es_pages[2],
    (FtAddress32)&g_menu_sv_pages[23],
    (FtAddress32)&g_menu_sv_pages[22],
    (FtAddress32)&g_menu_sv_pages[20],
    (FtAddress32)&g_menu_sv_pages[18],
    (FtAddress32)&g_menu_sv_pages[17],
    (FtAddress32)&g_menu_sv_pages[16],
    (FtAddress32)&g_menu_sv_pages[15],
    (FtAddress32)&g_menu_sv_pages[19],
    (FtAddress32)&g_menu_sv_pages[14],
    (FtAddress32)&g_menu_sv_pages[10],
    (FtAddress32)&g_menu_sv_pages[11],
    (FtAddress32)&g_menu_sv_pages[12],
    (FtAddress32)&g_menu_sv_pages[13],
    (FtAddress32)&g_menu_sv_pages[7],
    (FtAddress32)&g_menu_sv_pages[8],
    (FtAddress32)&g_menu_sv_pages[9],
    (FtAddress32)&g_menu_sv_pages[21],
    (FtAddress32)&g_menu_sv_pages[3],
    (FtAddress32)&g_menu_sv_pages[4],
    (FtAddress32)&g_menu_sv_pages[5],
    (FtAddress32)&g_menu_sv_pages[6],
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_sv_pages[0],
    (FtAddress32)&g_menu_sv_pages[1],
    (FtAddress32)&g_menu_sv_pages[2],
    (FtAddress32)&g_menu_fr_pages[23],
    (FtAddress32)&g_menu_fr_pages[22],
    (FtAddress32)&g_menu_fr_pages[20],
    (FtAddress32)&g_menu_fr_pages[18],
    (FtAddress32)&g_menu_fr_pages[17],
    (FtAddress32)&g_menu_fr_pages[16],
    (FtAddress32)&g_menu_fr_pages[15],
    (FtAddress32)&g_menu_fr_pages[19],
    (FtAddress32)&g_menu_fr_pages[14],
    (FtAddress32)&g_menu_fr_pages[10],
    (FtAddress32)&g_menu_fr_pages[11],
    (FtAddress32)&g_menu_fr_pages[12],
    (FtAddress32)&g_menu_fr_pages[13],
    (FtAddress32)&g_menu_fr_pages[7],
    (FtAddress32)&g_menu_fr_pages[8],
    (FtAddress32)&g_menu_fr_pages[9],
    (FtAddress32)&g_menu_fr_pages[21],
    (FtAddress32)&g_menu_fr_pages[3],
    (FtAddress32)&g_menu_fr_pages[4],
    (FtAddress32)&g_menu_fr_pages[5],
    (FtAddress32)&g_menu_fr_pages[6],
    (FtAddress32)&g_menu_language_page,
    (FtAddress32)&g_menu_fr_pages[0],
    (FtAddress32)&g_menu_fr_pages[1],
    (FtAddress32)&g_menu_fr_pages[2]
};

/* Origine : 0x004909E0 g_FtRendererDefaultTransitions. */
int16_t g_render_default_transitions[25][32] = {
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



















































































































































































































































































































































/* Uninitialized menu/input storage (this object's .bss). Their object of
 * origin is not proven: the original interleaves them with other objects'
 * uninitialized data. */
/** Pages de la langue courante, copiées depuis g_menu_language_pages au changement de langue. */
/* Origine : 0x004BE768 g_FtObservedDataBlock_00404A40_004BE768. */
FtAddress32 g_menu_pages[FT_MENU_PAGE_COUNT];

/** Pages de chaque langue (0 anglais à 5 français), recopiées au démarrage depuis g_menu_default_language_pages. */
/* Origine : 0x004BE8C8 g_FtObservedDataBlock_00404A40_004BE8C8. */
FtAddress32 g_menu_language_pages[6][FT_MENU_PAGE_COUNT];

extern FtAddress32 g_menu_screens_by_language[6];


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
extern unsigned char g_menu_fr_track_label_loaded_groups;
extern unsigned char g_menu_en_track_label_loaded_groups;
extern unsigned char g_menu_de_track_label_loaded_groups;
extern unsigned char g_menu_it_track_label_loaded_groups;
extern unsigned char g_menu_es_track_label_loaded_groups;
extern unsigned char g_menu_sv_track_label_loaded_groups;

/* Origine : 0x0054F920 g_FtKeyboardCheatToggleFlags. */
int32_t g_keyboard_cheat_toggle_flags[10];

} /* extern "C" */
