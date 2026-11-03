/**
 * @file memory_resource_management.h
 * @brief Arènes mémoire et registre des ressources.
 */
#ifndef FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H
#define FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H

#include "game/base_types.h"

#define FT_MEMORY_ARENA_COUNT 256
#define FT_REGISTERED_MEMORY_RESOURCE_COUNT 200

typedef struct FtMemoryArenaAllocationPage FtMemoryArenaAllocationPage;
typedef struct FtMemoryArenaAllocationTable FtMemoryArenaAllocationTable;

typedef struct FtMemoryArena {
    char name[64];
    FtMemoryArenaAllocationTable *allocation_tables[64];
} FtMemoryArena;

typedef struct FtMemoryArenaAllocationRecord {
    void *allocation;
    uint32_t size;
} FtMemoryArenaAllocationRecord;

struct FtMemoryArenaAllocationPage {
    FtMemoryArenaAllocationRecord records[16];
};

struct FtMemoryArenaAllocationTable {
    FtMemoryArenaAllocationPage *pages[64];
};

typedef void (__cdecl *FtRegisteredMemoryResourceReleaseCallback)(uint32_t resource_value);

/** Les arènes mémoire (FT_MEMORY_ARENA_COUNT). */
extern FtMemoryArena *g_memory_arena_table[FT_MEMORY_ARENA_COUNT];

/** Vide la table des arènes et crée l'arène DEFAULT ; rend 1. */
int __cdecl ft_platform_initialize_default_profile_state(void);
/** Crée une arène mémoire ; rend son indice. */
int32_t __cdecl ft_platform_create_named_memory_arena(const char *name);
/** Alloue un bloc dans une arène (fatal en cas de manque). */
void *__cdecl ft_platform_allocate_named_memory_arena_block(int32_t arena_index, uint32_t size);
/** Alloue un bloc mis à zéro dans une arène ; rend 0 en cas d'échec. */
void *__cdecl ft_platform_allocate_from_memory_arena(int32_t arena_index, uint32_t byte_count);
/** Libère un bloc d'une arène ; rend 0 s'il n'y est pas. */
int32_t __cdecl ft_platform_release_tracked_allocation(uint32_t arena_index, void *allocation);
/** Libère une arène et tous ses blocs. */
int32_t __cdecl ft_platform_release_named_memory_arena(int32_t arena_index);
/** Libère toutes les arènes. */
int32_t __cdecl ft_platform_release_all_named_memory_arenas(void);
/** Prépare les sous-systèmes : bannière, mémoire, clavier,
 *  ressources et rendu. */
int ft_platform_prepare_application_subsystems(void);
/** Libère les ressources enregistrées puis toutes les arènes. */
int32_t __cdecl ft_platform_shutdown_memory_subsystem(void);
/** Prend un emplacement libre du registre des
 *  ressources ; rend -1 s'il n'y en a plus. */
int32_t __cdecl ft_platform_acquire_registered_memory_resource_handle(void);
/** Prépare le registre des ressources. */
int32_t __cdecl ft_platform_initialize_indexed_resource_state(void);
/** Appelle la libération des ressources actives : catégorie 0x10000, puis 0x20000. */
int32_t __cdecl ft_platform_release_registered_memory_resources(void);
/**
 * @brief Enregistre la libération des polices LFT (catégorie 0x10000) pour owner.
 * @param owner Propriétaire de la ressource.
 * @return Place de la ressource enregistrée, 0 si la table n'est pas prête, -1 si elle est pleine.
 */
int32_t __cdecl ft_platform_register_lft_font_cleanup_resource(uint32_t owner);
/** Libère les ressources enregistrées par owner. */
int32_t __cdecl ft_platform_deactivate_registered_memory_resources_by_owner(uint32_t owner);


#endif
