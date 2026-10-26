/*
 * Input counter and rate A reset on code 6 (0x00404590-0x004045BA).
 *
 * Original file proven by its constant pool, 0x00479178 (0.01): the next file
 * keeps its own copy of 0.01 at 0x00479180.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "game/application/record_bank_storage.h"
#include "game/data/absolute_symbols.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"

/* Double view of input rate A (low dword symbol at 0x004BE8C0). */

/* Origine : 0x00404590 SetInputCounterAndRateAOnCode6. */
void ft_sys_set_input_counter_and_rate_a_on_code6(int32_t unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        ft_app_set_menu_input_lock_time(0x320);
        g_menu_quit_fade_time = 0.01;
    }
}
