/* Original file of ft_app_render_race_hud_status; its declarations stay in
 * application/race_presentation.h.
 */
#ifndef FT_APPLICATION_RENDER_RACE_HUD_STATUS_H
#define FT_APPLICATION_RENDER_RACE_HUD_STATUS_H

#include "game/application/race_presentation.h"
#include "render/software/software_renderer.h"

extern int32_t g_race_hud_slot_x[24];
extern int32_t g_race_hud_slot_y[20];
extern int32_t g_race_is_ghost_car_enabled;
extern FtSoftwareRendererTransform g_race_sprite_transform;

#endif
