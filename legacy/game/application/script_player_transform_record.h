#ifndef FUNTRACKS_SCRIPT_PLAYER_TRANSFORM_RECORD_H
#define FUNTRACKS_SCRIPT_PLAYER_TRANSFORM_RECORD_H
/* Packed script-player transform records, shared by the four contact and
 * transform files 0x0040EB60-0x0040F8A0. */
#include "base_types.h"
#include <math.h>

extern long ft_sim_compare_double_to_zero(double value);
extern void ft_sim_transform_car_planar_points(unsigned char *record, double scale);

#define FT_DOUBLE_AT(base, offset) (*(double *)(void *)((unsigned char *)(base) + (offset)))
#define FT_DWORD_AT(base, offset) (*(long *)(void *)((unsigned char *)(base) + (offset)))

extern uint8_t g_FtObservedInitializedBlock_004929F8[232];
#define FT_SEGMENT_INDEX_TABLE ((const long *)(g_FtObservedInitializedBlock_004929F8 + 0xa8))
#endif
