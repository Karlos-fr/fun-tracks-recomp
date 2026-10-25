#ifndef FUNTRACKS_SESSION_ASSET_LOADING_H
#define FUNTRACKS_SESSION_ASSET_LOADING_H

#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base_types.h"

/* Shared declarations for the session asset loading compilation unit. */

enum {
    FT_OPEN_BINARY_READ = 0x8000,
    FT_TEXTURE_ALIGNMENT_BYTES = 0x10000
};


extern void ft_diag_debug_log(const char *message, ...);
extern void ft_diag_debug_log(const char *format, ...);
extern void ft_app_fatal_out_of_memory(void);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    long arena_index,
    unsigned long size);
extern long ft_render_load_lft_font(const char *file_name, long option);

extern unsigned long g_game_arena_allocated_byte_count;
extern char g_car_asset_directory_name[];
extern char g_app_light_sprite_name[];
extern char g_app_smoke_sprite_name[];
extern char g_app_dark_smoke_sprite_name[];
extern char g_app_explosion_smoke_sprite_name[];
extern char g_app_misc_sprite_name[];
extern char g_app_general_asset_directory_name[];

extern FtAddress32 g_sim_animated_object_count_pointer;
extern FtAddress32 g_car_placement_data;
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_car_mesh_data;
extern FtAddress32 g_sim_ignition_bitmap_font_data;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern FtAddress32 g_app_pokal_pic_data;

extern uint8_t g_FtObservedAbsoluteData_005285E0[536];

extern char g_track_region_name[128];
extern char g_track_directory_prefix[64];
extern unsigned char g_FtObservedAbsoluteData_005530F0[200];
extern unsigned char g_FtObservedAbsoluteData_0054F974[8];

typedef struct FtTextureLoadWorkspace {
    char texture_path[52];
    unsigned long level_texture_size;
    unsigned long cars_texture_size;
    unsigned long smoke_texture_size;
    unsigned long darksmok_texture_size;
    unsigned long boom_texture_size;
    unsigned long exsmoke_texture_size;
    unsigned long divspr_texture_size;
    char texture_name[52];
} FtTextureLoadWorkspace;


void ft_app_load_placement_data(void);
void ft_app_load_mesh_data(void);
void ft_app_load_texture_data(void);
void ft_app_load_fonts(void);
void ft_app_load_ui_picture_assets(void);
#endif /* FUNTRACKS_SESSION_ASSET_LOADING_H */
