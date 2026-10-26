#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_delta.h"


#define FT_CAR_BARRIER_CONTACT_X(index) \
    g_app_car_barrier_contact_x[index]
#define FT_CAR_BARRIER_CONTACT_Z(index) \
    g_app_car_barrier_contact_z[index]

int32_t ft_app_resolve_car_barrier_contact(FtCarContactBody *record, const FtCarBarrierSegment *frame_points, int32_t frame_count);
extern double g_app_car_barrier_contact_x[8];
extern double g_app_car_barrier_contact_z[8];

#endif
