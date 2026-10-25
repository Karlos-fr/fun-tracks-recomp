/* DirectPlay data storage; original ownership retained during code regrouping. */
#include "application/directplay.h"

// GLOBAL: FUNWIN 0x0050F8D8
unsigned long g_FtEnumeratedDirectPlayPlayerIds[23];

// GLOBAL: FUNWIN 0x0050F988
long g_FtEnumeratedDirectPlayPlayerActive[23];

// GLOBAL: FUNWIN 0x0050F9F0
unsigned char g_FtEnumeratedDirectPlayPlayerNames[23 * 100];

// GLOBAL: FUNWIN 0x00510BEC
long g_FtEnumeratedDirectPlayPlayerCount;
