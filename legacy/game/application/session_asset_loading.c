/* Audit 2026-10-17: reconstructed bodies 0x00419A80-0x0041B344 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "application/session_asset_loading.h"
#include "reconstruction/global_data_links.h"

/*
 * Placement, mesh, texture, font, and UI picture asset loading.
 *
 * Probable original compilation unit: 0x00419A80-0x0041B060
 * Compiler profile: MSVC 4.2 /O2
 */


/* Source: src/application/placement_data_loading.c */


extern void ft_diag_debug_log(const char *message, ...);
extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    long arena_index,
    unsigned long size);

extern unsigned long g_game_arena_allocated_byte_count;
extern FtAddress32 g_sim_level_placements;
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_race_view_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern FtAddress32 g_car_placement_data;
extern FtAddress32 g_race_memory_arena;
extern char g_track_directory_prefix[64];

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CAR_PLACEMENT_FILE_NAME "CARS\\CARS.PLC"
#define FT_LEVEL_PLACEMENT_PATH_FORMAT "LEVELS\\%s%s.PLC"
#define FT_LEVEL_PLACEMENT_DATA g_sim_level_placements
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_CAR_PLACEMENT_DATA g_car_placement_data
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

/* Origine : 0x00419A80 LoadPlacementData. */
void ft_app_load_placement_data(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    unsigned long file_size;
    FtAddress32 allocation;

    sprintf(
        file_name,
        FT_LEVEL_PLACEMENT_PATH_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (unsigned long)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_LEVEL_PLACEMENT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_LEVEL_PLACEMENT_DATA;
    }
    *(FtAddress32 *)&FT_LEVEL_PLACEMENT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);

    sprintf(file_name, FT_CAR_PLACEMENT_FILE_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (unsigned long)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_CAR_PLACEMENT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_CAR_PLACEMENT_DATA;
    }
    *(FtAddress32 *)&FT_CAR_PLACEMENT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);
}


/* Source: src/application/mesh_data_loading.c */


extern void ft_diag_debug_log(const char *message, ...);
extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    long arena_index,
    unsigned long size);

extern unsigned long g_game_arena_allocated_byte_count;
extern char g_car_asset_directory_name[32];
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_car_mesh_data;
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_race_view_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern FtAddress32 g_race_memory_arena;
extern char g_track_directory_prefix[64];

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_CAR_ASSET_DIRECTORY_NAME g_car_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CAR_MESH_PATH_FORMAT "%sCARS.MSH"
#define FT_LEVEL_MESH_PATH_FORMAT "LEVELS\\%s%s.MSH"
#define FT_LEVEL_MESH_DATA g_level_mesh_data
#define FT_CAR_MESH_DATA g_car_mesh_data
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

/* Origine : 0x00419BC0 LoadMeshData. */
void ft_app_load_mesh_data(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    unsigned long file_size;
    FtAddress32 allocation;

    sprintf(
        file_name,
        FT_LEVEL_MESH_PATH_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (unsigned long)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_LEVEL_MESH_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_LEVEL_MESH_DATA;
    }
    *(FtAddress32 *)&FT_LEVEL_MESH_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);

    sprintf(file_name, FT_CAR_MESH_PATH_FORMAT, FT_CAR_ASSET_DIRECTORY_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (unsigned long)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_CAR_MESH_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_CAR_MESH_DATA;
    }
    *(FtAddress32 *)&FT_CAR_MESH_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);
}


/* Source: src/application/texture_data_loading.c */


extern char *strcpy(char *destination, const char *source);
extern char *strcat(char *destination, const char *source);

extern void ft_diag_debug_log(const char *format, ...);
extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_from_memory_arena(
    FtAddress32 arena,
    unsigned long size);

extern unsigned long g_game_arena_allocated_byte_count;
extern char g_car_asset_directory_name[32];
extern char g_app_light_sprite_name[16];
extern char g_app_smoke_sprite_name[16];
extern char g_app_dark_smoke_sprite_name[16];
extern char g_app_explosion_sprite_name[16];
extern char g_app_explosion_smoke_sprite_name[16];
extern char g_app_misc_sprite_name[16];
extern char g_app_general_asset_directory_name[32];
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_race_view_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern FtAddress32 g_race_memory_arena;
extern char g_track_directory_prefix[64];

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_CAR_TEXTURE_DIRECTORY g_car_asset_directory_name
#define FT_GENERAL_LIGHT_NAME g_app_light_sprite_name
#define FT_GENERAL_SMOKE_NAME g_app_smoke_sprite_name
#define FT_GENERAL_DARKSMOK_NAME g_app_dark_smoke_sprite_name
#define FT_GENERAL_BOOM_NAME g_app_explosion_sprite_name
#define FT_GENERAL_EXSMOKE_NAME g_app_explosion_smoke_sprite_name
#define FT_GENERAL_DIVSPR_NAME g_app_misc_sprite_name
#define FT_GENERAL_TEXTURE_DIRECTORY g_app_general_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CARS_TEXTURE_JOINED_FORMAT "%sCARS.TEX"
#define FT_TEXTURE_EXTENSION ".TEX" /* literal of this unit, 0x00498BB8 */
#define FT_CARS_TEXTURE_SEPARATED_FORMAT "%s\\CARS.TEX"
#define FT_LEVEL_TEXTURE_FORMAT "LEVELS\\%s%s.TEX"
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

#define FT_ALIGNED_TEX_SIZE(size_value) \
    (((FtAddress32)(size_value) + (FT_TEXTURE_ALIGNMENT_BYTES - 1)) & \
     ~(FtAddress32)(FT_TEXTURE_ALIGNMENT_BYTES - 1))

#define FT_TEXTURE_LEVEL_BASE g_race_level_texture_addresses[0]
#define FT_VOLATILE_TEXTURE_LEVEL_BASE g_race_level_texture_addresses[0]
#define FT_TEXTURE_CARS_BASE g_race_level_texture_addresses[1]
#define FT_TEXTURE_DIVSPR_BASE g_race_level_texture_addresses[2]
#define FT_TEXTURE_LIGHT_BASE g_race_level_texture_addresses[3]
#define FT_TEXTURE_SMOKE_BASE g_race_level_texture_addresses[4]
#define FT_TEXTURE_DARKSMOK_BASE g_race_level_texture_addresses[5]
#define FT_TEXTURE_BOOM_BASE g_race_level_texture_addresses[6]
#define FT_TEXTURE_EXSMOKE_BASE g_race_level_texture_addresses[7]
#define FT_TEXTURE_END_BASE g_race_level_texture_addresses[8]
#define FT_LEVEL_TEXTURE_ALIGNED_SIZE (*(FtAddress32 *)&g_race_level_texture_size)

/* Origine : 0x00419D00 LoadTextureData. */
/*
 * Loads the active level texture pack, car textures and shared general texture
 * packs into one aligned allocation, then stores the adjusted texture pointers.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_load_texture_data(void)
{
    FtTextureLoadWorkspace workspace;
    FtFsFile *texture_file;
    unsigned long light_texture_size;
    unsigned long total_texture_size;
    FtAddress32 allocation_base;
    FtAddress32 aligned_allocation_base;

    sprintf(
        workspace.texture_path,
        FT_LEVEL_TEXTURE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    total_texture_size = FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.level_texture_size = total_texture_size;
    FT_LEVEL_TEXTURE_ALIGNED_SIZE = total_texture_size;
    ft_fs_close(texture_file);

    sprintf(workspace.texture_path, FT_CARS_TEXTURE_SEPARATED_FORMAT, FT_CAR_TEXTURE_DIRECTORY);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_CARS_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.cars_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_LIGHT_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_LIGHT_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    light_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_SMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_SMOKE_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.smoke_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DARKSMOK_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_DARKSMOK_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.darksmok_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_BOOM_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_BOOM_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.boom_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_EXSMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_EXSMOKE_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.exsmoke_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DIVSPR_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    FT_TEXTURE_DIVSPR_BASE = total_texture_size;
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.divspr_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    FT_TEXTURE_END_BASE = total_texture_size;
    total_texture_size += FT_TEXTURE_ALIGNMENT_BYTES;
    allocation_base = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        total_texture_size + (FT_TEXTURE_ALIGNMENT_BYTES - 1));
    FT_TEXTURE_LEVEL_BASE = allocation_base;
    allocation_base = FT_VOLATILE_TEXTURE_LEVEL_BASE;
    FT_ARENA_ALLOCATED_BYTE_COUNT += total_texture_size +
                                     (FT_TEXTURE_ALIGNMENT_BYTES - 1);
    if (allocation_base == 0u) {
        ft_app_fatal_out_of_memory();
    }

    aligned_allocation_base = FT_ALIGNED_TEX_SIZE(FT_TEXTURE_LEVEL_BASE);
    FT_VOLATILE_TEXTURE_LEVEL_BASE = aligned_allocation_base;
    FT_TEXTURE_CARS_BASE += aligned_allocation_base;
    FT_TEXTURE_DIVSPR_BASE += aligned_allocation_base;
    FT_TEXTURE_LIGHT_BASE += aligned_allocation_base;
    FT_TEXTURE_SMOKE_BASE += aligned_allocation_base;
    FT_TEXTURE_DARKSMOK_BASE += aligned_allocation_base;
    FT_TEXTURE_BOOM_BASE += aligned_allocation_base;
    FT_TEXTURE_EXSMOKE_BASE += aligned_allocation_base;
    FT_TEXTURE_END_BASE += aligned_allocation_base;

    sprintf(
        workspace.texture_path,
        FT_LEVEL_TEXTURE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_LEVEL_BASE, workspace.level_texture_size);
    ft_fs_close(texture_file);

    sprintf(workspace.texture_path, FT_CARS_TEXTURE_JOINED_FORMAT, FT_CAR_TEXTURE_DIRECTORY);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_CARS_BASE, workspace.cars_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_LIGHT_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_LIGHT_BASE, light_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_SMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_SMOKE_BASE, workspace.smoke_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DARKSMOK_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_DARKSMOK_BASE, workspace.darksmok_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_BOOM_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_BOOM_BASE, workspace.boom_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_EXSMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_EXSMOKE_BASE, workspace.exsmoke_texture_size);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DIVSPR_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_DIVSPR_BASE, workspace.divspr_texture_size);
    ft_fs_close(texture_file);
}


/* Preserve the prototype visible before the later loaders in the original unit. */

/* Source: src/application/font_assets_loading.c */


extern void ft_diag_debug_log(const char *message, ...);
extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    long arena_index,
    unsigned long size);
extern long ft_render_load_lft_font(const char *file_name, long option);

extern unsigned long g_game_arena_allocated_byte_count;
extern FtAddress32 g_sim_ignition_bitmap_font_data;
extern FtAddress32 g_race_memory_arena;
extern char g_font_asset_directory_name[32];

#define FT_ARENA_ALLOCATED_BYTE_COUNT g_game_arena_allocated_byte_count
#define FT_FONT_DIRECTORY g_font_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_SPEED_H_FONT_PATH "%s\\speed_h.lft"
#define FT_POS_H_FONT_PATH "%s\\pos_h.lft"
#define FT_YELLOW_H_FONT_PATH "%s\\yellow_h.lft"
#define FT_SPEED_FONT_PATH "%s\\speed.lft"
#define FT_POS_FONT_PATH "%s\\pos.lft"
#define FT_YELLOW_FONT_PATH "%s\\yellow.lft"
#define FT_SPEED_S_FONT_PATH "%s\\speed_s.lft"
#define FT_POS_S_FONT_PATH "%s\\pos_s.lft"
#define FT_FONT_HANDLE_ERROR "Cannot get a font handle\n"
#define FT_YELLOW_S_FONT_PATH "%s\\yellow_s.lft"
#define FT_IGNITION_FONT_PATH "%s\\IGNITION.FNT"
#define FT_IGNITION_FONT_DATA g_sim_ignition_bitmap_font_data
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

#define FT_LOAD_FONT(destination, path_format) \
    do { \
        sprintf(file_name, (path_format), FT_FONT_DIRECTORY); \
        (destination) = ft_render_load_lft_font(file_name, 0); \
        if ((destination) == -1) { \
            ft_diag_debug_log(FT_FONT_HANDLE_ERROR); \
            exit(-1); \
        } \
    } while (0)

/* Origine : 0x0041AC30 LoadFonts. */
void ft_app_load_fonts(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    unsigned long file_size;
    FtAddress32 allocation;

    sprintf(file_name, FT_IGNITION_FONT_PATH, FT_FONT_DIRECTORY);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (unsigned long)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_IGNITION_FONT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_IGNITION_FONT_DATA;
    }
    *(FtAddress32 *)&FT_IGNITION_FONT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);

    FT_LOAD_FONT((*(long *)&g_race_resource_handles[17]), FT_YELLOW_S_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[23]), FT_POS_S_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[26]), FT_SPEED_S_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[18]), FT_YELLOW_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[24]), FT_POS_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[27]), FT_SPEED_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[19]), FT_YELLOW_H_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[25]), FT_POS_H_FONT_PATH);
    FT_LOAD_FONT((*(long *)&g_race_resource_handles[28]), FT_SPEED_H_FONT_PATH);
}


/* Source: src/application/ui_picture_assets_exact.c */


extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    long arena_index,
    unsigned long size);

extern unsigned long g_game_arena_allocated_byte_count;
extern FtAddress32 g_race_memory_arena;
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern FtAddress32 g_app_pokal_pic_data;

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

#define FT_S_PANGFX_FILE "s_pangfx.pic"
#define FT_S_PANGFX_ERROR "Error while trying to read S_PANGFX.PIC\n"
#define FT_N_PANGFX_FILE "n_pangfx.pic"
#define FT_N_PANGFX_ERROR "Error while trying to read N_PANGFX.PIC\n"
#define FT_H_PAN1_FILE "h_pan1.pic"
#define FT_H_PAN1_ERROR "Error while trying to read H_PAN1.PIC\n"
#define FT_H_PAN2_FILE "h_pan2.pic"
#define FT_H_PAN2_ERROR "Error while trying to read H_PAN2.PIC\n"
#define FT_S_SIGNS_FILE "s_signs.pic"
#define FT_S_SIGNS_ERROR "Error while trying to read S_SIGNS.PIC\n"
#define FT_N_SIGNS_FILE "n_signs.pic"
#define FT_N_SIGNS_ERROR "Error while trying to read N_SIGNS.PIC\n"
#define FT_H_SIGNS_FILE "h_signs.pic"
#define FT_H_SIGNS_ERROR "Error while trying to read H_SIGNS.PIC\n"
#define FT_POKAL_FILE "pokal.pic"
#define FT_POKAL_ERROR "Error while trying to read POKAL.PIC\n"

#define FT_S_PANGFX_DATA g_app_s_pan_gfx_pic_data
#define FT_N_PANGFX_DATA g_app_n_pan_gfx_pic_data
#define FT_H_PAN1_DATA g_app_h_pan1_pic_data
#define FT_H_PAN2_DATA g_app_h_pan2_pic_data
#define FT_S_SIGNS_DATA g_app_s_signs_pic_data
#define FT_N_SIGNS_DATA g_app_n_signs_pic_data
#define FT_H_SIGNS_DATA g_app_h_signs_pic_data
#define FT_POKAL_DATA g_app_pokal_pic_data

#define FT_LOAD_UI_PICTURE(file_name, error_message, destination) \
    do { \
        file_handle = ft_fs_open_read((file_name)); \
        if (file_handle == NULL) { \
            ft_diag_debug_log((error_message)); \
            exit(1); \
        } \
        file_size = (unsigned long)ft_fs_get_size(file_handle); \
        allocation = ft_platform_allocate_named_memory_arena_block( \
            (long)FT_MAIN_MEMORY_ARENA, file_size); \
        (destination) = allocation; \
        FT_ARENA_ALLOCATED_BYTE_COUNT += file_size; \
        if (allocation == 0u) { \
            ft_app_fatal_out_of_memory(); \
            allocation = (destination); \
        } \
        *(FtAddress32 *)&(destination) = allocation; \
        (void)ft_fs_read(file_handle, (void *)allocation, file_size); \
        (void)ft_fs_close(file_handle); \
    } while (0)

/* Origine : 0x0041AF60 LoadUiPictureAssets. */
void ft_app_load_ui_picture_assets(void)
{
    FtFsFile *file_handle;
    unsigned long file_size;
    FtAddress32 allocation;
    unsigned long pokal_file_size;
    FtFsFile *pokal_file_handle;

    FT_LOAD_UI_PICTURE(
        FT_S_PANGFX_FILE, FT_S_PANGFX_ERROR, FT_S_PANGFX_DATA);
    FT_LOAD_UI_PICTURE(
        FT_N_PANGFX_FILE, FT_N_PANGFX_ERROR, FT_N_PANGFX_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_PAN1_FILE, FT_H_PAN1_ERROR, FT_H_PAN1_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_PAN2_FILE, FT_H_PAN2_ERROR, FT_H_PAN2_DATA);
    FT_LOAD_UI_PICTURE(
        FT_S_SIGNS_FILE, FT_S_SIGNS_ERROR, FT_S_SIGNS_DATA);
    FT_LOAD_UI_PICTURE(
        FT_N_SIGNS_FILE, FT_N_SIGNS_ERROR, FT_N_SIGNS_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_SIGNS_FILE, FT_H_SIGNS_ERROR, FT_H_SIGNS_DATA);
    pokal_file_handle = ft_fs_open_read(FT_POKAL_FILE);
    if (pokal_file_handle == NULL) {
        ft_diag_debug_log(FT_POKAL_ERROR);
        exit(1);
    }
    pokal_file_size = (unsigned long)ft_fs_get_size(pokal_file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (long)FT_MAIN_MEMORY_ARENA, pokal_file_size);
    FT_POKAL_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += pokal_file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_POKAL_DATA;
    }
    *(FtAddress32 *)&FT_POKAL_DATA = allocation;
    (void)ft_fs_read(pokal_file_handle, (void *)allocation, pokal_file_size);
    (void)ft_fs_close(pokal_file_handle);
}


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Defined by game_lifecycle_graphics.c (0x00494A10). */
extern char g_car_asset_directory_name[32];

/* Origine : 0x00525E60 g_FtLevelMeshData. */
FtAddress32 g_level_mesh_data;

/* Origine : 0x00527F34 g_FtCarMeshData. */
FtAddress32 g_car_mesh_data;

/* Origine : 0x00552FC8 g_FtCarPlacementData. */
FtAddress32 g_car_placement_data;

/* Origine : 0x00563C08 g_FtSPanGfxPicData. */
FtAddress32 g_app_s_pan_gfx_pic_data;

/* Origine : 0x00563C00 g_FtNPanGfxPicData. */
FtAddress32 g_app_n_pan_gfx_pic_data;

/* Origine : 0x0058A430 g_FtHPan1PicData. */
FtAddress32 g_app_h_pan1_pic_data;

/* Origine : 0x0058A440 g_FtHPan2PicData. */
FtAddress32 g_app_h_pan2_pic_data;

/* Origine : 0x0054F990 g_FtSSignsPicData. */
FtAddress32 g_app_s_signs_pic_data;

/* Origine : 0x0054F910 g_FtNSignsPicData. */
FtAddress32 g_app_n_signs_pic_data;

/* Origine : 0x0054F950 g_FtHSignsPicData. */
FtAddress32 g_app_h_signs_pic_data;

/* Origine : 0x0058A43C g_FtPokalPicData. */
FtAddress32 g_app_pokal_pic_data;

/* Data of this object in original address order, moved from the
 * reconstruction scaffolding (original .data layout). */

/* Defined by game_lifecycle_graphics.c (0x00497210). */
extern char g_app_light_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497220). */
extern char g_app_smoke_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497230). */
extern char g_app_dark_smoke_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497240). */
extern char g_app_explosion_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497250). */
extern char g_app_explosion_smoke_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497260). */
extern char g_app_misc_sprite_name[16];

/* Defined by game_lifecycle_graphics.c (0x00497270). */
extern char g_app_general_asset_directory_name[32];

/* End of moved data. */
