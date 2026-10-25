#include "reconstruction/absolute_symbols.h"

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;

extern int32_t g_FtMaxSixfoldLi00ChunkSize[1];
#define FT_MAX_SIXFOLD_LI00_CHUNK_SIZE g_FtMaxSixfoldLi00ChunkSize[0]



// GLOBAL: FUNWIN 0x004c4ca8
int32_t g_FtMaxSixfoldLi00ChunkSize[1];
