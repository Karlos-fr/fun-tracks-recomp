#include "reconstruction/absolute_symbols.h"

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;

#define FT_MAX_DOUBLED_CHUNK_SIZE g_app_max_doubled_chunk_size



/* Origine : 0x004C4C54 g_FtMaxDoubledChunkSizeByOffset4C4C54. */
/** Plus grande taille de bloc vue, doublée : taille de la zone de travail du lecteur de scripts. */
int32_t g_app_max_doubled_chunk_size;
