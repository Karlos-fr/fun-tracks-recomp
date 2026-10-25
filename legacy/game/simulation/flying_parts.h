#ifndef FUNTRACKS_FLYING_PARTS_H
#define FUNTRACKS_FLYING_PARTS_H

#include "base_types.h"

#pragma pack(push, 4)
typedef struct FtFlyingPartsMoveState {
    int32_t type_00;
    int32_t position_x_04;
    int32_t position_y_08;
    int32_t position_z_0c;
    int32_t velocity_x_10;
    int32_t velocity_y_14;
    int32_t velocity_z_18;
    int32_t horizontal_damping_1c;
    int32_t vertical_acceleration_20;
    int32_t orientation_x_24;
    int32_t orientation_y_28;
    int32_t orientation_z_2c;
    int32_t angular_velocity_x_30;
    int32_t angular_velocity_y_34;
    int32_t angular_velocity_z_38;
    int32_t material_3c;
    int32_t smoke_variant_40;
    int32_t trail_mode_44;
    int32_t age_48;
    int32_t lifetime_4c;
} FtFlyingPartsMoveState;

typedef struct FtFlyingPartsMesh {
    int32_t words[21];
    uint8_t unknown_054[0x320 - 0x54];
} FtFlyingPartsMesh;

typedef struct FtFlyingPartsOwner {
    uint8_t unknown_00[0x1c];
    int32_t linked_1c;
} FtFlyingPartsOwner;
#pragma pack(pop)


#endif
