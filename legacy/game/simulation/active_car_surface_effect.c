/* Existing data storage retained after the routine bodies moved to
 * dynamic_world_simulation. Original object layout is not established. */
#include "base_types.h"


/* Texture regions of the surface effect sprites, 36 values of the original
 * block 0x00497FD8-0x00498067 (multiples of 64); the effect commands pass
 * its address. */
/* Defined by game_lifecycle_graphics.c (0x00497FD8). */
extern long g_FtActiveCarSurfaceEffectResourceAnchor[36];

// GLOBAL: FUNWIN 0x005c2100
int32_t g_FtDynamicEffectCommand[25];
