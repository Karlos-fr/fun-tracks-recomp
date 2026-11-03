/**
 * @file track_collision_geometry.h
 * @brief Bords de piste proches d'un point, pour les chocs.
 */
#ifndef FT_TRACK_COLLISION_GEOMETRY_H
#define FT_TRACK_COLLISION_GEOMETRY_H

#include "game/simulation/update_car_track_collision_state.h"

/**
 * @brief Range les bords de triangles proches d'un point, sans les paires inversées.
 * @param output Reçoit les bords.
 * @param x Abscisse du point.
 * @param y Hauteur du point.
 * @param z Profondeur du point.
 * @param mode Choix de la distance et des faces.
 * @return Le nombre de bords gardés.
 */
int32_t ft_sim_collect_nearby_track_collision_geometry(double *output,
    int32_t x, int32_t y, int32_t z, int32_t mode);

#endif /* FT_TRACK_COLLISION_GEOMETRY_H */
