#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_OBJECT_TRANSFORMS_H
#include "application/script_player_transform_record.h"
#include "application/apply_script_player_transform_blend.h"

extern unsigned char g_FtObservedAbsoluteData_004C4B50[64];
extern unsigned char g_FtObservedAbsoluteData_004C4B90[64];

#define FT_INTERSECTION_X(index) FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4B90, (index) * 8)
#define FT_INTERSECTION_Z(index) FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4B50, (index) * 8)

long ft_app_update_script_player_object_transforms(unsigned char *first_record, unsigned char *second_record);
#endif
