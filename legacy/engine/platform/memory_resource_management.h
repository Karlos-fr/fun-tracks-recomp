#ifndef FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H
#define FUNTRACKS_MEMORY_RESOURCE_MANAGEMENT_H

#include "base_types.h"

typedef struct FtMemoryArenaAllocationPage FtMemoryArenaAllocationPage;
typedef struct FtMemoryArenaAllocationTable FtMemoryArenaAllocationTable;

typedef struct FtMemoryArena {
    char name[64];
    FtMemoryArenaAllocationTable *allocation_tables[64];
} FtMemoryArena;

typedef struct FtMemoryArenaAllocationRecord {
    void *allocation;
    unsigned long size;
} FtMemoryArenaAllocationRecord;

struct FtMemoryArenaAllocationPage {
    FtMemoryArenaAllocationRecord records[16];
};

struct FtMemoryArenaAllocationTable {
    FtMemoryArenaAllocationPage *pages[64];
};

typedef void (__cdecl *FtRegisteredMemoryResourceReleaseCallback)(unsigned long resource_value);

/* Storage stays in its established owner; these declarations create no data. */
extern FtAddress32 g_memory_arena_table[256];
extern long g_diag_registered_memory_resources_initialized[1];
extern FtAddress32 g_sys_registered_memory_resource_name[200];
extern unsigned long g_sys_registered_memory_resource_value[200];
extern unsigned short g_sys_registered_memory_resource_free_indices[200];
extern unsigned long g_sys_registered_memory_resource_owner[200];
extern long g_sys_registered_memory_resource_active[200];
extern FtCodePtr32 g_sys_registered_memory_resource_release_callback[200];
extern unsigned long g_sys_registered_memory_resource_flags[200];
extern short g_sys_registered_memory_resource_free_index_cursor;
extern FtAddress32 g_render_lft_font_cleanup_name;
extern FtCodePtr32 g_render_lft_font_cleanup_callback;
extern long g_render_lft_font_cleanup_value;

int __cdecl ft_platform_initialize_default_profile_state(void);
long __cdecl ft_platform_create_named_memory_arena(const char *name);
FtAddress32 __cdecl ft_platform_allocate_named_memory_arena_block(long arena_index, unsigned long size);
FtAddress32 __cdecl ft_platform_allocate_from_memory_arena(long arena_index, unsigned long byte_count);
long __cdecl ft_platform_release_tracked_allocation(unsigned long arena_index, FtAddress32 allocation);
long __cdecl ft_platform_release_named_memory_arena(long arena_index);
long __cdecl ft_platform_release_all_named_memory_arenas(void);
int ft_platform_prepare_application_subsystems(void);
long __cdecl ft_platform_shutdown_memory_subsystem(void);
long __cdecl ft_platform_acquire_registered_memory_resource_handle(void);
long __cdecl ft_platform_initialize_indexed_resource_state(void);
long __cdecl ft_platform_release_registered_memory_resources(void);
long __cdecl ft_platform_register_lft_font_cleanup_resource_flag20000(unsigned long owner);
long __cdecl ft_platform_register_lft_font_cleanup_resource_flag10000(unsigned long owner);
long __cdecl ft_platform_clear_registered_memory_resource_slot(unsigned long slot_index);
long __cdecl ft_platform_deactivate_registered_memory_resources_by_owner(unsigned long owner);
long __cdecl ft_platform_release_registered_memory_resource_slot(unsigned long slot_index);
long __cdecl ft_platform_release_registered_memory_resources_by_owner(unsigned long owner);


#endif
