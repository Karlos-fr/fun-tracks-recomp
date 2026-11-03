/**
 * @file update_car_track_collision_state.h
 * @brief Contact des voitures avec la piste et sol sous la voiture.
 */
#ifndef FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#define FUNTRACKS_UPDATE_CAR_TRACK_COLLISION_STATE_H
#include "game/simulation/car.h"

#include "game/simulation/car_simulation_runtime.h"

/**
 * @brief Range les moyennes des essieux (+0x640 et +0x648) dans l'état de la voiture.
 * @param car_index Voiture.
 */
void ft_sim_update_car_pair_averages(int32_t car_index);
/**
 * @brief Cherche la face de piste sous un point (faces ordinaires et spéciales).
 * @param x Abscisse du point.
 * @param y Hauteur du point.
 * @param z Profondeur du point.
 * @param pointer_slot Sonde de la voiture active qui garde les candidats (0 : aucune).
 * @param height_bias Décalage vertical ajouté à la hauteur des faces.
 * @return Le résultat commun de 16 mots ; son premier mot vaut -1 sans face utilisable.
 */
extern FtSimTrackContact *ft_sim_update_car_track_collision_state(
    int32_t x,
    int32_t y,
    int32_t z,
    int32_t pointer_slot,
    int32_t height_bias);
/**
 * @brief Cherche un triangle d'objet du monde sous la position de la voiture et le recopie dans le résultat
 *        commun.
 * @param coordinate_x Abscisse.
 * @param coordinate_y Hauteur.
 * @param coordinate_z Profondeur.
 * @param car_index Voiture.
 * @return Le résultat commun ; premier champ à -1 sans triangle.
 */
extern FtSimTrackContact *ft_sim_find_track_surface_near_car(
    int32_t coordinate_x,
    int32_t coordinate_y,
    int32_t coordinate_z,
    int32_t car_index);

/**
 * Travail de ft_sim_collect_nearby_track_collision_geometry : arêtes de cinq doubles (marque de
 * doublon, x0, z0, x1, z1) à partir du double 8. Les mots 6 à 8 servent aussi de Y du triangle
 * essayé par ft_sim_find_track_surface_near_car.
 */
extern double g_sim_track_edge_work[4008];
/**
 * Triangles retenus par ft_sim_update_car_track_collision_state avant le choix du plus proche ;
 * normal[] y porte la position de l'objet, pas encore la normale. Au plus 9 (message au-delà).
 */
extern FtSimTrackContact g_sim_track_probe_candidates[10];
/** Y des trois sommets du triangle essayé par ft_sim_update_car_track_collision_state. */
extern int32_t g_sim_track_probe_triangle_y[3];
/** Z des trois sommets du triangle essayé ; 40 octets réservés, 3 mots servent. */
extern int32_t g_sim_track_probe_triangle_z[10];

#endif
