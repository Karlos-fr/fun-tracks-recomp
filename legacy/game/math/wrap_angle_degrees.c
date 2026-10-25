/*
 * WrapAngleDegrees 0x00446400. A file of its own: its constant pool 0x0047AD88-0x0047AD97 (0.0, 360.0) holds its own
 * copy of 0.0, which the neighbouring files repeat (MSVC 4.2 keeps one copy
 * of a constant per file); compiled alone it gives that pool to the byte.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "math/wrap_angle_degrees.h"

// FUNCTION: FUNWIN 0x00446400
/* Wrap an angle into [0, 360). */
double WrapAngleDegrees(double angle)
{
    if (angle < 0.0) {
        do {
            angle += 360.0;
        } while (angle < 0.0);
    }

    while (angle >= 360.0) {
        angle -= 360.0;
    }

    return angle;
}
