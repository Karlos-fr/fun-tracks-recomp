/**
 * @file registered_resource_slots.h
 * @brief Données globales définies par registered_resource_slots.c.
 */
#ifndef FT_GAME_INPUT_REGISTERED_RESOURCE_SLOTS_H
#define FT_GAME_INPUT_REGISTERED_RESOURCE_SLOTS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_sys_registered_memory_resource_active[200];
extern uint32_t g_sys_registered_memory_resource_flags[200];
extern const char *g_sys_registered_memory_resource_name[200];
extern uint32_t g_sys_registered_memory_resource_owner[200];
extern FtRegisteredMemoryResourceReleaseCallback g_sys_registered_memory_resource_release_callback[200];
extern uint32_t g_sys_registered_memory_resource_value[200];

#ifdef __cplusplus
}
#endif

#endif
