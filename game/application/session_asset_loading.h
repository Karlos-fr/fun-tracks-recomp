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




extern uint8_t *g_car_placement_data;
extern uint8_t *g_level_mesh_data;
extern uint8_t *g_car_mesh_data;
extern uint8_t *g_app_s_pan_gfx_pic_data;
extern uint8_t *g_app_n_pan_gfx_pic_data;
extern uint8_t *g_app_h_pan1_pic_data;
extern uint8_t *g_app_h_pan2_pic_data;
extern uint8_t *g_app_s_signs_pic_data;
extern uint8_t *g_app_n_signs_pic_data;
extern uint8_t *g_app_h_signs_pic_data;
extern uint8_t *g_app_pokal_pic_data;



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
