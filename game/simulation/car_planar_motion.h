#ifndef FUNTRACKS_CAR_PLANAR_MOTION_H
#define FUNTRACKS_CAR_PLANAR_MOTION_H

#include "game/base_types.h"
#include "game/simulation/car.h"

#pragma pack(push, 4)
#pragma pack(pop)

void ft_sim_update_car_planar_motion(FtSimCarBody *motion, int32_t bypass_forces, double gravity_scale);

#endif
