/**
 * @file emit_car_impact_sound_and_particles.h
 * @brief Son et particules du choc entre deux voitures.
 */
#ifndef FUNTRACKS_EMIT_CAR_IMPACT_SOUND_AND_PARTICLES_H
#define FUNTRACKS_EMIT_CAR_IMPACT_SOUND_AND_PARTICLES_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Son du choc entre deux voitures et six particules.
 * @param car_a Première voiture.
 * @param car_b Seconde voiture.
 */
void ft_sim_emit_car_impact_sound_and_particles(int32_t car_a, int32_t car_b);

#endif
