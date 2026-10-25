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
extern FtAddress32 g_FtMemoryArenaTable[256];
extern long g_FtRegisteredMemoryResourcesInitialized[1];
extern FtAddress32 g_FtRegisteredMemoryResourceName[200];
extern unsigned long g_FtRegisteredMemoryResourceValue[200];
extern unsigned short g_FtRegisteredMemoryResourceFreeIndices[200];
extern unsigned long g_FtRegisteredMemoryResourceOwner[200];
extern long g_FtRegisteredMemoryResourceActive[200];
extern FtCodePtr32 g_FtRegisteredMemoryResourceReleaseCallback[200];
extern unsigned long g_FtRegisteredMemoryResourceFlags[200];
extern short g_FtRegisteredMemoryResourceFreeIndexCursor;
extern FtAddress32 g_FtLftFontCleanupName5C5460;
extern FtCodePtr32 g_FtLftFontCleanupCallback5C5464;
extern long g_FtLftFontCleanupContext5C5468;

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
