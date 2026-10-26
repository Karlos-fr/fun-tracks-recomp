#ifndef FUNTRACKS_MENU_CANADA_RESOURCES_H
#define FUNTRACKS_MENU_CANADA_RESOURCES_H

#include "game/renderer/display_modes.h"
#include "game/renderer/display_menu_runtime.h"
#include "game/base_types.h"
#include "game/application/script_player_runtime.h"
#include "render/world/world_scene.h"
#include "game/renderer/configure_current_display_mode.h"
#include "platform/engine/file_utility.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"

#define FT_CANADA_TEXTURE_FILE_COUNT 8
#define FT_CANADA_TEXTURE_PATH_STRIDE 50
#define FT_CANADA_TEXTURE_MAX_FILE_SIZE 1048576
#define FT_CANADA_TEXTURE_PAGE_SIZE 65536
#define FT_CANADA_SHADOW_BLOCK_SIZE 65536
#define FT_CANADA_SHADE_ROW_SIZE 256

extern void *memset(void *destination, int value, uint32_t count);


void ft_app_initialize_menu_canada_scene_resources(void);
void ft_app_load_menu_car_scene_resources(void);
int32_t ft_app_load_canada_texture_files_into_page_table(void);
int32_t ft_app_load_canada_shadow_data_and_build_shade_table(void);

#endif
