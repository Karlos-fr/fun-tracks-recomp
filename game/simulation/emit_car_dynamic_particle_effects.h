/**
 * @file emit_car_dynamic_particle_effects.h
 * @brief Particules des voitures, direction de la voiture active et sens de marche.
 */
#ifndef FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H
#define FUNTRACKS_EMIT_CAR_DYNAMIC_PARTICLE_EFFECTS_H

#include "game/simulation/car_simulation_runtime.h"

/** Émet les particules dynamiques de la voiture car_index. */
void ft_sim_emit_car_dynamic_particle_effects(int32_t car_index);
/** Direction de la voiture active : filtre la commande et règle sa
 *  réponse selon la vitesse et le modèle de voiture. */
void ft_sim_update_active_car_drive_response(int32_t command_value);
/** Sens de marche de la voiture active_index (avant ou arrière). */
void ft_sim_update_car_direction_state(int32_t active_index);

#endif
