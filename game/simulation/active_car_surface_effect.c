/* Existing data storage retained after the routine bodies moved to
 * dynamic_world_simulation. Original object layout is not established. */
#include "game/simulation/dynamic_world_object.h"
#include "game/base_types.h"


/* Texture regions of the surface effect sprites, 36 values of the original
 * block 0x00497FD8-0x00498067 (multiples of 64); the effect commands pass
 * its address. */
/* Defined by game_lifecycle_graphics.c (0x00497FD8). */
extern int32_t g_sim_car_surface_effect_frames[36];

/* Origine : 0x005C2100 g_FtDynamicEffectCommand. */
FtDynamicWorldObject g_sim_dynamic_effect_request;
