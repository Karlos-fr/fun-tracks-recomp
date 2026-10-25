#include "reconstruction/absolute_symbols.h"
#include "world/world.h"

#define FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE 0x27100
#define FT_DYNAMIC_WORLD_OBJECT_COUNT 200

/* Existing storage owner; initialization bodies live in race_world_initialization.c. */
// GLOBAL: FUNWIN 0x00528800
unsigned char g_FtDynamicWorldObjectBoundsStorage[FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE];
// GLOBAL: FUNWIN 0x0054F994
unsigned long g_FtDynamicWorldOwnerSlotsByOffset54F994;
// GLOBAL: FUNWIN 0x00563E10
unsigned char g_FtDynamicWorldObjects[
    FT_DYNAMIC_WORLD_OBJECT_COUNT * sizeof(FtDynamicWorldObject)];
