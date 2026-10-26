/* Structures used by the car collision spatial result builder. */
#ifndef FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H
#define FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world_geometry_pipeline.h"

/** Contact de la voiture avec la piste au point donné (virgule fixe). Origine : 0x00412F00. */
FtSimTrackContact *ft_sim_probe_track_contact(int32_t fixed_position, int32_t fixed_height,
                                              int32_t fixed_depth);

#endif
