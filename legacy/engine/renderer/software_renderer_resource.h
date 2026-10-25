#ifndef FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H
#define FUNTRACKS_SOFTWARE_RENDERER_RESOURCE_H

#include "base_types.h"

typedef struct FtSoftwareRendererResourceHandle {
    unsigned long resource_id;
    unsigned long field_04;
    unsigned long field_08;
} FtSoftwareRendererResourceHandle;

long InitializeSoftwareRendererResourceHandlePool(void);
FtSoftwareRendererResourceHandle *ManageSoftwareRendererResourceHandle(
    const unsigned long *descriptor,
    FtSoftwareRendererResourceHandle *handle);
int ManageSoftwareRendererResourceDescriptor(
    const void *descriptor,
    int index);
long CopySoftwareRendererResourceDescriptorDeep(
    void *destination,
    long index);
long ReleaseSoftwareRendererResourceDescriptorCopy(void *descriptor);
long CopySoftwareRendererResourceDescriptor(
    unsigned long *destination,
    long index);
int RendererResourceCallbackByOffset45CAB0(unsigned int value);

/* External renderer and rasterizer dependencies. */
extern void CopyRendererResourceDescriptorByIndex(
    unsigned long *destination,
    long index);
extern void ReleaseCopiedRendererResourceDescriptorAllocations(
    void *descriptor);
extern long ManageRendererResourceDescriptor(
    const void *descriptor,
    long index);
extern void CopyRendererResourceDescriptorDeepByIndex(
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
extern FtAddress32 g_FtSoftwareRendererResourceFreeSlotTableAnchor[2000];
extern FtAddress32 g_FtSoftwareRendererResourceFreeSlotCursor;
extern unsigned long g_FtSoftwareRendererResourceHandlePoolAnchor[6000];

extern unsigned char g_FtRasterizerLookupCarryByOffset4BAD58;
extern unsigned long g_FtRasterizerLookupStepByOffset4BAD5C;
extern FtAddress32 g_FtRasterizerLookupSourceByOffset4BAD60;
extern FtAddress32 g_FtRasterizerLookupTableByOffset4BAD64;
#endif
