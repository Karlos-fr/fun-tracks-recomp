/*
 * Input counter and rate A reset on code 6 (0x00404590-0x004045BA).
 *
 * Original file proven by its constant pool, 0x00479178 (0.01): the next file
 * keeps its own copy of 0.01 at 0x00479180.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "application/record_bank_storage.h"
#include "reconstruction/absolute_symbols.h"
#include "platform/set_input_counter_and_rate_a_on_code6.h"

/* Double view of input rate A (low dword symbol at 0x004BE8C0). */
#define FT_INPUT_RATE_A g_FtInputRateAField4BE8C0

/* Origine : 0x00404590 SetInputCounterAndRateAOnCode6. */
void ft_sys_set_input_counter_and_rate_a_on_code6(long unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        SetInputCounterByOffset4C4E5C(0x320);
        FT_INPUT_RATE_A = 0.01;
    }
}
