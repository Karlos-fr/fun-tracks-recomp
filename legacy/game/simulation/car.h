#ifndef FUNTRACKS_CAR_H
#define FUNTRACKS_CAR_H

#include "base_types.h"

/*
 * Car records are iterated with a proven stride of 0x484C bytes by
 * ft_app_update_race_cars (0x00422680).  The structure below intentionally exposes
 * only offsets observed repeatedly in the binary/decompiler output.
 *
 * The observed double at +0x5CC proves that this layout uses 4-byte member
 * packing rather than the default 8-byte alignment a modern compiler may
 * otherwise choose for double.
 */
#pragma pack(push, 4)
typedef struct FtCarStatePartial {
    double pos_00;                  /* +0x0000 */
    double pos_08;                  /* +0x0008 */
    double pos_10;                  /* +0x0010 */
    uint8_t unknown_018[0x108 - 0x18];
    uint32_t field_108;             /* +0x0108 */
    uint32_t field_10c;             /* +0x010C */
    uint32_t field_110;             /* +0x0110 */
    uint32_t field_114;             /* +0x0114 */
    double field_118;               /* +0x0118 */
    double field_120;               /* +0x0120 */
    uint8_t unknown_128[0x148 - 0x128];
    double field_148;               /* +0x0148 */
    uint8_t unknown_150[0x270 - 0x150];
    int32_t field_270;              /* +0x0270 */
    uint8_t unknown_274[0x278 - 0x274];
    int32_t transient_counter_278;  /* +0x0278 */
    uint8_t unknown_27c[0x350 - 0x27c];
    int32_t state_flag_350;         /* +0x0350 */
    int32_t state_flag_354;         /* +0x0354 */
    int32_t state_flag_358;         /* +0x0358 */
    int32_t state_flag_35c;         /* +0x035C */
    uint8_t unknown_360[0x364 - 0x360];
    int32_t race_value_364;         /* +0x0364 */
    uint8_t unknown_368[0x374 - 0x368];
    int32_t field_374;             /* +0x0374 */
    uint8_t unknown_378[0x39c - 0x378];
    int32_t race_order_39c;        /* +0x039C */
    uint8_t unknown_3a0[0x3a4 - 0x3a0];
    double race_time_3a4;          /* +0x03A4 */
    double elapsed_from_3d4_3ac;   /* +0x03AC */
    uint8_t unknown_3b4[0x3d4 - 0x3b4];
    double field_3d4;              /* +0x03D4 */
    uint8_t unknown_3dc[0x528 - 0x3dc];
    int32_t state_flag_528;         /* +0x0528 */
    uint8_t unknown_52c[0x55c - 0x52c];
    int32_t state_flag_55c;         /* +0x055C */
    int32_t state_flag_560;         /* +0x0560 */
    uint8_t unknown_564[0x57c - 0x564];
    int32_t state_flag_57c;         /* +0x057C */
    uint8_t unknown_580[0x5cc - 0x580];
    double derived_5cc;             /* +0x05CC */
    uint8_t unknown_5d4[0x4844 - 0x5d4];
    int32_t state_4844;             /* +0x4844 */
    int32_t state_4848;             /* +0x4848 */
} FtCarStatePartial;

typedef struct FtCarMotionPartial {
    uint8_t unknown_000[0x68];
    double planar_position_68;      /* +0x0068 */
    double planar_position_70;      /* +0x0070 */
    double planar_velocity_78;      /* +0x0078 */
    double planar_velocity_80;      /* +0x0080 */
    uint8_t unknown_088[0x1d0 - 0x88];
} FtCarMotionPartial;

#pragma pack(pop)


#endif /* FUNTRACKS_CAR_H */
