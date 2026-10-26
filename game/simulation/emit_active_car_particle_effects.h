/**
 * @file emit_active_car_particle_effects.h
 * @brief Particules de la voiture active.
 */
#ifndef FUNTRACKS_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_H
#define FUNTRACKS_EMIT_ACTIVE_CAR_PARTICLE_EFFECTS_H

#include "game/simulation/car_simulation_runtime.h"

/** Émet les particules de la voiture active selon ses positions, ses
 *  angles et son état d'effet. */
void ft_sim_emit_active_car_particle_effects(void);

#endif
