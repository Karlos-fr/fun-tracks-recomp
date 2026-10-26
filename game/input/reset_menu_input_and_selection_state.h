#ifndef FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H
#define FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H

#include "game/input/input_mode_switch.h"

void ft_sys_set_input_counter_and_rate_b_on_code6(int32_t unused, unsigned char code);
/**
 * Code 6 (entrée « Jeu en réseau ») : ferme la session réseau, laisse le joueur en choisir une,
 * puis prépare la page du réseau ou revient au menu.
 *
 * Parameters:
 *   unused: ignored first caller argument.
 *   code: command byte; only value 6 runs the reinitialization sequence.
 * Returns: nothing.
 */
void ft_sys_reinitialize_runtime_subsystems_for_mode_change(
    int32_t unused,
    unsigned char code);
void ft_sys_reset_input_defaults_preserving_selected_fields_on_code6(
    int32_t unused,
    unsigned char code);
void ft_sys_delete_bundled_ghost_files_on_code6(
    int32_t unused,
    unsigned char code);
void ft_sys_reset_menu_input_and_selection_state(void);

#endif /* FUNTRACKS_PLATFORM_RESET_MENU_INPUT_AND_SELECTION_STATE_H */
