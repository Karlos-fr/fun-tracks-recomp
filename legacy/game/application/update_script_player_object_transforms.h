#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#include "application/script_player_transform_record.h"
#include "reconstruction/global_data_links.h"
#include "application/apply_script_player_transform_blend.h"


#define FT_INTERSECTION_X(index) g_script_player_contact_x[index]
#define FT_INTERSECTION_Z(index) g_script_player_contact_z[index]

long ft_app_update_script_player_object_transforms(unsigned char *first_record, unsigned char *second_record);
#endif
