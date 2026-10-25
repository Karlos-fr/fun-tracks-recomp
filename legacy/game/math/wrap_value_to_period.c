/*
 * WrapValueToPeriod 0x004464C0. A file of its own: its constant pool 0x0047ADA8-0x0047ADAF (0.0) holds its own
 * copy of 0.0, which the neighbouring files repeat (MSVC 4.2 keeps one copy
 * of a constant per file); compiled alone it gives that pool to the byte.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "math/wrap_value_to_period.h"

// FUNCTION: FUNWIN 0x004464C0
/* Wrap value into [0, period). */
double WrapValueToPeriod(double value, double period)
{
    if (value < 0.0) {
        while (value < 0.0) {
            value += period;
        }
    } else {
        while (value >= period) {
            value -= period;
        }
    }

    return value;
}
