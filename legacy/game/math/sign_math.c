/*
 * Sign helpers 0x00446300-0x0044636D. A file of its own: its constant pool
 * 0x0047AD68-0x0047AD87 (0.0, 1.0, -1.0, -2.0) holds a second copy of the 1.0
 * of GenerateUnitRandomFloat (0x0047AD60) and a 0.0 that the next files repeat;
 * compiled alone it gives that pool to the byte. GetIntegerSign reads no
 * constant: kept with its neighbour, file not proven.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "math/sign_math.h"

// FUNCTION: FUNWIN 0x00446300
double ClassifyDoubleSign(double value)
{
    const unsigned long *words = (const unsigned long *)&value;
    unsigned long magnitude_high;
    unsigned long magnitude_low;

    if (value > 0.0) {
        return 1.0;
    }

    magnitude_high = words[1] & 0x7fffffffu;
    magnitude_low = words[0];
    if ((magnitude_high | magnitude_low) == 0) {
        return 0.0;
    }

    if (value < 0.0) {
        return -1.0;
    }
    return -2.0;
}

// FUNCTION: FUNWIN 0x00446350
long GetIntegerSign(long value)
{
    if (value > 0) {
        return 1;
    }
    if (value == 0) {
        return 0;
    }
    return (value < 0) - 2;
}
