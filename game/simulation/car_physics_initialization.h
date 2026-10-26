/* Initial car physics and race renderer resources (0x0041E730-0x0041F38D). */
#ifndef FT_CAR_PHYSICS_INITIALIZATION_H
#define FT_CAR_PHYSICS_INITIALIZATION_H

#include "game/simulation/race_world_initialization.h"

void ft_sim_initialize_car_cameras(void);
/** Crée les images du tableau de bord, des voyants, des voitures, des pilotes et des coupes. */
void ft_sim_initialize_race_renderer_resources(void);

extern double g_car_physics_accumulator0;
extern double g_car_physics_accumulator1;
extern double g_car_physics_accumulator2;
extern double g_dynamic_world_reference_position0;
extern double g_dynamic_world_reference_position1;
extern double g_dynamic_world_reference_position2;

#endif /* FT_CAR_PHYSICS_INITIALIZATION_H */
