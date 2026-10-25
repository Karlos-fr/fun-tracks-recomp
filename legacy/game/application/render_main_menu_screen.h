#ifndef FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H
#define FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H

#include "application/main_menu_runtime.h"

void ft_app_render_main_menu_screen(void);
void ft_app_render_race_results(void);
char *ft_app_format_duration_for_race_results(double elapsed_seconds);
void ft_app_render_menu_world_object_preview(
    long object_key,
    long angle_delta,
    double preview_scale,
    long x_offset,
    long y_offset);
int ft_app_submit_menu_software_render_state(FtAddress32 *state);
void ft_app_advance_and_submit_software_render_frame(void);
void ft_app_initialize_input_defaults(void);

#endif /* FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H */
