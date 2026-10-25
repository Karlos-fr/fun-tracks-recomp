#ifndef FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#define FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H

#include "simulation/car_simulation_runtime.h"

void ft_sim_update_car_pair_averages(long car_index);
extern FtSpatialResult412F00Partial *ft_sim_update_car_track_collision_state(
    long field_00,
    long coordinate_a,
    long coordinate_b,
    long coordinate_c,
    long field_10);
extern FtSpatialResult412F00Partial *ft_sim_find_track_surface_near_car(
    long coordinate_x,
    long coordinate_y,
    long coordinate_z,
    long car_index);

#endif
