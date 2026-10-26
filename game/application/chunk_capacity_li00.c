/**
 * @file chunk_capacity_li00.c
 * @brief Plus grande taille de bloc LI00 multipliée par 6, pour la réserve des commandes décodées.
 */
#include "game/data/absolute_symbols.h"
#include "game/application/chunk_capacity_li00.h"

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;




/* Origine : 0x004C4CA8 g_FtMaxSixfoldLi00ChunkSize. */
int32_t g_app_max_sixfold_li00_chunk_size;
