#ifndef FUNTRACKS_L3D_RESOURCE_PARSER_H
#define FUNTRACKS_L3D_RESOURCE_PARSER_H

#include "base_types.h"
#include "reconstruction/absolute_symbols.h"

#pragma pack(push, 4)
typedef struct FtL3dNamedRecord {
    FtAddress32 name_00;      /* 0x00 */
    unsigned long field_04;   /* 0x04 */
    FtAddress32 value_08;     /* 0x08 */
    unsigned char pad_0c[0x14];
    FtAddress32 next_20;      /* 0x20 */
} FtL3dNamedRecord;
#pragma pack(pop)


unsigned long *ft_l3d_parse_l3d_resource_file(
    unsigned long *counters_out,
    FtAddress32 stream_cursor,
    FtAddress32 stream_limit,
    FtAddress32 input_a,
    FtAddress32 input_b);
void ft_l3d_release_named_record_list(void);
void ft_l3d_parse_l3d_resource_chunk_stream(void);

#pragma pack(push, 4)
typedef struct FtL3dTemporaryRecord {
    double field_00;        /* 0x00 */
    double field_08;        /* 0x08 */
    double field_10;        /* 0x10 */
    long field_18;          /* 0x18 */
    long field_1c;          /* 0x1c */
    long field_20;          /* 0x20 */
    long field_24;          /* 0x24 */
    long field_28;          /* 0x28: copied by the lookup helper, not cleared here */
} FtL3dTemporaryRecord;

typedef struct FtL3dLookupNode {
    long field_00;          /* 0x00 */
    long field_04;          /* 0x04 */
    FtAddress32 next_08;    /* 0x08 */
} FtL3dLookupNode;

typedef struct FtNamedRecordNode {
    FtAddress32 name_00;    /* 0x00 */
    long key_04;            /* 0x04 */
    FtAddress32 value_08;   /* 0x08 */
    unsigned char pad_0c[0x14];
    FtAddress32 next_20;    /* 0x20 */
} FtNamedRecordNode;

typedef struct FtL3dMaterialRecord {
    FtAddress32 name_00;    /* 0x00 */
    long field_04;          /* 0x04 */
    long field_08;          /* 0x08 */
    float field_0c;         /* 0x0c */
    float field_10;         /* 0x10 */
    float field_14;         /* 0x14 */
    float field_18;         /* 0x18 */
    float field_1c;         /* 0x1c */
    long field_20;          /* 0x20 */
} FtL3dMaterialRecord;

typedef struct FtL3dGroupRecord4100 {
    long field_00;          /* 0x00 */
    FtAddress32 field_04;   /* 0x04 */
    long field_08;          /* 0x08 */
} FtL3dGroupRecord4100;

typedef struct FtL3dRecord4200 {
    long field_00;          /* 0x00 */
    FtAddress32 field_04;   /* 0x04 */
    long field_08;          /* 0x08 */
} FtL3dRecord4200;

typedef struct FtL3dTarget4100 {
    long field_00;          /* 0x00 */
    FtAddress32 points_04;  /* 0x04 */
    unsigned char pad_08[4];
    long field_0c;          /* 0x0c */
    FtAddress32 entries_10; /* 0x10 */
    FtAddress32 faces_14;   /* 0x14 */
    unsigned char pad_18[4];
    FtAddress32 resolved_1c;/* 0x1c */
} FtL3dTarget4100;

typedef struct FtL3dTarget4200 {
    long field_00;          /* 0x00 */
    long field_04;          /* 0x04 */
    long field_08;          /* 0x08 */
    long field_0c;          /* 0x0c */
    unsigned char pad_10[4];
    float field_14;         /* 0x14 */
    float field_18;         /* 0x18 */
    float field_1c;         /* 0x1c */
} FtL3dTarget4200;
#pragma pack(pop)


typedef struct FtResourceChunkScope {
    FtAddress32 start;
    unsigned long size;
    FtAddress32 next;
} FtResourceChunkScope;

extern FtAddress32 g_FtResourceChunkScopeHead525BEC;
extern FtAddress32 g_FtResourceChunkCursor;

unsigned short ft_l3d_begin_next_resource_chunk(void);
void ft_l3d_end_current_resource_chunk(void);
long ft_l3d_current_resource_chunk_has_remaining_data(void);
unsigned short ft_l3d_read_next_resource_chunk_word(void);
unsigned long ft_l3d_read_next_resource_chunk_dword(void);
float ft_l3d_read_next_resource_chunk_float(void);

#endif
