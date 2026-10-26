#include "reconstruction/absolute_symbols.h"

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;

extern int32_t g_app_max_sixfold_li00_chunk_size[1];



/* Origine : 0x004C4CA8 g_FtMaxSixfoldLi00ChunkSize. */
int32_t g_app_max_sixfold_li00_chunk_size[1];
