#ifndef FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#define FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#include "game/base_types.h"
#include "game/world/world.h"
#include "render/software/sprite_descriptor.h"
#include "game/simulation/update_active_car_input_and_audio.h"
#include "game/simulation/dynamic_world_simulation.h"
#include "game/simulation/spawn_active_car_dynamic_effects.h"
#include "game/simulation/update_active_car_sound_and_particle_effects.h"
#include "game/simulation/update_car_looping_sound_voices.h"
#include "game/simulation/update_car_heading_alignment_counter.h"
#include "game/simulation/update_car_physics_state.h"
#include "game/simulation/update_car_mesh_state.h"
#include "game/simulation/update_car_track_collision_state.h"
#include "game/application/race_loading.h"
#include "game/application/multiplayer_sync.h"
#include "platform/engine/joystick_devices.h"
#include "game/application/race_session_state.h"
#include "game/simulation/update_car_and_wheel_objects.h"
#include "game/renderer/update_frontend_sequence_frame.h"
#include "game/application/race_presentation.h"
#include "game/application/race_render_and_audio_setup.h"
#include "game/renderer/configure_race_viewports_and_rasterizer.h"
#include "render/world/world_scene.h"
#include "platform/engine/directinput_backend.h"
#include "platform/engine/directplay.h"
#include "game/application/race_session.h"
#include "platform/engine/file_utility.h"
#include "game/audio/sound_runtime.h"
#include "game/audio/cd_audio.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/simulation/car.h"
#include "game/application/menu_network_session.h"
#include "game/data/global_data_links.h"
#include "platform/ft_fs.h"
#include <stdio.h>
#include <stdlib.h>
enum FtMultiplayerEvent {
    FT_MULTIPLAYER_EVENT_HOST_QUIT = 100,
    FT_MULTIPLAYER_EVENT_HOST_RESTART = 101,
    FT_MULTIPLAYER_EVENT_PARTICIPANT_QUIT = 102,
    FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE = 50,
    FT_MULTIPLAYER_NOTIFICATION_LIFETIME = 80,
    FT_MULTIPLAYER_NOTIFICATION_DISPLAY = 8,
    FT_MULTIPLAYER_PARTICIPANT_COUNT = 8
};
#pragma pack(push, 8)
typedef struct FtLocalizedMultiplayerNotificationText {
    char text[FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE];
    char next_language_padding[100];
} FtLocalizedMultiplayerNotificationText;
#pragma pack(pop)
#pragma pack(push, 8)
#pragma pack(pop)
/**
 * Vue côté jeu d'un emplacement de police LFT (FtLftFontSlot, engine/renderer/lft_font.h, 0x640
 * octets) : ce module déclare g_render_lft_font_slots comme un tableau et ne peut donc pas
 * inclure lft_font.h. Seuls les deux premiers mots servent ici.
 */
typedef struct FtAppLftFontSlotView {
    int32_t is_loaded;
    int32_t horizontal_alignment; /**< 0 à gauche de x, 1 centré sur x, 2 à droite de x. */
    uint8_t glyph_data[0x640 - 8];
} FtAppLftFontSlotView;

int ft_app_initialize_game_lifecycle(void);
int ft_app_shutdown_game_lifecycle(void);
int32_t ft_app_run_game_frame(void);
void ft_app_process_pending_multiplayer_notification(void);
int ft_app_initialize_game_core(void);
void ft_app_load_system_graphics_and_fonts(void);
void ft_app_update_insert_cd_loading_screen(void);
int32_t ft_app_finalize_game_initialization(void);
int32_t ft_app_apply_selected_graphics_mode(void);
int32_t ft_app_configure_default_320x200_render_target(void);

extern int32_t g_application_lifecycle_phase;
extern int32_t g_application_clock_milliseconds;
extern int32_t g_game_paused;
extern int32_t g_app_selected_menu_repeat;
extern int32_t g_game_last_cd_music_check_s;
extern int32_t g_net_session_mode;
extern int32_t g_race_clock_baseline_milliseconds;
extern int32_t g_game_is_race_running;
extern int32_t g_race_game_mode;
extern int32_t g_game_mode7_output_flag;
extern int32_t g_app_active_race_participant_index;
extern double g_ghost_frame_time;
extern int32_t g_app_pending_multiplayer_event_code;
extern int32_t g_game_is_back_from_race;
extern double g_race_start_countdown_time;
extern int32_t g_race_cd_track_number;
extern int32_t g_race_network_mode;
/* Synchronisation réseau (application/multiplayer_sync.h, qui ne peut être inclus ici). */
extern int32_t g_race_championship_retries_left;
extern FtSimRaceParticipant *g_race_participant_base;
extern uint32_t g_frame_width;
extern int32_t g_race_is_two_players;
extern double g_race_elapsed_seconds;
extern int32_t g_ghost_recording_buffer_full;
extern int32_t g_race_result_row_count;
extern int32_t g_game_race_loading_step;
extern int32_t g_app_host_quit_notification_age;
extern int32_t g_dynamic_world_object_distance_gate_flag;
extern int32_t g_race_timing_state;
extern int32_t g_game_is_race_ending;
extern uint32_t g_frame_height;
extern int32_t g_game_is_frontend_running;
extern int32_t g_app_host_restart_notification_age;
extern FtSimCarBody *g_car_motion_base;
extern double g_app_simulation_frame_delta;
extern int32_t g_game_is_frontend_done;
extern int32_t g_race_is_results_retry_taken;
extern uint8_t *g_frame_buffer;
extern int32_t g_race_pause_restart_ticks;
extern FtSimCar *g_car_state_base;
extern int32_t g_ui_confirmation_prompt_mode;
extern int32_t g_sim_active_car_count;
extern int32_t g_game_lifecycle_state;
extern int32_t g_render_lft_font_slots[13093];
extern char g_participant_quit_texts_by_language[900];
extern char g_app_insert_cd_prompt_text_by_language[6][2][50];
extern char g_font_asset_directory_name[32];
extern int32_t g_app_pending_multiplayer_participant_index;
extern int32_t g_participant_quit_handled[FT_MULTIPLAYER_PARTICIPANT_COUNT];
extern char g_graphics_error_buffer_anchor[256];
extern double g_game_version;
extern int32_t g_race_memory_arena;
extern uint8_t *g_race_color_lookup_table;
extern uint8_t *g_render_active_color_lookup_table;
extern int32_t g_gfx_byte_band_lookup_arena_index;
extern int g_graphics_back_buffer_count;
extern int g_graphics_width;
extern int g_graphics_height;
extern int g_graphics_color_depth;
extern int g_game_unread_graphics_error_flag;
extern uint8_t g_graphics_backend_config_block[768];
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
extern uint8_t *g_app_system_graphics_data;
extern FtSoftwareRendererResourceHandle *g_app_shutdown_renderer_handles[4];
extern int32_t g_keyboard_cheat_toggle_flags[10];
extern FtSoftwareRendererResourceHandle *g_app_additional_shutdown_renderer_handle;
extern uint8_t *g_app_system_color_data;
extern unsigned char g_app_lookup_alignment_anchor[131072];
extern int32_t g_app_system_font_handles[8];
extern uint8_t *g_app_system_graphics2_data;
extern int32_t g_game_initialization_ready;
extern int32_t g_game_unread_cd_audio_word;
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

/* Routines and data used by the lifecycle and graphics code. */
extern int32_t ft_app_add_timed_message(const char *text, int32_t lifetime,
                                       int32_t display_parameter, int32_t target_index);
extern void ft_app_update_frame_and_race_timers(void);
extern void ft_app_update_race_cars(double);
extern void ft_sim_process_active_car_effects_if_unblocked(void);
extern void ft_app_update_participant_speed_range_flags(void);
extern void ft_sim_update_weather_system(void);
extern void ft_app_process_race_frame_input_and_state(void);
extern void ft_app_update_active_participant_controls(void);
extern void ft_sim_update_animated_object(void);
extern void ft_gfx_load_menu_background_data(void);
extern int32_t ft_gfx_present_frame_impl(void);

#endif /* FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H */
