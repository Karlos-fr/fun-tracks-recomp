/* Existing 3DS shared storage; bodies live in renderer/resource_memory.c.
 * Original data contribution boundary and layout remain unproven.
 */
#include "renderer/resource_memory.h"

// GLOBAL: FUNWIN 0x0051AB48
uint32_t g_Ft3dsParseResultValues[219];
// GLOBAL: FUNWIN 0x0051FB7C
FtAddress32 g_Ft3dsPrimaryListInsertCursor;
// GLOBAL: FUNWIN 0x0051FB84
FtAddress32 g_Ft3dsSecondaryListInsertCursor;
// GLOBAL: FUNWIN 0x0051FC30
uint32_t g_Ft3dsParserScratchValues[22];
// GLOBAL: FUNWIN 0x0051FE2C
FtAddress32 g_Ft3dsChunkEnd;
// GLOBAL: FUNWIN 0x0051FE50
Ft3dsResourceScratch g_Ft3dsParserResourceScratch;
// GLOBAL: FUNWIN 0x00520394
FtAddress32 g_Ft3dsPrimaryListHead;
// GLOBAL: FUNWIN 0x00520398
FtAddress32 g_Ft3dsSecondaryListHead;
