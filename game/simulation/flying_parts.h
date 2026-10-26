/**
 * @file flying_parts.h
 * @brief Enregistrements de 100 octets des objets dynamiques du monde : débris et sprites
 * transparents (fumée, poussière, éclaboussures).
 */
#ifndef FUNTRACKS_FLYING_PARTS_H
#define FUNTRACKS_FLYING_PARTS_H

#include "game/base_types.h"
#include "game/simulation/dynamic_world_object.h"

#pragma pack(push, 4)



/* Maillage d'un débris : trois sommets et deux faces écrits dans un emplacement de maillage de
 * 800 octets (0x320) des objets dynamiques. */
typedef struct FtFlyingPartsMesh {
    int32_t words[21];                       /* nombres de sommets et de faces, sommets, faces */
    uint8_t unused_slot_tail[0x320 - 0x54];  /* reste de l'emplacement, jamais écrit pour un débris */
} FtFlyingPartsMesh;
#pragma pack(pop)


#endif
