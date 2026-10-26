#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_delta.h"


#define FT_CAR_BARRIER_CONTACT_X(index) \
    g_app_car_barrier_contact_x[index]
#define FT_CAR_BARRIER_CONTACT_Z(index) \
    g_app_car_barrier_contact_z[index]

/** Croise les segments du bord de piste proches (mis à l'échelle) avec le contour réduit de
 * la voiture, fait la moyenne des contacts, prend leur plus grand écart pour l'angle et
 * applique l'impulsion du choc contre le bord.
 *
 * Parameters: record, mouvement de la voiture ; frame_points, frame_count segments du bord.
 * Returns: 1 after applying a contact span; 0 for fewer than two contacts
 * or an intersection list exceeding eight entries. */
int32_t ft_app_resolve_car_barrier_contact(FtCarContactBody *record, const FtCarBarrierSegment *frame_points, int32_t frame_count);
extern double g_app_car_barrier_contact_x[8];
/** Points de contact entre une voiture et le bord de piste (Z puis X), huit au plus. */
extern double g_app_car_barrier_contact_z[8];

#endif
