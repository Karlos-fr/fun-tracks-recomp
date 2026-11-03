/**
 * @file car_collision_spatial_kernel.h
 * @brief Structures du résultat spatial des chocs de voiture.
 */
#ifndef FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H
#define FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world_geometry_pipeline.h"

/** Contact de la voiture avec la piste au point donné (virgule fixe). Origine : 0x00412F00. */
/**
 * @brief Cherche le triangle du décor sous un point et rend le contact avec la piste (type, normale, trois
 *        sommets dans le monde, étiquettes de l'objet) aux routines de mise à jour des voitures. Les deux
 *        parcours de bornes, en assembleur dans l'original, sont appelés en C
 *        (game/simulation/spatial_bounds.c).
 * @param fixed_position Abscisse du point (virgule fixe) ; choisit la cellule de la grille.
 * @param fixed_height Hauteur, comparée à la moyenne de chaque triangle candidat.
 * @param fixed_depth Profondeur du point ; choisit la cellule de la grille.
 * @return Le bloc résultat, de type -1 sans triangle ; il reste valable jusqu'à l'appel suivant.
 */
FtSimTrackContact *ft_sim_probe_track_contact(int32_t fixed_position, int32_t fixed_height,
                                              int32_t fixed_depth);

#endif
