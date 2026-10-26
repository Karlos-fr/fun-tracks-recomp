#include "platform/engine/memory_resource_management.h"

/* Established data owner; routine bodies are in memory_resource_management.c. */

/* Origine : 0x00511230 g_FtRegisteredMemoryResourceFreeIndices. */
unsigned short g_sys_registered_memory_resource_free_indices[200];

/* Origine : 0x00512040 g_FtRegisteredMemoryResourceFreeIndexCursor. */
short g_sys_registered_memory_resource_free_index_cursor;
