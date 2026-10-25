#ifndef FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H
#define FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H

/* Script player: LI chunk loading, renderer menu state and placements. */

#include "base_types.h"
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

typedef struct FtLi00Record {
    FtAddress32 li00_payload;
    FtAddress32 li01_payload;
    int32_t li01_word_count;
} FtLi00Record;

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
    uint32_t lookup_value_18;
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
    uint32_t primary_lookup_value_18;
    uint32_t secondary_lookup_value_1c;
} FtLi03Record;

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;

#pragma pack(push, 1)
typedef struct FtRenderPlacementRecord {
    FtAddress32 primary_00;
    short x0_04;
    short y0_06;
    unsigned char unknown_08[6];
    FtAddress32 secondary_0e;
    short x1_12;
    short y1_14;
    short table_index_16;
} FtRenderPlacementRecord;
#pragma pack(pop)

typedef struct FtRendererResourcePairForScriptPlayer {
    FtAddress32 primary_00;
    FtAddress32 secondary_04;
} FtRendererResourcePairForScriptPlayer;

typedef void (*FtInputPollHook)(void);
typedef int32_t (FT_STDCALL *FtDestroyWindowProc)(FtAddress32 window);
typedef long (*FtMenuObjectCallback)(long input_index, unsigned char input_value);
typedef void (*FtMenuEntryCallback)(FtAddress32 entry_context, long input_value);

#pragma pack(push, 1)
typedef struct FtRendererEntryDetail {
    uint8_t reserved_00[4];
    FtAddress32 label_04;
    uint8_t reserved_08[12];
    int16_t type_14;
} FtRendererEntryDetail;

typedef struct FtRendererEntry {
    uint8_t reserved_00[0x16];
    FtAddress32 detail_16;
    int16_t forward_available_1A;
} FtRendererEntry;
#pragma pack(pop)

typedef struct FtRendererObject {
    uint32_t reserved_00[2];
    FtAddress32 title_08;
    int32_t entry_count_0C;
    FtAddress32 entries_10;
    int32_t selected_entry_14;
} FtRendererObject;

typedef struct FtRendererTransitionCell {
    int16_t required_selection_plus_one_00;
    int16_t target_02;
} FtRendererTransitionCell;

typedef struct FtRendererTransitionRecord {
    FtRendererTransitionCell slot[16];
} FtRendererTransitionRecord;

typedef void (*FtRendererTransitionCallback)(int32_t, int32_t);

#ifndef FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
#define FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
typedef struct FtFixedScreenPositionPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t field_08;
} FtFixedScreenPositionPartial;
#endif

#pragma pack(push, 1)
typedef struct FtSoftwareResourceDescriptor {
    uint32_t unknown_00;
    int32_t metric_x_04;
    int32_t metric_y_08;
    uint32_t unknown_0c;
    FtAddress32 payload_10;
    int32_t metric_z_14;
    int32_t reserved_18;
    int32_t reserved_1c;
} FtSoftwareResourceDescriptor;
#pragma pack(pop)


/* ---- Globals -------------------------------------------------------- */

extern int32_t g_script_player_memory_arena_index;
extern int32_t g_FtMaxDoubledChunkSizeByOffset4C4C54;
extern int32_t g_app_max_sixfold_li00_chunk_size;
extern FtAddress32 g_app_li00_record_table;
extern FtAddress32 g_app_li02_record_table;
extern FtAddress32 g_app_li03_record_table;
extern FtAddress32 g_app_li00_quarter_scratch_buffer;
extern FtAddress32 g_app_li01_scratch_buffer;
extern uint32_t g_app_li03_secondary_lookup_table[16];
extern FtAddress32 g_app_li00_scratch_buffer;

extern FtRendererResourcePair g_FtRendererResourcePairs4C4CB0[50];
extern FtRendererResourcePair g_FtRendererResourcePairsEnd4C4E40[1];
extern double g_menu_script_step_fraction;
extern FtAddress32 g_menu_script_input_states;
extern int16_t g_FtRendererMode4C4E58;
extern int32_t g_FtInputCounterByOffset4C4E5C;
extern int32_t g_menu_is_first_navigation_frame;
extern int32_t g_FtRendererSelectionBySlot4C4E88[79];
extern char g_menu_text_input[260];
extern int32_t g_FtRendererCurrentEntryIndex4C50CC;
extern FtAddress32 g_menu_root_page;
extern FtAddress32 g_FtObservedDataBlock_00404A40_004C50DC;
extern FtAddress32 g_menu_assignable_keys;
extern FtAddress32 g_menu_screens;
extern FtAddress32 g_menu_transitions;
extern unsigned long g_menu_transition_count;
extern int32_t g_FtSoundQueueEnabledByOffset4C50F4;
extern FtAddress32 g_menu_font_table;
extern unsigned long g_menu_view_scale;
extern unsigned long g_menu_is_coordinate_scaling;
extern unsigned long g_menu_is_entry_selection_kept;
extern FtAddress32 g_FtRendererResourcePairAllocation4C5108[1];
extern long g_menu_transition_index;
extern unsigned char g_FtObservedDescriptorBlock_004C5110[32];
extern int32_t g_menu_is_exit_requested;
extern long g_menu_script_step_index;
extern int32_t g_menu_text_input_length;
extern FtAddress32 g_FtRendererEntryBySlot4C5140[16];
extern double g_menu_script_frame_delta;
extern FtAddress32 g_FtRendererCurrentObject4C5298;
extern int32_t g_FtRendererCurrentSlot4C529C;
extern FtAddress32 g_FtRendererSavedEntryBySlot4C52A0[16];
extern int32_t g_FtRendererSavedSelectionBySlot4C52E0[16];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern FtAddress32 g_FtRendererSavedResourceValue4C5324;
extern int32_t g_FtRendererSavedCurrentSlot4C5328;
extern int32_t g_FtRendererSavedCurrentEntryIndex4C532C;
extern int32_t g_FtRendererSavedSelectionIndex4C5330;
extern int16_t g_FtRendererSavedMode4C5334;
extern long g_menu_is_page_changed;
extern FtAddress32 g_input_state_byte_table_base;
extern uint32_t g_render_unread_hash_table[4];

extern double g_gfx_previous_scaled_renderer_clock;

extern long g_application_clock_milliseconds;
extern uint8_t *g_keyboard_scan_code_names[256];
extern unsigned char g_keyboard_scan_code_to_character[84];
extern uint8_t g_keyboard_key_name_storage[1976]; /* 0x00492AF0; +1720 = default empty title */

extern int32_t g_app_fullscreen_graphics_mode_enabled;
extern int32_t g_graphics_mode_switch_in_progress;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern long g_menu_pending_network_role_selection;
extern int32_t g_game_skip_display_mode_prepass_once;
extern FtAddress32 g_game_main_window;
extern int32_t g_FtNetworkModeByOffset50F9E4;
extern FtCodePtr32 g_FtImportDestroyWindow;

extern unsigned long g_menu_display_width;
extern unsigned long g_menu_display_height;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;

/* ---- External routines ---------------------------------------------- */

extern int32_t ft_platform_create_named_memory_arena(const char *name);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(int32_t arena_index, uint32_t size);
extern int32_t ft_platform_release_named_memory_arena(int32_t arena_index);
/* Operator new / delete of the original C++ runtime (0x004695E0/0x004695F0). */
extern int32_t ft_render_software_renderer_dispatch20(uint32_t a0, uint32_t a1);
extern int32_t ft_render_software_renderer_dispatch1c(
    uint32_t resource,
    FtFixedScreenPositionPartial *position,
    void *transform);
extern void ft_render_initialize_state_record_with128_byte_buffer(void *state);
extern int32_t ft_audio_process_sound_queue(void);
extern int32_t ft_gfx_configure_current_display_mode(void);
extern int32_t ft_app_reset_session_selection_state(FtAddress32 state);
extern int32_t ft_platform_shutdown_direct_input(void);
extern int32_t ft_platform_reinitialize_direct_input(void);
extern int32_t ft_render_initialize_graphics_backend(void);
extern int32_t ft_render_shutdown_graphics_backend(void);
extern int32_t ft_render_graphics_backend_dispatch30(FtAddress32 palette_data);
extern int32_t ft_audio_suspend_sound_system(void);
extern int32_t ft_audio_resume_sound_system(void);
extern int32_t ft_net_initialize_direct_play_state_and_open_configuration_dialog(void);
extern int32_t ft_net_shutdown_direct_play_session(void);
extern void ft_render_lft_text(FtAddress32 object, FtAddress32 table_value, int32_t x, int32_t y);

/* ---- Routines of this unit ------------------------------------------ */

int32_t ft_app_initialize_script_player_from_li_chunks(
    FtLiChunkHeader *first_chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_values);
void BuildLi00RecordTable(FtLiChunkHeader *chunk);
void ft_app_update_maximum_sixfold_li00_chunk_size(FtAddress32 chunk_address);
void ft_app_update_maximum_doubled_chunk_size(FtAddress32 chunk_address);
int32_t ft_app_load_li02_record_table(
    const FtLiChunkHeader *chunk,
    const uint32_t *lookup_table);
int32_t ft_app_load_li03_record_table(
    const FtLiChunkHeader *chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_table);
unsigned long ft_app_build_software_render_command_stream_by_index(long command_index);
int32_t ft_app_release_script_player_memory_arena(void);
int32_t ft_app_initialize_renderer_interaction_state(void);
int ft_app_advance_script_player_frame(void);
long ft_app_submit_script_player_render_placements(void);
int32_t ft_app_release_renderer_resource_pair_table(void);
int32_t SetInputCounterByOffset4C4E5C(int32_t value);
void ft_app_update_and_render_script_player(void);
void ft_app_snapshot_renderer_state(void);
uint8_t ft_app_clear_input_state_byte_if_set(int16_t state_index);
double ft_app_read_renderer_frame_delta(void);
int32_t ft_app_process_sound_queue_if_enabled(void);
int32_t ft_app_move_renderer_selection(int16_t direction);
void ft_app_submit_render_placement_record(FtRenderPlacementRecord *record, FtAddress32 context);
int32_t DrawSoftwareResourceAtPixelPositionByOffset411A50(
    uint32_t resource,
    int32_t x,
    int32_t y);
int32_t ft_app_build_renderer_entry_resource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry);

#endif
