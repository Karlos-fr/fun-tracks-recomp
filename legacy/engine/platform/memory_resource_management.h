#ifndef FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H
#define FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H

#include "base_types.h"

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

/* Storage stays in its established owner; these declarations create no data. */
extern FtMemoryArena *g_memory_arena_table[FT_MEMORY_ARENA_COUNT];
extern int32_t g_diag_registered_memory_resources_initialized[1];
extern const char *g_sys_registered_memory_resource_name[200];
extern uint32_t g_sys_registered_memory_resource_value[200];
extern unsigned short g_sys_registered_memory_resource_free_indices[200];
extern uint32_t g_sys_registered_memory_resource_owner[200];
extern int32_t g_sys_registered_memory_resource_active[200];
extern FtRegisteredMemoryResourceReleaseCallback g_sys_registered_memory_resource_release_callback[200];
extern uint32_t g_sys_registered_memory_resource_flags[200];
extern short g_sys_registered_memory_resource_free_index_cursor;
extern const char *g_render_lft_font_cleanup_name;
extern FtRegisteredMemoryResourceReleaseCallback g_render_lft_font_cleanup_callback;
extern int32_t g_render_lft_font_cleanup_value;

int __cdecl ft_platform_initialize_default_profile_state(void);
int32_t __cdecl ft_platform_create_named_memory_arena(const char *name);
void *__cdecl ft_platform_allocate_named_memory_arena_block(int32_t arena_index, uint32_t size);
void *__cdecl ft_platform_allocate_from_memory_arena(int32_t arena_index, uint32_t byte_count);
int32_t __cdecl ft_platform_release_tracked_allocation(uint32_t arena_index, void *allocation);
int32_t __cdecl ft_platform_release_named_memory_arena(int32_t arena_index);
int32_t __cdecl ft_platform_release_all_named_memory_arenas(void);
int ft_platform_prepare_application_subsystems(void);
int32_t __cdecl ft_platform_shutdown_memory_subsystem(void);
int32_t __cdecl ft_platform_acquire_registered_memory_resource_handle(void);
int32_t __cdecl ft_platform_initialize_indexed_resource_state(void);
int32_t __cdecl ft_platform_release_registered_memory_resources(void);
int32_t __cdecl ft_platform_register_lft_font_cleanup_resource_flag20000(uint32_t owner);
int32_t __cdecl ft_platform_register_lft_font_cleanup_resource_flag10000(uint32_t owner);
int32_t __cdecl ft_platform_clear_registered_memory_resource_slot(uint32_t slot_index);
int32_t __cdecl ft_platform_deactivate_registered_memory_resources_by_owner(uint32_t owner);
int32_t __cdecl ft_platform_release_registered_memory_resource_slot(uint32_t slot_index);
int32_t __cdecl ft_platform_release_registered_memory_resources_by_owner(uint32_t owner);


#endif
