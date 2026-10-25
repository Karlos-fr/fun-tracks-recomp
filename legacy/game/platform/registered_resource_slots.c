#include "platform/memory_resource_management.h"

/* Established data owner; routine bodies are in memory_resource_management.c. */

// GLOBAL: FUNWIN 0x00510BF0
FtAddress32 g_FtRegisteredMemoryResourceName[200];

// GLOBAL: FUNWIN 0x00510F10
unsigned long g_FtRegisteredMemoryResourceValue[200];

// GLOBAL: FUNWIN 0x005113C0
unsigned long g_FtRegisteredMemoryResourceOwner[200];

// GLOBAL: FUNWIN 0x005116E0
long g_FtRegisteredMemoryResourceActive[200];

// GLOBAL: FUNWIN 0x00511A00
FtCodePtr32 g_FtRegisteredMemoryResourceReleaseCallback[200];

// GLOBAL: FUNWIN 0x00511D20
unsigned long g_FtRegisteredMemoryResourceFlags[200];
