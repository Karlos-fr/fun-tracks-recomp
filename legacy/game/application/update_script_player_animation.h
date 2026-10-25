#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#include "application/script_player_transform_record.h"
#include "reconstruction/global_data_links.h"
#include "application/apply_script_player_transform_delta.h"


#define FT_ANIMATION_INTERSECTION_X(index) \
    g_script_player_animation_contact_x[index]
#define FT_ANIMATION_INTERSECTION_Z(index) \
    g_script_player_animation_contact_z[index]

long ft_app_update_script_player_animation(unsigned char *record, unsigned char *frame_points, long frame_count);
#endif
