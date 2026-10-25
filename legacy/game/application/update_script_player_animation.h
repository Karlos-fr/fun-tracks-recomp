#ifndef FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#define FUNTRACKS_UPDATE_SCRIPT_PLAYER_ANIMATION_H
#include "application/script_player_transform_record.h"
#include "application/apply_script_player_transform_delta.h"

extern unsigned char g_FtObservedAbsoluteData_004C4BD0[64];
extern unsigned char g_FtObservedAbsoluteData_004C4C10[64];

#define FT_ANIMATION_INTERSECTION_X(index) \
    FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4C10, (index) * 8)
#define FT_ANIMATION_INTERSECTION_Z(index) \
    FT_DOUBLE_AT(g_FtObservedAbsoluteData_004C4BD0, (index) * 8)

long ft_app_update_script_player_animation(unsigned char *record, unsigned char *frame_points, long frame_count);
#endif
