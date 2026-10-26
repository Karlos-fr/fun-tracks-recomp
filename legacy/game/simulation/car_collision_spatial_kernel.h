/* Structures used by the car collision spatial result builder. */
#ifndef FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H
#define FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H

#include "base_types.h"
#include "simulation/car.h"

typedef struct FtSpatialCandidate {
    void *owner;       /* 0x00 */
    void *triplet;     /* 0x04 */
} FtSpatialCandidate;

typedef struct FtSpatialBoundItem {
    int32_t base_position;           /* 0x00 */
    int32_t bound_position;          /* 0x04 */
    int32_t slope_from_lower;        /* 0x08 */
    int32_t slope_from_upper;        /* 0x0C */
    short span;                   /* 0x10 */
    unsigned short triplet_index; /* 0x12 */
    void *owner;                  /* 0x14 */
} FtSpatialBoundItem;

typedef struct FtSpatialCell {
    FtSpatialBoundItem **lower_items; /* 0x00 */
    FtSpatialBoundItem **upper_items; /* 0x04 */
    unsigned short upper_count;       /* 0x08 */
    unsigned short lower_count;       /* 0x0A */
} FtSpatialCell;

/* Enregistrement spatial d'un objet du monde vu par le noyau (même disposition que
 * FtSpatialObject de common/world/world.h). */
typedef struct FtSpatialOwner {
    int32_t record_id;          /* 0x00 */
    int32_t *vertex_records;    /* 0x04 */
    int32_t resource_index;     /* 0x08, ressource de rendu (0 décor, 1 voiture, 2 objet mobile) */
    int32_t origin_x;           /* 0x0C */
    int32_t origin_y;           /* 0x10 */
    int32_t origin_z;           /* 0x14 */
    short angle_x;           /* 0x18, angles recopiés du propriétaire (FtSpatialObject) */
    short angle_y;           /* 0x1A */
    short angle_z;           /* 0x1C */
    short response_z;        /* 0x1E, étiquette de l'objet (object_tag de FtSpatialObject) */
    short response_y;        /* 0x20, composant du placement (placement_component) */
} FtSpatialOwner;

typedef struct FtTripletRecord {
    int32_t normal_or_sort; /* 0x00 */
    int32_t first_index;    /* 0x04 */
    int32_t second_index;   /* 0x08 */
    int32_t third_index;    /* 0x0C */
} FtTripletRecord;

/** Contact de la voiture avec la piste au point donné (virgule fixe). Origine : 0x00412F00. */
FtSimTrackContact *ft_sim_probe_track_contact(int32_t fixed_position, int32_t fixed_height,
                                              int32_t fixed_depth);

#endif
