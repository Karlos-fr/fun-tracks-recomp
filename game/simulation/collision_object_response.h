/* Original file of Collision object responses; its declarations stay in
 * simulation/dynamic_world_simulation.h.
 */
#ifndef FT_SIMULATION_COLLISION_OBJECT_RESPONSE_H
#define FT_SIMULATION_COLLISION_OBJECT_RESPONSE_H

#include "game/simulation/dynamic_world_simulation.h"

/** Direction (radians, atan2 dz/dx) de la ligne de contact entre les deux points d'intersection
 * les plus éloignés ; écrite par ft_sim_compute_collision_object_orientation_response. */
extern float g_sim_collision_contact_angle;
/** Point de contact : moyenne des intersections des contours des deux objets, X du monde. */
extern float g_sim_collision_contact_x;
/** Point de contact, Z du monde. */
extern float g_sim_collision_contact_z;
extern float g_sim_segment_intersection_coordinates[8];
extern float g_sim_segment_intersection_second_coordinates[8];

#endif
