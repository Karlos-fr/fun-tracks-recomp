#ifndef FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H
#define FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H

#include "platform/input_mode_switch.h"

void ft_sys_set_input_counter_and_rate_b_on_code6(long unused, unsigned char code);
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    long unused,
    unsigned char code);
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    unsigned long unused,
    unsigned char code);
void ft_sys_delete_bundled_ghost_files_on_code6(
    unsigned long unused,
    unsigned char code);
void ft_sys_reset_menu_input_and_selection_state(void);

#endif /* FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H */
