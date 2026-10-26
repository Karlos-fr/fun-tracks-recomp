#ifndef FUNTRACKS_SOFTWARE_RENDERER_H
#define FUNTRACKS_SOFTWARE_RENDERER_H

#include "game/base_types.h"
#include "render/software/software_renderer_resource.h"
#include "render/software/software_sample_rasterization.h"
#include "render/software/software_lookup_rasterization.h"
#include "render/software/resource_memory.h"
#include "platform/engine/graphics.h"
#include "render/software/renderer.h"


extern uint8_t *g_software_renderer_buffer;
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
extern uint8_t *g_render_mirror_buffer;

extern const float g_software_renderer_fixed_transform_scale;
/* Native byte cursor: keeps staged list reads in MSVC 4.2.
 * Proof: reconstruction/historical/004573F0/summary.json. */
extern const struct FtSoftwareRendererSubmissionEntry *g_software_renderer_current_list_entry;
/** Table de couleurs (256 octets) appliquée par les copies d'image du rendu logiciel ; posée par le jeu avant de dessiner. Origine : 0x005C80A8. */
extern uint8_t *g_render_active_color_lookup_table;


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

/** Une image à tracer : position (x, y en 1/256 de pixel), poignée et rotation facultative. */
typedef struct FtSoftwareRendererSubmissionEntry {
    const int32_t *position;
    const struct FtSoftwareRendererResourceHandle *resource;
    const FtSoftwareRendererFixedTransform *transform;   /**< 0 : sans rotation. */
} FtSoftwareRendererSubmissionEntry;

typedef struct FtSoftwareRendererBlitParameters {
    int32_t destination_x_00;
    int32_t destination_y_04;
    int32_t source_left_fixed8_08;
    int32_t source_top_fixed8_0c;
    int32_t source_right_fixed8_10;
    int32_t source_bottom_fixed8_14;
    const uint8_t *source_page_18;      /* page d'images (64 Kio) */
    const uint8_t *color_lookup_1c;
} FtSoftwareRendererBlitParameters;

typedef struct FtSoftwareRendererBlitCommand {
    uint32_t mode_00;
    const int32_t *position_04;
    const FtSoftwareRendererBlitParameters *parameters_08;
    const FtSoftwareRendererFixedTransform *transform_0c;
} FtSoftwareRendererBlitCommand;

extern FtSoftwareRendererSubmissionEntry g_software_renderer_submission_scratch;
extern FtSoftwareRendererFixedTransform g_software_renderer_fixed_transform;
extern FtSoftwareRendererBlitParameters g_software_renderer_blit_parameters;
extern FtSoftwareRendererBlitCommand g_software_renderer_blit_command;

/** Recomp (étape 8.3) : la table d'appels du rendu logiciel n'est plus remplie (graphics_dispatch.c
 * appelle les routines directement) ; restent les préparations. */
int32_t ft_render_register_software_renderer_callbacks(void);
int32_t ft_render_software_renderer_callback00(void);
int32_t ft_render_software_renderer_callback04(void);
int32_t ft_render_configure_software_renderer_state(
    uint8_t *buffer, uint32_t pitch, uint32_t width,
    uint32_t height, uint32_t bits_per_pixel);
int32_t ft_render_set_software_renderer_viewport(int32_t left, int32_t top, int32_t right, int32_t bottom);
int32_t ft_render_submit_software_renderer_resource(
    const struct FtSoftwareRendererResourceHandle *resource, const int32_t *position,
    const FtSoftwareRendererTransform *transform);
void ft_render_rasterize_current_software_renderer_resource(void);

void ft_raster_blit_kernel(void);

#endif
