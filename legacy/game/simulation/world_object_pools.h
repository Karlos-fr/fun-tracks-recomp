/* World object pools, weather and cameras (0x0041CD60-0x0041D17F). */
#ifndef FT_WORLD_OBJECT_POOLS_H
#define FT_WORLD_OBJECT_POOLS_H

#include "simulation/race_world_initialization.h"

void InitializeDynamicWorldObjectPool(void);
void InitializeWorldObjectSlotPool(void);
void InitializeWorldWeatherAndCameras(void);

#endif /* FT_WORLD_OBJECT_POOLS_H */
