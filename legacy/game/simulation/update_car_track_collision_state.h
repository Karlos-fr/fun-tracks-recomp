#ifndef FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#define FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H

#include "simulation/car_simulation_runtime.h"

void ft_sim_update_car_pair_averages(long car_index);
extern FtSimTrackContact *ft_sim_update_car_track_collision_state(
    long x,
    long y,
    long z,
    long pointer_slot,
    long height_bias);
extern FtSimTrackContact *ft_sim_find_track_surface_near_car(
    long coordinate_x,
    long coordinate_y,
    long coordinate_z,
    long car_index);

#endif
