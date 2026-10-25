/* Isolated declaration order preserves the proven O2 code generation.
 * Both contexts use the single bodies in race_presentation.c. */
#ifndef FUNTRACKS_RACE_PRESENTATION_H
#define FUNTRACKS_RACE_PRESENTATION_H

#include "base_types.h"
#include "math/game_math.h"
#include "renderer/software_render_parameters.h"
#include "simulation/car.h"

/* Proven partial views; functional grouping does not prove an object boundary. */
#pragma pack(push, 4)


typedef struct FtCarSoundReferencePartial {
    float position_00, field_04, position_08, field_0c, field_10;
} FtCarSoundReferencePartial;

typedef struct FtRaceFrameParticipantPartial {
    unsigned char unknown_000[0x2c];
    long viewport_left_2c;
    long viewport_top_30;
    long viewport_right_34;
    long viewport_bottom_38;
    unsigned char unknown_03c[0x4c - 0x3c];
} FtRaceFrameParticipantPartial;

#pragma pack(pop)


typedef struct FtRaceParticipantRenderRegion {
    unsigned char unknown_00[0x2c];
    long left_2c;
    long top_30;
    long right_34;
    long bottom_38;
    unsigned char unknown_3c[0x10];
} FtRaceParticipantRenderRegion;


typedef struct FtHeightBox { int32_t value; } FtHeightBox;

enum {
    FT_PROMPT_PROMPT_RESTART = 2,
    FT_PROMPT_PROMPT_QUIT = 1,
    FT_PROMPT_PROMPT_TEXT_STRIDE = 30,
    FT_PROMPT_FONT_SLOT_STRIDE = 0x640,
    FT_PROMPT_OVERLAY_WIDTH = 320,
    FT_PROMPT_OVERLAY_HEIGHT = 100,
    FT_PROMPT_OVERLAY_BUFFER_OFFSET = 0x25800
};

#pragma pack(push,1)


typedef struct FtResultsLocals {
    long position_x;                 /* pair passed to renderer; do not address before local */
    long position_y;              /* physical frame slot immediately after position_x */
    unsigned char unknown04[8];
    long car_map[8];
    char swap_name[8];
    char message[52];
    long scores[8];
    char retry_text[40];
    char quit_text[40];
} FtResultsLocals;

#pragma pack(pop)


typedef signed long I32;

typedef unsigned long U32;

typedef unsigned char U8;

typedef struct Car { U8 prefix[0x3a0]; I32 rank; U8 tail[0x484c-0x3a4]; } Car;

typedef struct Font { I32 loaded; I32 alignment; U8 rest[0x640-8]; } Font;

#pragma pack(push, 4)


typedef struct FtDebugTelemetryCarState {
    /* Byte storage stays opaque; only double slots +0x118/+0x120/+0x128 are read.
     * This array view keeps the original MSVC register choice for the subtraction. */
    union {
        unsigned char bytes[0x130];
        double double_slots[0x130 / sizeof(double)];
    } telemetry_storage;
    unsigned char unknown_130[0x364 - 0x130];
    long race_value_364;             /* +0x0364 */
    unsigned char unknown_368[0x4DAC - 0x368];
    long old_road_number_4dac;       /* +0x4DAC */
} FtDebugTelemetryCarState;

#pragma pack(pop)


#pragma pack(push, 4)


typedef struct FtDebugTelemetryParticipant {
    unsigned char unknown_00[4];
    long field_04;                  /* +0x04 */
    unsigned char unknown_08[0x50 - 0x08];
    long field_50;                  /* +0x50 */
} FtDebugTelemetryParticipant;

#pragma pack(pop)


#pragma pack(push, 4)


typedef struct FtCarAuxiliaryState40960 {
    unsigned char pad_000[0x38];
    double field_38;              /* 0x38 */
} FtCarAuxiliaryState40960;

typedef struct FtRaceParticipant40960 {
    unsigned char pad_00[0x2c];
    long field_2c;                /* 0x2c */
    long field_30;                /* 0x30 */
    long field_34;                /* 0x34 */
    long field_38;                /* 0x38 */
} FtRaceParticipant40960;

typedef struct FtRaceRenderConfiguration40960 {
    unsigned char pad_00[0x14];
    long field_14;                /* 0x14 */
    long field_18;                /* 0x18 */
    long field_1c;                /* 0x1c */
    long field_20;                /* 0x20 */
    long field_24;                /* 0x24 */
    long field_28;                /* 0x28 */
    long field_2c;                /* 0x2c */
    long field_30;                /* 0x30 */
} FtRaceRenderConfiguration40960;

typedef struct FtCarState40960 {
    unsigned char pad_000[0x288];
    double field_288;             /* 0x288 */
    double field_290;             /* 0x290 */
} FtCarState40960;

typedef struct FtCarMotion40960 {
    unsigned char pad_000[0x98];
    double field_098;             /* 0x98 */
} FtCarMotion40960;

typedef struct FtSoftwareRenderState40960 {
    FtAddress32 field_00;         /* 0x00 */
    FtAddress32 field_04;         /* 0x04 */
    FtAddress32 field_08;         /* 0x08 */
    FtAddress32 field_0c;         /* 0x0c */
    FtAddress32 field_10;         /* 0x10 */
    FtAddress32 field_14;         /* 0x14 */
    FtAddress32 field_18;         /* 0x18 */
    FtAddress32 field_1c;         /* 0x1c */
} FtSoftwareRenderState40960;

typedef struct FtRenderCommandPayload40960 {
    long field_00;                /* 0x00 */
    long field_04;                /* 0x04 */
    long field_08;                /* 0x08 */
    long field_0c;                /* 0x0c */
    long field_10;                /* 0x10 */
    long field_14;                /* 0x14 */
    long field_18;                /* 0x18 */
    long field_1c;                /* 0x1c */
    long field_20;                /* 0x20 */
    long field_24;                /* 0x24 */
    long field_28;                /* 0x28 */
    long field_2c;                /* 0x2c */
} FtRenderCommandPayload40960;

#pragma pack(pop)


typedef struct FtTimedMessageSlot {
    long active;
    char text[100];
    long lifetime;
    long display_parameter;
    long age;
    long target_index;
} FtTimedMessageSlot;


enum {
    FT_MESSAGE_RENDER_TIMED_MESSAGE_COUNT = 5,
    FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE = 0x78,
    FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE = 0x4C,
    FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE = 0x640
};

typedef struct FtTimedMessageRenderSlot {
    int32_t active_00;
    char text_04[100];
    int32_t lifetime_68;
    int32_t blink_half_period_6c;
    int32_t age_70;
    int32_t target_participant_74;
} FtTimedMessageRenderSlot;


typedef struct FtTimedMessageParticipantView {
    uint8_t unknown_00[0x2C];
    int32_t left_2c;
    uint8_t unknown_30[0x34 - 0x30];
    int32_t right_34;
    int32_t top_38;
    uint8_t unknown_3c[FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE - 0x3C];
} FtTimedMessageParticipantView;


extern int32_t g_game_paused;
/* Existing declaration order preserves the observed-car CMPs in MSVC 4.2. */
extern long g_FtCdTrackSelectionByOffset527F6C;
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern FtCarSoundReferencePartial g_car_sound_track_references[21];
extern uint8_t g_FtObservedAbsoluteData_00525E18[40];
extern int32_t g_race_render_configuration_group;
extern uint8_t g_FtObservedAbsoluteData_00527F40[44];
extern double g_ghost_frame_time;
extern int32_t g_keyboard_cheat_toggle_flags[10];
extern uint32_t g_app_shutdown_renderer_handles[4];
extern double g_dynamic_world_object_distance_gate_value;
extern uint8_t g_FtObservedAbsoluteData_0054F9D8[12];
extern FtAddress32 g_world_object_component_table;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern int32_t g_app_selected_track_index;
extern FtAddress32 g_race_participant_base;
extern unsigned long g_frame_width;
extern int32_t g_FtRaceModeByOffset55306C;
extern uint8_t g_FtObservedAbsoluteData_00553098[12];
extern int32_t g_FtRaceSetupStateByOffset5530A8;
extern double g_dynamic_world_reference_position0;
extern int32_t g_dynamic_world_object_distance_gate_flag;
extern double g_dynamic_world_reference_position1;
extern double g_dynamic_world_reference_position2;
extern uint8_t g_FtObservedAbsoluteData_00553780[12];
extern FtAddress32 g_level_shadow_data;
extern unsigned char g_FtObservedAbsoluteData_00563BEC[4];
extern unsigned long g_frame_height;
extern uint8_t g_FtObservedAbsoluteData_00563C14[8];
extern uint8_t g_FtObservedAbsoluteData_00563C40[8];
extern uint8_t g_FtObservedAbsoluteData_00563C48[8];
extern uint8_t g_FtObservedAbsoluteData_00563C50[8];
extern uint8_t g_FtObservedAbsoluteData_00563C58[8];
extern int32_t g_app_simulation_threshold_reached;
extern int32_t g_car_sound_reference_variant;
extern uint8_t g_FtObservedAbsoluteData_00563D8C[4];
extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_car_auxiliary_state_base;
extern FtAddress32 g_car_state_base;
extern uint8_t g_FtObservedAbsoluteData_0058A434[8];
extern int32_t g_app_observed_car_index;
extern double g_car_physics_accumulator0;
extern double g_car_physics_accumulator2;
extern FtAddress32 g_world_record_pool_base;
extern uint8_t g_FtObservedAbsoluteData_005C53A8[4];
extern FtAddress32 g_world_renderer_state;
extern char g_track_region_name[128];
extern long g_app_observed_car_switch_delay;
extern int32_t g_sim_active_car_count;
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern double g_D2;
extern double g_DHalf;
extern double g_DThreeQuarters;
extern char g_app_localized_pause_menu_texts[6][7][30];
extern unsigned long g_FtColorLookupTableByOffset525E64;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceModeByOffset552F10;
extern long g_FtRaceParticipantCountByOffset552F28;
extern long g_app_system_font_handles[8];
extern long g_FtPauseMenuSelectionByOffset563C04;
extern unsigned long g_FtRaceLargeWorkBufferByOffset563D40;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern unsigned long g_FtRendererStateByOffset568C34;
extern unsigned long g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern char g_app_quit_prompt_text_by_language[180];
extern char g_app_restart_prompt_text_by_language[180];
extern int32_t g_ui_confirmation_prompt_mode;
extern int32_t g_FtRaceParticipantProcessingCountByOffset553280;
extern uint8_t g_FtObservedAbsoluteData_00553070[12];
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern long g_game_mode7_confirm_enabled;
extern uint8_t g_FtObservedAbsoluteData_005A20E0[4];
extern uint8_t g_FtObservedAbsoluteData_00563D00[32];
extern uint8_t g_FtObservedAbsoluteData_0055303C[40];
extern long g_PerCarRecordProcessed[];
extern uint8_t g_FtObservedAbsoluteData_00525E68[44];
extern uint8_t g_FtObservedInitializedBlock_004929F8[232];
extern long g_ChampionshipThresholdA[6];
extern long g_ChampionshipThresholdB[6];
extern uint8_t g_FtObservedAbsoluteData_00525E44[4];
extern uint8_t g_FtObservedAbsoluteData_0058A450[16];
extern char g_FtString00495450[184];
extern char g_FtString00495508[184];
extern char g_FtString004955C0[184];
extern char g_FtString00495F50[600];
extern char g_FtString004961A8[600];
extern char g_FtString00495788[184];
extern char g_FtString00495678[272];
extern char g_app_press_return_to_continue_text[6][50];
extern char g_FtString00496928[96];
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
extern char g_FtString00496400[6][2][50];
extern int32_t g_race_render_configuration_index_table[25];
extern char g_FtString00496988[6][7][35];
extern char g_FtString00496658[6][4][30];
extern char g_app_gold_statue_requirement_line1[6][2][35];
extern char g_app_try_league_message_format[240];
extern uint8_t g_FtObservedAbsoluteData_0054F974[8];
extern uint8_t g_FtObservedAbsoluteData_0054F9D0[4];
extern uint8_t g_FtObservedAbsoluteData_00563E08[8];
extern double g_race_elapsed_seconds;
extern long g_app_current_frame_rate;
extern uint8_t g_FtObservedAbsoluteData_00494990[12];
extern long g_app_recording_overlay_enabled;
extern FtAddress32 g_sim_ignition_bitmap_font_data;
extern long g_sim_opponent_configuration_index;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_race_render_configuration_index;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_sim_active_race_render_configuration;
extern FtAddress32 g_render_command_write_cursor;
extern double g_app_simulation_frame_delta;
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern unsigned char g_FtObservedAbsoluteData_00563D94[4];
extern unsigned char g_FtObservedAbsoluteData_005531C0[16];
extern unsigned char g_FtObservedAbsoluteData_00563C30[12];
extern unsigned char g_FtObservedAbsoluteData_00563D70[8];
extern unsigned char g_FtObservedAbsoluteData_005285E0[536];
extern unsigned char g_FtOpaqueZeroFillRegion_005A2070[80];
extern unsigned char g_FtOpaqueZeroFillRegion_00552D90[176];
extern FtAddress32 g_app_timed_message_slots_address;
extern int32_t g_race_display_mode_code;
extern FtAddress32 g_app_timed_message_slots_address;
extern char g_race_result_time_text_buffer[32];
extern char g_race_time_text_buffer[32];
extern FtAddress32 g_car_motion_base;
extern int32_t g_car_coordinate_debug_overlay_enabled;

extern void ft_scene_render_current_world_scene(void);
int ft_app_process_software_render_command_stream(void *state);
extern long ft_scene_insert_world_spatial_object(void *object);
extern long ft_scene_remove_world_spatial_object(void *object);
extern long ft_render_software_renderer_dispatch1c(unsigned long resource, long *position, void *extra);
extern void ft_app_save_ghost_car_recording(void);
extern double asin(double value);
extern double cos(double value);
extern int sprintf(char *destination, const char *format, ...);
extern long ft_render_configure_software_render_target(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern long ft_render_measure_lft_text_width(const char *text, long font);
extern void ft_gfx_append_region_node(
    long x, long row, long width, long unknown, long selected);
extern void ft_gfx_render_region_node_chain_to_buffer(FtAddress32 target, long stride);
extern void ft_gfx_reset_region_node_chain(void);
extern long ft_render_lft_text(const char *text, long font, long x, long y);
extern void ft_gfx_composite_indexed_rect_with_lookup(FtAddress32 source, long source_x, long source_y, long width, long height, FtAddress32 destination, long destination_x, long destination_y, FtAddress32 lookup, long source_stride, long destination_stride);
extern long ft_gfx_configure_race_graphics_mode(void);
extern long ft_render_software_renderer_dispatch14(unsigned long left, unsigned long top, unsigned long right, unsigned long bottom);
extern long ft_audio_play_cd_audio_track(long track_number);
extern double sin(double);
extern void ft_sim_draw_bitmap_font_text_to_8bit_surface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
extern long ft_sound_start_positional_sound(long,long,long,long,long,long,long,float,float);

void ft_app_render_race_frame(double delta);
long ft_app_update_observed_car_selection(void);
void ft_app_mirror_race_participant_framebuffer_region(long participant_index);
void ft_app_apply_framebuffer_warp_blend(int32_t amount);
void ft_app_render_pause_menu_overlay(void);
void ft_app_render_confirmation_prompt_overlay(void);
long ft_app_update_race_results_presentation(void);
void __cdecl ft_app_render_race_results_screen(void);
void ft_app_render_debug_telemetry(void);
void ft_app_draw_car_coordinate_debug_overlay(void);
void ft_app_render_race_hud_status(long car_index, void *effect_context);
char *ft_app_format_race_time(double elapsed_seconds);
void ft_app_update_race_hud_and_car_viewport_effects(long car_index, void *unused_context);
long ft_app_add_timed_message(
    const char *text,
    long lifetime,
    long display_parameter,
    long target_index);
void ft_app_update_timed_message_slot_lifetimes(void);
void ft_app_render_timed_messages(void);

#endif

/* Championship threshold table at 0x005A2070, [tier][slot]; the two tiers
 * are also visible above as g_ChampionshipThresholdA/B.  Declared last on
 * purpose: moving this name earlier changes the register allocation of
 * ft_app_format_race_time (0x004408E0) and makes it non-exact. */

