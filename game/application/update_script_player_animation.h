/**
 * @file update_script_player_animation.h
 * @brief Choc d'une voiture contre le bord de piste : points de contact.
 */
#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_delta.h"


#define FT_CAR_BARRIER_CONTACT_X(index) \
    g_app_car_barrier_contact_x[index]
#define FT_CAR_BARRIER_CONTACT_Z(index) \
    g_app_car_barrier_contact_z[index]

/**
 * @brief Croise les segments du bord de piste proches (mis à l'échelle) avec le contour réduit de la voiture,
 *        fait la moyenne des contacts, prend leur plus grand écart pour l'angle et applique l'impulsion du
 *        choc contre le bord.
 * @param record Mouvement de la voiture, modifié sur place.
 * @param frame_points Segments du bord de piste.
 * @param frame_count Nombre de segments.
 * @return 1 après l'impulsion ; 0 pour moins de deux contacts ou plus de huit croisements.
 */
int32_t ft_app_resolve_car_barrier_contact(FtCarContactBody *record, const FtCarBarrierSegment *frame_points, int32_t frame_count);

#endif
