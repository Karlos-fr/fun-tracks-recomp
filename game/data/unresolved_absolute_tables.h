#ifndef FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#define FUNTRACKS_UNRESOLVED_ABSOLUTE_TABLES_H
#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"
#include "game/data/global_data_links.h"

/* Observed storage retained here while original object ownership remains open. */
extern FtSoftwareRendererResourceHandle *g_menu_car_icons[12];
extern int32_t g_sim_weather_sound_handles[2];
extern uint8_t g_sim_car_direction_tables[13200];
extern uint8_t g_race_hud_slot_timers[80];
extern unsigned char g_sim_car_special_bounds[1600];
extern unsigned char g_sim_car_wheel_meshes[66560];
extern unsigned char g_sim_car_shadow_bounds[960];
extern int32_t g_race_is_best_time_recorded[8];
#endif
