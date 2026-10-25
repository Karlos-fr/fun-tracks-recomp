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

int __cdecl InitializeDefaultProfileState(void);
long __cdecl CreateNamedMemoryArena(const char *name);
FtAddress32 __cdecl AllocateNamedMemoryArenaBlock(long arena_index, unsigned long size);
FtAddress32 __cdecl AllocateFromMemoryArena(long arena_index, unsigned long byte_count);
long __cdecl ReleaseTrackedAllocation(unsigned long arena_index, FtAddress32 allocation);
long __cdecl ReleaseNamedMemoryArena(long arena_index);
long __cdecl ReleaseAllNamedMemoryArenas(void);
int PrepareApplicationSubsystems(void);
long __cdecl ShutdownMemorySubsystem(void);
long __cdecl AcquireRegisteredMemoryResourceHandle(void);
long __cdecl InitializeIndexedResourceState(void);
long __cdecl ReleaseRegisteredMemoryResources(void);
long __cdecl RegisterLftFontCleanupResourceFlag20000(unsigned long owner);
long __cdecl RegisterLftFontCleanupResourceFlag10000(unsigned long owner);
long __cdecl ClearRegisteredMemoryResourceSlot(unsigned long slot_index);
long __cdecl DeactivateRegisteredMemoryResourcesByOwner(unsigned long owner);
long __cdecl ReleaseRegisteredMemoryResourceSlot(unsigned long slot_index);
long __cdecl ReleaseRegisteredMemoryResourcesByOwner(unsigned long owner);


#endif
