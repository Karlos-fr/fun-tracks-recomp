#include "platform/engine/memory_resource_management.h"
#include "game/input/registered_resource_slots.h"

/* Established data owner; routine bodies are in memory_resource_management.c. */

/* Origine : 0x00510BF0 g_FtRegisteredMemoryResourceName. */
const char *g_sys_registered_memory_resource_name[200];

/* Origine : 0x00510F10 g_FtRegisteredMemoryResourceValue. */
uint32_t g_sys_registered_memory_resource_value[200];

/* Origine : 0x005113C0 g_FtRegisteredMemoryResourceOwner. */
uint32_t g_sys_registered_memory_resource_owner[200];

/* Origine : 0x005116E0 g_FtRegisteredMemoryResourceActive. */
int32_t g_sys_registered_memory_resource_active[200];

/* Origine : 0x00511A00 g_FtRegisteredMemoryResourceReleaseCallback. */
FtRegisteredMemoryResourceReleaseCallback g_sys_registered_memory_resource_release_callback[200];

/* Origine : 0x00511D20 g_FtRegisteredMemoryResourceFlags. */
uint32_t g_sys_registered_memory_resource_flags[200];
