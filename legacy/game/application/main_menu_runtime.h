#ifndef FUNTRACKS_MAIN_MENU_RUNTIME_H
#define FUNTRACKS_MAIN_MENU_RUNTIME_H
/* Shared declarations of the three original main-menu files (0x00404A40-0x0040C926):
 * process_main_menu_input_and_state.c, update_and_render_main_menu.c and
 * render_main_menu_screen.c. */
#include "base_types.h"
#include "application/menu_network_session.h"
#include "renderer/cdp_types.h"
#include "renderer/software_render_parameters.h"
#include "application/record_bank_initialization.h"
#include "application/menu_object_records.h"
int ft_app_process_main_menu_input_and_state(unsigned char input_code, signed char command);
void ft_app_process_keyboard_cheat_codes(void);
void ft_app_update_and_render_main_menu(void);
int32_t ft_app_draw_software_resource_at_pixel_position(uint32_t resource, int32_t x, int32_t y);
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(uint32_t resource, int32_t x, int32_t y, float scale, float angle);
void ft_app_render_main_menu_screen(void);
void ft_app_render_race_results(void);
char *ft_app_format_duration_for_race_results(double elapsed_seconds);
void ft_app_render_menu_world_object_preview(long object_key, long angle_delta, double preview_scale, long x_offset, long y_offset);
void ft_app_advance_and_submit_software_render_frame(void);
void ft_app_initialize_input_defaults(void);
extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE8C8[600];
/* File reads and default initialization cover this complete serialized block.
 * Individual fields remain byte views: this is not a recovered full schema. */
typedef struct FtInputDefaultsSerializedBlock {
    unsigned char bytes[1431];
} FtInputDefaultsSerializedBlock;
#endif

#ifndef FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
#define FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
typedef struct FtFixedScreenPositionPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t field_08;
} FtFixedScreenPositionPartial;
#endif

#ifndef FUNTRACKS_FT_SOFTWARE_RENDER_TRANSFORM_DEFINED
#define FUNTRACKS_FT_SOFTWARE_RENDER_TRANSFORM_DEFINED
typedef struct FtSoftwareRenderTransform {
    float scale_00;
    float angle_04;
} FtSoftwareRenderTransform;
#endif

#ifndef FUNTRACKS_FT_CHEAT_TARGET_RECORD_DEFINED
#define FUNTRACKS_FT_CHEAT_TARGET_RECORD_DEFINED
typedef struct FtCheatTargetRecord {
    uint8_t unknown_00[16];
    FtAddress32 target_state_10;
} FtCheatTargetRecord;
#endif

#ifndef FUNTRACKS_FT_CHEAT_TARGET_STATE_DEFINED
#define FUNTRACKS_FT_CHEAT_TARGET_STATE_DEFINED
typedef struct FtCheatTargetState {
    uint8_t unknown_00[8];
    int32_t selection_08;
} FtCheatTargetState;
#endif

#ifndef FUNTRACKS_FT_RENDER_SEQUENCE_RECORD_DEFINED
#define FUNTRACKS_FT_RENDER_SEQUENCE_RECORD_DEFINED
typedef struct FtRenderSequenceRecord {
    int32_t first_command_index;
    int32_t frame_count;
    int32_t unknown_08;
} FtRenderSequenceRecord;
#endif

#ifndef FUNTRACKS_FT_DISPLAY_DIMENSIONS_DEFINED
#define FUNTRACKS_FT_DISPLAY_DIMENSIONS_DEFINED
typedef struct FtDisplayDimensions {
    uint32_t width;
    uint32_t height;
} FtDisplayDimensions;
#endif

#ifndef FUNTRACKS_FT_SOFTWARE_RENDER_STATE_DEFINED
#define FUNTRACKS_FT_SOFTWARE_RENDER_STATE_DEFINED
typedef struct FtSoftwareRenderState {
    FtAddress32 command_stream;
    FtAddress32 workspace_a;
    FtAddress32 workspace_b;
    FtAddress32 level_shadow_data;
    int32_t viewport_left;
    int32_t viewport_top;
    int32_t viewport_right;
    int32_t viewport_bottom;
} FtSoftwareRenderState;

#endif

/* Phase-local typed views refer to the same existing storage. They introduce
 * neither definitions nor new owners; their byte widths come from the old C. */

#ifndef FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#define FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#pragma pack(push, 1)
typedef struct FtExclusionLocals {
    volatile int count;
    signed char indices[4];
} FtExclusionLocals;
#pragma pack(pop)
#endif

#ifndef FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
#define FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
typedef union FtMenuUpdateScratch {
    double scale;
    long preview_keys[4];
    long participant_positions[72];
} FtMenuUpdateScratch;
#endif

#if (!0 || 0)  && !defined(FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES)
#define FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES
typedef int (*FtConfigureTargetFn)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
typedef int (*FtMeasureTextFn)(const char *, long);
typedef int (*FtDrawBoxFn)(long, long, long, long, long);
typedef int (*FtCopyTargetFn)(unsigned long, unsigned long);
typedef int (*FtDrawTextFn)(const char *, long, long, long);
#endif

#ifndef FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
#define FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
typedef struct FtMenuDisplayDimensions {
    long width;  /* 0x00 */
    long height; /* 0x04 */
} FtMenuDisplayDimensions;
#endif

#ifndef FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED
#define FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED
typedef struct FtMenuPreviewRenderState {
    FtAddress32 world_record_pool; /* 0x00 */
    FtAddress32 workspace_a;       /* 0x04 */
    FtAddress32 workspace_b;       /* 0x08 */
    FtAddress32 level_shadow_data; /* 0x0c */
    long viewport_left;            /* 0x10 */
    long viewport_top;             /* 0x14 */
    long viewport_right;           /* 0x18 */
    long viewport_bottom;          /* 0x1c */
} FtMenuPreviewRenderState;

#endif

#if !0 && !defined(FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS)
#define FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS
/* Shared storage remains in its owning subsystem. Observed interior views
 * resolve to the existing storage through the documented COFF aliases. */
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_net_active_direct_play_player_count;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern int32_t g_application_clock_milliseconds;
extern int32_t g_FtCheatIndexCountByOffset4BE858;
extern int32_t g_FtCheatIndexOrderByOffset4BE6E0[11];
extern int32_t g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern int32_t g_FtCheatStateDirtyFlagByOffset4BE58C;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
/* Raw owner storage; FtDisplayDimensions provides the established 8-byte view. */
extern uint8_t g_display_dimensions[24];
extern uint32_t g_FtDisplayModeIndexByOffset4BE730;
extern double g_frame_delta_time;
extern double g_FtInputRateBField4BE8A0;
extern FtAddress32 g_input_state_byte_table_base;
extern int32_t g_FtNetworkModeByOffset50F9E4;
extern uint8_t g_FtObservedAbsoluteData_004BA9E8[264];
extern double g_menu_intro_frame_time;
extern long g_menu_page_entry_frame_count;
extern long g_menu_intro_frame_index;
extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern long g_menu_network_ready_state;
extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;
extern FtAddress32 g_menu_blend_palette;
extern long g_menu_selector_spin_time;
extern uint8_t g_menu_resource_descriptor[32];
extern FtAddress32 g_menu_car_select_sprite;
extern FtAddress32 g_menu_track_sprites;
extern FtAddress32 g_menu_credits_first_sprite;
extern long g_menu_is_settings_saved;
extern FtAddress32 g_menu_credits_second_sprite;
extern long g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern long g_menu_voice_first_handle;
extern long g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern long g_menu_applied_cd_volume;
extern long g_menu_is_loaded;
extern long g_menu_is_track_picture_dirty;
extern FtAddress32 g_menu_title_sprite;
extern long g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern long g_menu_is_key_conflict_shown;
extern double g_menu_preview_phase;
extern long g_menu_car_mesh_file_size;
extern uint8_t g_FtObservedAbsoluteData_004C5336[4];
extern uint8_t g_FtObservedAbsoluteData_00563C58[8];
extern uint8_t g_FtObservedByteLookup_0047DC68[256];
extern uint8_t g_FtObservedByteLookup_0047DD68[256];
extern uint8_t g_FtObservedDataBlock_00404A40_004BE768[100];
extern uint8_t g_FtObservedInitializedBlock_0047E4D8[128];
extern int32_t g_menu_renderer_offsets[8];
extern uint8_t g_FtOpaqueZeroFillRegion_004BE7D0[48];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern unsigned short g_FtRendererSavedMode4C5334;
extern uint32_t g_app_shutdown_renderer_handles[4];
extern unsigned char * g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_software_render_shared_workspace;
extern int32_t g_app_system_font_handles[8];
/* Screen, result formatting and render-state dependencies. Definitions remain
 * in the single storage owners recorded by reconstruction/units/main_menu_runtime.json. */
extern char g_race_result_time_text_buffer[32];
extern FtAddress32 g_keyboard_cheat_code_table[7];
extern int32_t g_keyboard_cheat_toggle_flags[10];
extern int32_t g_FtRendererClipMaximumXFixed;
extern int32_t g_render_sequence_record_index;
extern FtAddress32 g_render_sequence_record_table;
extern int32_t g_render_sequence_frame_index;
extern int32_t g_render_sequence_record_table_byte_size;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern int g_FtRendererSavedCurrentEntryIndex4C532C;
extern long g_menu_resource_page_command_seen;
extern uint8_t g_FtObservedDataBlock_00404A40_004C50E4[16];
extern uint8_t g_FtObservedDataBlock_00404A40_004BEB20[24];
extern uint8_t g_FtObservedAbsoluteData_0047DC60[4];
extern int g_FtMenuFramebufferClearField1;
extern FtCdpDecoder g_menu_intro_decoder;
extern unsigned char g_keyboard_scan_code_names[];
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern void (__cdecl *g_render_default_transition_callbacks[5])(long unused, unsigned char code);
extern uint8_t g_render_default_auxiliary_table[256];
extern int16_t g_render_default_transitions[25][32];
extern FtAddress32 g_world_record_pool_base;
extern FtAddress32 g_menu_world_object_records;
extern FtAddress32 g_game_main_render_state_address;
extern FtAddress32 g_world_dword_pool1500;

int ft_app_initialize_track_label_record_banks(void);
#endif
