/* Audit 2026-10-17: reconstructed bodies 0x0045C920-0x00461BB2 inclusive; 2 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/software_renderer_resource.h"
#include "reconstruction/absolute_symbols.h"

/*
 * Software renderer resource handle and rasterizer bridge helpers.
 *
 * Probable original compilation unit: 0x0045C920-0x0045CB80
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_RESOURCE_FREE_SLOTS \
    ((FtAddress32 *)&g_FtSoftwareRendererResourceFreeSlotTableAnchor)
#define FT_RESOURCE_DESCRIPTOR_SCRATCH \
    g_FtSoftwareRendererResourceDescriptorScratchAnchor
#define FT_RESOURCE_HANDLE_POOL \
    ((FtSoftwareRendererResourceHandle *)&g_FtSoftwareRendererResourceHandlePoolAnchor)
#define FT_RESOURCE_FREE_SLOT_CURSOR \
    g_FtSoftwareRendererResourceFreeSlotCursor

// FUNCTION: FUNWIN 0x0045c920
long InitializeSoftwareRendererResourceHandlePool(void)
{
    FtAddress32 *free_slot;
    FtSoftwareRendererResourceHandle *record;

    record = FT_RESOURCE_HANDLE_POOL;
    free_slot = FT_RESOURCE_FREE_SLOTS;
    FT_RESOURCE_FREE_SLOT_CURSOR =
        (FtAddress32)(uintptr_t)(FT_RESOURCE_FREE_SLOTS + 2000);

    do {
        *free_slot = (FtAddress32)(uintptr_t)record;
        ++free_slot;
        record->resource_id = 0;
        ++record;
    } while (free_slot < FT_RESOURCE_FREE_SLOTS + 2000);

    CopyRendererResourceDescriptorByIndex(FT_RESOURCE_DESCRIPTOR_SCRATCH, 0);
    return 1;
}

// FUNCTION: FUNWIN 0x0045C960
FtSoftwareRendererResourceHandle *ManageSoftwareRendererResourceHandle(
    const unsigned long *descriptor,
    FtSoftwareRendererResourceHandle *handle)
{
    if (handle == 0) {
        if (descriptor == 0) {
            return 0;
        }
        if (FT_RESOURCE_FREE_SLOT_CURSOR ==
            (FtAddress32)(uintptr_t)FT_RESOURCE_FREE_SLOTS) {
            return 0;
        }

        FT_RESOURCE_FREE_SLOT_CURSOR -= sizeof(FtAddress32);
        handle = (FtSoftwareRendererResourceHandle *)(uintptr_t)
            (*(FtAddress32 *)(uintptr_t)FT_RESOURCE_FREE_SLOT_CURSOR);
        handle->resource_id = 0;
    } else {
        if (handle->resource_id == 0) {
            return 0;
        }
        if (descriptor == 0) {
            (void)ManageRendererResourceDescriptor(
                0,
                (long)handle->resource_id);
            handle->resource_id = 0;
            *(FtAddress32 *)(uintptr_t)FT_RESOURCE_FREE_SLOT_CURSOR =
                (FtAddress32)(uintptr_t)handle;
            FT_RESOURCE_FREE_SLOT_CURSOR += sizeof(FtAddress32);
            return 0;
        }
    }

    FT_RESOURCE_DESCRIPTOR_SCRATCH[0] = 0;
    FT_RESOURCE_DESCRIPTOR_SCRATCH[1] = descriptor[1];
    FT_RESOURCE_DESCRIPTOR_SCRATCH[2] = descriptor[2];
    FT_RESOURCE_DESCRIPTOR_SCRATCH[3] = descriptor[3];
    FT_RESOURCE_DESCRIPTOR_SCRATCH[4] = descriptor[4];
    FT_RESOURCE_DESCRIPTOR_SCRATCH[5] = descriptor[5];
    handle->resource_id = (unsigned long)ManageRendererResourceDescriptor(
        FT_RESOURCE_DESCRIPTOR_SCRATCH,
        (long)handle->resource_id);
    handle->field_04 = descriptor[6];
    handle->field_08 = descriptor[7];
    return handle;
}

// FUNCTION: FUNWIN 0x0045ca30
int ManageSoftwareRendererResourceDescriptor(
    const void *descriptor,
    int index)
{
    return ManageRendererResourceDescriptor(descriptor, index);
}

// FUNCTION: FUNWIN 0x0045ca50
long CopySoftwareRendererResourceDescriptorDeep(
    void *destination,
    long index)
{
    CopyRendererResourceDescriptorDeepByIndex(destination, index);
    return 1;
}

// FUNCTION: FUNWIN 0x0045ca70
long ReleaseSoftwareRendererResourceDescriptorCopy(void *descriptor)
{
    ReleaseCopiedRendererResourceDescriptorAllocations(descriptor);
    return 1;
}

// FUNCTION: FUNWIN 0x0045ca90
long CopySoftwareRendererResourceDescriptor(
    unsigned long *destination,
    long index)
{
    CopyRendererResourceDescriptorByIndex(destination, index);
    return 1;
}

// FUNCTION: FUNWIN 0x0045cab0
/*
 * Forwards one renderer resource value to the implementation callback.
 *
 * Parameters:
 *   value: renderer resource value forwarded unchanged.
 * Returns: the value returned by the implementation callback.
 */
int RendererResourceCallbackByOffset45CAB0(unsigned int value)
{
    return RendererResourceCallbackImplByOffset461BB0(value);
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
// GLOBAL: FUNWIN 0x0051A9D8
FtAddress32 g_FtRendererScratchBufferByOffset51A9D8;

// GLOBAL: FUNWIN 0x0051A9DC
FtAddress32 g_FtRendererScratchBufferByOffset51A9DC;

// GLOBAL: FUNWIN 0x0051A9E0
FtAddress32 g_FtRendererScratchBufferByOffset51A9E0;

// GLOBAL: FUNWIN 0x0051AA5C
FtAddress32 g_FtRendererScratchBufferByOffset51AA5C;

// GLOBAL: FUNWIN 0x0051AA60
FtAddress32 g_FtRendererScratchBufferByOffset51AA60;

// GLOBAL: FUNWIN 0x0051AA64
FtAddress32 g_FtRendererScratchBufferByOffset51AA64;

/* Defined by software_lookup_rasterization.c (0x004BACDC). */
extern long g_FtRendererScratchInitializedByOffset4BACDC;

/* Defined by software_sample_rasterization.c (0x004BACE0). */
extern long g_FtRendererScratchInitializedByOffset4BACE0;

// GLOBAL: FUNWIN 0x0051A9CC
long g_FtRendererScratchStateByOffset51A9CC;

// GLOBAL: FUNWIN 0x0051AA50
long g_FtRendererScratchStateByOffset51AA50;

/* The free-slot table ends where the descriptor scratch begins (the pool
 * initializer loops up to it), then the 2000 handle records follow: one
 * block in the original, kept in that layout at link time. */
// GLOBAL: FUNWIN 0x00512C58
FtAddress32 g_FtSoftwareRendererResourceFreeSlotTableAnchor[2000];

// GLOBAL: FUNWIN 0x00514B98
uint32_t g_FtSoftwareRendererResourceDescriptorScratchAnchor[16];

// GLOBAL: FUNWIN 0x00514BD8
unsigned long g_FtSoftwareRendererResourceHandlePoolAnchor[6000];

// GLOBAL: FUNWIN 0x0051A998
FtAddress32 g_FtSoftwareRendererResourceFreeSlotCursor;
