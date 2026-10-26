/* Audit 2026-10-17: reconstructed bodies 0x0040FE20-0x0040FF16 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Functional grouping; original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2 /G5. */
#include "game/simulation/car_planar_geometry.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"


/* Origine : 0x0040FE20 TransformCarPlanarPoints. */
/*
 * Parameters:
 *   motion: heading, planar position, local points and both output outlines.
 *   scale: factor applied to rotated offsets for the second outline.
 * Returns: nothing.
 */
void ft_sim_transform_car_planar_points(FtSimCarBody *motion, double scale)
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

    position_x = motion->position_x_m;
    position_y = motion->position_z_m;
    cosine = cos(motion->heading_rad);
    sine = sin(motion->heading_rad);
    for (i = 0; i < 4; i++) {
        local_x = motion->corner_local_x_m[i];
        local_y = motion->corner_local_z_m[i];
        rotated_x = local_x * cosine - local_y * sine;
        rotated_y = local_x * sine + local_y * cosine;
        motion->corners_m[i].x = position_x + rotated_x;
        motion->corners_m[i].z = position_y + rotated_y;
        motion->scaled_corners_m[i].x = position_x + rotated_x * scale;
        motion->scaled_corners_m[i].z = position_y + rotated_y * scale;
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
