#ifndef FUNTRACKS_RACE_SESSION_H
#define FUNTRACKS_RACE_SESSION_H

#include "game/base_types.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/simulation/track_collision_geometry.h"
#include "game/simulation/emit_car_impact_sound_and_particles.h"
#include "game/simulation/car_planar_motion.h"
#include "game/simulation/update_car_planar_response.h"
#include "game/simulation/update_car_race_state.h"
#include "game/simulation/change_car_mesh_for_state.h"
#include "game/simulation/emit_car_dynamic_particle_effects.h"
#include "game/renderer/race_render_runtime.h"
#include "game/world/track_geometry_loading.h"
#include "game/world/world_geometry_pipeline.h"
#include "game/application/level_mesh_processing.h"
#include "render/software/lft_font.h"
#include "game/audio/sound_resource_bank.h"
#include "game/simulation/dynamic_world_simulation.h"
#include "game/simulation/update_car_track_interaction.h"
#include "game/simulation/update_active_car_simulation.h"
#include "game/application/race_session_state.h"
#include "render/world/world_scene.h"
#include "game/application/race_render_and_audio_setup.h"
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "platform/engine/directinput_backend.h"
#include "game/audio/sound_runtime.h"
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/audio/positional_sound.h"
#include "game/application/fatal_error.h"
#include "game/audio/cd_audio.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/file_utility.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "game/simulation/car.h"

void ft_app_load_ghost_car_recording(void);
void ft_app_reload_session_resources(void);
void ft_app_release_renderer_session_resources(void);



extern int32_t g_race_render_configuration_preset0[8];
extern int32_t g_race_render_configuration_preset1[8];
extern int32_t g_race_render_configuration_preset2[8];
extern int32_t g_race_render_configuration_group;
extern int32_t g_race_is_two_players;
extern int32_t g_race_display_mode_code;
extern int32_t g_race_render_configuration_index_table[];
extern const int32_t *g_sim_active_race_render_configuration;
extern int32_t g_race_render_configuration_index;
extern uint8_t *g_app_s_pan_gfx_pic_data;
extern uint8_t *g_app_n_pan_gfx_pic_data;
extern uint8_t *g_app_h_pan1_pic_data;
extern uint8_t *g_app_h_pan2_pic_data;
extern uint8_t *g_app_s_signs_pic_data;
extern uint8_t *g_app_n_signs_pic_data;
extern uint8_t *g_app_h_signs_pic_data;
extern uint8_t *g_app_system_graphics_data;
extern uint8_t *g_app_system_graphics2_data;
extern uint8_t *g_app_pokal_pic_data;
extern int32_t g_race_clock_baseline_milliseconds;
extern double g_sim_current_lap_record_time;
/* Keep this order with g_sim_active_car_count for the elimination loop CMP. */
extern int32_t g_app_observed_car_index;
/* MSVC 4.2 uses this declaration order for the ghost-save comparison. */
extern FtSimCar *g_car_state_base;
extern int32_t g_application_clock_milliseconds;
extern uint32_t g_game_arena_allocated_byte_count;
extern int32_t g_game_paused;
extern int32_t g_sim_active_car_count;
extern int32_t g_sim_remaining_participant_count;
extern int32_t g_race_game_mode;
extern double g_ghost_frame_time;
extern int32_t g_app_pending_multiplayer_event_code;
extern char g_track_region_name[12];
extern int32_t g_race_end_fade_countdown;
extern int32_t g_race_view_height;
extern int32_t g_ghost_frame_cursor;
extern int32_t g_race_is_single_view;
extern int32_t g_race_view_height_scale;
extern FtSimTrackSegment *g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAnimatedObjectTransform *g_race_car_body_transforms;
extern int32_t g_race_track_effect_emitter_count;
extern int32_t g_race_car_arrow_bounds[14];
extern FtAnimatedObjectTransform *g_race_car_wheel_transforms;
extern FtSimRaceParticipant *g_race_participant_base;
extern int32_t g_race_memory_arena;
extern int32_t g_race_results_screen_step;
extern int32_t g_ghost_recording_buffer_full;
extern int32_t g_race_frame_counter;
extern int32_t g_race_result_row_count;
extern int32_t g_race_timing_state;
extern int32_t g_race_pause_menu_selection;
extern int32_t g_app_simulation_threshold_reached;
extern uint8_t *g_ghost_frame_buffer;
extern int32_t g_race_is_results_retry_taken;
extern int32_t g_race_pause_restart_ticks;
extern int32_t g_ui_confirmation_prompt_mode;
extern int32_t g_participant_quit_handled[8];
#include "platform/engine/joystick_devices.h"
extern int32_t g_app_selected_track_index;
extern unsigned char g_race_hud_slot_timers[80];
extern uint8_t *g_level_mesh_data;
extern FtSimPlacementTable *g_sim_level_placements;
extern int sprintf(char *destination, const char *format, ...);
#include <stdlib.h>
extern char g_car_asset_directory_name[32];
extern char g_app_car_model_names[11][9];
extern char g_app_general_asset_directory_name[32];
extern unsigned char g_audio_sound_request[28];
extern int32_t g_race_is_best_time_recorded[8]; /* 0x00553010 */
extern char g_track_directory_prefix[64];
extern int sprintf(char *buffer, const char *format, ...);
extern char g_track_level_name[12];
extern int32_t g_ghost_playback_car_index;
extern FtAnimatedObjectTransform *g_ghost_object_transforms;
extern unsigned char g_race_ghost_wheel_meshes[8328];
extern int32_t g_ghost_body_mesh_vertex_count[2000];
extern uint8_t *g_gfx_byte_band_lookup_base;
extern int32_t g_gfx_byte_band_lookup_arena_index;
extern void ft_app_save_fun_win_btz_state(void);
extern unsigned char g_graphics_backend_config_block[768];
extern uint8_t *g_race_source_picture_buffer;
extern int32_t g_race_network_mode;
extern uint8_t *g_frame_buffer;


/* Session control, persistence and simulation views. */
enum FtRaceSessionConstant {
    FT_TRACK_RECORD_STRIDE = 0x78,
    FT_CAR_TRACK_RECORD_OFFSET = 0x3A4,
    FT_CAR_LAP_RECORD_OFFSET = 0x3B4,
    FT_CAR_LAP_ONE_OFFSET = 0x3BC,
    FT_CAR_LAP_TWO_OFFSET = 0x3C4,
    FT_CAR_LAP_THREE_OFFSET = 0x3CC
};




extern int32_t g_frame_rate_sample_total;

extern int32_t g_frame_rate_sample_count;

extern FtSoftwareRendererResourceHandle *g_app_shutdown_renderer_handles[4];

extern FtSoftwareRendererResourceHandle *g_app_additional_shutdown_renderer_handle;

extern int32_t g_app_current_frame_rate;

extern double g_race_elapsed_seconds;

extern double g_app_previous_scaled_frame_clock;



extern double ft_app_compute_frame_delta(void);


extern void ft_app_update_eligible_car_race_times(void);


extern double g_race_start_countdown_time;

extern double g_app_simulation_frame_delta;

#pragma pack(push, 4)
#pragma pack(pop)


extern int32_t g_app_active_race_participant_index;




extern double g_dynamic_world_object_distance_gate_value;


extern int32_t g_game_mode7_output_flag;


extern int32_t g_app_pending_multiplayer_participant_index;

extern int32_t g_race_cd_track_number;


extern int32_t g_race_championship_retries_left;

extern uint32_t g_frame_width;

extern int32_t g_app_host_quit_notification_age;


extern uint32_t g_frame_height;


extern int32_t g_app_host_restart_notification_age;

extern int32_t g_game_mode7_confirm_enabled;



extern int32_t g_sim_trackside_camera_index;





extern void ft_app_update_race_participant_rankings(void);










enum FtGhostRecordingConstant {
    FT_GHOST_FRAME_COUNT = 0x5460,
    FT_GHOST_FRAME_SIZE = 0x0E
    /* FT_CAR_STATE_STRIDE : simulation/car.h. */
};

/* FtGhostCarFrame : simulation/car.h. */



extern int32_t g_sim_track_segment_count;


extern int _ftol(void);





extern FtSimCarBody *g_car_motion_base;

extern FtSimCarCamera *g_sim_car_camera_base;








extern void ft_app_emit_car_recovery_sound_and_particles(int32_t car_index);



extern void ft_app_handle_race_elimination(void);










extern void ft_app_record_active_car_ghost_frame(void);



extern int32_t g_app_observed_car_switch_delay;

extern FtDynamicWorldObject g_sim_dynamic_effect_request;





extern int32_t ft_app_add_timed_message(const char *text, int32_t lifetime, int32_t display_parameter, int32_t target_index);

void ft_app_shutdown_game_core(void);
void ft_app_update_frame_and_race_timers(void);
void ft_app_update_active_participant_controls(void);
void ft_app_process_race_frame_input_and_state(void);
void ft_app_process_active_car_keyboard_controls(void);
void ft_app_save_ghost_car_recording(void);
void ft_app_update_race_cars(double delta);

extern int32_t g_application_clock_milliseconds;
extern int32_t g_game_unread_graphics_error_flag;

/* Deferred in the canonical C to preserve the existing compiler context. */
#endif

#if !defined(FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS) && !defined(FUNTRACKS_RACE_SESSION_TRACKING_H)
#define FUNTRACKS_RACE_SESSION_TRACKING_H

/* Raw words preserve the original MOV copies, including NaN payloads. */
typedef union FtRaceRankingDoubleWords {
    double value;
    struct FtRaceDoubleWordPair { uint32_t low; uint32_t high; } words;
} FtRaceRankingDoubleWords;

typedef struct FtRaceRankingLocalFramePartial {
    int32_t key_stack[8];        /* final esp +0x24 */
    int32_t index_stack[8];      /* final esp +0x44 */
    FtRaceRankingDoubleWords group_value_stack[8];    /* final esp +0x64 */
} FtRaceRankingLocalFramePartial;


/* Phase 4: participant speed rules, ranking and ghost recording. */
void ft_app_update_participant_speed_range_flags(void);
extern int32_t g_sim_participant0_speed_range_flag;
extern int32_t g_sim_participant1_speed_range_flag;
extern int32_t g_race_speed_range_rule_mode;
extern int32_t g_sim_track_segment_count;
extern int32_t g_race_unread_ghost_comparison;

#endif
