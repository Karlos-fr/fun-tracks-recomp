/* Audit 2026-10-17: reconstructed bodies 0x0040FE20-0x0040FF16 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Functional grouping; original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2 /G5. */
#include "simulation/car_planar_geometry.h"


/* Origine : 0x0040FE20 TransformCarPlanarPoints. */
/*
 * Parameters:
 *   motion: heading, planar position, local points and both output outlines.
 *   scale: factor applied to rotated offsets for the second outline.
 * Returns: nothing.
 */
void ft_sim_transform_car_planar_points(FtCarPlanarTransformPartial *motion, double scale)
{
    double position_x;
    double position_y;
    double cosine;
    double sine;
    int i;
    double local_x;
    double local_y;
    double rotated_x;
    double rotated_y;

    position_x = motion->planar_position_68;
    position_y = motion->planar_position_70;
    cosine = cos(motion->heading_28);
    sine = sin(motion->heading_28);
    for (i = 0; i < 4; i++) {
        local_x = motion->local_point_x_f0[i];
        local_y = motion->local_point_y_110[i];
        rotated_x = local_x * cosine - local_y * sine;
        rotated_y = local_x * sine + local_y * cosine;
        motion->world_point_138[i].x = position_x + rotated_x;
        motion->world_point_138[i].y = position_y + rotated_y;
        motion->scaled_point_178[i].x = position_x + rotated_x * scale;
        motion->scaled_point_178[i].y = position_y + rotated_y * scale;
    }
}


/* Origine : 0x00479398 g_FtZeroDoubleConstant. */
const double g_sim_zero_double_constant = 0.0;

/* Origine : 0x0040FEE0 CompareDoubleToZero. */
int32_t ft_sim_compare_double_to_zero(double value)
{
    if (value < g_sim_zero_double_constant) {
        return -1;
    }
    if (value > g_sim_zero_double_constant) {
        return 1;
    }
    return 0;
}
