#ifndef FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H
#define FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H

#include "renderer/display_menu_runtime.h"

extern uint8_t g_FtObservedAbsoluteData_0047DC40[4];
extern char g_menu_table_path[23];
extern char g_menu_color_file_path[23];
extern FtAddress32 g_menu_world_object_records;
extern long g_menu_sound_output_level;
extern long g_menu_local_ready_state;
extern double g_menu_credits_time;
extern long g_menu_frontend_result;
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern FtCdpDecoder g_menu_intro_decoder;
extern uint8_t g_FtObservedAbsoluteData_004BE5E0[16];
extern long g_menu_sound_available;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;
extern uint8_t g_FtObservedAbsoluteData_004BE62C[4];
extern long g_menu_pending_network_role_selection;
extern FtAddress32 g_menu_car_texture_allocation;
extern long g_game_skip_display_mode_prepass_once;
extern uint8_t g_FtObservedAbsoluteData_004BE72C[4];
extern FtAddress32 g_game_main_render_state_address;
extern FtAddress32 g_menu_track_sprites;
extern FtAddress32 g_menu_credits_first_sprite;
extern long g_menu_is_settings_saved;
extern uint8_t g_FtObservedAbsoluteData_004BE830[16];
extern uint8_t g_FtObservedAbsoluteData_004BE86C[8];
extern int32_t g_FtSoundQueueEnabledByOffset4BE874;
extern long g_menu_frame_tick;
extern long g_menu_car_spin_time;
extern FtAddress32 g_menu_intro_videos[6];
extern double g_FtInputRateBField4BE8A0;
extern uint8_t g_FtObservedAbsoluteData_004BE8A8[4];
extern FtAddress32 g_game_active_palette_buffer_address;
extern double g_frame_delta_time;
extern uint8_t g_FtObservedAbsoluteData_004BEB48[4];
extern long g_menu_is_loaded;
extern long g_menu_is_track_picture_dirty;
extern FtAddress32 g_menu_title_sprite;
extern long g_menu_track_picture_sprite;
extern FtAddress32 g_menu_car_select_pictures;
extern long g_menu_is_key_conflict_shown;

void ft_gfx_initialize_menu_scene_resources(void);
int ft_gfx_initialize_software_rasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context);
long ft_gfx_update_frontend_sequence_frame(void);
int ft_gfx_shutdown_game_runtime_resources(void);
void ft_gfx_no_op_after_direct_input_poll(void);

#endif /* FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H */
