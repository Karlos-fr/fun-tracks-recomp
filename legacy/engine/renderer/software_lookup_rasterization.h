#ifndef FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H

#include "base_types.h"

/**
 * Entrée des noyaux d'arête (lue par ESI) : extrémités d'une arête et valeurs d'échantillonnage
 * (A, B) de ses deux sommets, en virgule fixe.
 */
typedef struct FtRasterEdgeInput {
    long x0;
    long y0;
    long x1;
    long y1;
    long a0;
    long b0;
    long a1;
    long b1;
} FtRasterEdgeInput;

/** Entrée des noyaux d'arête du tracé découpé ; les deux derniers mots n'ont pas de lecteur connu. */
typedef struct FtRasterClippedEdgeInput {
    FtRasterEdgeInput edge;
    long unread_tail[2];
} FtRasterClippedEdgeInput;

/** Position d'écriture du triangle en cours : ligne courante du tampon et abscisse minimale. */
typedef struct FtRasterSpanCursor {
    unsigned long framebuffer_cursor;
    long minimum_x;
} FtRasterSpanCursor;

void ft_render_configure_software_rasterizer_lookup_sampling(
    long first_delta,
    long second_delta,
    FtAddress32 source,
    FtAddress32 lookup_table);

void ft_render_draw_software_rasterizer_blended_span(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate,
    FtAddress32 blend_edge_state);

void ft_render_draw_software_rasterizer_lookup_span(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate);

void ft_render_initialize_lookup_edge_buffers(void);

extern void ft_raster_configure_lookup_sampling_kernel(void);

extern void ft_raster_draw_blended_span_kernel(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate,
    FtAddress32 blend_edge_state);

extern void ft_raster_draw_lookup_span_kernel(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate);

extern FtAddress32 malloc(unsigned long size);

/** Remis à zéro par ft_render_initialize_lookup_edge_buffers ; aucune routine ne le lit. Origine : 0x0051A9CC. */
extern long g_render_lookup_cleared_word;

/** 1 une fois les trois tampons d'arête alloués. Origine : 0x004BACDC. */
extern long g_render_lookup_edges_allocated;

/**
 * Tampons d'arête du triangle en cours (FtRasterSampleEdgeBuffer, 700 lignes chacun) : arête du
 * sommet haut au sommet du milieu, arête longue (haut vers bas), arête du milieu au bas.
 * Origine : 0x0051A9D8, 0x0051A9DC, 0x0051A9E0.
 */
extern FtAddress32 g_render_lookup_upper_edge;

extern FtAddress32 g_render_lookup_long_edge;

extern FtAddress32 g_render_lookup_lower_edge;

typedef struct FtRasterLookupTriangle {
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
    FtAddress32 lookup_38;
} FtRasterLookupTriangle;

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

extern void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle);

extern int32_t __cdecl ft_render_compute_raster_edge_slope_q8(int32_t x0,int32_t y0,int32_t x1,int32_t y1);

extern void __cdecl ft_render_configure_software_rasterizer_lookup_sampling(long first_delta,long second_delta,FtAddress32 source,FtAddress32 lookup_table);

extern void __cdecl ft_render_draw_software_rasterizer_blended_span(FtAddress32 destination,long pixel_count,unsigned long lookup_accumulator,unsigned long source_coordinate,FtAddress32 blend_edge_state);

extern void __cdecl ft_raster_begin_sample_triangle_kernel(void);

extern void __cdecl ft_raster_walk_sampled_edge_kernel(void);

extern void __cdecl ft_raster_walk_blend_edge_kernel(void);

extern int32_t g_raster_sample_vertex1_x;

extern int32_t g_raster_sample_vertex1_y;

extern int32_t g_raster_sample_vertex0_x;

extern int32_t g_raster_sample_vertex2_y;

/** Abscisse maximale du triangle en cours. Origine : 0x0051A9F8. */
extern long g_render_lookup_maximum_x;

extern int32_t g_raster_sample_vertex0_y;

extern int32_t g_raster_sample_vertex0_a;

extern int32_t g_raster_sample_vertex0_b;

extern int32_t g_raster_sample_vertex1_a;

extern int32_t g_raster_sample_vertex1_b;

extern int32_t g_raster_sample_vertex2_a;

extern int32_t g_raster_sample_vertex2_b;

extern int32_t g_raster_sample_delta_a;

extern int32_t g_raster_sample_delta_b;

/** Image source du triangle en cours. Origine : 0x0051A9C4. */
extern unsigned long g_render_lookup_triangle_source;

extern int32_t g_raster_sample_vertex2_x;

/** Origine : 0x0051A9D0. */
extern FtRasterSpanCursor g_render_lookup_span_cursor;

extern uint32_t g_render_mirror_viewport_top_fixed8;

extern uint32_t g_render_mirror_viewport_bottom_fixed8;

extern uint32_t g_render_mirror_viewport_left_fixed8;

extern uint32_t g_render_mirror_viewport_right_fixed8;

extern uint32_t g_render_mirror_pitch;

extern FtAddress32 g_render_mirror_buffer;

/** Entrée des noyaux d'arête du tracé non découpé. Origine : 0x0051A9A0. */
extern FtRasterEdgeInput g_render_lookup_edge_input;

void ft_render_rasterize_software_triangle_lookup(
    const FtRasterLookupTriangle *triangle);

extern void __cdecl ft_raster_walk_clipped_sampled_edge_kernel(void);

extern void __cdecl ft_raster_walk_clipped_blend_edge_kernel(void);

/** Entrée des noyaux d'arête du tracé découpé. Origine : 0x0051AA00. */
extern FtRasterClippedEdgeInput g_render_lookup_clipped_edge_input;

extern int32_t g_render_mirror_viewport_left;

extern void __cdecl ft_render_draw_software_rasterizer_lookup_span(FtAddress32 destination,long pixel_count,unsigned long lookup_accumulator,unsigned long source_coordinate);

void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle);

int32_t ft_render_compute_raster_edge_slope_q8(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1);

#endif /* FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H */
