/* Audit 2026-10-17: reconstructed bodies 0x00411D00-0x00411FDD inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Functional grouping; original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2 /G5. */
#include "math/cubic_interpolation_segments.h"


// FUNCTION: FUNWIN 0x00411D00
void SampleCubicInterpolationSegments(
    int32_t x0, int32_t y0,
    int32_t x1, int32_t y1,
    int32_t x2, int32_t y2,
    int32_t x3, int32_t y3,
    int16_t *out)
{
    float A[4];
    float C[4];
    float B[4];
    float D[4];
    int32_t h0;
    int32_t base;
    int32_t h2;
    int32_t h1;
    int32_t i;

    C[1] = (float)(y2 - y0) / (float)(x2 - x0);
    C[2] = (float)(y3 - y1) / (float)(x3 - x1);

    h0 = x1 - x0;
    A[0] = ((C[1] + 1.2f) * (float)h0 + (float)(2 * (y0 - y1))) /
           (float)(h0 * h0 * h0);
    B[0] = ((float)(3 * (y1 - y0)) - (C[1] + 2.4f) * (float)h0) /
           (float)(h0 * h0);
    D[0] = (float)y0;

    h1 = x2 - x1;
    A[1] = ((C[1] + C[2]) * (float)h1 + (float)(2 * (y1 - y2))) /
           (float)(h1 * h1 * h1);
    B[1] = ((float)(3 * (y2 - y1)) - (2.0f * C[1] + C[2]) * (float)h1) /
           (float)(h1 * h1);
    D[1] = (float)y1;

    h2 = x3 - x2;
    A[2] = (C[2] * (float)h2 + (float)(2 * (y2 - y3))) /
           (float)(h2 * h2 * h2);
    B[2] = ((float)(3 * (y3 - y2)) - (2.0f * C[2]) * (float)h2) /
           (float)(h2 * h2);
    D[2] = (float)y2;

    base = 0;
    {
        int32_t i0;
        for (i0 = 0; i0 < h0; ++i0)
            out[base++] = (int16_t)((((A[0] * (float)i0 + B[0]) * (float)i0 + 1.2f) * (float)i0) + D[0]);
    }
    for (i = 0; i < h1; ++i)
        out[base++] = (int16_t)((((A[1] * (float)i + B[1]) * (float)i + C[1]) * (float)i) + D[1]);
    for (i = 0; i < h2; ++i)
        out[base++] = (int16_t)((((A[2] * (float)i + B[2]) * (float)i + C[2]) * (float)i) + D[2]);
    out[base] = (int16_t)y3;
}
