/**
 * @file flying_parts.h
 * @brief Enregistrements de 100 octets des objets dynamiques du monde : débris et sprites
 * transparents (fumée, poussière, éclaboussures).
 */
#ifndef FUNTRACKS_FLYING_PARTS_H
#define FUNTRACKS_FLYING_PARTS_H

#include "base_types.h"
#include "simulation/dynamic_world_object.h"

#pragma pack(push, 4)



/* Maillage d'un débris : trois sommets et deux faces écrits dans un emplacement de maillage de
 * 800 octets (0x320) des objets dynamiques. */
typedef struct FtFlyingPartsMesh {
    int32_t words[21];                       /* nombres de sommets et de faces, sommets, faces */
    uint8_t unused_slot_tail[0x320 - 0x54];  /* reste de l'emplacement, jamais écrit pour un débris */
} FtFlyingPartsMesh;

/* Emplacement de propriétaire spatial (32 octets) d'un débris, même disposition que
 * FtAnimatedObjectTransform. */
typedef struct FtFlyingPartsOwner {
    struct FtSpatialObject *spatial_object; /* +0x00, enregistrement spatial */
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
