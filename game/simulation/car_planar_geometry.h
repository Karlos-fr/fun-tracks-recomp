#ifndef FUNTRACKS_CAR_PLANAR_GEOMETRY_H
#define FUNTRACKS_CAR_PLANAR_GEOMETRY_H
/*
 * Rotation and translation of four planar points, with a second scaled outline.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include <math.h>

#include "game/base_types.h"
#include "game/simulation/car.h"

#pragma pack(push, 4)

#pragma pack(pop)


extern const double g_sim_zero_double_constant;

void ft_sim_transform_car_planar_points(FtSimCarBody *motion, double scale);
int32_t ft_sim_compare_double_to_zero(double value);

#endif /* FUNTRACKS_CAR_PLANAR_GEOMETRY_H */
