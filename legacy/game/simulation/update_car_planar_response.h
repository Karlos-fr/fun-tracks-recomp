#ifndef FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H
#define FUNTRACKS_UPDATE_CAR_PLANAR_RESPONSE_H

#include "simulation/car_simulation_runtime.h"

void UpdateCarVerticalTransition(long car_index);
void IntegrateCarPlanarPosition(long car_index);
void UpdateCarPlanarResponse(int car_index);

#endif
