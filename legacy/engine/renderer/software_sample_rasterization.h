#ifndef FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H

#include "base_types.h"

typedef struct FtRasterSampleTriangle {
    uint32_t reserved_00;
    int32_t x0_04;
    int32_t y0_08;
    int32_t x1_0c;
    int32_t y1_10;
    int32_t x2_14;
    int32_t y2_18;
    int32_t sample0_a_1c;
    int32_t sample0_b_20;
    int32_t sample1_a_24;
    int32_t sample1_b_28;
    int32_t sample2_a_2c;
    int32_t sample2_b_30;
    FtAddress32 source_34;
} FtRasterSampleTriangle;

/** Une ligne d'une arête : valeurs d'échantillonnage et abscisse à cette ligne (12 octets). */
typedef struct FtRasterSampleEdgeEntry {
    uint32_t sample;                /**< Mot bas : valeur d'échantillonnage en virgule fixe. */
    int32_t source_coordinate;      /**< Coordonnée dans l'image source (octet bas ajouté à sample). */
    int32_t x;                      /**< Abscisse de l'arête sur cette ligne. */
} FtRasterSampleEdgeEntry;

/** Une arête rendue ligne par ligne par les noyaux d'arête : première ligne, nombre de lignes, lignes. */
typedef struct FtRasterSampleEdgeBuffer {
    int32_t first_row;
    int32_t row_count;
    FtRasterSampleEdgeEntry rows[1]; /**< Tableau ouvert : jusqu'à 700 lignes (0x20D8 octets alloués). */
} FtRasterSampleEdgeBuffer;

/* Ligne row d'un tampon d'arête. */
static __inline FtRasterSampleEdgeEntry *ft_raster_edge_entry(FtAddress32 buffer, long row)
{
    return ((FtRasterSampleEdgeBuffer *)(uintptr_t)buffer)->rows + row;
}

// EAX=first_delta, EBX=second_delta, ECX=source; EBX is preserved by the
// wrapper, the caller cleans the three stack arguments, and there is no return
// value.
void ft_render_configure_software_rasterizer_sampling(
    int32_t first_delta,
    int32_t second_delta,
    FtAddress32 source);

/*
 * ABI bridge contract:
 *   EDI = destination, ESI = pixel_count, ECX = sampling_accumulator,
 *   EBX = source_coordinate, EAX = blend_edge_state. The caller cleans the
 *   stack; EBX, ESI, and EDI are preserved. The register kernel has no
 *   separate C return value.
 */
void ft_render_draw_software_rasterizer_blended_sample_span(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    FtAddress32 blend_edge_state);

/*
 * ABI bridge contract:
 *   EDI = destination, ESI = pixel_count, ECX = sampling_accumulator,
 *   EBX = source_coordinate. The caller cleans the stack; EBX, ESI, and EDI
 *   are preserved. The register kernel has no separate C return value.
 */
void ft_render_draw_software_rasterizer_sample_span(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate);

void ft_render_initialize_sample_edge_buffers(void);
void ft_render_rasterize_software_sample_triangle(
    const FtRasterSampleTriangle *triangle);
void ft_render_rasterize_clipped_software_sample_triangle(
    const FtRasterSampleTriangle *triangle);
int32_t ft_render_compute_raster_sample_edge_slope_q8(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1);
void FtRuntimeConfigureSoftwareRasterizerSamplingKernel(void);

/* Register-ABI kernels: EDI destination, ESI pixel count, ECX accumulator,
 * EBX source coordinate (and EAX blend edge state for the blended span). */
extern void DrawSoftwareRasterizerBlendedSampleSpanRegisterKernel(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    FtAddress32 blend_edge_state);
extern void DrawSoftwareRasterizerSampleSpanRegisterKernel(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate);
extern void FtRuntimeConfigureSoftwareRasterizerLookupSamplingKernel(void);

/*
 * Raster edge kernels generated into the fixed renderer code arena at
 * runtime. Their complete callsites prove the same register ABI: EBX is an
 * output buffer and ESI is the eight-DWORD edge state beginning at
 * 0x0051AA28. No calculation is performed in assembly here.
 */
extern void FtRuntimeRasterSampleBeginKernel(void);
extern void FtRuntimeRasterSampleEdgeC00Kernel(void);
extern void FtRuntimeRasterSampleEdgeC40Kernel(void);
extern void FtRuntimeRasterLookupEdge7FA0Kernel(void);
extern void FtRuntimeRasterLookupEdge80C0Kernel(void);

extern FtAddress32 malloc(uint32_t size);

extern int32_t g_render_sample_cleared_word;
extern int32_t g_render_sample_edges_allocated;
extern FtAddress32 g_render_sample_upper_edge;
extern FtAddress32 g_render_sample_long_edge;
extern FtAddress32 g_render_sample_lower_edge;

extern int32_t g_FtRasterSampleVertex0X;
extern int32_t g_FtRasterSampleVertex0Y;
extern int32_t g_FtRasterSampleVertex1X;
extern int32_t g_FtRasterSampleVertex1Y;
extern int32_t g_FtRasterSampleVertex2X;
extern int32_t g_FtRasterSampleVertex2Y;
extern int32_t g_FtRasterSampleVertex0A;
extern int32_t g_FtRasterSampleVertex0B;
extern int32_t g_FtRasterSampleVertex1A;
extern int32_t g_FtRasterSampleVertex1B;
extern int32_t g_FtRasterSampleVertex2A;
extern int32_t g_FtRasterSampleVertex2B;
extern int32_t g_FtRasterSampleDeltaA;
extern int32_t g_FtRasterSampleDeltaB;

/* These eight words are consumed by the runtime ASM kernels. */
extern int32_t g_render_raster_sample_edge_x0[8];
extern unsigned char g_FtObservedAbsoluteData_0051AA80[36];

extern FtAddress32 g_render_raster_sample_triangle_source;
extern FtAddress32 g_render_raster_sample_framebuffer_cursor;
extern int32_t g_render_raster_sample_minimum_x;
extern int32_t g_render_raster_sample_maximum_x;
extern uint32_t g_render_mirror_viewport_top_fixed8;
extern uint32_t g_render_mirror_viewport_bottom_fixed8;
extern uint32_t g_render_mirror_viewport_left_fixed8;
extern uint32_t g_render_mirror_viewport_right_fixed8;
extern int32_t g_render_mirror_viewport_left;
extern uint32_t g_render_mirror_pitch;
extern FtAddress32 g_render_mirror_buffer;

extern FtAddress32 ft_render_allocate_memory_if_nonzero(uint32_t size);
extern void ft_render_free_memory_if_nonzero(FtAddress32 allocation);

extern unsigned char g_render_sample_span_carry;
extern unsigned long g_render_sample_span_step;
extern FtAddress32 g_render_sample_span_source;

#endif
