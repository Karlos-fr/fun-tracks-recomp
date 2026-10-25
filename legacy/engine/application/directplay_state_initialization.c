/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "application/directplay.h"

/* Defined by directplay.c (0x004BAAF0). */
extern long g_FtDirectPlayStateByOffset4BAAF0;

/* Defined by directplay.c (0x004BAAF4). */
extern long g_FtDirectPlayStateByOffset4BAAF4;

// GLOBAL: FUNWIN 0x004C5398
FtAddress32 g_FtApplicationInstanceHandle;

// GLOBAL: FUNWIN 0x0050F7A8
long g_FtActiveDirectPlayPlayerCount;

// GLOBAL: FUNWIN 0x0050F7B0
unsigned long g_FtActiveDirectPlayPlayerIds[23];

// GLOBAL: FUNWIN 0x0050F878
long g_FtActiveDirectPlayPlayerFlags[23];

// GLOBAL: FUNWIN 0x005102F0
unsigned char g_FtActiveDirectPlayPlayerRecords[23 * 100];
