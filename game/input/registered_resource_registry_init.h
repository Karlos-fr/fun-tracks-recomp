/**
 * @file registered_resource_registry_init.h
 * @brief Données globales définies par registered_resource_registry_init.c.
 */
#ifndef FT_GAME_INPUT_REGISTERED_RESOURCE_REGISTRY_INIT_H
#define FT_GAME_INPUT_REGISTERED_RESOURCE_REGISTRY_INIT_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern short g_sys_registered_memory_resource_free_index_cursor;
extern unsigned short g_sys_registered_memory_resource_free_indices[200];

#ifdef __cplusplus
}
#endif

#endif
