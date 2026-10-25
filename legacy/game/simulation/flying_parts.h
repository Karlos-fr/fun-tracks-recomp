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

/* Maillage d'un débris : trois sommets et deux faces écrits dans un emplacement de maillage de
 * 800 octets (0x320) des objets dynamiques. */
typedef struct FtFlyingPartsMesh {
    int32_t words[21];                       /* nombres de sommets et de faces, sommets, faces */
    uint8_t unused_slot_tail[0x320 - 0x54];  /* reste de l'emplacement, jamais écrit pour un débris */
} FtFlyingPartsMesh;

/* Emplacement de propriétaire spatial (32 octets) d'un débris, même disposition que
 * FtAnimatedObjectTransform. */
typedef struct FtFlyingPartsOwner {
    FtAddress32 spatial_object; /* +0x00, enregistrement spatial */
    int32_t position_x;         /* +0x04 */
    int32_t position_y;         /* +0x08 */
    int32_t position_z;         /* +0x0C */
    int32_t angle_x;            /* +0x10 */
    int32_t angle_y;            /* +0x14 */
    int32_t angle_z;            /* +0x18 */
    int32_t linked_1c;          /* +0x1C, non nul quand l'objet est inséré dans la grille */
} FtFlyingPartsOwner;
#pragma pack(pop)


#endif
