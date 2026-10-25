#ifndef FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H
#define FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H

#include "base_types.h"

typedef struct FtSoftwareRendererResourceHandle {
    unsigned long resource_id;
    unsigned long field_04;
    unsigned long field_08;
} FtSoftwareRendererResourceHandle;

long ft_render_initialize_software_renderer_resource_handle_pool(void);
FtSoftwareRendererResourceHandle *ft_render_manage_software_renderer_resource_handle(
    const unsigned long *descriptor,
    FtSoftwareRendererResourceHandle *handle);
int ft_render_manage_software_renderer_resource_descriptor(
    const void *descriptor,
    int index);
long ft_render_copy_software_renderer_resource_descriptor_deep(
    void *destination,
    long index);
long ft_render_release_software_renderer_resource_descriptor_copy(void *descriptor);
long ft_render_copy_software_renderer_resource_descriptor(
    unsigned long *destination,
    long index);
int RendererResourceCallbackByOffset45CAB0(unsigned int value);

/* External renderer and rasterizer dependencies. */
extern void ft_render_copy_renderer_resource_descriptor_by_index(
    unsigned long *destination,
    long index);
extern void ft_render_release_copied_renderer_resource_descriptor_allocations(
    void *descriptor);
extern long ft_render_manage_renderer_resource_descriptor(
    const void *descriptor,
    long index);
extern void ft_render_copy_renderer_resource_descriptor_deep_by_index(
    void *destination,
    long index);
long RendererResourceCallbackImplByOffset461BB0(
    unsigned long value);
extern void FtRuntimeConfigureSoftwareRasterizerLookupSamplingKernel(void);

extern FtAddress32 g_FtRendererScratchBufferByOffset51A9D8;
extern FtAddress32 g_FtRendererScratchBufferByOffset51A9DC;
extern FtAddress32 g_FtRendererScratchBufferByOffset51A9E0;
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA5C;
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA60;
extern FtAddress32 g_FtRendererScratchBufferByOffset51AA64;
extern long g_FtRendererScratchInitializedByOffset4BACDC;
extern long g_FtRendererScratchInitializedByOffset4BACE0;
extern long g_FtRendererScratchStateByOffset51A9CC;
extern long g_FtRendererScratchStateByOffset51AA50;
extern FtAddress32 g_software_renderer_resource_free_slot_table_anchor[2000];
extern FtAddress32 g_software_renderer_resource_free_slot_cursor;
extern unsigned long g_software_renderer_resource_handle_pool_anchor[6000];

extern unsigned char g_FtRasterizerLookupCarryByOffset4BAD58;
extern unsigned long g_FtRasterizerLookupStepByOffset4BAD5C;
extern FtAddress32 g_FtRasterizerLookupSourceByOffset4BAD60;
extern FtAddress32 g_FtRasterizerLookupTableByOffset4BAD64;
#endif
