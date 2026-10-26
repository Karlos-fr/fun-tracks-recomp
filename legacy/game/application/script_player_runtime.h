#ifndef FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H
#define FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H

/* Script player: LI chunk loading, renderer menu state and placements. */

#include "base_types.h"
#include "application/menu_object_records.h"
#include "renderer/resource_memory.h"
#include "application/multiplayer_sync.h"
#include "platform/directinput_backend.h"
#include "renderer/configure_current_display_mode.h"
#include "application/directplay.h"
#include "audio/sound_runtime.h"
#include "platform/memory_resource_management.h"
#include "renderer/lft_font.h"
#include "renderer/graphics_dispatch.h"
#include "renderer/sprite_descriptor.h"
#include "application/menu_network_session.h"
#include "renderer/software_render_command_stream.h"
#include <string.h>
#include <stdlib.h>

#undef FT_STDCALL
#define FT_STDCALL __stdcall

/* LI chunk tags ("li00".."li03", "lixx"). */
#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu

/* ---- Types ---------------------------------------------------------- */

typedef struct FtLiChunkHeader {
    uint32_t tag;
    int32_t payload_size;
    uint8_t payload[1];
} FtLiChunkHeader;

/* Enregistrement li00 : FtRenderCommandSourceRecord (renderer/software_render_command_stream.h). */
typedef FtRenderCommandSourceRecord FtLi00Record;

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;

typedef struct FtLi02SourceRecord {
    uint16_t value_00;
    uint16_t value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    int32_t lookup_index_0c;
} FtLi02SourceRecord;

typedef struct FtLi02Record {
    uint32_t value_00;
    uint32_t value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint8_t *lookup_value_18;    /**< Page de texture (table des pages). */
} FtLi02Record;

typedef struct FtLi03SourceRecord {
    int16_t signed_value_00;
    int16_t signed_value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    uint16_t primary_lookup_index_0c;
    uint16_t secondary_lookup_index_0e;
} FtLi03SourceRecord;

typedef struct FtLi03Record {
    int32_t signed_value_00;
    int32_t signed_value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint8_t *primary_lookup_value_18;      /**< Page de texture. */
    uint8_t *secondary_lookup_value_1c;    /**< Table d'ombrage. */
} FtLi03Record;

typedef void (*FtInputPollHook)(void);

#ifndef FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
#define FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
typedef struct FtFixedScreenPositionPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t reserved_08;  /* Jamais écrit par les appels du menu. */
} FtFixedScreenPositionPartial;
#endif



/* ---- Globals -------------------------------------------------------- */

extern int32_t g_script_player_memory_arena_index;
extern int32_t g_app_max_doubled_chunk_size;
extern int32_t g_app_max_sixfold_li00_chunk_size;
extern FtLi00Record *g_app_li00_record_table;
extern FtLi02Record *g_app_li02_record_table;
extern FtLi03Record *g_app_li03_record_table;
extern void **g_app_li00_quarter_scratch_buffer;    /* liste des commandes construites */
extern int32_t *g_app_li01_scratch_buffer;          /* couples de coordonnées (x 16) */
extern uint8_t *g_app_li03_secondary_lookup_table[16];
extern uint32_t *g_app_li00_scratch_buffer;         /* mots des commandes construites */

extern double g_menu_script_step_fraction;
extern int16_t g_menu_player_mode;
extern int32_t g_menu_input_lock_time;
extern int32_t g_menu_is_first_navigation_frame;
extern int32_t g_menu_selection_by_slot[79];
extern char g_menu_text_input[260];
extern int32_t g_menu_active_entry_index;
extern uint32_t g_menu_transition_count;
extern int32_t g_menu_sound_queue_flag_address;
extern uint32_t g_menu_view_scale;
extern uint32_t g_menu_is_coordinate_scaling;
extern uint32_t g_menu_is_entry_selection_kept;
extern int32_t g_menu_transition_index;
extern FtSpriteDescriptor g_menu_page_sprite_descriptor;
extern int32_t g_menu_is_exit_requested;
extern int32_t g_menu_script_step_index;
extern int32_t g_menu_text_input_length;
extern double g_menu_script_frame_delta;
extern int32_t g_menu_active_slot;
extern int32_t g_menu_snapshot_selection_by_slot[16];
extern int32_t g_menu_snapshot_slot;
extern int32_t g_menu_snapshot_entry_index;
extern int32_t g_menu_snapshot_selection_index;
extern int16_t g_menu_snapshot_player_mode;
extern int32_t g_menu_is_page_changed;

extern double g_gfx_previous_scaled_renderer_clock;

extern int32_t g_application_clock_milliseconds;
extern uint8_t *g_keyboard_scan_code_names[256];
extern unsigned char g_keyboard_scan_code_to_character[84];
extern uint8_t g_keyboard_key_name_storage[1720]; /* 0x00492AF0 */

extern int32_t g_app_fullscreen_graphics_mode_enabled;
extern int32_t g_graphics_mode_switch_in_progress;
extern double g_menu_ripple_in_time;
extern uint8_t *g_menu_palette;
extern int32_t g_menu_pending_network_role_selection;
extern int32_t g_game_skip_display_mode_prepass_once;
extern void *g_game_main_window;
extern int32_t g_net_session_mode;

extern uint32_t g_menu_display_width;
extern uint32_t g_menu_display_height;
extern uint8_t *g_render_active_color_lookup_table;
extern uint8_t *g_race_color_lookup_table;

/* ---- External routines ---------------------------------------------- */

/* Operator new / delete of the original C++ runtime (0x004695E0/0x004695F0). */

/* ---- Routines of this unit ------------------------------------------ */

int32_t ft_app_initialize_script_player_from_li_chunks(
    FtLiChunkHeader *first_chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_values);
void ft_app_build_li00_record_table(FtLiChunkHeader *chunk);
void ft_app_update_maximum_sixfold_li00_chunk_size(const FtLiChunkHeader *chunk);
void ft_app_update_maximum_doubled_chunk_size(const FtLiChunkHeader *chunk);
int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *lookup_table);
int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    uint8_t *const *primary_lookup_table,
    uint8_t *const *secondary_lookup_table);
void **ft_app_build_software_render_command_stream_by_index(int32_t command_index);
int32_t ft_app_release_script_player_memory_arena(void);
int32_t ft_app_initialize_renderer_interaction_state(void);
int ft_app_advance_script_player_frame(void);
int32_t ft_app_submit_script_player_render_placements(void);
int32_t ft_app_release_renderer_resource_pair_table(void);
int32_t ft_app_set_menu_input_lock_time(int32_t value);
void ft_app_update_and_render_script_player(void);
void ft_app_snapshot_renderer_state(void);
uint8_t ft_app_clear_input_state_byte_if_set(int16_t state_index);
double ft_app_read_renderer_frame_delta(void);
int32_t ft_app_process_sound_queue_if_enabled(void);
int32_t ft_app_move_renderer_selection(int16_t direction);
void ft_app_submit_render_placement_record(const FtMenuTextElement *element,
                                           const FtSoftwareRendererResourceHandle *resource);
int32_t ft_app_draw_page_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y);
int32_t ft_app_build_renderer_entry_resource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry);

#endif
