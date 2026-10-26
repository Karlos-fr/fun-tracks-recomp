#ifndef FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H
#define FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H

#include "renderer/display_menu_runtime.h"
#include "renderer/sprite_descriptor.h"

extern int32_t g_menu_is_ambient_sound_pending;
extern char g_menu_table_path[23];
extern char g_menu_color_file_path[23];
extern FtAddress32 g_menu_world_object_records;
extern int32_t g_menu_sound_output_level;
extern int32_t g_menu_local_ready_state;
extern double g_menu_credits_time;
extern int32_t g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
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
extern FtAddress32 g_menu_car_texture_allocation;
extern int32_t g_game_skip_display_mode_prepass_once;
extern FtAddress32 g_game_main_render_state_address;
extern FtAddress32 g_menu_track_sprites;
extern FtSoftwareRendererResourceHandle *g_menu_credits_first_sprite;
extern int32_t g_menu_is_settings_saved;
extern int32_t g_gfx_is_sound_queue_enabled;
extern int32_t g_menu_frame_tick;
extern int32_t g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern double g_menu_start_race_fade_time;
extern FtAddress32 g_game_active_palette_buffer_address;
extern double g_frame_delta_time;
extern int32_t g_menu_is_loaded;
extern int32_t g_menu_is_track_picture_dirty;
extern FtSoftwareRendererResourceHandle *g_menu_title_sprite;
extern FtSoftwareRendererResourceHandle *g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern int32_t g_menu_is_key_conflict_shown;

int32_t ft_gfx_initialize_menu_scene_resources(void);
int ft_gfx_initialize_software_rasterizer(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);
int32_t ft_gfx_update_frontend_sequence_frame(void);
int ft_gfx_shutdown_game_runtime_resources(void);
void ft_gfx_no_op_after_direct_input_poll(void);

#endif /* FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H */
