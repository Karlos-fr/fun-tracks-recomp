#include "reconstruction/absolute_symbols.h"

typedef struct FtLi03Chunk {
    uint32_t tag_00;
    int32_t payload_size_04;
    uint8_t payload_08[1];
} FtLi03Chunk;

typedef struct FtLi03SourceRecord {
    int16_t signed_value_00;
    int16_t signed_value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    uint16_t primary_lookup_index_0c;
    uint16_t secondary_lookup_index_0e;
} FtLi03SourceRecord;

typedef struct FtLi03Record {
    int32_t signed_value_00;
    int32_t signed_value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint32_t primary_lookup_value_18;
    uint32_t secondary_lookup_value_1c;
} FtLi03Record;


extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    int32_t arena_index,
    uint32_t size);

/* Origine : 0x004C4C58 g_FtLi03RecordTable. */
FtAddress32 g_app_li03_record_table;

#define FT_LI03_RECORD_TABLE g_app_li03_record_table


