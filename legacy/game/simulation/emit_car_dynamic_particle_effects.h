#ifndef FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H
#define FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H

#include "simulation/car_simulation_runtime.h"

void EmitCarDynamicParticleEffects(int32_t car_index);
extern void UpdateActiveCarDriveResponse(long command_value);
extern void UpdateCarDirectionState(long active_index);

#endif
