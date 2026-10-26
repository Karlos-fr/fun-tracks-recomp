#ifndef FUNTRACKS_SESSION_ASSET_LOADING_H
#define FUNTRACKS_SESSION_ASSET_LOADING_H

#include "game/data/global_data_links.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/software/lft_font.h"
#include "game/application/fatal_error.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/application_diagnostics.h"
#include "platform/ft_fs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/base_types.h"

/* Shared declarations for the session asset loading compilation unit. */

enum FtSessionAssetConstant {
    FT_TEXTURE_ALIGNMENT_BYTES = 0x10000
};



extern uint32_t g_game_arena_allocated_byte_count;
extern char g_car_asset_directory_name[];
extern char g_app_light_sprite_name[];
extern char g_app_smoke_sprite_name[];
extern char g_app_dark_smoke_sprite_name[];
extern char g_app_explosion_smoke_sprite_name[];
extern char g_app_misc_sprite_name[];
extern char g_app_general_asset_directory_name[];

extern FtSimPlacementTable *g_sim_level_placements;
extern uint8_t *g_car_placement_data;
extern uint8_t *g_level_mesh_data;
extern uint8_t *g_car_mesh_data;
extern uint8_t *g_sim_ignition_bitmap_font_data;
extern int32_t g_race_memory_arena;
extern uint8_t *g_app_s_pan_gfx_pic_data;
extern uint8_t *g_app_n_pan_gfx_pic_data;
extern uint8_t *g_app_h_pan1_pic_data;
extern uint8_t *g_app_h_pan2_pic_data;
extern uint8_t *g_app_s_signs_pic_data;
extern uint8_t *g_app_n_signs_pic_data;
extern uint8_t *g_app_h_signs_pic_data;
extern uint8_t *g_app_pokal_pic_data;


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
extern char g_track_directory_prefix[64];

typedef struct FtTextureLoadWorkspace {
    char texture_path[52];
    uint32_t level_texture_size;
    uint32_t cars_texture_size;
    uint32_t smoke_texture_size;
    uint32_t darksmok_texture_size;
    uint32_t boom_texture_size;
    uint32_t exsmoke_texture_size;
    uint32_t divspr_texture_size;
    char texture_name[52];
} FtTextureLoadWorkspace;


void ft_app_load_placement_data(void);
void ft_app_load_mesh_data(void);
void ft_app_load_texture_data(void);
void ft_app_load_fonts(void);
void ft_app_load_ui_picture_assets(void);
#endif /* FUNTRACKS_SESSION_ASSET_LOADING_H */
