#include "reconstruction/absolute_symbols.h"

enum {
    FT_WORLD_OBJECT_SLOT_SIZE = 0x20,
    FT_WORLD_OBJECT_SLOT_STORAGE_SIZE = 0x5780,
    FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_SIZE = 0x34,
    FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_COUNT = 700,
    FT_WORLD_OBJECT_SHARED_BOUNDS_STORAGE_SIZE =
        FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_SIZE *
        FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_COUNT
};

/* Existing storage owner; initialization body lives in race_world_initialization.c. */
// GLOBAL: FUNWIN 0x005532f0
int32_t g_FtWorldObjectSlotCountByOffset5532F0;
// GLOBAL: FUNWIN 0x00563cec
FtAddress32 g_FtWorldObjectSlotRecordsByOffset563CEC;
// GLOBAL: FUNWIN 0x00568c40
/* The records fill the first 36400 bytes; the zero-filled extent up to the
 * next datum of the original (0x0058A430) belongs to the same storage. */
uint8_t g_FtWorldObjectSharedBoundsByOffset568C40[137200];
