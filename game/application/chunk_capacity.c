/**
 * @file chunk_capacity.c
 * @brief Plus grande taille de bloc doublée, pour la réserve du lecteur de séquences.
 */
#include "game/data/absolute_symbols.h"
#include "game/application/chunk_capacity.h"

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;



/* Origine : 0x004C4C54 g_FtMaxDoubledChunkSizeByOffset4C4C54. */
/** Plus grande taille de bloc vue, doublée : taille de la zone de travail du lecteur de scripts. */
int32_t g_app_max_doubled_chunk_size;
