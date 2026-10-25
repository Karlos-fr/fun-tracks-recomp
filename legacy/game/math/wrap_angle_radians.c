/*
 * WrapAngleRadians 0x00446460. A file of its own: its constant pool 0x0047AD98-0x0047ADA7 (0.0, 2 pi) holds its own
 * copy of 0.0, which the neighbouring files repeat (MSVC 4.2 keeps one copy
 * of a constant per file); compiled alone it gives that pool to the byte.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "math/wrap_angle_radians.h"

// FUNCTION: FUNWIN 0x00446460
/* Wrap an angle into [0, 2 pi). */
double WrapAngleRadians(double angle)
{
    if (angle < 0.0) {
        do {
            angle += 6.2831853071796;
        } while (angle < 0.0);
    }

    while (angle >= 6.2831853071796) {
        angle -= 6.2831853071796;
    }

    return angle;
}
