#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#include "game/application/script_player_transform_record.h"
#include "game/data/global_data_links.h"
#include "game/application/apply_script_player_transform_blend.h"


#define FT_CAR_PAIR_CONTACT_X(index) g_app_car_pair_contact_x[index]
#define FT_CAR_PAIR_CONTACT_Z(index) g_app_car_pair_contact_z[index]

int32_t ft_app_resolve_car_pair_contact(FtCarContactBody *first_record, FtCarContactBody *second_record);
#endif
