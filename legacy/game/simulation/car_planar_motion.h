#ifndef FUNTRACKS_CAR_PLANAR_MOTION_H
#define FUNTRACKS_CAR_PLANAR_MOTION_H

#include "base_types.h"

#pragma pack(push, 4)
typedef struct FtPlanarMotionState {
    double mass_00;
    double turn_divisor_08;
    uint8_t unknown_010[0x18 - 0x10];
    double axle_a_18;
    double axle_b_20;
    double heading_28;
    double yaw_rate_30;
    uint8_t unknown_038[0x68 - 0x38];
    double position_x_68;
    double position_z_70;
    double velocity_x_78;
    double velocity_z_80;
    uint8_t unknown_088[0x98 - 0x88];
    double forward_speed_98;
    double lateral_speed_a0;
    int32_t limited_a8;
    double steering_ac;
    double slope_x_b4;
    double slope_z_bc;
    double grip_c4;
    double friction_cc;
    int32_t sliding_d4;
    double drive_force_d8;
    double grip_force_e0;
    double friction_force_e8;
} FtPlanarMotionState;
#pragma pack(pop)

void ft_sim_update_car_planar_motion(FtPlanarMotionState *motion, long bypass_forces, double gravity_scale);

#endif
