#ifndef FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_SAMPLE_RASTERIZATION_H

#include "game/base_types.h"
#include <stdlib.h>
#include "render/software/renderer.h"
#include "render/software/resource_memory.h"

/* FtRasterSampleTriangle : renderer/renderer.h. */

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
static __inline FtRasterSampleEdgeEntry *ft_raster_edge_entry(uint8_t *buffer, int32_t row)
{
    return ((FtRasterSampleEdgeBuffer *)buffer)->rows + row;
}

void ft_render_initialize_sample_edge_buffers(void);
void ft_raster_configure_sampling_kernel(void);

/* Register-ABI kernels: EDI destination, ESI pixel count, ECX accumulator,
 * EBX source coordinate (and EAX blend edge state for the blended span). */
extern void ft_raster_draw_blended_sample_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    const FtRasterSampleEdgeEntry *blend_edge_state);
extern void ft_raster_draw_sample_span_kernel(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate);
extern void ft_raster_configure_lookup_sampling_kernel(void);

/*
 * Raster edge kernels generated into the fixed renderer code arena at
 * runtime. Their complete callsites prove the same register ABI: EBX is an
 * output buffer and ESI is the eight-DWORD edge state beginning at
 * 0x0051AA28. No calculation is performed in assembly here.
 */
extern void ft_raster_begin_sample_triangle_kernel(void);
extern void ft_raster_walk_sampled_edge_kernel(void);
extern void ft_raster_walk_blend_edge_kernel(void);
extern void ft_raster_walk_clipped_sampled_edge_kernel(void);
extern void ft_raster_walk_clipped_blend_edge_kernel(void);


extern int32_t g_render_sample_cleared_word;
extern int32_t g_render_sample_edges_allocated;
extern uint8_t *g_render_sample_upper_edge;
extern uint8_t *g_render_sample_long_edge;
extern uint8_t *g_render_sample_lower_edge;

extern int32_t g_raster_sample_vertex0_x;
extern int32_t g_raster_sample_vertex0_y;
extern int32_t g_raster_sample_vertex1_x;
extern int32_t g_raster_sample_vertex1_y;
extern int32_t g_raster_sample_vertex2_x;
extern int32_t g_raster_sample_vertex2_y;
extern int32_t g_raster_sample_vertex0_a;
extern int32_t g_raster_sample_vertex0_b;
extern int32_t g_raster_sample_vertex1_a;
extern int32_t g_raster_sample_vertex1_b;
extern int32_t g_raster_sample_vertex2_a;
extern int32_t g_raster_sample_vertex2_b;
extern int32_t g_raster_sample_delta_a;
extern int32_t g_raster_sample_delta_b;

/* These eight words are consumed by the runtime ASM kernels. */
extern int32_t g_render_raster_sample_edge_x0[8];
extern unsigned char g_render_sample_edge_state[36];

extern uint8_t *g_render_raster_sample_triangle_source;
extern uint8_t *g_render_raster_sample_framebuffer_cursor;
extern int32_t g_render_raster_sample_minimum_x;
extern int32_t g_render_raster_sample_maximum_x;
extern uint32_t g_render_mirror_viewport_top_fixed8;
extern uint32_t g_render_mirror_viewport_bottom_fixed8;
extern uint32_t g_render_mirror_viewport_left_fixed8;
extern uint32_t g_render_mirror_viewport_right_fixed8;
extern int32_t g_render_mirror_viewport_left;
extern uint32_t g_render_mirror_pitch;
extern uint8_t *g_render_mirror_buffer;


extern unsigned char g_render_sample_span_carry;
extern uint32_t g_render_sample_span_step;
extern uint8_t *g_render_sample_span_source;

#endif
