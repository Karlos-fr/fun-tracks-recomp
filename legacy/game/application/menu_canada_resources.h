#ifndef FUNTRACKS_MENU_CANADA_RESOURCES_H
#define FUNTRACKS_MENU_CANADA_RESOURCES_H

#include "renderer/display_modes.h"
#include "base_types.h"
#include "application/script_player_runtime.h"
#include "renderer/world_scene.h"
#include "renderer/configure_current_display_mode.h"
#include "runtime/file_utility.h"
#include "renderer/lft_font.h"
#include "renderer/graphics_dispatch.h"

#define FT_CANADA_TEXTURE_FILE_COUNT 8
#define FT_CANADA_TEXTURE_PATH_STRIDE 50
#define FT_CANADA_TEXTURE_MAX_FILE_SIZE 1048576
#define FT_CANADA_TEXTURE_PAGE_SIZE 65536
#define FT_CANADA_SHADOW_BLOCK_SIZE 65536
#define FT_CANADA_SHADE_ROW_SIZE 256

extern void *memset(void *destination, int value, uint32_t count);

extern FtAddress32 g_gfx_software_framebuffer;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern int32_t g_menu_car_carousel_direction;
extern int32_t g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern int32_t g_menu_cd_check_timer;
extern int32_t g_menu_language_index;
extern int32_t g_app_system_font_handles[8];
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern FtAddress32 g_app_canada_texture_load_buffer;
extern FtAddress32 g_app_canada_shadow_workspace_allocation;
extern int32_t g_render_sequence_record_table_byte_size;
extern FtAddress32 g_render_sequence_record_table;
extern int32_t g_render_sequence_record_index;
extern int32_t g_render_sequence_frame_index;
extern int32_t g_menu_script_file_size;
extern FtAddress32 g_app_canada_texture_page_table_anchor[30];
extern FtAddress32 g_app_canada_shadow_tables[3];
extern double g_menu_preview_phase;
extern int32_t g_menu_car_mesh_file_size;
extern int32_t g_menu_car_placement_file_size;
extern int32_t g_menu_car_texture_size;
extern FtAddress32 g_menu_car_texture_allocation;
extern FtAddress32 g_world_dword_pool1000;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern FtAddress32 g_game_main_render_state_address;
extern uint32_t g_gfx_display_mode_index;
extern FtAddress32 g_menu_world_object_records;
extern char g_app_canada_texture_file_names[];
extern char g_app_canada_shadow_file_name[];

void ft_app_initialize_menu_canada_scene_resources(void);
void ft_app_load_menu_car_scene_resources(void);
int32_t ft_app_load_canada_texture_files_into_page_table(void);
int32_t ft_app_load_canada_shadow_data_and_build_shade_table(void);

#endif
