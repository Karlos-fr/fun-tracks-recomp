#ifndef FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#define FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#include "game/simulation/car.h"

#include "game/simulation/car_simulation_runtime.h"

void ft_sim_update_car_pair_averages(int32_t car_index);
extern FtSimTrackContact *ft_sim_update_car_track_collision_state(
    int32_t x,
    int32_t y,
    int32_t z,
    int32_t pointer_slot,
    int32_t height_bias);
extern FtSimTrackContact *ft_sim_find_track_surface_near_car(
    int32_t coordinate_x,
    int32_t coordinate_y,
    int32_t coordinate_z,
    int32_t car_index);

#endif
