/* Existing data storage retained after the routine bodies moved to
 * dynamic_world_simulation. Original object layout is not established. */
#include "game/simulation/dynamic_world_object.h"
#include "game/base_types.h"
#include "game/simulation/active_car_surface_effect.h"


/* Texture regions of the surface effect sprites, 36 values of the original
 * block 0x00497FD8-0x00498067 (multiples of 64); the effect commands pass
 * its address. */
/* Defined by game_lifecycle_graphics.c (0x00497FD8). */

/* Origine : 0x005C2100 g_FtDynamicEffectCommand. */
FtDynamicWorldObject g_sim_dynamic_effect_request;
