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
#include "render/software/ft_render_sprite.h"

/* Origine : 0x00456F90 RegisterSoftwareRendererCallbacks. */
long ft_render_register_software_renderer_callbacks(void)
{
    g_software_renderer_post_initialize = (FtCodePtr32)ft_render_software_renderer_callback00;
    g_software_renderer_slot04_by_offset = (FtCodePtr32)ft_render_software_renderer_callback04;
    g_software_renderer_slot08_by_offset = (FtCodePtr32)ft_render_software_renderer_callback08;
    g_software_renderer_slot0c_by_offset = (FtCodePtr32)ft_render_software_renderer_callback0c;
    g_software_renderer_configure_target = (FtCodePtr32)ft_render_configure_software_renderer_state;
    g_software_renderer_set_viewport = (FtCodePtr32)ft_render_set_software_renderer_viewport;
    g_software_renderer_slot18_by_offset = (FtCodePtr32)ft_render_process_software_renderer_list;
    g_software_renderer_slot1c_by_offset = (FtCodePtr32)ft_render_submit_software_renderer_resource;
    g_software_renderer_slot20_by_offset = (FtCodePtr32)ft_render_manage_software_renderer_resource_handle;
    g_software_renderer_slot38_by_offset = (FtCodePtr32)ft_render_manage_renderer_resource_descriptor;
    g_software_renderer_slot34_by_offset = (FtCodePtr32)ft_render_copy_software_renderer_resource_descriptor_deep;
    g_software_renderer_slot3c_by_offset = (FtCodePtr32)ft_render_release_software_renderer_resource_descriptor_copy;
    g_software_renderer_slot40_by_offset = (FtCodePtr32)ft_render_copy_software_renderer_resource_descriptor;
    g_software_renderer_slot44_by_offset = (FtCodePtr32)ft_render_resource_callback_returns_zero;
    g_software_renderer_get_config = (FtCodePtr32)ft_render_get_software_renderer_config;
    g_software_renderer_apply_config = (FtCodePtr32)ft_render_apply_software_renderer_config;

    ft_render_initialize_sample_edge_buffers();
    ft_render_initialize_lookup_edge_buffers();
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
    g_software_renderer_buffer = buffer;
    g_software_renderer_pitch = pitch;
    g_software_renderer_width = width;
    g_software_renderer_height = height;
    g_software_renderer_bits_per_pixel = bits_per_pixel;

    g_software_renderer_viewport_left = 0;
    g_software_renderer_viewport_left_fixed8 = 0;
    g_software_renderer_viewport_top = 0;
    g_software_renderer_viewport_top_fixed8 = 0;
    g_software_renderer_viewport_right = width;
    g_software_renderer_viewport_right_fixed8 = width << 8;
    g_software_renderer_viewport_bottom = height;
    g_software_renderer_viewport_bottom_fixed8 = height << 8;

    g_render_mirror_viewport_left = 0;
    g_render_mirror_viewport_top = 0;
    g_render_mirror_viewport_right = width;
    g_render_mirror_viewport_bottom = height;
    g_render_mirror_viewport_left_fixed8 = 0;
    g_render_mirror_viewport_top_fixed8 = 0;
    g_render_mirror_viewport_right_fixed8 = g_software_renderer_viewport_right_fixed8;
    g_render_mirror_viewport_bottom_fixed8 = g_software_renderer_viewport_bottom_fixed8;
    g_render_mirror_buffer = buffer;
    g_render_mirror_pitch = pitch;
    g_render_mirror_height = height;
    return 1;
}


/* Origine : 0x00457150 SetSoftwareRendererViewport. */
long ft_render_set_software_renderer_viewport(long left, long top, long right, long bottom)
{
    /* The height identity preserves the original memory-first CMP/JG. */
    if (left < 0 || top < 0 || right <= left || bottom <= top ||
        right > (long)g_software_renderer_width ||
        bottom > ((long)g_software_renderer_height &&
                  !(long)g_software_renderer_height ?
                  0 : (long)g_software_renderer_height)) {
        return 0;
    }

    g_software_renderer_viewport_left = left;
    g_software_renderer_viewport_left_fixed8 = (unsigned long)left << 8;
    g_software_renderer_viewport_top = top;
    g_software_renderer_viewport_top_fixed8 = (unsigned long)top << 8;
    g_software_renderer_viewport_right = right;
    g_software_renderer_viewport_right_fixed8 = (unsigned long)right << 8;
    g_software_renderer_viewport_bottom = bottom;
    g_software_renderer_viewport_bottom_fixed8 = (unsigned long)bottom << 8;

    g_render_mirror_viewport_left = left;
    g_render_mirror_viewport_top = top;
    g_render_mirror_viewport_right = right;
    g_render_mirror_viewport_bottom = bottom;
    g_render_mirror_viewport_left_fixed8 = g_software_renderer_viewport_left_fixed8;
    g_render_mirror_viewport_top_fixed8 = g_software_renderer_viewport_top_fixed8;
    g_render_mirror_viewport_right_fixed8 = g_software_renderer_viewport_right_fixed8;
    g_render_mirror_viewport_bottom_fixed8 = g_software_renderer_viewport_bottom_fixed8;
    return 1;
}

/* Origine : 0x00457240 GetSoftwareRendererConfig. */
long ft_render_get_software_renderer_config(FtSoftwareRendererConfig *out)
{
    unsigned long pitch;

    out->width_00 = g_software_renderer_width;
    out->height_04 = g_software_renderer_height;
    out->bits_per_pixel_08 = g_software_renderer_bits_per_pixel;
    pitch = g_software_renderer_pitch;
    out->mode_20 = 3;
    out->pitch_1c = pitch;
    out->buffer_24 = g_software_renderer_buffer;
    out->viewport_left_0c = g_software_renderer_viewport_left;
    out->viewport_top_10 = g_software_renderer_viewport_top;
    out->viewport_right_14 = g_software_renderer_viewport_right;
    out->viewport_bottom_18 = g_software_renderer_viewport_bottom;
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

    g_software_renderer_submission_scratch.position_00 = position;
    g_software_renderer_submission_scratch.transform_08 = 0;
    g_software_renderer_submission_scratch.resource_04 = resource;
    if (transform != 0) {
        fixed_scale = (long)(transform->scale_00 * g_software_renderer_fixed_transform_scale);
        angle = transform->angle_04;
        cosine = (long)(cos(angle) * fixed_scale);
        g_software_renderer_fixed_transform.cosine_00 = cosine;
        g_software_renderer_fixed_transform.sine_04 = (long)(sin(angle) * fixed_scale);
        g_software_renderer_fixed_transform.sine_08 = g_software_renderer_fixed_transform.sine_04;
        g_software_renderer_submission_scratch.transform_08 = (FtAddress32)&g_software_renderer_fixed_transform;
        g_software_renderer_fixed_transform.cosine_0c = cosine;
    }
    g_software_renderer_current_list_entry = (const char *)&g_software_renderer_submission_scratch;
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
            g_software_renderer_current_list_entry = (const char *)entry;
            if (*(const unsigned long *)entry != 0) {
                do {
                    ft_render_rasterize_current_software_renderer_list_triangle();
                    g_software_renderer_current_list_entry +=
                        g_software_renderer_list_entry_stride_dwords * sizeof(unsigned long);
                } while (*(const unsigned long *)g_software_renderer_current_list_entry != 0);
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
        g_software_renderer_current_list_entry;

    g_software_renderer_raster_sample_triangle.x0_04 =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_software_renderer_raster_sample_triangle.y0_08 =
        *(const long *)(uintptr_t)(*cursor + 4u);
    ++cursor;
    g_software_renderer_raster_sample_triangle.x1_0c =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_software_renderer_raster_sample_triangle.y1_10 =
        *(const long *)(uintptr_t)(*cursor + 4u);

    cursor = (const FtAddress32 *)(uintptr_t)
        g_software_renderer_current_list_entry + 2;
    g_software_renderer_raster_sample_triangle.x2_14 =
        *(const long *)(uintptr_t)(*cursor + 0u);
    g_software_renderer_raster_sample_triangle.y2_18 =
        *(const long *)(uintptr_t)(*cursor + 4u);

    cursor = (const FtAddress32 *)(uintptr_t)
        g_software_renderer_current_list_entry + 3;
    g_software_renderer_raster_sample_triangle.sample0_a_1c =
        *(const long *)(uintptr_t)(*cursor + 0x08u);
    g_software_renderer_raster_sample_triangle.sample0_b_20 =
        *(const long *)(uintptr_t)(*cursor + 0x0cu);
    g_software_renderer_raster_sample_triangle.sample1_a_24 =
        *(const long *)(uintptr_t)(*cursor + 0x10u);
    g_software_renderer_raster_sample_triangle.sample1_b_28 =
        *(const long *)(uintptr_t)(*cursor + 0x14u);
    g_software_renderer_raster_sample_triangle.sample2_a_2c =
        *(const long *)(uintptr_t)(*cursor + 0x18u);
    g_software_renderer_raster_sample_triangle.sample2_b_30 =
        *(const long *)(uintptr_t)(*cursor + 0x1cu);
    g_software_renderer_raster_sample_triangle.source_34 =
        *(const FtAddress32 *)(uintptr_t)(*cursor + 0u);

    ft_render_rasterize_software_sample_triangle(&g_software_renderer_raster_sample_triangle);
}

/* Origine : 0x004574A0 RasterizeCurrentSoftwareRendererResource. */
void ft_render_rasterize_current_software_renderer_resource(void)
{
    /* Keep the coordinate pair together: MSVC 4.2 then retains Y in EDX
     * while masking X. The pair emits no additional stack storage.
     * Proof: reconstruction/historical/004574A0/summary.json. */
    struct FtSoftwareRendererPosition {
        long x;
        long y;
    } position;
    FtRendererResourceDescriptor descriptor;
    FtSoftwareRendererSubmissionEntry *entry;
    FtSoftwareRendererResourceReference *resource;
    /* Keep the packed word cached, as in the original ECX sequence. */
    long encoded_source;

    entry = (FtSoftwareRendererSubmissionEntry *)(uintptr_t)
        g_software_renderer_current_list_entry;
    g_software_renderer_blit_command.position_04 = entry->position_00;
    g_software_renderer_blit_command.transform_0c = entry->transform_08;

    resource = (FtSoftwareRendererResourceReference *)(uintptr_t)
        entry->resource_04;
    ft_render_copy_renderer_resource_descriptor_by_index(
        &descriptor, resource->descriptor_index_00);

    position.x = resource->destination_x_04;
    g_software_renderer_blit_parameters.destination_x_00 = position.x;
    position.y = resource->destination_y_08;
    g_software_renderer_blit_parameters.destination_y_04 = position.y;
    encoded_source = descriptor.fields[4];
    g_software_renderer_blit_parameters.source_left_fixed8_08 =
        (long)((encoded_source & 0xffu) << 8);
    g_software_renderer_blit_parameters.source_top_fixed8_0c =
        (long)(encoded_source & 0xff00u);
    g_software_renderer_blit_parameters.source_right_fixed8_10 =
        (long)(descriptor.fields[1] << 8) +
        g_software_renderer_blit_parameters.source_left_fixed8_08;
    g_software_renderer_blit_parameters.source_bottom_fixed8_14 =
        (long)(descriptor.fields[2] << 8) +
        g_software_renderer_blit_parameters.source_top_fixed8_0c;
    g_software_renderer_blit_parameters.source_page_18 =
        encoded_source & 0xffff0000u;
    g_software_renderer_blit_parameters.color_lookup_1c =
        g_render_active_color_lookup_table;

    /* Recomp (étape 8.2) : sans transformation, la copie est en C (render/software), vérifiée
     * contre le noyau 0x00465CE5 par tests/units. */
    if (g_software_renderer_blit_command.transform_0c == 0) {
        FtRenderSpriteTarget target;
        FtRenderSpriteSource source;
        const int32_t *sprite_position = (const int32_t *)(uintptr_t)g_software_renderer_blit_command.position_04;

        target.pixels = (uint8_t *)(uintptr_t)g_render_mirror_buffer;
        target.pitch = (int32_t)g_render_mirror_pitch;
        target.left = g_render_mirror_viewport_left;
        target.top = g_render_mirror_viewport_top;
        target.right = g_render_mirror_viewport_right;
        target.bottom = g_render_mirror_viewport_bottom;
        source.hotspot_x_fixed8 = g_software_renderer_blit_parameters.destination_x_00;
        source.hotspot_y_fixed8 = g_software_renderer_blit_parameters.destination_y_04;
        source.left_fixed8 = g_software_renderer_blit_parameters.source_left_fixed8_08;
        source.top_fixed8 = g_software_renderer_blit_parameters.source_top_fixed8_0c;
        source.right_fixed8 = g_software_renderer_blit_parameters.source_right_fixed8_10;
        source.bottom_fixed8 = g_software_renderer_blit_parameters.source_bottom_fixed8_14;
        source.page = (const uint8_t *)(uintptr_t)g_software_renderer_blit_parameters.source_page_18;
        source.blend_table = (const uint8_t *)(uintptr_t)g_software_renderer_blit_parameters.color_lookup_1c;
        ft_render_blit_sprite(&target, sprite_position[0], sprite_position[1], &source);
        return;
    }

#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov esi, offset g_software_renderer_blit_command
        call ft_raster_blit_kernel
        mov ebx, ebx
        mov edi, edi
    }
#else
    ft_raster_blit_kernel();
#endif
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */

/* Origine : 0x005C8080 g_FtRendererMirrorViewportTopFixed8. */
unsigned long g_render_mirror_viewport_top_fixed8;

/* Origine : 0x005C8094 g_FtRendererMirrorViewportBottomFixed8. */
unsigned long g_render_mirror_viewport_bottom_fixed8;

/* Origine : 0x005C809C g_FtRendererMirrorViewportLeftFixed8. */
unsigned long g_render_mirror_viewport_left_fixed8;

/* Origine : 0x005C80A0 g_FtRendererMirrorViewportRightFixed8. */
unsigned long g_render_mirror_viewport_right_fixed8;

/* Origine : 0x005C8098 g_FtRendererMirrorPitch. */
unsigned long g_render_mirror_pitch;

/* Origine : 0x005C8090 g_FtRendererMirrorViewportLeft. */
long g_render_mirror_viewport_left;

/* Origine : 0x0050ED20 g_FtSoftwareRendererViewportLeft. */
long g_software_renderer_viewport_left;

/* Origine : 0x0050ED24 g_FtSoftwareRendererViewportTop. */
long g_software_renderer_viewport_top;

/* Origine : 0x0050ED28 g_FtSoftwareRendererViewportRight. */
long g_software_renderer_viewport_right;

/* Origine : 0x0050ED2C g_FtSoftwareRendererWidth. */
unsigned long g_software_renderer_width;

/* Origine : 0x0050ED30 g_FtSoftwareRendererViewportBottom. */
long g_software_renderer_viewport_bottom;

/* Origine : 0x0050ED38 g_FtSoftwareRendererHeight. */
unsigned long g_software_renderer_height;

/* Origine : 0x005C80A4 g_FtRendererMirrorBuffer. */
FtAddress32 g_render_mirror_buffer;

/* The active color lookup table ends this file's uninitialized block
 * 0x005C807C..0x005C80AB. The game's references to it are why LINK pulled
 * this file fourth from the engine library in the original (right after
 * graphics_dispatch, before file_utility). */
/* Origine : 0x005C80A8 g_FtActiveColorLookupTableByOffset5C80A8. */
FtAddress32 g_render_active_color_lookup_table;
/* Initialized data of this object in original order, 0x004BA6FC-0x004BA78B.
 * The submission scratch and blit parameters lie between this object's
 * initialized words, so they are initialized data too. */
/* Origine : 0x004BA6F0 g_FtSoftwareRendererBuffer. */
FtAddress32 g_software_renderer_buffer = 0;
/* Two words read by no routine (0 and 3 in the original). */
/* Origine : 0x004BA6F4 g_FtObservedAbsoluteData_004BA6F4. */
long g_software_renderer_unread_word_a = 0;
/* Origine : 0x004BA6F8 g_FtObservedAbsoluteData_004BA6F8. */
long g_software_renderer_unread_word_b = 3;
/* Origine : 0x004BA6FC g_FtSoftwareRendererListEntryStrideDwords. */
unsigned long g_software_renderer_list_entry_stride_dwords = 4;

/* Origine : 0x004BA700 g_FtSoftwareRendererSubmissionScratch. */
FtSoftwareRendererSubmissionScratch g_software_renderer_submission_scratch = { 0 };

/* Origine : 0x004BA710 g_FtSoftwareRendererRasterSampleTriangle. */
FtRasterSampleTriangle g_software_renderer_raster_sample_triangle = {18u};
/* Two words after the sample triangle, read by no routine (0 in the original). */
/* Origine : 0x004BA748 g_FtObservedAbsoluteData_004BA748. */
long g_software_renderer_unread_word_c = 0;
/* Origine : 0x004BA74C g_FtObservedAbsoluteData_004BA74C. */
long g_software_renderer_unread_word_d = 0;

/* Origine : 0x004BA750 g_FtSoftwareRendererBlitParameters. */
FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters = { 0 };

/* Origine : 0x004BA770 g_FtSoftwareRendererBlitCommand. */
FtSoftwareRendererBlitCommand g_software_renderer_blit_command = {
    4u,
    0u,
    (FtAddress32)&g_software_renderer_blit_parameters,
    0u
};


/* Origine : 0x0050EBF0 g_FtSoftwareRendererViewportLeftFixed8. */
unsigned long g_software_renderer_viewport_left_fixed8;

/* Origine : 0x0050EBF8 g_FtSoftwareRendererViewportRightFixed8. */
unsigned long g_software_renderer_viewport_right_fixed8;

/* Origine : 0x0050EC00 g_FtSoftwareRendererViewportTopFixed8. */
unsigned long g_software_renderer_viewport_top_fixed8;

/* Origine : 0x0050EC04 g_FtSoftwareRendererViewportBottomFixed8. */
unsigned long g_software_renderer_viewport_bottom_fixed8;

/* Origine : 0x0050ED34 g_FtSoftwareRendererBitsPerPixel. */
unsigned long g_software_renderer_bits_per_pixel;

/* Origine : 0x005C8084 g_FtRendererMirrorViewportBottom. */
long g_render_mirror_viewport_bottom;

/* Origine : 0x005C8088 g_FtRendererMirrorViewportTop. */
long g_render_mirror_viewport_top;

/* Origine : 0x005C808C g_FtRendererMirrorViewportRight. */
long g_render_mirror_viewport_right;

/* Origine : 0x005C807C g_FtRendererMirrorHeight. */
unsigned long g_render_mirror_height;

/* Origine : 0x0050EBF4 g_FtSoftwareRendererPitch. */
unsigned long g_software_renderer_pitch;

/* Origine : 0x0050EBFC g_FtSoftwareRendererCurrentListEntry. */
const char *g_software_renderer_current_list_entry;

/* Origine : 0x0047AED8 g_FtSoftwareRendererFixedTransformScale. */
const float g_software_renderer_fixed_transform_scale = 65536.0f;

/* Origine : 0x0050EC10 g_FtSoftwareRendererFixedTransform. */
FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;

