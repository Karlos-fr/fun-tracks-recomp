/* Nearby track collision geometry collection (0x00428B90). */
#ifndef FT_TRACK_COLLISION_GEOMETRY_H
#define FT_TRACK_COLLISION_GEOMETRY_H

#include "simulation/update_car_track_collision_state.h"

long ft_sim_collect_nearby_track_collision_geometry(double *output,
    long x, long y, long z, long mode);

#endif /* FT_TRACK_COLLISION_GEOMETRY_H */
