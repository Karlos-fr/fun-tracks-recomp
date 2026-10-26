#include "game/application/race_loading.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/* Origine : 0x00563DC0 g_FtCarStateBase. */
FtSimCar *g_car_state_base;

/* Origine : 0x00563D54 g_FtCarMotionBase. */
FtSimCarBody *g_car_motion_base;

/* Origine : 0x00563DFC g_FtCarWorldObjectBase. */
FtAnimatedObjectTransform *g_car_world_object_base;
