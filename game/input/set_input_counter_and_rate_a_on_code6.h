/**
 * @file set_input_counter_and_rate_a_on_code6.h
 * @brief Action « Quitter » du menu principal.
 */
#ifndef FUNTRACKS_PLATFORM_SET_INPUT_COUNTER_AND_RATE_A_ON_CODE6_H
#define FUNTRACKS_PLATFORM_SET_INPUT_COUNTER_AND_RATE_A_ON_CODE6_H

#include "game/input/input_mode_switch.h"

/**
 * @brief Action « Quitter » (code 6) : bloque les commandes du menu et lance le fondu de sortie
 *        (g_menu_quit_fade_time).
 * @param unused Ignoré.
 * @param code Code de l'action ; seul 6 agit.
 */
void ft_sys_set_input_counter_and_rate_a_on_code6(int32_t unused, unsigned char code);

#endif /* FUNTRACKS_PLATFORM_SET_INPUT_COUNTER_AND_RATE_A_ON_CODE6_H */
