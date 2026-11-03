/**
 * @file car_planar_geometry.h
 * @brief Contour d'une voiture et comparaison à zéro.
 */
#ifndef FUNTRACKS_CAR_PLANAR_GEOMETRY_H
#define FUNTRACKS_CAR_PLANAR_GEOMETRY_H
#include <math.h>

#include "game/base_types.h"
#include "game/simulation/car.h"

#pragma pack(push, 4)

#pragma pack(pop)



/**
 * @brief Tourne et place les quatre points du contour de la voiture selon son cap et sa position, puis un
 *        second contour dont les écarts sont multipliés par scale.
 * @param motion Mouvement de la voiture, qui reçoit les contours.
 * @param scale Facteur du second contour.
 */
void ft_sim_transform_car_planar_points(FtSimCarBody *motion, double scale);
/**
 * @brief Signe d'un double.
 * @param value Valeur.
 * @return -1, 0 ou 1.
 */
int32_t ft_sim_compare_double_to_zero(double value);

#endif /* FUNTRACKS_CAR_PLANAR_GEOMETRY_H */
