/**
 * @file update_active_car_sound_and_particle_effects.h
 * @brief Intensité des commandes, sons et particules de la voiture active.
 */
#ifndef FUNTRACKS_UPDATE_ACTIVE_CAR_SOUND_AND_PARTICLE_EFFECTS_H
#define FUNTRACKS_UPDATE_ACTIVE_CAR_SOUND_AND_PARTICLE_EFFECTS_H

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Applique l'intensité de commande aux drapeaux de la voiture active.
 * @param intensity Intensité de la commande.
 */
void ft_sim_update_active_car_control_intensity_state(int32_t intensity);
/** Sons, valeurs de mouvement temporaires et particules de
 *  la voiture active. */
void ft_sim_update_active_car_sound_and_particle_effects(void);

#endif
