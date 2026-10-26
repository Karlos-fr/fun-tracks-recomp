#ifndef FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#define FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#include "renderer/display_modes.h"
#include "application/menu_object_records.h"
#include "base_types.h"
#include "renderer/store_timed_text_message.h"
#include "renderer/initialize_menu_resources_and_state.h"
#include "renderer/apply_animated_menu_framebuffer_ripple.h"
#include "renderer/world_scene.h"
#include "renderer/cdp_decoder.h"
#include "application/multiplayer_sync.h"
#include "application/menu_canada_resources.h"
#include "renderer/update_frontend_sequence_frame.h"
#include "audio/sound_resource_bank.h"
#include "platform/reset_menu_input_and_selection_state.h"
#include "application/script_player_runtime.h"
#include "platform/set_input_counter_and_rate_a_on_code6.h"
#include "renderer/configure_current_display_mode.h"
#include "platform/directinput_backend.h"
#include "application/race_session.h"
#include "audio/sound_runtime.h"
#include "audio/cd_audio.h"
#include "runtime/file_utility.h"
#include "renderer/lft_font.h"
#include "renderer/graphics_dispatch.h"
#include "renderer/sprite_descriptor.h"
#include "application/menu_pages.h"
#include "application/menu_network_session.h"
#include "renderer/cdp_types.h"
#include "renderer/software_render_parameters.h"
#include "audio/audio.h"
#include "application/record_bank_initialization.h"
#include "renderer/menu_frontend_state.h"

/** Vue partielle de l'état du rendu 3D des menus (g_game_main_render_state_address) : seuls
 *  les champs écrits par les menus sont nommés, le reste est l'état du rendu non décrit ici. */
typedef struct FtDisplayMenuRenderStatePartial {
    double camera_position[3];             /**< +0x00, x, y, z (1000, 1100, 800 au menu Canada). */
    unsigned char other_state_a[0x18];     /**< +0x18, non lu par les menus. */
    double projection_scale_30;            /**< +0x30, 1.0 aux menus. */
    unsigned char other_state_b[0x64];     /**< +0x38, non lu par les menus. */
    int32_t viewport_center_x_9c;             /**< +0x9C, demi-largeur de l'affichage. */
    int32_t viewport_center_y_a0;             /**< +0xA0. */
    uint32_t other_state_c;           /**< +0xA4, non lu par les menus. */
} FtDisplayMenuRenderStatePartial;


typedef struct FtLongPairPartial {
    int32_t low;
    int32_t high;
} FtLongPairPartial;

#define FT_MENU_FRAMEBUFFER_BYTE_COUNT 64000u
#define FT_ENTER_KEY_CODE 0x1cu
#define FT_LFT_FONT_SLOT_STRIDE 0x640u

/*
 * Shared declarations of the five original files of the display/menu runtime
 * (0x00402970-0x00404587): update_frontend_sequence_frame.c,
 * configure_current_display_mode.c, initialize_menu_resources_and_state.c,
 * store_timed_text_message.c and apply_animated_menu_framebuffer_ripple.c.
 */

/* Interior fields of the front-end state blocks (evidence aliases). The code
 * addresses them through the block offsets of their owner blocks below. */

/* Front-end sequence state and dependencies. */
extern double g_menu_start_race_fade_time;
extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern int32_t g_menu_network_ready_state;
#include "platform/joystick_devices.h"
extern int32_t g_menu_is_ambient_sound_pending;
extern int32_t g_menu_is_first_frontend_entry;
extern double g_menu_intro_frame_time;
extern int32_t g_menu_page_entry_frame_count;
extern int32_t g_menu_intro_frame_index;
extern int32_t g_menu_needs_redraw;
extern int32_t g_menu_local_ready_state;
extern double g_menu_credits_time;
extern int32_t g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern int32_t g_menu_sound_output_level;
extern FtCdpDecoder g_menu_intro_decoder;
extern int32_t g_menu_sound_available;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern int32_t g_menu_car_carousel_direction;
extern int32_t g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern int32_t g_menu_cd_check_timer;
extern int32_t g_menu_language_index;
extern int32_t g_menu_pending_network_role_selection;
extern FtAddress32 g_menu_blend_palette;
extern int32_t g_menu_selector_spin_time;
extern int32_t g_menu_is_track_picture_refresh_requested;
extern FtAddress32 g_menu_track_sprites;
extern FtSoftwareRendererResourceHandle *g_menu_credits_first_sprite;
extern int32_t g_menu_is_settings_saved;
extern FtAddress32 g_gfx_software_framebuffer;
extern FtSoftwareRendererResourceHandle *g_menu_credits_second_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
extern int32_t g_gfx_is_sound_queue_enabled;
extern int32_t g_menu_frame_tick;
extern int32_t g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern int32_t g_menu_voice_first_handle;
extern int32_t g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern int32_t g_menu_applied_cd_volume;
extern double g_menu_quit_fade_time;
extern FtAddress32 g_game_active_palette_buffer_address;
extern double g_frame_delta_time;
extern int32_t g_menu_is_loaded;
extern int32_t g_menu_is_track_picture_dirty;
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern int32_t g_menu_is_key_conflict_shown;

#include "reconstruction/absolute_symbols.h"

/* Menu scene, display, sound and shutdown state. */
extern int32_t g_game_skip_display_mode_prepass_once;
extern FtAddress32 g_game_main_render_state_address;
extern FtAddress32 g_game_active_palette_buffer_address;
extern uint32_t g_gfx_display_mode_index;
#include "platform/graphics.h"
extern FtAddress32 g_gfx_software_framebuffer;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern int32_t g_sound_card_warning_acknowledged;
extern int32_t g_menu_sound_output_level;
extern int32_t g_menu_sound_available;
extern int32_t g_render_lft_font_slots[13093];
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern FtAudioSoundRequest g_gfx_non_positional_sound_request;
extern double g_gfx_previous_scaled_application_clock;
extern double g_app_timed_text_slot_countdowns[10];
extern char g_gfx_timed_text_slot_buffers[2560];
extern double g_frame_delta_time;
extern char g_menu_table_path[23];
extern int32_t g_app_system_font_handles[8];

extern int32_t g_menu_local_ready_state;
extern double g_menu_credits_time;
extern int32_t g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern int32_t g_menu_car_carousel_direction;
extern int32_t g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern int32_t g_menu_cd_check_timer;
extern int32_t g_menu_language_index;
extern int32_t g_menu_pending_network_role_selection;
extern FtAddress32 g_menu_track_sprites;
extern FtSoftwareRendererResourceHandle *g_menu_credits_first_sprite;
extern int32_t g_menu_is_settings_saved;
extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern int32_t g_menu_network_ready_state;
extern FtAddress32 g_menu_blend_palette;
extern int32_t g_menu_selector_spin_time;
extern int32_t g_menu_voice_first_handle;
extern int32_t g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern int32_t g_menu_applied_cd_volume;
extern int32_t g_menu_is_loaded;
extern int32_t g_menu_is_track_picture_dirty;
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern int32_t g_menu_is_key_conflict_shown;
extern FtSoftwareRendererResourceHandle *g_menu_credits_second_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
extern double g_menu_intro_frame_time;
extern int32_t g_menu_page_entry_frame_count;
extern int32_t g_menu_intro_frame_index;
extern int32_t g_menu_resource_page_command_seen;
extern FtSoftwareRendererResourceHandle *g_menu_car_select_sprite;
extern int32_t g_menu_frame_tick;
extern int32_t g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern FtSoftwareRendererResourceHandle *g_menu_car_icons[12];
extern int32_t g_menu_is_track_picture_refresh_requested;
extern FtAddress32 g_software_render_shared_workspace;
extern char g_menu_color_file_path[23];
extern FtAddress32 g_app_system_graphics_data;

extern int sprintf(char *destination, const char *format, ...);
extern double asin(double value);
extern double cos(double value);


/* Front-end dependencies re-declared with their parameter names, as the
 * proven build declares them. */

/* Shutdown and scene initialization dependencies. */
extern FtAddress32 g_render_sequence_record_table;
extern FtAddress32 g_app_canada_texture_load_buffer;
extern FtAddress32 g_app_canada_shadow_workspace_allocation;
extern FtAddress32 g_menu_car_texture_allocation;
extern unsigned char g_graphics_backend_config_block[768];
extern FtAddress32 g_render_active_color_lookup_table;
extern FtAddress32 g_menu_world_object_records;
extern void ft_raster_initialize_kernels(uint32_t width, uint32_t height, FtAddress32 context);
extern int abs(int value);


/* Interior fields of the menu state blocks (evidence aliases). */
extern FtSpriteDescriptor g_menu_resource_descriptor;

#endif /* FUNTRACKS_DISPLAY_MENU_RUNTIME_H */
