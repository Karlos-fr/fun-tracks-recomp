/* Structures used by the car collision spatial result builder. */
#ifndef FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H
#define FUNTRACKS_CAR_COLLISION_SPATIAL_KERNEL_H

#include "base_types.h"

typedef struct FtSpatialCandidate {
    void *owner;       /* 0x00 */
    void *triplet;     /* 0x04 */
} FtSpatialCandidate;

typedef struct FtSpatialBoundItem {
    long base_position;           /* 0x00 */
    long bound_position;          /* 0x04 */
    long slope_from_lower;        /* 0x08 */
    long slope_from_upper;        /* 0x0C */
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

typedef struct FtSpatialOwner {
    long record_id;          /* 0x00 */
    long *vertex_records;    /* 0x04 */
    long field_08;           /* 0x08 */
    long origin_x;           /* 0x0C */
    long origin_y;           /* 0x10 */
    long origin_z;           /* 0x14 */
    unsigned char pad_18[6]; /* 0x18 */
    short response_z;        /* 0x1E */
    short response_y;        /* 0x20 */
} FtSpatialOwner;

typedef struct FtTripletRecord {
    long normal_or_sort; /* 0x00 */
    long first_index;    /* 0x04 */
    long second_index;   /* 0x08 */
    long third_index;    /* 0x0C */
} FtTripletRecord;


#endif
