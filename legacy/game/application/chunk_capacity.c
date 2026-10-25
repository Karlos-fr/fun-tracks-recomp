#include "reconstruction/absolute_symbols.h"

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;

#define FT_MAX_DOUBLED_CHUNK_SIZE g_FtMaxDoubledChunkSizeByOffset4C4C54



// GLOBAL: FUNWIN 0x004C4C54
int32_t g_FtMaxDoubledChunkSizeByOffset4C4C54;
