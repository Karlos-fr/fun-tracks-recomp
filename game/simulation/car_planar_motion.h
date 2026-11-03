/**
 * @file car_planar_motion.h
 * @brief Mouvement d'une voiture dans le plan.
 */
#ifndef FUNTRACKS_CAR_PLANAR_MOTION_H
#define FUNTRACKS_CAR_PLANAR_MOTION_H

#include "game/base_types.h"
#include "game/simulation/car.h"

#pragma pack(push, 4)
#pragma pack(pop)

/**
 * @brief Avance le mouvement d'une voiture dans le plan selon ses forces, sa direction et la pente du sol.
 * @param motion Mouvement de la voiture.
 * @param bypass_forces Non nul pour sauter les forces.
 * @param gravity_scale Facteur de la pente.
 */
void ft_sim_update_car_planar_motion(FtSimCarBody *motion, int32_t bypass_forces, double gravity_scale);

#endif
