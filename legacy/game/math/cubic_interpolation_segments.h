#ifndef FUNTRACKS_CUBIC_INTERPOLATION_SEGMENTS_H
#define FUNTRACKS_CUBIC_INTERPOLATION_SEGMENTS_H

#include "base_types.h"

void SampleCubicInterpolationSegments(
    int32_t x0, int32_t y0,
    int32_t x1, int32_t y1,
    int32_t x2, int32_t y2,
    int32_t x3, int32_t y3,
    int16_t *out);

#endif /* FUNTRACKS_CUBIC_INTERPOLATION_SEGMENTS_H */
