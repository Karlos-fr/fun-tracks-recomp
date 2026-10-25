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

long ft_render_register_software_renderer_callbacks(void);
long ft_render_software_renderer_callback00(void);
long ft_render_software_renderer_callback04(void);
long ft_render_software_renderer_callback08(void);
long ft_render_software_renderer_callback0c(void);
long ft_render_configure_software_renderer_state(
    FtAddress32 buffer, unsigned long pitch, unsigned long width,
    unsigned long height, unsigned long bits_per_pixel);
long ft_render_set_software_renderer_viewport(long left, long top, long right, long bottom);
long ft_render_get_software_renderer_config(FtSoftwareRendererConfig *out);
long ft_render_apply_software_renderer_config(const FtSoftwareRendererConfig *config);
long ft_render_submit_software_renderer_resource(
    FtAddress32 resource, FtAddress32 position,
    const FtSoftwareRendererTransform *transform);
long ft_render_process_software_renderer_list(FtAddress32 list_address);
void ft_render_ignore_software_renderer_list_value(long unused);
void ft_render_rasterize_current_software_renderer_list_triangle(void);
void ft_render_rasterize_current_software_renderer_resource(void);

void InitializeRendererScratchBuffersByOffset51AA5C(void);
void InitializeRendererScratchBuffersByOffset51A9D8(void);
long ft_render_initialize_software_renderer_resource_handle_pool(void);
void *ft_render_manage_software_renderer_resource_handle(const unsigned long *descriptor, void *handle);
long ft_render_copy_software_renderer_resource_descriptor_deep(void *destination, long index);
long ft_render_release_software_renderer_resource_descriptor_copy(void *descriptor);
long ft_render_copy_software_renderer_resource_descriptor(unsigned long *destination, long index);
long ft_render_manage_renderer_resource_descriptor(const void *descriptor, long index);
long RendererResourceCallbackImplByOffset461BB0(unsigned long value);
void ft_render_rasterize_software_sample_triangle(const FtRasterSampleTriangle *triangle);
void ft_render_copy_renderer_resource_descriptor_by_index(FtRendererResourceDescriptor *destination, long index);
void FtRuntimeRasterizeSoftwareRendererBlitKernel(void);

#endif
