/* Storage of the renderer resource pair table. Its release routine
 * (0x00410C60) lives in application/script_player_runtime.c. */
#include "reconstruction/absolute_symbols.h"

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;

// GLOBAL: FUNWIN 0x004c4cb0
FtRendererResourcePair g_FtRendererResourcePairs4C4CB0[50];
// GLOBAL: FUNWIN 0x004c4e40
FtRendererResourcePair g_FtRendererResourcePairsEnd4C4E40[1];
// GLOBAL: FUNWIN 0x004c5108
FtAddress32 g_FtRendererResourcePairAllocation4C5108[1];
