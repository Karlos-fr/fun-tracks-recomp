/*
 * Random unit float 0x004462B0. A file of its own: its constant pool
 * 0x0047AD50-0x0047AD67 (1/16384, 0.0f, 1.0) is given to the byte by this
 * file compiled alone, and its 1.0 is repeated by the next file (0x0047AD70).
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "math/generate_unit_random_float.h"

// FUNCTION: FUNWIN 0x004462B0
/* Return a random float in [0, 1) from 14 random bits, and log when it
 * falls outside [0, 1]. MSVC compares `result > 1.0` on the bits of the
 * float but still emits the 1.0 constant, as the original. */
float GenerateUnitRandomFloat(void)
{
    float result;

    result = (float)((rand() & 0x3fff) * (1.0 / 16384.0));
    if (result < 0.0f || result > 1.0) {
        DebugLog("FLUM SLUMP!!\n");
    }

    return result;
}
