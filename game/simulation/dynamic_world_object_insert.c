/* Existing data storage retained after the routine bodies moved to
 * dynamic_world_simulation. Original object layout is not established. */
#include "game/base_types.h"



/* Defined by game_lifecycle_graphics.c (0x004986C0). */
extern int32_t g_dynamic_world_object_type_priority[20];


/* Origine : 0x0054F980 g_FtDynamicWorldObjectDistanceGateValue. */
double g_dynamic_world_object_distance_gate_value;


/* Origine : 0x005532B0 g_FtDynamicWorldObjectDistanceGateFlag. */
int32_t g_dynamic_world_object_distance_gate_flag;
