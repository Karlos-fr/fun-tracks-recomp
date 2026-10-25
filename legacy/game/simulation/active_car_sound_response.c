/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "simulation/car_simulation_runtime.h"

/* Defined by game_lifecycle_graphics.c (0x004974B0). */
extern long g_car_sound_route_values[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_COUNT];

/* Defined by game_lifecycle_graphics.c (0x00498518). */
extern FtCarSoundReferencePartial g_car_sound_track_references[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_COUNT];

/* Origine : 0x00563D20 g_FtCarSoundReferenceVariant. */
long g_car_sound_reference_variant;
