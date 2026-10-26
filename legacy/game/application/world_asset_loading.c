#include "application/race_loading.h"
#include "world/world.h"

/* Origine : 0x00563DC0 g_FtCarStateBase. */
FtAddress32 g_car_state_base;

/* Origine : 0x00563D54 g_FtCarMotionBase. */
FtAddress32 g_car_motion_base;

/* Origine : 0x00563DFC g_FtCarWorldObjectBase. */
FtAnimatedObjectTransform *g_car_world_object_base;
