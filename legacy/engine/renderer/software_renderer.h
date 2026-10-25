#ifndef FUNTRACKS_SOFTWARE_RENDERER_H
#define FUNTRACKS_SOFTWARE_RENDERER_H

#include "base_types.h"
#include "platform/graphics.h"
#include "renderer/renderer.h"

extern FtCodePtr32 g_FtSoftwareRendererPostInitialize;
extern FtCodePtr32 g_FtSoftwareRendererSlot04ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot08ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot0CByOffset;
extern FtCodePtr32 g_FtSoftwareRendererConfigureTarget;
extern FtCodePtr32 g_FtSoftwareRendererSetViewport;
extern FtCodePtr32 g_FtSoftwareRendererSlot18ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot1CByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot20ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot34ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot38ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot3CByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot40ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererSlot44ByOffset;
extern FtCodePtr32 g_FtSoftwareRendererApplyConfig;
extern FtCodePtr32 g_FtSoftwareRendererGetConfig;

extern FtAddress32 g_FtSoftwareRendererBuffer;
extern unsigned long g_FtSoftwareRendererPitch;
extern unsigned long g_FtSoftwareRendererWidth;
extern unsigned long g_FtSoftwareRendererHeight;
extern unsigned long g_FtSoftwareRendererBitsPerPixel;
extern long g_FtSoftwareRendererViewportLeft;
extern long g_FtSoftwareRendererViewportTop;
extern long g_FtSoftwareRendererViewportRight;
extern long g_FtSoftwareRendererViewportBottom;
extern unsigned long g_FtSoftwareRendererViewportLeftFixed8;
extern unsigned long g_FtSoftwareRendererViewportTopFixed8;
extern unsigned long g_FtSoftwareRendererViewportRightFixed8;
extern unsigned long g_FtSoftwareRendererViewportBottomFixed8;
extern unsigned long g_FtRendererMirrorHeight;
extern unsigned long g_FtRendererMirrorViewportTopFixed8;
extern long g_FtRendererMirrorViewportBottom;
extern long g_FtRendererMirrorViewportTop;
extern long g_FtRendererMirrorViewportRight;
extern long g_FtRendererMirrorViewportLeft;
extern unsigned long g_FtRendererMirrorViewportBottomFixed8;
extern unsigned long g_FtRendererMirrorPitch;
extern unsigned long g_FtRendererMirrorViewportLeftFixed8;
extern unsigned long g_FtRendererMirrorViewportRightFixed8;
extern FtAddress32 g_FtRendererMirrorBuffer;

extern const float g_FtSoftwareRendererFixedTransformScale;
/* Native byte cursor: keeps staged list reads in MSVC 4.2.
 * Proof: reconstruction/historical/004573F0/summary.json. */
extern const char *g_FtSoftwareRendererCurrentListEntry;
extern unsigned long g_FtSoftwareRendererListEntryStrideDwords;
extern FtRasterSampleTriangle g_FtSoftwareRendererRasterSampleTriangle;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

typedef struct FtSoftwareRendererSubmissionScratch {
    FtAddress32 position_00;
    FtAddress32 resource_04;
    FtAddress32 transform_08;
} FtSoftwareRendererSubmissionScratch;

typedef struct FtSoftwareRendererTransform {
    float scale_00;
    float angle_04;
} FtSoftwareRendererTransform;

typedef struct FtSoftwareRendererFixedTransform {
    long cosine_00;
    long sine_04;
    long sine_08;
    long cosine_0c;
} FtSoftwareRendererFixedTransform;

typedef struct FtRendererResourceDescriptor {
    unsigned long fields[16];
} FtRendererResourceDescriptor;

typedef struct FtSoftwareRendererResourceReference {
    long descriptor_index_00;
    long destination_x_04;
    long destination_y_08;
} FtSoftwareRendererResourceReference;

typedef struct FtSoftwareRendererSubmissionEntry {
    FtAddress32 position_00;
    FtAddress32 resource_04;
    FtAddress32 transform_08;
} FtSoftwareRendererSubmissionEntry;

typedef struct FtSoftwareRendererBlitParameters {
    long destination_x_00;
    long destination_y_04;
    long source_left_fixed8_08;
    long source_top_fixed8_0c;
    long source_right_fixed8_10;
    long source_bottom_fixed8_14;
    FtAddress32 source_page_18;
    FtAddress32 color_lookup_1c;
} FtSoftwareRendererBlitParameters;

typedef struct FtSoftwareRendererBlitCommand {
    unsigned long mode_00;
    FtAddress32 position_04;
    FtAddress32 parameters_08;
    FtAddress32 transform_0c;
} FtSoftwareRendererBlitCommand;

extern FtSoftwareRendererSubmissionScratch g_FtSoftwareRendererSubmissionScratch;
extern FtSoftwareRendererFixedTransform g_FtSoftwareRendererFixedTransform;
extern FtSoftwareRendererBlitParameters g_FtSoftwareRendererBlitParameters;
extern FtSoftwareRendererBlitCommand g_FtSoftwareRendererBlitCommand;

long RegisterSoftwareRendererCallbacks(void);
long SoftwareRendererCallback00(void);
long SoftwareRendererCallback04(void);
long SoftwareRendererCallback08(void);
long SoftwareRendererCallback0C(void);
long ConfigureSoftwareRendererState(
    FtAddress32 buffer, unsigned long pitch, unsigned long width,
    unsigned long height, unsigned long bits_per_pixel);
long SetSoftwareRendererViewport(long left, long top, long right, long bottom);
long GetSoftwareRendererConfig(FtSoftwareRendererConfig *out);
long ApplySoftwareRendererConfig(const FtSoftwareRendererConfig *config);
long SubmitSoftwareRendererResource(
    FtAddress32 resource, FtAddress32 position,
    const FtSoftwareRendererTransform *transform);
long ProcessSoftwareRendererList(FtAddress32 list_address);
void IgnoreSoftwareRendererListValue(long unused);
void RasterizeCurrentSoftwareRendererListTriangle(void);
void RasterizeCurrentSoftwareRendererResource(void);

void InitializeRendererScratchBuffersByOffset51AA5C(void);
void InitializeRendererScratchBuffersByOffset51A9D8(void);
long InitializeSoftwareRendererResourceHandlePool(void);
void *ManageSoftwareRendererResourceHandle(const unsigned long *descriptor, void *handle);
long CopySoftwareRendererResourceDescriptorDeep(void *destination, long index);
long ReleaseSoftwareRendererResourceDescriptorCopy(void *descriptor);
long CopySoftwareRendererResourceDescriptor(unsigned long *destination, long index);
long ManageRendererResourceDescriptor(const void *descriptor, long index);
long RendererResourceCallbackImplByOffset461BB0(unsigned long value);
void RasterizeSoftwareSampleTriangle(const FtRasterSampleTriangle *triangle);
void CopyRendererResourceDescriptorByIndex(FtRendererResourceDescriptor *destination, long index);
void FtRuntimeRasterizeSoftwareRendererBlitKernel(void);

#endif
