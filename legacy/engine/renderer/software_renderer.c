/* Audit 2026-10-17: reconstructed bodies 0x00456F90-0x00457546 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Software renderer callback registration, configuration and submission.
 *
 * Probable original compilation unit: 0x00456F90-0x00457547
 * Compiler profile: MSVC 4.2 /O2
 */
#include <math.h>
#include <stddef.h>

#include "renderer/software_renderer.h"

/* Origine : 0x00456F90 RegisterSoftwareRendererCallbacks. */
long ft_render_register_software_renderer_callbacks(void)
{
    g_FtSoftwareRendererPostInitialize = (FtCodePtr32)ft_render_software_renderer_callback00;
    g_FtSoftwareRendererSlot04ByOffset = (FtCodePtr32)ft_render_software_renderer_callback04;
    g_FtSoftwareRendererSlot08ByOffset = (FtCodePtr32)ft_render_software_renderer_callback08;
    g_FtSoftwareRendererSlot0CByOffset = (FtCodePtr32)ft_render_software_renderer_callback0c;
    g_FtSoftwareRendererConfigureTarget = (FtCodePtr32)ft_render_configure_software_renderer_state;
    g_FtSoftwareRendererSetViewport = (FtCodePtr32)ft_render_set_software_renderer_viewport;
    g_FtSoftwareRendererSlot18ByOffset = (FtCodePtr32)ft_render_process_software_renderer_list;
    g_FtSoftwareRendererSlot1CByOffset = (FtCodePtr32)ft_render_submit_software_renderer_resource;
    g_FtSoftwareRendererSlot20ByOffset = (FtCodePtr32)ft_render_manage_software_renderer_resource_handle;
    g_FtSoftwareRendererSlot38ByOffset = (FtCodePtr32)ft_render_manage_renderer_resource_descriptor;
    g_FtSoftwareRendererSlot34ByOffset = (FtCodePtr32)ft_render_copy_software_renderer_resource_descriptor_deep;
    g_FtSoftwareRendererSlot3CByOffset = (FtCodePtr32)ft_render_release_software_renderer_resource_descriptor_copy;
    g_FtSoftwareRendererSlot40ByOffset = (FtCodePtr32)ft_render_copy_software_renderer_resource_descriptor;
    g_FtSoftwareRendererSlot44ByOffset = (FtCodePtr32)RendererResourceCallbackImplByOffset461BB0;
    g_FtSoftwareRendererGetConfig = (FtCodePtr32)ft_render_get_software_renderer_config;
    g_FtSoftwareRendererApplyConfig = (FtCodePtr32)ft_render_apply_software_renderer_config;

    InitializeRendererScratchBuffersByOffset51AA5C();
    InitializeRendererScratchBuffersByOffset51A9D8();
    ft_render_initialize_software_renderer_resource_handle_pool();
    return 1;
}

/* Origine : 0x00457050 SoftwareRendererCallback00. */
long ft_render_software_renderer_callback00(void) { return 1; }

/* Origine : 0x00457060 SoftwareRendererCallback04. */
long ft_render_software_renderer_callback04(void) { return 1; }

/* Origine : 0x00457070 SoftwareRendererCallback08. */
long ft_render_software_renderer_callback08(void) { return 1; }

/* Origine : 0x00457080 SoftwareRendererCallback0C. */
long ft_render_software_renderer_callback0c(void) { return 0; }


/* Origine : 0x00457090 ConfigureSoftwareRendererState. */
long ft_render_configure_software_renderer_state(
    FtAddress32 buffer, unsigned long pitch, unsigned long width,
    unsigned long height, unsigned long bits_per_pixel)
{
    g_FtSoftwareRendererBuffer = buffer;
    g_FtSoftwareRendererPitch = pitch;
    g_FtSoftwareRendererWidth = width;
    g_FtSoftwareRendererHeight = height;
    g_FtSoftwareRendererBitsPerPixel = bits_per_pixel;

    g_FtSoftwareRendererViewportLeft = 0;
    g_FtSoftwareRendererViewportLeftFixed8 = 0;
    g_FtSoftwareRendererViewportTop = 0;
    g_FtSoftwareRendererViewportTopFixed8 = 0;
    g_FtSoftwareRendererViewportRight = width;
    g_FtSoftwareRendererViewportRightFixed8 = width << 8;
    g_FtSoftwareRendererViewportBottom = height;
    g_FtSoftwareRendererViewportBottomFixed8 = height << 8;

    g_FtRendererMirrorViewportLeft = 0;
    g_FtRendererMirrorViewportTop = 0;
    g_FtRendererMirrorViewportRight = width;
    g_FtRendererMirrorViewportBottom = height;
    g_FtRendererMirrorViewportLeftFixed8 = 0;
    g_FtRendererMirrorViewportTopFixed8 = 0;
    g_FtRendererMirrorViewportRightFixed8 = g_FtSoftwareRendererViewportRightFixed8;
    g_FtRendererMirrorViewportBottomFixed8 = g_FtSoftwareRendererViewportBottomFixed8;
    g_FtRendererMirrorBuffer = buffer;
    g_FtRendererMirrorPitch = pitch;
    g_FtRendererMirrorHeight = height;
    return 1;
}


/* Origine : 0x00457150 SetSoftwareRendererViewport. */
long ft_render_set_software_renderer_viewport(long left, long top, long right, long bottom)
{
    /* The height identity preserves the original memory-first CMP/JG. */
    if (left < 0 || top < 0 || right <= left || bottom <= top ||
        right > (long)g_FtSoftwareRendererWidth ||
        bottom > ((long)g_FtSoftwareRendererHeight &&
                  !(long)g_FtSoftwareRendererHeight ?
                  0 : (long)g_FtSoftwareRendererHeight)) {
        return 0;
    }

    g_FtSoftwareRendererViewportLeft = left;
    g_FtSoftwareRendererViewportLeftFixed8 = (unsigned long)left << 8;
    g_FtSoftwareRendererViewportTop = top;
    g_FtSoftwareRendererViewportTopFixed8 = (unsigned long)top << 8;
    g_FtSoftwareRendererViewportRight = right;
    g_FtSoftwareRendererViewportRightFixed8 = (unsigned long)right << 8;
    g_FtSoftwareRendererViewportBottom = bottom;
    g_FtSoftwareRendererViewportBottomFixed8 = (unsigned long)bottom << 8;

    g_FtRendererMirrorViewportLeft = left;
    g_FtRendererMirrorViewportTop = top;
    g_FtRendererMirrorViewportRight = right;
    g_FtRendererMirrorViewportBottom = bottom;
    g_FtRendererMirrorViewportLeftFixed8 = g_FtSoftwareRendererViewportLeftFixed8;
    g_FtRendererMirrorViewportTopFixed8 = g_FtSoftwareRendererViewportTopFixed8;
    g_FtRendererMirrorViewportRightFixed8 = g_FtSoftwareRendererViewportRightFixed8;
    g_FtRendererMirrorViewportBottomFixed8 = g_FtSoftwareRendererViewportBottomFixed8;
    return 1;
}

/* Origine : 0x00457240 GetSoftwareRendererConfig. */
long ft_render_get_software_renderer_config(FtSoftwareRendererConfig *out)
{
    unsigned long pitch;

    out->width_00 = g_FtSoftwareRendererWidth;
    out->height_04 = g_FtSoftwareRendererHeight;
    out->bits_per_pixel_08 = g_FtSoftwareRendererBitsPerPixel;
    pitch = g_FtSoftwareRendererPitch;
    out->mode_20 = 3;
    out->pitch_1c = pitch;
    out->buffer_24 = g_FtSoftwareRendererBuffer;
    out->viewport_left_0c = g_FtSoftwareRendererViewportLeft;
    out->viewport_top_10 = g_FtSoftwareRendererViewportTop;
    out->viewport_right_14 = g_FtSoftwareRendererViewportRight;
    out->viewport_bottom_18 = g_FtSoftwareRendererViewportBottom;
    return 1;
}

/* Origine : 0x004572A0 ApplySoftwareRendererConfig. */
long ft_render_apply_software_renderer_config(const FtSoftwareRendererConfig *config)
{
    ft_render_configure_software_renderer_state(
        config->buffer_24, config->pitch_1c, config->width_00,
        config->height_04, config->bits_per_pixel_08);
    ft_render_set_software_renderer_viewport(
        config->viewport_left_0c, config->viewport_top_10,
        config->viewport_right_14, config->viewport_bottom_18);
    return 1;
}

/* Origine : 0x004572E0 SubmitSoftwareRendererResource. */
long ft_render_submit_software_renderer_resource(
    FtAddress32 resource, FtAddress32 position,
    const FtSoftwareRendererTransform *transform)
{
    double angle;
    long fixed_scale;
    long cosine;

    g_FtSoftwareRendererSubmissionScratch.position_00 = position;
    g_FtSoftwareRendererSubmissionScratch.transform_08 = 0;
    g_FtSoftwareRendererSubmissionScratch.resource_04 = resource;
    if (transform != 0) {
        fixed_scale = (long)(transform->scale_00 * g_FtSoftwareRendererFixedTransformScale);
        angle = transform->angle_04;
        cosine = (long)(cos(angle) * fixed_scale);
        g_FtSoftwareRendererFixedTransform.cosine_00 = cosine;
        g_FtSoftwareRendererFixedTransform.sine_04 = (long)(sin(angle) * fixed_scale);
        g_FtSoftwareRendererFixedTransform.sine_08 = g_FtSoftwareRendererFixedTransform.sine_04;
        g_FtSoftwareRendererSubmissionScratch.transform_08 = (FtAddress32)&g_FtSoftwareRendererFixedTransform;
        g_FtSoftwareRendererFixedTransform.cosine_0c = cosine;
    }
    g_FtSoftwareRendererCurrentListEntry = (const char *)&g_FtSoftwareRendererSubmissionScratch;
    ft_render_rasterize_current_software_renderer_resource();
    return 1;
}

/* Origine : 0x00457380 ProcessSoftwareRendererList. */
long ft_render_process_software_renderer_list(FtAddress32 list_address)
{
    const FtAddress32 *cursor;
    FtAddress32 entry;

    cursor = (const FtAddress32 *)list_address;
    while (*cursor != 0) {
        ft_render_ignore_software_renderer_list_value((long)*cursor++);
        while (*cursor != 0) {
            entry = *cursor++;
            g_FtSoftwareRendererCurrentListEntry = (const char *)entry;
            if (*(const unsigned long *)entry != 0) {
                do {
                    ft_render_rasterize_current_software_renderer_list_triangle();
                    g_FtSoftwareRendererCurrentListEntry +=
                        g_FtSoftwareRendererListEntryStrideDwords * sizeof(unsigned long);
                } while (*(const unsigned long *)g_FtSoftwareRendererCurrentListEntry != 0);
            }
        }
        ++cursor;
    }
    return 1;
}

/* Origine : 0x004573E0 IgnoreSoftwareRendererListValue. */
void ft_render_ignore_software_renderer_list_value(long unused)
{
    (void)unused;
}

/* Origine : 0x004573F0 RasterizeCurrentSoftwareRendererListTriangle. */
void ft_render_rasterize_current_software_renderer_list_triangle(void)
{
    const FtAddress32 *cursor;

    cursor = (const FtAddress32 *)(uintptr_t)
        g_FtSoftwareRendererCurrentListEntry;

    g_FtSoftwareRendererRasterSampleTriangle.x0_04 =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_FtSoftwareRendererRasterSampleTriangle.y0_08 =
        *(const long *)(uintptr_t)(*cursor + 4u);
    ++cursor;
    g_FtSoftwareRendererRasterSampleTriangle.x1_0c =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_FtSoftwareRendererRasterSampleTriangle.y1_10 =
        *(const long *)(uintptr_t)(*cursor + 4u);

    cursor = (const FtAddress32 *)(uintptr_t)
        g_FtSoftwareRendererCurrentListEntry + 2;
    g_FtSoftwareRendererRasterSampleTriangle.x2_14 =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_FtSoftwareRendererRasterSampleTriangle.y2_18 =
        *(const long *)(uintptr_t)(*cursor + 4u);

    cursor = (const FtAddress32 *)(uintptr_t)
        g_FtSoftwareRendererCurrentListEntry + 3;
    g_FtSoftwareRendererRasterSampleTriangle.sample0_a_1c =
        *(const long *)(uintptr_t)(*cursor + 0x08u);
    g_FtSoftwareRendererRasterSampleTriangle.sample0_b_20 =
        *(const long *)(uintptr_t)(*cursor + 0x0cu);
    g_FtSoftwareRendererRasterSampleTriangle.sample1_a_24 =
        *(const long *)(uintptr_t)(*cursor + 0x10u);
    g_FtSoftwareRendererRasterSampleTriangle.sample1_b_28 =
        *(const long *)(uintptr_t)(*cursor + 0x14u);
    g_FtSoftwareRendererRasterSampleTriangle.sample2_a_2c =
        *(const long *)(uintptr_t)(*cursor + 0x18u);
    g_FtSoftwareRendererRasterSampleTriangle.sample2_b_30 =
        *(const long *)(uintptr_t)(*cursor + 0x1cu);
    g_FtSoftwareRendererRasterSampleTriangle.source_34 =
        *(const FtAddress32 *)(uintptr_t)(*cursor + 0u);

    ft_render_rasterize_software_sample_triangle(&g_FtSoftwareRendererRasterSampleTriangle);
}

/* Origine : 0x004574A0 RasterizeCurrentSoftwareRendererResource. */
void ft_render_rasterize_current_software_renderer_resource(void)
{
    /* Keep the coordinate pair together: MSVC 4.2 then retains Y in EDX
     * while masking X. The pair emits no additional stack storage.
     * Proof: reconstruction/historical/004574A0/summary.json. */
    struct {
        long x;
        long y;
    } position;
    FtRendererResourceDescriptor descriptor;
    FtSoftwareRendererSubmissionEntry *entry;
    FtSoftwareRendererResourceReference *resource;
    /* Keep the packed word cached, as in the original ECX sequence. */
    long encoded_source;

    entry = (FtSoftwareRendererSubmissionEntry *)(uintptr_t)
        g_FtSoftwareRendererCurrentListEntry;
    g_FtSoftwareRendererBlitCommand.position_04 = entry->position_00;
    g_FtSoftwareRendererBlitCommand.transform_0c = entry->transform_08;

    resource = (FtSoftwareRendererResourceReference *)(uintptr_t)
        entry->resource_04;
    ft_render_copy_renderer_resource_descriptor_by_index(
        &descriptor, resource->descriptor_index_00);

    position.x = resource->destination_x_04;
    g_FtSoftwareRendererBlitParameters.destination_x_00 = position.x;
    position.y = resource->destination_y_08;
    g_FtSoftwareRendererBlitParameters.destination_y_04 = position.y;
    encoded_source = descriptor.fields[4];
    g_FtSoftwareRendererBlitParameters.source_left_fixed8_08 =
        (long)((encoded_source & 0xffu) << 8);
    g_FtSoftwareRendererBlitParameters.source_top_fixed8_0c =
        (long)(encoded_source & 0xff00u);
    g_FtSoftwareRendererBlitParameters.source_right_fixed8_10 =
        (long)(descriptor.fields[1] << 8) +
        g_FtSoftwareRendererBlitParameters.source_left_fixed8_08;
    g_FtSoftwareRendererBlitParameters.source_bottom_fixed8_14 =
        (long)(descriptor.fields[2] << 8) +
        g_FtSoftwareRendererBlitParameters.source_top_fixed8_0c;
    g_FtSoftwareRendererBlitParameters.source_page_18 =
        encoded_source & 0xffff0000u;
    g_FtSoftwareRendererBlitParameters.color_lookup_1c =
        g_FtActiveColorLookupTableByOffset5C80A8;

#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov esi, offset g_FtSoftwareRendererBlitCommand
        call FtRuntimeRasterizeSoftwareRendererBlitKernel
        mov ebx, ebx
        mov edi, edi
    }
#else
    FtRuntimeRasterizeSoftwareRendererBlitKernel();
#endif
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */

// GLOBAL: FUNWIN 0x005C8080
unsigned long g_FtRendererMirrorViewportTopFixed8;

// GLOBAL: FUNWIN 0x005C8094
unsigned long g_FtRendererMirrorViewportBottomFixed8;

// GLOBAL: FUNWIN 0x005C809C
unsigned long g_FtRendererMirrorViewportLeftFixed8;

// GLOBAL: FUNWIN 0x005C80A0
unsigned long g_FtRendererMirrorViewportRightFixed8;

// GLOBAL: FUNWIN 0x005C8098
unsigned long g_FtRendererMirrorPitch;

// GLOBAL: FUNWIN 0x005C8090
long g_FtRendererMirrorViewportLeft;

// GLOBAL: FUNWIN 0x0050ED20
long g_FtSoftwareRendererViewportLeft;

// GLOBAL: FUNWIN 0x0050ED24
long g_FtSoftwareRendererViewportTop;

// GLOBAL: FUNWIN 0x0050ED28
long g_FtSoftwareRendererViewportRight;

// GLOBAL: FUNWIN 0x0050ED2C
unsigned long g_FtSoftwareRendererWidth;

// GLOBAL: FUNWIN 0x0050ED30
long g_FtSoftwareRendererViewportBottom;

// GLOBAL: FUNWIN 0x0050ED38
unsigned long g_FtSoftwareRendererHeight;

// GLOBAL: FUNWIN 0x005C80A4
FtAddress32 g_FtRendererMirrorBuffer;

/* The active color lookup table ends this file's uninitialized block
 * 0x005C807C..0x005C80AB. The game's references to it are why LINK pulled
 * this file fourth from the engine library in the original (right after
 * graphics_dispatch, before file_utility). */
// GLOBAL: FUNWIN 0x005C80A8
FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
/* Initialized data of this object in original order, 0x004BA6FC-0x004BA78B.
 * The submission scratch and blit parameters lie between this object's
 * initialized words, so they are initialized data too. */
// GLOBAL: FUNWIN 0x004BA6F0
FtAddress32 g_FtSoftwareRendererBuffer = 0;
/* Two words read by no routine (0 and 3 in the original). */
// GLOBAL: FUNWIN 0x004BA6F4
long g_FtObservedAbsoluteData_004BA6F4 = 0;
// GLOBAL: FUNWIN 0x004BA6F8
long g_FtObservedAbsoluteData_004BA6F8 = 3;
// GLOBAL: FUNWIN 0x004BA6FC
unsigned long g_FtSoftwareRendererListEntryStrideDwords = 4;

// GLOBAL: FUNWIN 0x004BA700
FtSoftwareRendererSubmissionScratch g_FtSoftwareRendererSubmissionScratch = { 0 };

// GLOBAL: FUNWIN 0x004BA710
FtRasterSampleTriangle g_FtSoftwareRendererRasterSampleTriangle = {18u};
/* Two words after the sample triangle, read by no routine (0 in the original). */
// GLOBAL: FUNWIN 0x004BA748
long g_FtObservedAbsoluteData_004BA748 = 0;
// GLOBAL: FUNWIN 0x004BA74C
long g_FtObservedAbsoluteData_004BA74C = 0;

// GLOBAL: FUNWIN 0x004BA750
FtSoftwareRendererBlitParameters g_FtSoftwareRendererBlitParameters = { 0 };

// GLOBAL: FUNWIN 0x004BA770
FtSoftwareRendererBlitCommand g_FtSoftwareRendererBlitCommand = {
    4u,
    0u,
    (FtAddress32)&g_FtSoftwareRendererBlitParameters,
    0u
};


// GLOBAL: FUNWIN 0x0050EBF0
unsigned long g_FtSoftwareRendererViewportLeftFixed8;

// GLOBAL: FUNWIN 0x0050EBF8
unsigned long g_FtSoftwareRendererViewportRightFixed8;

// GLOBAL: FUNWIN 0x0050EC00
unsigned long g_FtSoftwareRendererViewportTopFixed8;

// GLOBAL: FUNWIN 0x0050EC04
unsigned long g_FtSoftwareRendererViewportBottomFixed8;

// GLOBAL: FUNWIN 0x0050ED34
unsigned long g_FtSoftwareRendererBitsPerPixel;

// GLOBAL: FUNWIN 0x005C8084
long g_FtRendererMirrorViewportBottom;

// GLOBAL: FUNWIN 0x005C8088
long g_FtRendererMirrorViewportTop;

// GLOBAL: FUNWIN 0x005C808C
long g_FtRendererMirrorViewportRight;

// GLOBAL: FUNWIN 0x005C807C
unsigned long g_FtRendererMirrorHeight;

// GLOBAL: FUNWIN 0x0050EBF4
unsigned long g_FtSoftwareRendererPitch;

// GLOBAL: FUNWIN 0x0050EBFC
const char *g_FtSoftwareRendererCurrentListEntry;

// GLOBAL: FUNWIN 0x0047AED8
const float g_FtSoftwareRendererFixedTransformScale = 65536.0f;

// GLOBAL: FUNWIN 0x0050EC10
FtSoftwareRendererFixedTransform g_FtSoftwareRendererFixedTransform;

