#ifndef FUNTRACKS_MENU_CANADA_RESOURCES_H
#define FUNTRACKS_MENU_CANADA_RESOURCES_H

#include "base_types.h"

#define FT_CANADA_TEXTURE_FILE_COUNT 8
#define FT_CANADA_TEXTURE_PATH_STRIDE 50
#define FT_CANADA_TEXTURE_MAX_FILE_SIZE 1048576
#define FT_CANADA_TEXTURE_PAGE_SIZE 65536
#define FT_CANADA_SHADOW_BLOCK_SIZE 65536
#define FT_CANADA_SHADE_ROW_SIZE 256

extern long ft_render_measure_lft_text_width(const char *text, long font_slot);
extern long ft_render_lft_text(const char *text, long font_slot, long x, long y);
extern void ft_gfx_present_software_framebuffer(void);
extern void ft_render_graphics_backend_dispatch30(FtAddress32 value);
extern long ft_file_get_file_size_by_path(const char *file_name);
extern long ft_file_read_exact_file_slice_at_offset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
extern long ft_app_initialize_script_player_from_li_chunks(
    void *first_chunk,
    const unsigned long *primary_lookup_table,
    const unsigned long *secondary_lookup_values);
extern long ft_scene_build_texture_mipmaps(
    FtAddress32 state,
    long width,
    long height,
    long x,
    long y,
    long count,
    FtAddress32 table_a,
    FtAddress32 table_b,
    FtAddress32 palette);
extern long ft_scene_allocate_world_spatial_object(
    FtAddress32 owner_slot,
    FtAddress32 bounds,
    FtAddress32 user,
    unsigned long field_1e,
    unsigned long field_20,
    long radius,
    unsigned long field_24);
extern void *memset(void *destination, int value, unsigned long count);

extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_menu_car_mesh_file;
extern FtAddress32 g_menu_script_file;
extern long g_menu_car_carousel_direction;
extern long g_menu_skip_frontend_update;
extern FtAddress32 g_menu_car_placement_file;
extern long g_menu_cd_check_timer;
extern long g_menu_language_index;
extern int32_t g_app_system_font_handles[8];
extern double g_menu_ripple_in_time;
extern FtAddress32 g_menu_palette;
extern FtAddress32 g_app_canada_texture_load_buffer;
extern FtAddress32 g_app_canada_shadow_workspace_allocation;
extern int32_t g_render_sequence_record_table_byte_size;
extern FtAddress32 g_render_sequence_record_table;
extern int32_t g_render_sequence_record_index;
extern int32_t g_render_sequence_frame_index;
extern long g_FtObservedAbsoluteData_004BE734;
extern FtAddress32 g_app_canada_texture_page_table_anchor[30];
extern FtAddress32 g_app_canada_shadow_tables[3];
extern uint8_t g_FtObservedAbsoluteData_004BF570[12];
extern long g_FtMenuPlacementStateB;
extern long g_menu_car_placement_file_size;
extern long g_FtObservedAbsoluteData_004BE814;
extern uint8_t g_FtObservedAbsoluteData_004BE658[4];
extern FtAddress32 g_world_dword_pool1000;
extern FtAddress32 g_gfx_active_level_shadow_data;
extern FtAddress32 g_game_main_render_state_address;
extern long g_FtDisplayModeIndexByOffset4BE730;
extern unsigned long g_display_dimensions[];
extern FtAddress32 g_menu_world_object_records;
extern char g_app_canada_texture_file_names[];
extern char g_app_canada_shadow_file_name[];

void ft_app_initialize_menu_canada_scene_resources(void);
void LoadMenuCarSceneResources(void);
long ft_app_load_canada_texture_files_into_page_table(void);
long ft_app_load_canada_shadow_data_and_build_shade_table(void);

#endif
