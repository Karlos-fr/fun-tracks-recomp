/**
 * @file registered_resource_registry_init.h
 * @brief Indices libres du registre des ressources mémoire (memory_resource_management.c).
 */
#ifndef FT_PLATFORM_ENGINE_REGISTERED_RESOURCE_REGISTRY_INIT_H
#define FT_PLATFORM_ENGINE_REGISTERED_RESOURCE_REGISTRY_INIT_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Prochain indice libre à donner, rang dans g_sys_registered_memory_resource_free_indices. */
extern short g_sys_registered_memory_resource_free_index_cursor;
/** Pile des emplacements libres du registre des ressources mémoire (200 emplacements). */
extern unsigned short g_sys_registered_memory_resource_free_indices[200];

#ifdef __cplusplus
}
#endif

#endif
