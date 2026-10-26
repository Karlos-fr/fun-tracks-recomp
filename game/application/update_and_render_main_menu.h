#ifndef FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H
#define FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H

#include "game/application/main_menu_runtime.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_network_session.h"
#include "game/settings/settings_file.h"

extern uint8_t *g_menu_blend_palette;
extern int32_t g_menu_selector_spin_time;

void ft_app_update_and_render_main_menu(void);
int32_t ft_app_draw_software_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y);
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle);

extern FtMenuNetworkSession g_menu_network_session;
extern FtSettings g_settings_menu;

#endif /* FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H */
