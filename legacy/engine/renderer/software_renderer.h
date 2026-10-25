#ifndef FUNTRACKS_SOFTWARE_RENDERER_H
#define FUNTRACKS_SOFTWARE_RENDERER_H

#include "base_types.h"
#include "platform/graphics.h"
#include "renderer/renderer.h"

extern FtCodePtr32 g_software_renderer_post_initialize;
extern FtCodePtr32 g_software_renderer_slot04_by_offset;
extern FtCodePtr32 g_software_renderer_slot08_by_offset;
extern FtCodePtr32 g_software_renderer_slot0c_by_offset;
extern FtCodePtr32 g_software_renderer_configure_target;
extern FtCodePtr32 g_software_renderer_set_viewport;
extern FtCodePtr32 g_software_renderer_slot18_by_offset;
extern FtCodePtr32 g_software_renderer_slot1c_by_offset;
extern FtCodePtr32 g_software_renderer_slot20_by_offset;
extern FtCodePtr32 g_software_renderer_slot34_by_offset;
extern FtCodePtr32 g_software_renderer_slot38_by_offset;
extern FtCodePtr32 g_software_renderer_slot3c_by_offset;
extern FtCodePtr32 g_software_renderer_slot40_by_offset;
extern FtCodePtr32 g_software_renderer_slot44_by_offset;
extern FtCodePtr32 g_software_renderer_apply_config;
extern FtCodePtr32 g_software_renderer_get_config;

extern FtAddress32 g_software_renderer_buffer;
extern unsigned long g_software_renderer_pitch;
extern unsigned long g_software_renderer_width;
extern unsigned long g_software_renderer_height;
extern unsigned long g_software_renderer_bits_per_pixel;
extern long g_software_renderer_viewport_left;
extern long g_software_renderer_viewport_top;
extern long g_software_renderer_viewport_right;
extern long g_software_renderer_viewport_bottom;
extern unsigned long g_software_renderer_viewport_left_fixed8;
extern unsigned long g_software_renderer_viewport_top_fixed8;
extern unsigned long g_software_renderer_viewport_right_fixed8;
extern unsigned long g_software_renderer_viewport_bottom_fixed8;
extern unsigned long g_render_mirror_height;
extern unsigned long g_render_mirror_viewport_top_fixed8;
extern long g_render_mirror_viewport_bottom;
extern long g_render_mirror_viewport_top;
extern long g_render_mirror_viewport_right;
extern long g_render_mirror_viewport_left;
extern unsigned long g_render_mirror_viewport_bottom_fixed8;
extern unsigned long g_render_mirror_pitch;
extern unsigned long g_render_mirror_viewport_left_fixed8;
extern unsigned long g_render_mirror_viewport_right_fixed8;
extern FtAddress32 g_render_mirror_buffer;

extern const float g_software_renderer_fixed_transform_scale;
/* Native byte cursor: keeps staged list reads in MSVC 4.2.
 * Proof: reconstruction/historical/004573F0/summary.json. */
extern const char *g_software_renderer_current_list_entry;
extern unsigned long g_software_renderer_list_entry_stride_dwords;
extern FtRasterSampleTriangle g_software_renderer_raster_sample_triangle;
/** Table de couleurs (256 octets) appliquée par les copies d'image du rendu logiciel ; posée par le jeu avant de dessiner. Origine : 0x005C80A8. */
extern FtAddress32 g_render_active_color_lookup_table;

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

extern FtSoftwareRendererSubmissionScratch g_software_renderer_submission_scratch;
extern FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;
extern FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters;
extern FtSoftwareRendererBlitCommand g_software_renderer_blit_command;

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

void ft_render_initialize_sample_edge_buffers(void);
void ft_render_initialize_lookup_edge_buffers(void);
long ft_render_initialize_software_renderer_resource_handle_pool(void);
void *ft_render_manage_software_renderer_resource_handle(const unsigned long *descriptor, void *handle);
long ft_render_copy_software_renderer_resource_descriptor_deep(void *destination, long index);
long ft_render_release_software_renderer_resource_descriptor_copy(void *descriptor);
long ft_render_copy_software_renderer_resource_descriptor(unsigned long *destination, long index);
long ft_render_manage_renderer_resource_descriptor(const void *descriptor, long index);
long ft_render_resource_callback_returns_zero(unsigned long value);
void ft_render_rasterize_software_sample_triangle(const FtRasterSampleTriangle *triangle);
void ft_render_copy_renderer_resource_descriptor_by_index(FtRendererResourceDescriptor *destination, long index);
void FtRuntimeRasterizeSoftwareRendererBlitKernel(void);

#endif
