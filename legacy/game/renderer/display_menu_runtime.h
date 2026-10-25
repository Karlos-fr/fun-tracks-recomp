#ifndef FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#define FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#include "base_types.h"
#include "application/menu_network_session.h"
#include "renderer/cdp_types.h"
#include "renderer/software_render_parameters.h"
#include "audio/audio.h"
#include "application/record_bank_initialization.h"
typedef struct FtDisplayMenuRuntimeDimensions {
    long width;
    long height;
} FtDisplayMenuRuntimeDimensions;

typedef struct FtDisplayMenuRenderStatePartial {
    unsigned char unknown_00[0x30];
    double projection_scale_30;
    unsigned char unknown_38[0x64];
    long viewport_center_x_9c;
    long viewport_center_y_a0;
    unsigned long unknown_a4;
} FtDisplayMenuRenderStatePartial;


typedef struct FtLongPairPartial {
    long low;
    long high;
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
extern double g_FtInputRateBField4BE8A0;
extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern long g_menu_network_ready_state;
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_FtObservedAbsoluteData_0047DC40[4];
extern unsigned char g_FtObservedAbsoluteData_0047DC60[4];
extern double g_menu_intro_frame_time;
extern long g_menu_page_entry_frame_count;
extern long g_menu_intro_frame_index;
extern long g_FtCheatStateDirtyFlagByOffset4BE58C;
extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern long g_menu_sound_output_level;
extern FtCdpDecoder g_menu_intro_decoder;
extern unsigned char g_FtObservedAbsoluteData_004BE5E0[16];
extern long g_menu_sound_available;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;
extern unsigned char g_FtObservedAbsoluteData_004BE62C[4];
extern long g_menu_pending_network_role_selection;
extern FtAddress32 g_menu_blend_palette;
extern long g_menu_selector_spin_time;
extern long g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern unsigned char g_FtObservedAbsoluteData_004BE72C[4];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern FtAddress32 g_menu_track_sprites;
extern FtAddress32 g_menu_credits_first_sprite;
extern long g_menu_is_settings_saved;
extern unsigned char g_FtObservedAbsoluteData_004BE830[16];
extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_menu_credits_second_sprite;
extern long g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
extern long g_FtSoundQueueEnabledByOffset4BE874;
extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern long g_menu_voice_first_handle;
extern long g_menu_voice_second_handle;
extern FtAddress32 g_menu_back_buffer;
extern long g_menu_applied_cd_volume;
extern double g_FtInputRateAField4BE8C0;
extern FtAddress32 g_game_active_palette_buffer_address;
extern double g_frame_delta_time;
extern long g_menu_is_loaded;
extern long g_menu_is_track_picture_dirty;
extern FtAddress32 g_menu_title_sprite;
extern long g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern long g_menu_is_key_conflict_shown;
extern FtAddress32 g_input_state_byte_table_base;
extern int ft_render_restore_graphics_surfaces(void);
extern double ft_gfx_update_and_read_clamped_application_time_delta(void);
extern void ft_platform_poll_joystick_input_state(void);
extern void ft_platform_poll_direct_input_events(void);
extern void ft_gfx_no_op_after_direct_input_poll(void);
extern void ft_gfx_apply_animated_menu_framebuffer_ripple(double position);
extern void ft_sys_reset_menu_input_and_selection_state(void);
extern void ft_app_initialize_menu_canada_scene_resources(void);
extern void ft_app_process_multiplayer_sync_stage2(void *state, void *file_buffer);
extern long ProcessSoundQueueIfFlag4BE874Set(void);
extern int ft_gfx_decode_next_cdp_frame(void *decoder);
extern int ft_gfx_initialize_cdp_decoder_from_file_data(void *decoder);
extern void ft_gfx_upload_cdp_palette(void *decoder);
extern void SetInputCounterByOffset4C4E5C(long value);
extern long ft_render_graphics_backend_dispatch30(unsigned long palette_data);
extern FtAddress32 ft_audio_resolve_sound_voice_handle(FtAddress32 handle);
extern void ft_audio_clear_direct_sound_output_buffer_forwarder(void);
extern void ft_audio_release_sound_resource_allocation_by_index(long group, long index, long type);
extern void ft_file_write_exact_file_contents(const char *name, const void *bytes, unsigned long length);
extern void ft_gfx_blend_rgb_palette_bytes(FtAddress32 source_a, FtAddress32 source_b, FtAddress32 destination, long blend);
extern long ft_audio_set_cd_audio_output_for_level(long level);
extern long ft_audio_is_cd_audio_playing(void);
extern long ft_audio_update_cd_audio_status(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern long ft_audio_play_cd_audio_track(long track_number);
extern long ft_audio_set_sound_output_level(long level);
extern long ft_gfx_start_non_positional_sound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
extern long ft_app_advance_script_player_frame(void);
extern void ft_sys_set_input_counter_and_rate_a_on_code6(long unused, unsigned char code);
extern void ft_gfx_draw_timed_text_messages(void);
extern long ft_gfx_present_software_framebuffer(void);

#include "reconstruction/absolute_symbols.h"

/* Menu scene, display, sound and shutdown state. */
extern FtDisplayMenuRuntimeDimensions g_display_dimensions[3];
extern long g_game_skip_display_mode_prepass_once;
extern FtAddress32 g_game_main_render_state_address;
extern FtAddress32 g_game_active_palette_buffer_address;
extern unsigned long g_FtDisplayModeIndexByOffset4BE730;
extern unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];
extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern long g_sound_card_warning_acknowledged;
extern long g_menu_sound_output_level;
extern long g_menu_sound_available;
extern long g_FtMenuSoundInitializationField04;
extern short g_FtMenuSoundInitializationField08;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern FtAddress32 g_gfx_byte_band_lookup_base;
extern FtSoundRequestPartial g_gfx_non_positional_sound_request;
extern double g_gfx_previous_scaled_application_clock;
extern double g_app_timed_text_slot_countdowns[10];
extern char g_gfx_timed_text_slot_buffers[2560];
extern double g_frame_delta_time;
extern char g_menu_table_path[23];
extern long g_app_system_font_handles[8];

extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;
extern long g_menu_pending_network_role_selection;
extern unsigned char g_FtObservedAbsoluteData_004BE72C[4];
extern FtAddress32 g_menu_track_sprites;
extern FtAddress32 g_menu_credits_first_sprite;
extern long g_menu_is_settings_saved;
extern double g_menu_frame_time_step;
extern FtAddress32 g_menu_white_palette;
extern FtAddress32 g_menu_last_voice;
extern long g_menu_network_ready_state;
extern FtAddress32 g_menu_blend_palette;
extern long g_menu_selector_spin_time;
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
extern FtAddress32 g_menu_credits_second_sprite;
extern long g_menu_car_picture_sprite;
extern FtAddress32 g_menu_car_pictures;
extern double g_menu_voice_timer;
extern double g_menu_intro_frame_time;
extern long g_menu_page_entry_frame_count;
extern long g_menu_intro_frame_index;
extern unsigned char g_FtObservedAbsoluteData_004BE62C[4];
extern unsigned char g_FtObservedAbsoluteData_004BE5E0[16];
extern long g_menu_resource_page_command_seen;
extern FtAddress32 g_menu_car_select_sprite;
extern unsigned char g_FtObservedAbsoluteData_004BE830[16];
extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern unsigned char g_FtOpaqueZeroFillRegion_004BE7D0[48];
extern unsigned char g_FtObservedAbsoluteData_004BE614[24];
extern long g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern FtAddress32 g_software_render_shared_workspace;
extern char g_menu_color_file_path[23];
extern FtAddress32 g_app_system_graphics_data;
extern unsigned char g_FtObservedAbsoluteData_004BEB48[4];
extern unsigned char g_FtObservedAbsoluteData_004BE8A8[4];

extern long ft_render_graphics_backend_dispatch08(void);
extern long ft_render_graphics_backend_dispatch18(
    unsigned long source,
    unsigned long source_pitch,
    unsigned long source_x,
    unsigned long source_y,
    unsigned long width,
    unsigned long height,
    unsigned long surface_state,
    unsigned long destination_x,
    unsigned long destination_y);
extern long ft_render_graphics_backend_dispatch1c(unsigned long surface_state);
extern long ft_render_graphics_backend_dispatch20(unsigned long surface_state);
extern long ft_render_graphics_backend_dispatch30(unsigned long palette_data);
extern long ft_audio_initialize_sound_system(
    const FtSoundInitializationConfigPartial *config);
extern long ft_render_lft_text(
    const char *text,
    long font_slot,
    long x,
    long y);
extern void ft_platform_poll_direct_input_events(void);
extern unsigned long ft_platform_get_keyboard_key_state(unsigned char key_code);
extern long ft_audio_load_sound_resource_bank_directory(
    const char *base_path,
    long bank_index);
extern long ft_audio_set_sound_output_level(long level);
extern long ft_audio_start_sound_voice(const FtSoundRequestPartial *request);
extern int sprintf(char *destination, const char *format, ...);
extern int ft_file_read_exact_file_slice_at_offset(
    const char *path,
    void *buffer,
    unsigned long size,
    long offset);
extern int ft_render_restore_graphics_surfaces(void);
extern int ft_render_software_renderer_dispatch20(unsigned long command, unsigned long zero);
extern double ft_app_compute_frame_delta(void);
extern double asin(double value);
extern double cos(double value);

void ft_gfx_configure_current_display_mode(void);
void ft_gfx_initialize_menu_sound_and_warn_if_unavailable(void);
long ft_gfx_start_non_positional_sound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
long ft_gfx_present_software_framebuffer(void);
double ft_gfx_update_and_read_clamped_application_time_delta(void);
long ProcessSoundQueueIfFlag4BE874Set(void);
long ft_audio_process_sound_queue(void);
long ft_gfx_initialize_menu_resources_and_state(void);
void ft_gfx_store_timed_text_message(const char *text, double countdown);
void ft_gfx_draw_timed_text_messages(void);
void ft_gfx_apply_animated_menu_framebuffer_ripple(double radius);

/* Front-end dependencies re-declared with their parameter names, as the
 * proven build declares them. */
extern void ft_gfx_apply_animated_menu_framebuffer_ripple(double position);
extern void ft_app_process_multiplayer_sync_stage2(void *state, void *file_buffer);
extern int ft_gfx_decode_next_cdp_frame(void *decoder);
extern int ft_gfx_initialize_cdp_decoder_from_file_data(void *decoder);
extern void ft_gfx_upload_cdp_palette(void *decoder);
extern void SetInputCounterByOffset4C4E5C(long value);
extern FtAddress32 ft_audio_resolve_sound_voice_handle(FtAddress32 handle);
extern void ft_audio_release_sound_resource_allocation_by_index(long group, long index, long type);
extern void ft_file_write_exact_file_contents(const char *name, const void *bytes, unsigned long length);
extern void ft_gfx_blend_rgb_palette_bytes(FtAddress32 source_a, FtAddress32 source_b, FtAddress32 destination, long blend);
extern long ft_audio_set_cd_audio_output_for_level(long level);
extern long ft_audio_play_cd_audio_track(long track_number);
extern void ft_sys_set_input_counter_and_rate_a_on_code6(long unused, unsigned char code);

/* Shutdown and scene initialization dependencies. */
extern long ft_audio_stop_cd_audio_playback(void);
extern void ft_app_release_renderer_resource_pair_table(void);
extern void ft_audio_shutdown_sound_system(void);
extern void ft_app_release_script_player_memory_arena(void);
extern void ft_scene_shutdown_world_memory_pools(void);
extern unsigned long g_render_sequence_record_table;
extern unsigned long g_app_canada_texture_load_buffer;
extern unsigned long g_app_canada_shadow_workspace_allocation;
extern FtAddress32 g_menu_car_texture_allocation;
extern unsigned char g_FtObservedAbsoluteData_004BE86C[8];
extern unsigned char g_graphics_backend_config_block[768];
extern FtAddress32 ft_scene_initialize_world_memory_pools(void);
extern int ft_render_configure_software_render_target(
    FtAddress32 target,
    unsigned long width,
    unsigned long height,
    unsigned long parameter4,
    unsigned long parameter5);
extern int ft_gfx_initialize_software_rasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context);
extern int ft_render_measure_lft_text_width(
    const char *text,
    long font_slot);
extern void ft_scene_initialize_world_spatial_index(
    long bucket_count,
    long record_count,
    long record_stride);
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtObservedAbsoluteData_005C80A8;
extern FtAddress32 g_menu_world_object_records;
extern void InitializeSoftwareRasterizerRegisterKernel(unsigned long width, unsigned long height, FtAddress32 context);
void ft_gfx_initialize_menu_scene_resources(void);
int ft_gfx_initialize_software_rasterizer(unsigned long width, unsigned long height, FtAddress32 context);
long ft_gfx_update_frontend_sequence_frame(void);
int ft_gfx_shutdown_game_runtime_resources(void);
extern int abs(int value);


/* Interior fields of the menu state blocks (evidence aliases). */
extern uint8_t g_menu_resource_descriptor[32]; /* 0x004BE738, FtMenuResourceDescriptor in global_data_links.c; byte view, a struct tag here would add a name */

#endif /* FUNTRACKS_DISPLAY_MENU_RUNTIME_H */
