/* Existing storage retained after phase-1 routine grouping.
 * Its original object layout and external DATA_EXACT remain separate proofs. */
#include "game/simulation/car_simulation_runtime.h"
#include "game/simulation/car.h"
#include "game/simulation/active_car_auxiliary_position.h"

/* Origine : 0x00563DB8 g_FtCarAuxiliaryStateBase. */
FtSimCarCamera *g_sim_car_camera_base;
