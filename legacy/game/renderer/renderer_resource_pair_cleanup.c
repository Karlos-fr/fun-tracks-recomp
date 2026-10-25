/* Storage of the renderer resource pair table. Its release routine
 * (0x00410C60) lives in application/script_player_runtime.c. */
#include "reconstruction/absolute_symbols.h"

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;

/* Origine : 0x004C4CB0 g_FtRendererResourcePairs4C4CB0. */
FtRendererResourcePair g_menu_resource_pairs[50];
/* Origine : 0x004C4E40 g_FtRendererResourcePairsEnd4C4E40. */
FtRendererResourcePair g_menu_resource_pairs_end[1];
/* Origine : 0x004C5108 g_FtRendererResourcePairAllocation4C5108. */
FtAddress32 g_menu_resource_pair_allocation[1];
