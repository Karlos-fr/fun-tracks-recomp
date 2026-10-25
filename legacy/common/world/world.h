#ifndef FUNTRACKS_WORLD_H
#define FUNTRACKS_WORLD_H

#include "base_types.h"

/*
 * Dynamic world records are traversed by 0x00434190 with a fixed stride of
 * 0x64 bytes.  Only the type field at +0x00 is proven at this stage.
 */
typedef struct FtDynamicWorldObject {
    int32_t type;                /* +0x00: jump-table selector */
    uint8_t unknown_04[0x60];    /* +0x04..+0x63 */
} FtDynamicWorldObject;


/*
 * 0x00446DD0 allocates these records as count * 0x2A bytes.  0x00446EC0
 * fills the fields and 0x00446FE0 links them into a 256-unit spatial grid.
 * Several field meanings are still unknown, so names remain offset-oriented.
 */
#pragma pack(push, 1)
typedef struct FtSpatialObject {
    FtAddress32 link_or_self_00; /* +0x00 */
    FtAddress32 mesh_04;         /* +0x04 */
    FtAddress32 user_08;         /* +0x08 */
    int32_t coord_0c;            /* +0x0C */
    int32_t coord_10;            /* +0x10 */
    int32_t coord_14;            /* +0x14 */
    int16_t field_18;            /* +0x18 */
    int16_t field_1a;            /* +0x1A */
    int16_t field_1c;            /* +0x1C */
    int16_t field_1e;            /* +0x1E */
    int16_t field_20;            /* +0x20 */
    int16_t radius_22;           /* +0x22, derived from bounds if -1 */
    int16_t field_24;            /* +0x24 */
    FtAddress32 next_26;         /* +0x26, intentionally unaligned */
} FtSpatialObject;
#pragma pack(pop)


/* Grid dimensions are computed by ceil(world_dimension / 256). */
enum { FT_WORLD_SPATIAL_CELL_UNITS = 256 };

typedef struct FtAnimationFrame {
    int32_t translation_x;
    int32_t translation_y;
    int32_t translation_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
} FtAnimationFrame;

typedef struct FtAnimationSequencePartial {
    int32_t frame_count;
    int32_t current_frame;
    FtAnimationFrame frames[1];
} FtAnimationSequencePartial;

typedef struct FtAnimatedObjectTransform {
    FtAddress32 spatial_object;
    int32_t position_x;
    int32_t position_y;
    int32_t position_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
    int32_t movement_mode;
} FtAnimatedObjectTransform;


#endif /* FUNTRACKS_WORLD_H */
