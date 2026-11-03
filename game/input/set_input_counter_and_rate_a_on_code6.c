/**
 * @file set_input_counter_and_rate_a_on_code6.c
 * @brief Action « Quitter » du menu principal (0x00404590-0x004045BA).
 *
 * Fichier d'origine établi par sa réserve de constantes, 0x00479178 (0,01) : le fichier
 * suivant garde sa propre copie de 0,01 en 0x00479180. Profil du compilateur : MSVC 4.2
 * /O2 /G5.
 */

#include "game/application/record_bank_storage.h"
#include "game/data/absolute_symbols.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"

/* Origine : 0x00404590 SetInputCounterAndRateAOnCode6. */
/**
 * @brief Action « Quitter » (code 6) : bloque les commandes du menu et lance le fondu de sortie
 *        (g_menu_quit_fade_time) (voir set_input_counter_and_rate_a_on_code6.h).
 */
void ft_sys_set_input_counter_and_rate_a_on_code6(int32_t unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        ft_app_set_menu_input_lock_time(800);
        g_menu_quit_fade_time = 0.01;
    }
}
