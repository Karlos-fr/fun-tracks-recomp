/* Nearby track collision geometry collection (0x00428B90). */
#ifndef FT_TRACK_COLLISION_GEOMETRY_H
#define FT_TRACK_COLLISION_GEOMETRY_H

#include "game/simulation/update_car_track_collision_state.h"

int32_t ft_sim_collect_nearby_track_collision_geometry(double *output,
    int32_t x, int32_t y, int32_t z, int32_t mode);

#endif /* FT_TRACK_COLLISION_GEOMETRY_H */
