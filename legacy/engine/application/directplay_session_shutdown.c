/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "application/directplay.h"

// GLOBAL: FUNWIN 0x0050F9E4
long g_FtNetworkModeByOffset50F9E4;

// GLOBAL: FUNWIN 0x0050F874
unsigned long g_FtDirectPlayLocalPlayerId;

/* Defined by directplay.c (0x004BAAFC). */
extern FtDirectPlayPartial *g_FtDirectPlayInterface;

/* Defined by directplay.c (0x004BAAF8). */
extern long g_FtDirectPlayStateByOffset4BAAF8;
