#ifndef FUNTRACKS_SOFTWARE_RENDERER_H
#define FUNTRACKS_SOFTWARE_RENDERER_H

#include "base_types.h"
#include "renderer/software_renderer_resource.h"
#include "renderer/software_sample_rasterization.h"
#include "renderer/software_lookup_rasterization.h"
#include "renderer/resource_memory.h"
#include "platform/graphics.h"
#include "renderer/renderer.h"


extern FtAddress32 g_software_renderer_buffer;
extern uint32_t g_software_renderer_pitch;
extern uint32_t g_software_renderer_width;
extern uint32_t g_software_renderer_height;
extern uint32_t g_software_renderer_bits_per_pixel;
extern int32_t g_software_renderer_viewport_left;
extern int32_t g_software_renderer_viewport_top;
extern int32_t g_software_renderer_viewport_right;
extern int32_t g_software_renderer_viewport_bottom;
extern uint32_t g_software_renderer_viewport_left_fixed8;
extern uint32_t g_software_renderer_viewport_top_fixed8;
extern uint32_t g_software_renderer_viewport_right_fixed8;
extern uint32_t g_software_renderer_viewport_bottom_fixed8;
extern uint32_t g_render_mirror_height;
extern uint32_t g_render_mirror_viewport_top_fixed8;
extern int32_t g_render_mirror_viewport_bottom;
extern int32_t g_render_mirror_viewport_top;
extern int32_t g_render_mirror_viewport_right;
extern int32_t g_render_mirror_viewport_left;
extern uint32_t g_render_mirror_viewport_bottom_fixed8;
extern uint32_t g_render_mirror_pitch;
extern uint32_t g_render_mirror_viewport_left_fixed8;
extern uint32_t g_render_mirror_viewport_right_fixed8;
extern FtAddress32 g_render_mirror_buffer;

extern const float g_software_renderer_fixed_transform_scale;
/* Native byte cursor: keeps staged list reads in MSVC 4.2.
 * Proof: reconstruction/historical/004573F0/summary.json. */
extern const char *g_software_renderer_current_list_entry;
extern uint32_t g_software_renderer_list_entry_stride_dwords;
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
    int32_t cosine_00;
    int32_t sine_04;
    int32_t sine_08;
    int32_t cosine_0c;
} FtSoftwareRendererFixedTransform;

/* FtRendererResourceDescriptor : renderer/resource_memory.h. */

typedef struct FtSoftwareRendererResourceReference {
    int32_t descriptor_index_00;
    int32_t destination_x_04;
    int32_t destination_y_08;
} FtSoftwareRendererResourceReference;

typedef struct FtSoftwareRendererSubmissionEntry {
    FtAddress32 position_00;
    FtAddress32 resource_04;
    FtAddress32 transform_08;
} FtSoftwareRendererSubmissionEntry;

typedef struct FtSoftwareRendererBlitParameters {
    int32_t destination_x_00;
    int32_t destination_y_04;
    int32_t source_left_fixed8_08;
    int32_t source_top_fixed8_0c;
    int32_t source_right_fixed8_10;
    int32_t source_bottom_fixed8_14;
    FtAddress32 source_page_18;
    FtAddress32 color_lookup_1c;
} FtSoftwareRendererBlitParameters;

typedef struct FtSoftwareRendererBlitCommand {
    uint32_t mode_00;
    FtAddress32 position_04;
    FtAddress32 parameters_08;
    FtAddress32 transform_0c;
} FtSoftwareRendererBlitCommand;

extern FtSoftwareRendererSubmissionScratch g_software_renderer_submission_scratch;
extern FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;
extern FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters;
extern FtSoftwareRendererBlitCommand g_software_renderer_blit_command;

int32_t ft_render_register_software_renderer_callbacks(void);
int32_t ft_render_software_renderer_callback00(void);
int32_t ft_render_software_renderer_callback04(void);
int32_t ft_render_software_renderer_callback08(void);
int32_t ft_render_software_renderer_callback0c(void);
int32_t ft_render_configure_software_renderer_state(
    FtAddress32 buffer, uint32_t pitch, uint32_t width,
    uint32_t height, uint32_t bits_per_pixel);
int32_t ft_render_set_software_renderer_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom);
int32_t ft_render_get_software_renderer_config(FtSoftwareRendererConfig *out);
int32_t ft_render_apply_software_renderer_config(const FtSoftwareRendererConfig *config);
int32_t ft_render_submit_software_renderer_resource(
    FtAddress32 resource, FtAddress32 position,
    const FtSoftwareRendererTransform *transform);
int32_t ft_render_process_software_renderer_list(FtAddress32 list_address);
void ft_render_ignore_software_renderer_list_value(int32_t unused);
void ft_render_rasterize_current_software_renderer_list_triangle(void);
void ft_render_rasterize_current_software_renderer_resource(void);

int32_t ft_render_resource_callback_returns_zero(uint32_t value);
void ft_raster_blit_kernel(void);

#endif
