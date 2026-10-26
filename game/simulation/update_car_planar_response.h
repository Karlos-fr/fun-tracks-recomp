#ifndef FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H
#define FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H

#include "game/simulation/car_simulation_runtime.h"

void ft_sim_update_car_vertical_transition(int32_t car_index);
void ft_sim_integrate_car_planar_position(int32_t car_index);
void ft_sim_update_car_planar_response(int car_index);

#endif
