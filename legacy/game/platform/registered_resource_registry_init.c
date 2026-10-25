#include "platform/memory_resource_management.h"

/* Established data owner; routine bodies are in memory_resource_management.c. */

// GLOBAL: FUNWIN 0x00511230
unsigned short g_FtRegisteredMemoryResourceFreeIndices[200];

// GLOBAL: FUNWIN 0x00512040
short g_FtRegisteredMemoryResourceFreeIndexCursor;
