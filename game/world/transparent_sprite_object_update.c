/**
 * @file transparent_sprite_object_update.c
 * @brief Échelle de largeur de la vue de course ; les routines sont dans
 * dynamic_world_simulation.c.
 */
#include "game/base_types.h"
#include "game/world/transparent_sprite_object_update.h"


/* Origine : 0x00552D80 g_FtWorldRenderWidthScaleByOffset552D80. */
/** Échelle de largeur de la vue : largeur de l'image fois 204,796875 (65535 pour 320 pixels). */
int32_t g_race_view_width_scale;



