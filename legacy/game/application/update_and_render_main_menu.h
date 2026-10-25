#ifndef FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H
#define FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H

#include "application/main_menu_runtime.h"

extern uint8_t g_FtObservedAbsoluteData_004BE710[4];
extern uint8_t g_FtObservedAbsoluteData_004BE718[4];
extern uint8_t g_FtObservedAbsoluteData_004BE720[8];

void ft_app_update_and_render_main_menu(void);
int32_t ft_app_draw_software_resource_at_pixel_position(
    uint32_t resource,
    int32_t x,
    int32_t y);
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    uint32_t resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle);

#endif /* FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H */
