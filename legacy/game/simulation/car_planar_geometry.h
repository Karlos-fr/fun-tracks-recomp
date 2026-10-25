#ifndef FUNTRACKS_CAR_PLANAR_GEOMETRY_H
#define FUNTRACKS_CAR_PLANAR_GEOMETRY_H
/*
 * Rotation and translation of four planar points, with a second scaled outline.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include <math.h>

#include "base_types.h"

#pragma pack(push, 4)
/* One planar point of an outline. */
typedef struct FtPlanarPoint {
    double x;
    double y;
} FtPlanarPoint;

typedef struct FtCarPlanarTransformPartial {
    unsigned char unknown_000[0x28];
    double heading_28;
    unsigned char unknown_030[0x68 - 0x30];
    double planar_position_68;
    double planar_position_70;
    unsigned char unknown_078[0xf0 - 0x78];
    double local_point_x_f0[4];
    double local_point_y_110[4];
    unsigned char unknown_130[0x138 - 0x130];
    FtPlanarPoint world_point_138[4];
    FtPlanarPoint scaled_point_178[4];
    unsigned char unknown_1b8[0x1d0 - 0x1b8];
} FtCarPlanarTransformPartial;
#pragma pack(pop)


extern const double g_sim_zero_double_constant;

void ft_sim_transform_car_planar_points(FtCarPlanarTransformPartial *motion, double scale);
int32_t ft_sim_compare_double_to_zero(double value);

#endif /* FUNTRACKS_CAR_PLANAR_GEOMETRY_H */
