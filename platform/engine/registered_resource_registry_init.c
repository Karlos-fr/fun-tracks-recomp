#include "platform/engine/memory_resource_management.h"
#include "platform/engine/registered_resource_registry_init.h"

/**
 * @file registered_resource_registry_init.c
 * @brief Indices libres du registre des ressources mémoire ; les routines sont dans
 * memory_resource_management.c.
 */

/* Origine : 0x00511230 g_FtRegisteredMemoryResourceFreeIndices. */
unsigned short g_sys_registered_memory_resource_free_indices[200];

/* Origine : 0x00512040 g_FtRegisteredMemoryResourceFreeIndexCursor. */
short g_sys_registered_memory_resource_free_index_cursor;
