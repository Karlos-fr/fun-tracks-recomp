/**
 * @file registered_resource_slots.h
 * @brief Emplacements du registre des ressources mémoire (memory_resource_management.c) :
 * une colonne par champ, 200 emplacements.
 */
#ifndef FT_PLATFORM_ENGINE_REGISTERED_RESOURCE_SLOTS_H
#define FT_PLATFORM_ENGINE_REGISTERED_RESOURCE_SLOTS_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 1 pour un emplacement occupé par une ressource enregistrée. */
extern int32_t g_sys_registered_memory_resource_active[200];
/** Catégorie de chaque ressource (0x10000 à l'enregistrement) ; la libération par catégorie
 *  la compare. */
extern uint32_t g_sys_registered_memory_resource_flags[200];
/** Nom donné à chaque ressource à son enregistrement (pour le journal). */
extern const char *g_sys_registered_memory_resource_name[200];
/** Propriétaire de chaque ressource ; la libération par propriétaire le compare. */
extern uint32_t g_sys_registered_memory_resource_owner[200];
/** Fonction appelée avec la valeur de la ressource pour la libérer. */
extern FtRegisteredMemoryResourceReleaseCallback g_sys_registered_memory_resource_release_callback[200];
/** Valeur de chaque ressource (adresse ou poignée), passée à sa fonction de libération. */
extern uint32_t g_sys_registered_memory_resource_value[200];

#ifdef __cplusplus
}
#endif

#endif
