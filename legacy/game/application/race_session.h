#ifndef FUNTRACKS_RACE_SESSION_H
#define FUNTRACKS_RACE_SESSION_H

#include "base_types.h"
#include "math/game_math.h"
#include "simulation/car.h"

void ft_app_select_race_render_configuration(void);
void ft_app_apply_race_renderer_resource_set(void);
void ft_app_reset_race_timing_state(void);
void ft_app_initialize_game_audio_assets(void);
void ft_app_initialize_race_session_state(void);
void ft_app_rebuild_special_level_mesh_records(void);
void ft_app_initialize_800x405_byte_band_lookup(void);
void ft_app_load_ghost_car_recording(void);
void ft_app_reload_session_resources(void);
void ReleaseRendererSessionResourcesByOffset420980(void);

typedef struct FtPlacementMeshRecord {
    uint32_t unknown_00;
    uint32_t mesh_index;
    int32_t type;
    uint32_t unknown_0c[2];
} FtPlacementMeshRecord;

typedef struct FtPlacementMeshRecordTable {
    int32_t count;
    FtPlacementMeshRecord records[1];
} FtPlacementMeshRecordTable;


extern long g_race_render_configuration_preset0[8];
extern long g_race_render_configuration_preset1[8];
extern long g_race_render_configuration_preset2[8];
extern long g_race_render_configuration_group;
extern long g_FtRaceModeByOffset55306C;
extern long g_race_display_mode_code;
extern long g_race_render_configuration_index_table[];
extern FtAddress32 g_sim_active_race_render_configuration;
extern long g_race_render_configuration_index;
extern void ft_app_select_race_render_configuration(void);
extern long ft_render_software_renderer_dispatch20(void *descriptor, unsigned long current_handle);
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern long *g_FtObservedAbsoluteData_00563D94;
extern FtAddress32 g_FtObservedAbsoluteData_00553780;
extern long g_FtObservedAbsoluteData_00563BF8;
extern unsigned char g_FtObservedAbsoluteData_005285E0[536];
extern unsigned char g_FtObservedAbsoluteData_004974D8[];
extern unsigned char g_FtObservedAbsoluteData_00497718[];
extern unsigned char g_FtObservedAbsoluteData_00497958[];
extern unsigned char g_FtObservedAbsoluteData_00497C08[];
extern unsigned char g_FtObservedAbsoluteData_00497C78[];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern FtAddress32 g_app_system_graphics_data;
extern FtAddress32 g_app_system_graphics2_data;
extern FtAddress32 g_app_pokal_pic_data;
extern long g_race_clock_baseline_milliseconds;
extern double g_sim_current_lap_record_time;
/* Keep this order with g_sim_active_car_count for the elimination loop CMP. */
extern long g_app_observed_car_index;
/* MSVC 4.2 uses this declaration order for the ghost-save comparison. */
extern unsigned char g_FtObservedAbsoluteData_005A20E0[4];
extern FtAddress32 g_car_state_base;
extern long g_application_clock_milliseconds;
extern unsigned long g_FtArenaAllocatedByteCountByOffset494960;
extern long g_game_paused;
extern long g_sim_active_car_count;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern double g_ghost_frame_time;
extern long g_app_pending_multiplayer_event_code;
extern char g_track_region_name[128];
extern FtAddress32 g_race_participant_base;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern long g_FtRaceSetupStateByOffset5530A8;
extern long g_ghost_recording_buffer_full;
extern long g_race_frame_counter;
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern long g_race_timing_state;
extern long g_FtPauseMenuSelectionByOffset563C04;
extern long g_app_simulation_threshold_reached;
extern FtAddress32 g_ghost_frame_buffer;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern long g_ui_confirmation_prompt_mode;
extern long g_participant_quit_handled[8];
extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_FtObservedAbsoluteData_00525E18[24];
extern unsigned char g_FtObservedAbsoluteData_00527F40[44];
extern unsigned char g_FtObservedAbsoluteData_005285C4[16];
extern unsigned char g_FtObservedAbsoluteData_0054F948[8];
extern unsigned char g_FtObservedAbsoluteData_0054F974[8];
extern unsigned char g_FtObservedAbsoluteData_0054F988[4];
extern unsigned char g_FtObservedAbsoluteData_0054F9A0[8];
extern unsigned char g_FtObservedAbsoluteData_0054F9D0[4];
extern unsigned char g_FtObservedAbsoluteData_00553070[12];
extern unsigned char g_FtObservedAbsoluteData_005531B8[4];
extern unsigned char g_FtObservedAbsoluteData_005531C0[16];
extern unsigned char g_FtObservedAbsoluteData_00563BD0[8];
extern unsigned char g_FtObservedAbsoluteData_00563C30[12];
extern unsigned char g_FtObservedAbsoluteData_00563C64[12];
extern unsigned char g_FtObservedAbsoluteData_00563D00[32];
extern unsigned char g_FtObservedAbsoluteData_00563D44[16];
extern unsigned char g_FtObservedAbsoluteData_00563E08[8];
extern long g_app_selected_track_index;
extern unsigned char g_FtOpaqueZeroFillRegion_005A2070[80];
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena_index, unsigned long size);
extern void ft_app_fatal_out_of_memory(void);
extern void ft_app_release_nested_allocation_record_table(void);
extern void ft_app_build_nested_allocation_record_from_level_mesh(
    unsigned int *mesh_record,
    int mode);
extern unsigned long *g_level_mesh_data;
extern FtAddress32 g_sim_animated_object_count_pointer;
extern int sprintf(char *destination, const char *format, ...);
#include <stdlib.h>
extern int ft_audio_initialize_sound_system(void *configuration);
extern int ft_audio_load_sound_resource_directory_slot(const char *path, int bank, int slot);
extern FtAddress32 ft_file_load_file_into_tracked_allocation(const char *path);
extern int ft_audio_initialize_default_sound_request(void *request);
extern int ft_audio_set_sound_output_level(long level);
extern long ft_sound_start_positional_sound(
    long kind,
    long index,
    long flag,
    long unknown_negative,
    long level,
    long range,
    long zero,
    float x,
    float y);
extern long ft_platform_release_tracked_allocation(unsigned long mode, FtAddress32 block);
extern char g_car_asset_directory_name[32];
extern char g_FtString00494A50[11][9];
extern char *g_FtString00494AB4;
extern char g_FtString00497270[32];
extern unsigned char g_FtObservedAbsoluteData_00527F20[4];
extern unsigned char g_FtObservedAbsoluteData_0054F958[8];
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern unsigned char g_FtObservedAbsoluteData_005530D0[10];
extern unsigned char g_FtObservedAbsoluteData_005532D0[28];
extern long g_PerCarRecordProcessed[8]; /* 0x00553010 */
extern unsigned char g_FtObservedAbsoluteData_0058A434[8];
extern unsigned char g_FtObservedAbsoluteData_0058C8A8[4];
extern char g_track_directory_prefix[64];
extern int sprintf(char *buffer, const char *format, ...);
extern int ft_diag_debug_log(const char *format, ...);
extern FtAddress32 ft_platform_create_named_memory_arena(const char *name);
extern int ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
extern long ft_platform_release_named_memory_arena(long arena_index);
extern long ft_scene_allocate_world_spatial_object(
    void *owner_transform,
    void *mesh_bounds,
    long user,
    long field_1e,
    long field_20,
    long radius,
    long field_24);
extern unsigned char g_FtObservedAbsoluteData_00525E44[4];
extern char g_track_level_name[12];
extern unsigned char g_FtObservedAbsoluteData_0058A450[16];
extern long g_ghost_playback_car_index;
extern FtAddress32 g_ghost_object_transforms;
extern FtAddress32 g_car_mesh_asset_table_anchor;
extern FtAddress32 g_ghost_wheel_mesh_table_anchor[44];
extern unsigned char g_FtObservedAbsoluteData_00553300[176];
extern unsigned char g_FtObservedAbsoluteData_005533B0[176];
extern uint8_t g_FtObservedAbsoluteData_00525E68[44];
extern unsigned char g_FtOpaqueZeroFillRegion_00525E98[8328];
extern long g_ghost_body_mesh_vertex_count[2000];
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern FtAddress32 g_gfx_byte_band_lookup_arena_index;
extern long ft_render_graphics_backend_dispatch30(unsigned long state_address);
extern long ft_gfx_present_frame(void);
extern long ft_audio_stop_cd_audio_playback(void);
extern void ft_track_release_loaded_srf_buffer(void);
extern void ReleaseRendererSessionResourcesByOffset420980(void);
extern long ft_track_release_five_global_work_allocations(void);
extern void ft_scene_shutdown_world_memory_pools(void);
extern long ft_audio_shutdown_sound_system(void);
extern void ft_app_save_fun_win_btz_state(void);
extern long ft_platform_release_tracked_allocation(
    unsigned long arena_index,
    FtAddress32 allocation);
extern long ft_render_release_lft_font(long font_index);
extern long ft_file_write_exact_file_contents(
    const char *file_name,
    void *destination,
    long byte_count);
extern unsigned char g_graphics_backend_config_block[768];
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern long g_FtRaceModeByOffset552F10;
extern FtAddress32 g_frame_buffer;


/* Session control, persistence and simulation views. */
enum {
    FT_TRACK_RECORD_STRIDE = 0x78,
    FT_CAR_TRACK_RECORD_OFFSET = 0x3A4,
    FT_CAR_LAP_RECORD_OFFSET = 0x3B4,
    FT_CAR_LAP_ONE_OFFSET = 0x3BC,
    FT_CAR_LAP_TWO_OFFSET = 0x3C4,
    FT_CAR_LAP_THREE_OFFSET = 0x3CC
};

extern long ft_audio_close_cd_audio_device(void);

extern int32_t ft_platform_shutdown_joystick_input(void);

extern int32_t ft_diag_shutdown_debug_log(void);

extern int32_t g_frame_rate_sample_total;

extern int32_t g_frame_rate_sample_count;

extern uint32_t g_app_shutdown_renderer_handles[4];

extern uint32_t g_app_additional_shutdown_renderer_handle;

extern int32_t g_app_current_frame_rate;

extern double g_race_elapsed_seconds;

extern double g_app_previous_scaled_frame_clock;

#pragma pack(push, 4)
typedef struct FtRaceTimingCarPartial {
    uint8_t unknown_0000[0x528];
    int32_t timing_gate_0528;
    uint8_t unknown_052c[0x4844 - 0x052c];
    int32_t countdown_4844;
    uint8_t unknown_4848[0x484C - 0x4848];
} FtRaceTimingCarPartial;
#pragma pack(pop)


extern double ft_app_compute_frame_delta(void);

extern void ft_app_reset_race_timing_state(void);

extern void ft_app_update_eligible_car_race_times(void);

extern long ft_gfx_configure_race_graphics_mode(void);

extern double g_FtRaceControlTimeValueByOffset552E48;

extern double g_app_simulation_frame_delta;

#pragma pack(push, 4)
typedef struct FtRaceParticipantControlPartial {
    uint8_t unknown_00[0x08];
    int32_t control_mode_08;
    uint8_t unknown_0c[0x4C - 0x0C];
} FtRaceParticipantControlPartial;
#pragma pack(pop)


extern int32_t g_app_active_race_participant_index;

#pragma pack(push, 4)
typedef struct FtRaceCarState20EA0 {
    unsigned char pad_0000[0x39c];
    long field_039c;              /* 0x039c */
    long field_03a0;              /* 0x03a0 */
    unsigned char pad_03a4[0x184];
    long field_0528;              /* 0x0528 */
} FtRaceCarState20EA0;
#pragma pack(pop)



extern double g_dynamic_world_object_distance_gate_value;


extern long g_game_mode7_output_flag;


extern long g_app_pending_multiplayer_participant_index;

extern long g_FtSelectedCdTrackNumberByOffset552E54;

extern long g_FtObservedAbsoluteData_00552F18;

extern long g_FtRaceParticipantCountByOffset552F28;

extern long g_frame_width;

extern long g_app_host_quit_notification_age;

extern uint8_t g_FtObservedAbsoluteData_00563C14[8];

extern long g_frame_height;


extern long g_app_host_restart_notification_age;

extern long g_game_mode7_confirm_enabled;

extern long g_FtObservedAbsoluteData_00563D8C;

extern long g_FtObservedAbsoluteData_00563DBC;

extern long g_car_sound_reference_variant;


extern long ft_platform_get_keyboard_key_state(long key_code);

extern void ft_app_apply_race_renderer_resource_set(void);

extern void ft_gfx_configure_race_viewports_and_rasterizer(void);

extern void ft_app_update_race_participant_rankings(void);

extern void ft_gfx_save_indexed_framebuffer_screenshot(void);

extern void ft_audio_clear_direct_sound_output_buffer_forwarder(void);

extern long ft_audio_update_cd_audio_status(void);

extern long ft_audio_read_cd_audio_disc_track_information(void);

extern long ft_audio_play_cd_audio_track(long track_number);

#pragma pack(push, 4)
typedef struct FtActiveParticipantControl21BC0 {
    unsigned char pad_00[0x08];
    long control_mode_08;         /* 0x08 */
    long field_0c;                /* 0x0c */
    unsigned char pad_10[0x08];
    long field_18;                /* 0x18 */
    unsigned char key_1c;          /* 0x1c */
    unsigned char key_1d;          /* 0x1d */
    unsigned char key_1e;          /* 0x1e */
    unsigned char key_1f;          /* 0x1f */
    unsigned char key_20;          /* 0x20 */
    unsigned char key_21;          /* 0x21 */
    unsigned char key_22;          /* 0x22 */
    unsigned char key_23;          /* 0x23 */
    long last_key_24;             /* 0x24 */
    long last_key_28;             /* 0x28 */
    unsigned char pad_2c[0x20];
} FtActiveParticipantControl21BC0;

typedef struct FtActiveCarControl21BC0 {
    unsigned char pad_000[0x27c];
    long field_27c;               /* 0x27c */
    unsigned char pad_280[0x0c4];
    long field_344;               /* 0x344 */
    unsigned char pad_348[0x00c];
    long field_354;               /* 0x354 */
    long field_358;               /* 0x358 */
    long field_35c;               /* 0x35c */
    unsigned char pad_360[0x004];
    long field_364;               /* 0x364 */
    unsigned char pad_368[0x03c];
    double field_3a4;             /* 0x3a4 */
    unsigned char pad_3ac[0x180];
    long field_52c;               /* 0x52c */
    long field_530;               /* 0x530 */
    unsigned char pad_534[0x008];
    long field_53c;               /* 0x53c */
    unsigned char pad_540[0x018];
    long field_558;               /* 0x558 */
    unsigned char pad_55c[0x048];
    long field_5a4;               /* 0x5a4 */
    unsigned char pad_5a8[0x3fc];
    long field_9a4;               /* 0x9a4 */
    double field_9a8;             /* 0x9a8 */
} FtActiveCarControl21BC0;
#pragma pack(pop)


extern void ft_sim_update_active_car_simulation(long a, long b, long c, long d);

extern void ft_sim_update_car_direction_state(long participant_index);

enum {
    FT_GHOST_FRAME_COUNT = 0x5460,
    FT_GHOST_FRAME_SIZE = 0x0E,
    FT_CAR_STATE_STRIDE = 0x484C
};

#pragma pack(push, 2)
typedef struct FtGhostCarFrame {
    int16_t position_00;
    int16_t position_02;
    int16_t position_04;
    int16_t angle_06;
    int16_t angle_08;
    int16_t angle_0a;
    int16_t state_0c;
} FtGhostCarFrame;
#pragma pack(pop)

#pragma pack(push, 4)
typedef struct FtGhostRecordingCarPartial {
    double position_00;
    double position_08;
    double position_10;
    uint8_t unknown_018[0xF8 - 0x18];
    double angle_f8;
    double angle_100;
    double angle_108;
    double angle_110;
    uint8_t unknown_118[0x354 - 0x118];
    int32_t state_flag_354;
    uint8_t unknown_358[0x364 - 0x358];
    int32_t state_364;
    uint8_t unknown_368[0x374 - 0x368];
    int32_t state_374;
    int32_t state_flag_378;
    uint8_t unknown_37c[FT_CAR_STATE_STRIDE - 0x37C];
} FtGhostRecordingCarPartial;
#pragma pack(pop)


extern int32_t g_FtRaceParticipantCountByOffset5287F8;


extern int _ftol(void);



extern unsigned char g_FtObservedInitializedBlock_004929F8[232];

extern FtAddress32 g_world_object_component_table;

extern FtAddress32 g_car_motion_base;

extern FtAddress32 g_car_auxiliary_state_base;

extern long g_FtObservedAbsoluteData_005C53A8;

extern unsigned char *g_world_renderer_state;

extern void ft_sim_change_car_mesh_for_state(long car_index, long value);

extern void ft_sim_update_car_race_state(long car_index);

extern void ft_sim_integrate_car_planar_position(long car_index);

extern void ft_sim_update_car_vertical_transition(long car_index);

extern void ft_sim_update_car_planar_motion(void *body, long field_270, double scale);

extern void ft_app_emit_car_recovery_sound_and_particles(long car_index);

extern void ft_sim_update_car_planar_response(long car_index);

extern void ft_sim_transform_car_planar_points(void *body, double value);

extern void ft_app_handle_race_elimination(void);

extern void ft_sim_rebuild_car_mesh(long car_index);

extern long ft_app_update_script_player_object_transforms(void *body_a, void *body_b);

extern void ft_sim_emit_car_impact_sound_and_particles(long car_index, long other_index);

extern void ft_scene_collect_nearby_world_spatial_objects(void);

extern long ft_sim_collect_nearby_track_collision_geometry(long, long, long, long, long);

extern void ft_app_update_script_player_animation(void *body, void *car_field, long value);


extern void ft_sim_update_active_car_simulation(long control_a, long control_b,
    long control_c, long control_d);

extern void ft_sim_update_car_track_interaction(char car_index);

extern void ft_app_record_active_car_ghost_frame(void);

#pragma pack(push, 4)
typedef struct FtRaceEliminationCar23620 {
    unsigned char pad_000[0x354];
    long field_354;               /* 0x354 */
    unsigned char pad_358[0x1c];
    long field_374;               /* 0x374 */
    unsigned char pad_378[0x024];
    long field_39c;               /* 0x39c */
    long field_3a0;               /* 0x3a0 */
    unsigned char pad_3a4[0x184];
    long field_528;               /* 0x528 */
    unsigned char pad_52c[0x0e0];
    double field_60c;             /* 0x60c */
} FtRaceEliminationCar23620;

typedef struct FtRaceEliminationParticipant23620 {
    unsigned char pad_00[0x04];
    long field_04;                /* 0x04 */
    unsigned char pad_08[0x34];
    char text_3c[16];             /* 0x3c */
} FtRaceEliminationParticipant23620;
#pragma pack(pop)


extern long g_app_observed_car_switch_delay;

extern long g_FtDynamicEffectCommand[25];




extern long ft_sim_insert_dynamic_world_object(void *payload);

extern long ft_app_add_timed_message(const char *text, long lifetime, long display_parameter, long target_index);

void ft_app_select_race_render_configuration(void);
void ft_app_apply_race_renderer_resource_set(void);
void ft_app_reset_race_timing_state(void);
void ft_app_initialize_game_audio_assets(void);
void ft_app_initialize_race_session_state(void);
void ft_app_rebuild_special_level_mesh_records(void);
void ft_app_initialize_800x405_byte_band_lookup(void);
void ft_app_load_ghost_car_recording(void);
void ft_app_reload_session_resources(void);
void ReleaseRendererSessionResourcesByOffset420980(void);
void ft_app_shutdown_game_core(void);
double ft_app_compute_frame_delta(void);
void ft_app_update_frame_and_race_timers(void);
void ft_app_update_active_participant_controls(void);
void ft_app_process_race_frame_input_and_state(void);
void ft_app_process_active_car_keyboard_controls(void);
void ft_app_save_ghost_car_recording(void);
void ft_app_save_fun_win_btz_state(void);
void ft_app_update_race_cars(double delta);
void ft_app_handle_race_elimination(void);
void ft_app_emit_car_recovery_sound_and_particles(long car_index);

extern long g_application_clock_milliseconds;
extern long g_FtInitializationStatusByOffset54F970;
#endif

/* Deferred in the canonical C to preserve the existing compiler context. */
#if !defined(FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS) && !defined(FUNTRACKS_RACE_SESSION_TRACKING_H)
#define FUNTRACKS_RACE_SESSION_TRACKING_H
#pragma pack(push, 4)
typedef struct FtRaceRankingCarStatePartial {
    unsigned char pad_0000[0x364];
    long signed_progress_offset_364;      /* 0x364 */
    unsigned char pad_0368[0x374 - 0x368];
    long progress_scale_374;              /* 0x374 */
    long inactive_skip_flag_378;          /* 0x378 */
    unsigned char pad_037C[0x39C - 0x37C];
    long first_rank_39c;                  /* 0x39C */
    long second_rank_or_group_3a0;        /* 0x3A0 */
    double group_sort_value_3a4;          /* 0x3A4 */
    unsigned char pad_03AC[0x528 - 0x3AC];
    long active_flag_528;                 /* 0x528 */
    unsigned char pad_052C[0x608 - 0x52C];
    long key_base_608;                    /* 0x608 */
} FtRaceRankingCarStatePartial;
#pragma pack(pop)

/* Raw words preserve the original MOV copies, including NaN payloads. */
typedef union FtRaceRankingDoubleWords {
    double value;
    struct { unsigned long low; unsigned long high; } words;
} FtRaceRankingDoubleWords;

typedef struct FtRaceRankingLocalFramePartial {
    long key_stack[8];        /* final esp +0x24 */
    long index_stack[8];      /* final esp +0x44 */
    FtRaceRankingDoubleWords group_value_stack[8];    /* final esp +0x64 */
} FtRaceRankingLocalFramePartial;


/* Phase 4: participant speed rules, ranking and ghost recording. */
void ft_app_update_participant_speed_range_flags(void);
void ft_app_update_race_participant_rankings(void);
void ft_app_update_eligible_car_race_times(void);
void ft_app_record_active_car_ghost_frame(void);
extern int32_t g_sim_participant0_speed_range_flag;
extern int32_t g_sim_participant1_speed_range_flag;
extern int32_t g_race_speed_range_rule_mode;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern unsigned char g_FtObservedAbsoluteData_0058C3B0[4];
extern unsigned char g_FtObservedInitializedBlock_00497290[32];

#endif
