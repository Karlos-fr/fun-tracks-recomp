#ifndef FUNTRACKS_RACE_SESSION_H
#define FUNTRACKS_RACE_SESSION_H

#include "base_types.h"
#include "application/race_participant.h"
#include "reconstruction/global_data_links.h"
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
void ft_app_release_renderer_session_resources(void);



extern long g_race_render_configuration_preset0[8];
extern long g_race_render_configuration_preset1[8];
extern long g_race_render_configuration_preset2[8];
extern long g_race_render_configuration_group;
extern long g_race_is_two_players;
extern long g_race_display_mode_code;
extern long g_race_render_configuration_index_table[];
extern FtAddress32 g_sim_active_race_render_configuration;
extern long g_race_render_configuration_index;
extern void ft_app_select_race_render_configuration(void);
extern long ft_render_manage_software_resource_handle(void *descriptor, unsigned long current_handle);
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern FtAddress32 g_app_system_graphics_data;
extern FtAddress32 g_app_system_graphics2_data;
extern FtAddress32 g_app_pokal_pic_data;
extern long g_race_clock_baseline_milliseconds;
extern double g_sim_current_lap_record_time;
/* Keep this order with g_sim_active_car_count for the elimination loop CMP. */
extern long g_app_observed_car_index;
/* MSVC 4.2 uses this declaration order for the ghost-save comparison. */
extern FtAddress32 g_car_state_base;
extern long g_application_clock_milliseconds;
extern unsigned long g_game_arena_allocated_byte_count;
extern long g_game_paused;
extern long g_sim_active_car_count;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_race_game_mode;
extern double g_ghost_frame_time;
extern long g_app_pending_multiplayer_event_code;
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_world_render_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern FtAddress32 g_race_participant_base;
extern FtAddress32 g_race_memory_arena;
extern long g_race_results_screen_step;
extern long g_ghost_recording_buffer_full;
extern long g_race_frame_counter;
extern long g_race_result_row_count;
extern long g_race_timing_state;
extern long g_race_pause_menu_selection;
extern long g_app_simulation_threshold_reached;
extern FtAddress32 g_ghost_frame_buffer;
extern long g_race_is_results_retry_taken;
extern long g_race_pause_restart_ticks;
extern long g_ui_confirmation_prompt_mode;
extern long g_participant_quit_handled[8];
#include "platform/joystick_devices.h"
extern long g_app_selected_track_index;
extern unsigned char g_race_hud_slot_timers[80];
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena_index, unsigned long size);
extern void ft_app_fatal_out_of_memory(void);
extern void ft_app_release_nested_allocation_record_table(void);
extern void ft_app_build_nested_allocation_record_from_level_mesh(
    unsigned int *mesh_record,
    int mode);
extern unsigned long *g_level_mesh_data;
extern FtAddress32 g_sim_level_placements;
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
extern char g_app_car_model_names[11][9];
extern char *g_app_test_ais_file_name;
extern char g_app_general_asset_directory_name[32];
extern unsigned char g_audio_sound_request[28];
extern long g_PerCarRecordProcessed[8]; /* 0x00553010 */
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
    long object_tag,
    long placement_component,
    long radius,
    long visibility_group);
extern char g_track_level_name[12];
extern long g_ghost_playback_car_index;
extern FtAddress32 g_ghost_object_transforms;
extern FtAddress32 g_car_mesh_asset_table_anchor;
extern FtAddress32 g_ghost_wheel_mesh_table_anchor[44];
extern unsigned char g_race_ghost_wheel_meshes[8328];
extern long g_ghost_body_mesh_vertex_count[2000];
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern FtAddress32 g_gfx_byte_band_lookup_arena_index;
extern long ft_render_upload_graphics_palette(unsigned long state_address);
extern long ft_gfx_present_frame(void);
extern long ft_audio_stop_cd_audio_playback(void);
extern void ft_track_release_loaded_srf_buffer(void);
extern void ft_app_release_renderer_session_resources(void);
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
extern FtAddress32 g_race_source_picture_buffer;
extern long g_race_network_mode;
extern FtAddress32 g_frame_buffer;


/* Session control, persistence and simulation views. */
enum FtRaceSessionConstant {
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



extern double ft_app_compute_frame_delta(void);

extern void ft_app_reset_race_timing_state(void);

extern void ft_app_update_eligible_car_race_times(void);

extern long ft_gfx_configure_race_graphics_mode(void);

extern double g_race_start_countdown_time;

extern double g_app_simulation_frame_delta;

#pragma pack(push, 4)
#pragma pack(pop)


extern int32_t g_app_active_race_participant_index;




extern double g_dynamic_world_object_distance_gate_value;


extern long g_game_mode7_output_flag;


extern long g_app_pending_multiplayer_participant_index;

extern long g_race_cd_track_number;


extern long g_race_championship_retries_left;

extern long g_frame_width;

extern long g_app_host_quit_notification_age;


extern long g_frame_height;


extern long g_app_host_restart_notification_age;

extern long g_game_mode7_confirm_enabled;



extern long g_sim_trackside_camera_index;


extern long ft_platform_get_keyboard_key_state(long key_code);

extern void ft_app_apply_race_renderer_resource_set(void);

extern void ft_gfx_configure_race_viewports_and_rasterizer(void);

extern void ft_app_update_race_participant_rankings(void);

extern void ft_gfx_save_indexed_framebuffer_screenshot(void);

extern void ft_audio_clear_direct_sound_output_buffer_forwarder(void);

extern long ft_audio_update_cd_audio_status(void);

extern long ft_audio_read_cd_audio_disc_track_information(void);

extern long ft_audio_play_cd_audio_track(long track_number);



extern void ft_sim_update_active_car_simulation(long a, long b, long c, long d);

extern void ft_sim_update_car_direction_state(long participant_index);

enum FtGhostRecordingConstant {
    FT_GHOST_FRAME_COUNT = 0x5460,
    FT_GHOST_FRAME_SIZE = 0x0E,
    FT_CAR_STATE_STRIDE = 0x484C
};

#pragma pack(push, 2)
/** Image enregistrée du fantôme (14 octets) ; même disposition que dans car_simulation_runtime.h. */
typedef struct FtGhostCarFrame {
    int16_t position_x; /**< Position - 25600. */
    int16_t position_y; /**< Hauteur, + 5000 pendant une remise en piste après une sortie. */
    int16_t position_z; /**< Position - 25600. */
    int16_t angle_x;    /**< Roulis en radians x 1024. */
    int16_t angle_y;    /**< Cap en radians x 1024. */
    int16_t angle_z;    /**< Tangage en radians x 1024. */
    int16_t state;      /**< Progression : tours x (segments + 10) + segment. */
} FtGhostCarFrame;
#pragma pack(pop)



extern int32_t g_FtRaceParticipantCountByOffset5287F8;


extern int _ftol(void);




extern FtAddress32 g_world_object_component_table;

extern FtAddress32 g_car_motion_base;

extern FtAddress32 g_sim_car_camera_base;


extern unsigned char *g_world_renderer_state;

extern void ft_sim_change_car_mesh_for_state(long car_index, long value);

extern void ft_sim_update_car_race_state(long car_index);

extern void ft_sim_integrate_car_planar_position(long car_index);

extern void ft_sim_update_car_vertical_transition(long car_index);

extern void ft_sim_update_car_planar_motion(void *body, long bypass_forces, double gravity_scale);

extern void ft_app_emit_car_recovery_sound_and_particles(long car_index);

extern void ft_sim_update_car_planar_response(long car_index);


extern void ft_app_handle_race_elimination(void);

extern void ft_sim_rebuild_car_mesh(long car_index);


extern void ft_sim_emit_car_impact_sound_and_particles(long car_index, long other_index);

extern void ft_scene_collect_nearby_world_spatial_objects(void);

extern long ft_sim_collect_nearby_track_collision_geometry(long, long, long, long, long);



extern void ft_sim_update_active_car_simulation(long control_a, long control_b,
    long control_c, long control_d);

extern void ft_sim_update_car_track_interaction(char car_index);

extern void ft_app_record_active_car_ghost_frame(void);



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
void ft_app_release_renderer_session_resources(void);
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
extern long g_game_unread_graphics_error_flag;
#endif

/* Deferred in the canonical C to preserve the existing compiler context. */
#if !defined(FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS) && !defined(FUNTRACKS_RACE_SESSION_TRACKING_H)
#define FUNTRACKS_RACE_SESSION_TRACKING_H

/* Raw words preserve the original MOV copies, including NaN payloads. */
typedef union FtRaceRankingDoubleWords {
    double value;
    struct FtRaceDoubleWordPair { unsigned long low; unsigned long high; } words;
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
extern long g_race_unread_ghost_comparison;

#endif
