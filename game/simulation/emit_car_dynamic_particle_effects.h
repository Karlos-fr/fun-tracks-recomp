#ifndef FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H
#define FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H

#include "game/simulation/car_simulation_runtime.h"

/** car dynamic particle effects */
void ft_sim_emit_car_dynamic_particle_effects(int32_t car_index);
extern void ft_sim_update_active_car_drive_response(int32_t command_value);
/** car direction state */
extern void ft_sim_update_car_direction_state(int32_t active_index);

#endif
