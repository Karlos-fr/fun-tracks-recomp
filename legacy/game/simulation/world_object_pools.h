/* World object pools, weather and cameras (0x0041CD60-0x0041D17F). */
#ifndef FT_WORLD_OBJECT_POOLS_H
#define FT_WORLD_OBJECT_POOLS_H

#include "simulation/race_world_initialization.h"

void ft_sim_initialize_dynamic_world_object_pool(void);
void ft_sim_initialize_world_object_slot_pool(void);
void ft_sim_initialize_world_weather_and_cameras(void);

#endif /* FT_WORLD_OBJECT_POOLS_H */
