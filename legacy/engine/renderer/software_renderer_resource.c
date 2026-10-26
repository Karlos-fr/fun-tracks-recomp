/* Audit 2026-10-17: reconstructed bodies 0x0045C920-0x00461BB2 inclusive; 2 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "renderer/software_renderer_resource.h"
#include "renderer/resource_memory.h"
#include "reconstruction/absolute_symbols.h"

/*
 * Software renderer resource handle and rasterizer bridge helpers.
 *
 * Probable original compilation unit: 0x0045C920-0x0045CB80
 * Compiler profile: MSVC 4.2 /O2
 */

#define FT_RESOURCE_FREE_SLOTS \
    ((FtAddress32 *)&g_software_renderer_resource_free_slot_table_anchor)
#define FT_RESOURCE_DESCRIPTOR_SCRATCH \
    g_software_renderer_resource_descriptor_scratch_anchor
#define FT_RESOURCE_HANDLE_POOL \
    ((FtSoftwareRendererResourceHandle *)&g_software_renderer_resource_handle_pool_anchor)
#define FT_RESOURCE_FREE_SLOT_CURSOR \
    g_software_renderer_resource_free_slot_cursor

/* Origine : 0x0045C920 InitializeSoftwareRendererResourceHandlePool. */
int32_t ft_render_initialize_software_renderer_resource_handle_pool(void)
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

    ft_render_copy_renderer_resource_descriptor_by_index(FT_RESOURCE_DESCRIPTOR_SCRATCH, 0);
    return 1;
}

/* Origine : 0x0045C960 ManageSoftwareRendererResourceHandle. */
FtSoftwareRendererResourceHandle *ft_render_manage_software_renderer_resource_handle(
    const FtSpriteDescriptor *descriptor,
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
            (void)ft_render_manage_renderer_resource_descriptor(
                0,
                (int32_t)handle->resource_id);
            handle->resource_id = 0;
            *(FtAddress32 *)(uintptr_t)FT_RESOURCE_FREE_SLOT_CURSOR =
                (FtAddress32)(uintptr_t)handle;
            FT_RESOURCE_FREE_SLOT_CURSOR += sizeof(FtAddress32);
            return 0;
        }
    }

    FT_RESOURCE_DESCRIPTOR_SCRATCH[0] = 0;
    FT_RESOURCE_DESCRIPTOR_SCRATCH[1] = (uint32_t)descriptor->width;
    FT_RESOURCE_DESCRIPTOR_SCRATCH[2] = (uint32_t)descriptor->height;
    FT_RESOURCE_DESCRIPTOR_SCRATCH[3] = descriptor->reserved_0c;
    FT_RESOURCE_DESCRIPTOR_SCRATCH[4] = FT_RASTER_WORD(descriptor->pixels);
    FT_RESOURCE_DESCRIPTOR_SCRATCH[5] = (uint32_t)descriptor->pitch;
    handle->resource_id = (uint32_t)ft_render_manage_renderer_resource_descriptor(
        FT_RESOURCE_DESCRIPTOR_SCRATCH,
        (int32_t)handle->resource_id);
    handle->origin_x = descriptor->origin_x;
    handle->origin_y = descriptor->origin_y;
    return handle;
}

/* Origine : 0x0045CA30 ManageSoftwareRendererResourceDescriptor. */
int ft_render_manage_software_renderer_resource_descriptor(
    const void *descriptor,
    int index)
{
    return ft_render_manage_renderer_resource_descriptor(descriptor, index);
}

/* Origine : 0x0045CA50 CopySoftwareRendererResourceDescriptorDeep. */
int32_t ft_render_copy_software_renderer_resource_descriptor_deep(
    void *destination,
    int32_t index)
{
    ft_render_copy_renderer_resource_descriptor_deep_by_index(destination, index);
    return 1;
}

/* Origine : 0x0045CA70 ReleaseSoftwareRendererResourceDescriptorCopy. */
int32_t ft_render_release_software_renderer_resource_descriptor_copy(void *descriptor)
{
    ft_render_release_copied_renderer_resource_descriptor_allocations(descriptor);
    return 1;
}

/* Origine : 0x0045CA90 CopySoftwareRendererResourceDescriptor. */
int32_t ft_render_copy_software_renderer_resource_descriptor(
    uint32_t *destination,
    int32_t index)
{
    ft_render_copy_renderer_resource_descriptor_by_index(destination, index);
    return 1;
}

/* Origine : 0x0045CAB0 RendererResourceCallbackByOffset45CAB0. */
/*
 * Forwards one renderer resource value to the implementation callback.
 *
 * Parameters:
 *   value: renderer resource value forwarded unchanged.
 * Returns: the value returned by the implementation callback.
 */
int ft_render_forward_resource_callback(unsigned int value)
{
    return ft_render_resource_callback_returns_zero(value);
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Origine : 0x0051A9D8 g_FtRendererScratchBufferByOffset51A9D8. */
FtAddress32 g_render_lookup_upper_edge;

/* Origine : 0x0051A9DC g_FtRendererScratchBufferByOffset51A9DC. */
FtAddress32 g_render_lookup_long_edge;

/* Origine : 0x0051A9E0 g_FtRendererScratchBufferByOffset51A9E0. */
FtAddress32 g_render_lookup_lower_edge;

/* Origine : 0x0051AA5C g_FtRendererScratchBufferByOffset51AA5C. */
FtAddress32 g_render_sample_upper_edge;

/* Origine : 0x0051AA60 g_FtRendererScratchBufferByOffset51AA60. */
FtAddress32 g_render_sample_long_edge;

/* Origine : 0x0051AA64 g_FtRendererScratchBufferByOffset51AA64. */
FtAddress32 g_render_sample_lower_edge;

/* Defined by software_lookup_rasterization.c (0x004BACDC). */
extern int32_t g_render_lookup_edges_allocated;

/* Defined by software_sample_rasterization.c (0x004BACE0). */
extern int32_t g_render_sample_edges_allocated;

/* Origine : 0x0051A9CC g_FtRendererScratchStateByOffset51A9CC. */
int32_t g_render_lookup_cleared_word;

/* Origine : 0x0051AA50 g_FtRendererScratchStateByOffset51AA50. */
int32_t g_render_sample_cleared_word;

/* The free-slot table ends where the descriptor scratch begins (the pool
 * initializer loops up to it), then the 2000 handle records follow: one
 * block in the original, kept in that layout at link time. */
/* Origine : 0x00512C58 g_FtSoftwareRendererResourceFreeSlotTableAnchor. */
FtAddress32 g_software_renderer_resource_free_slot_table_anchor[2000];

/* Origine : 0x00514B98 g_FtSoftwareRendererResourceDescriptorScratchAnchor. */
uint32_t g_software_renderer_resource_descriptor_scratch_anchor[16];

/* Origine : 0x00514BD8 g_FtSoftwareRendererResourceHandlePoolAnchor. */
uint32_t g_software_renderer_resource_handle_pool_anchor[6000];

/* Origine : 0x0051A998 g_FtSoftwareRendererResourceFreeSlotCursor. */
FtAddress32 g_software_renderer_resource_free_slot_cursor;
