/**
 * @file software_lookup_rasterization.c
 * @brief Rastériseur « lookup » : lignes, zones de travail, triangles, découpe et
 * pentes (0x0045CAC0-0x0045D904).
 */
#include "tests/units/reference/software_lookup_rasterization.h"

/* Origine : 0x004BACDC g_FtRendererScratchInitializedByOffset4BACDC. */
int32_t g_render_lookup_edges_allocated = 0;
/* Origine : 0x0051A9A0 g_FtObservedAbsoluteData_0051A9A0. */
FtRasterEdgeInput g_render_lookup_edge_input;

/* Origine : 0x0051A9C4 g_FtObservedAbsoluteData_0051A9C4. */
const uint8_t *g_render_lookup_triangle_source;

/* Origine : 0x0051A9D0 g_FtObservedAbsoluteData_0051A9D0. */
FtRasterSpanCursor g_render_lookup_span_cursor;

/* Origine : 0x0051A9F8 g_FtObservedAbsoluteData_0051A9F8. */
int32_t g_render_lookup_maximum_x;

/* Origine : 0x0051AA00 g_FtObservedAbsoluteData_0051AA00. */
FtRasterClippedEdgeInput g_render_lookup_clipped_edge_input;


#define FT_RENDERER_SCRATCH_STATE g_render_lookup_cleared_word
#define FT_RENDERER_SCRATCH_INITIALIZED     g_render_lookup_edges_allocated
#define FT_RENDERER_SCRATCH_BUFFER_A g_render_lookup_upper_edge
#define FT_RENDERER_SCRATCH_BUFFER_B g_render_lookup_long_edge
#define FT_RENDERER_SCRATCH_BUFFER_C g_render_lookup_lower_edge

/* Origine : 0x0045CAC0 ConfigureSoftwareRasterizerLookupSampling. */
/**
 * @brief Règle l'échantillonnage « lookup » à partir des écarts (0x0045CAC0)
 *        (voir software_lookup_rasterization.h).
 */
void ft_render_configure_software_rasterizer_lookup_sampling(
    int32_t first_delta,
    int32_t second_delta,
    const uint8_t *source,
    const uint8_t *lookup_table)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, first_delta
        mov ebx, second_delta
        mov ecx, source
        mov edx, lookup_table
        call ft_raster_configure_lookup_sampling_kernel
        mov esi, esi
        mov edi, edi
    }
#endif
}

/* Origine : 0x0045CAE0 DrawSoftwareRasterizerBlendedSpan. */
/** @brief Trace une ligne mélangée (0x0045CAE0) (voir software_lookup_rasterization.h). */
void ft_render_draw_software_rasterizer_blended_span(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate,
    const FtRasterSampleEdgeEntry *blend_edge_state)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, lookup_accumulator
        mov ebx, source_coordinate
        mov eax, blend_edge_state
        call ft_raster_draw_blended_span_kernel
    }
#else
    ft_raster_draw_blended_span_kernel(
        destination,
        pixel_count,
        lookup_accumulator,
        source_coordinate,
        blend_edge_state);
#endif
}

/* Origine : 0x0045CB00 DrawSoftwareRasterizerLookupSpan. */
/** @brief Trace une ligne échantillonnée par table (0x0045CB00) (voir software_lookup_rasterization.h). */
void ft_render_draw_software_rasterizer_lookup_span(
    uint8_t *destination,
    int32_t pixel_count,
    uint32_t lookup_accumulator,
    uint32_t source_coordinate)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, lookup_accumulator
        mov ebx, source_coordinate
        call ft_raster_draw_lookup_span_kernel
    }
#else
    ft_raster_draw_lookup_span_kernel(
        destination,
        pixel_count,
        lookup_accumulator,
        source_coordinate);
#endif
}

/* Origine : 0x0045CB20 InitializeRendererScratchBuffersByOffset51A9D8. */
/** Prépare les zones d'arêtes du rastériseur « lookup ». */
void ft_render_initialize_lookup_edge_buffers(void)
{
    FT_RENDERER_SCRATCH_STATE = 0;

    if (FT_RENDERER_SCRATCH_INITIALIZED == 0) {
        FT_RENDERER_SCRATCH_BUFFER_A = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_B = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_C = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_INITIALIZED = 1;
    }
}

#define FT_V0_X g_raster_sample_vertex0_x
#define FT_V0_Y g_raster_sample_vertex0_y
#define FT_V1_X g_raster_sample_vertex1_x
#define FT_V1_Y g_raster_sample_vertex1_y
#define FT_V2_X g_raster_sample_vertex2_x
#define FT_V2_Y g_raster_sample_vertex2_y
#define FT_V0_A g_raster_sample_vertex0_a
#define FT_V0_B g_raster_sample_vertex0_b
#define FT_V1_A g_raster_sample_vertex1_a
#define FT_V1_B g_raster_sample_vertex1_b
#define FT_V2_A g_raster_sample_vertex2_a
#define FT_V2_B g_raster_sample_vertex2_b
#define FT_SAMPLE_DELTA_A g_raster_sample_delta_a
#define FT_SAMPLE_DELTA_B g_raster_sample_delta_b
#define FT_SAMPLE_SOURCE (g_render_lookup_triangle_source)
#define FT_FRAMEBUFFER_CURSOR (g_render_lookup_span_cursor.framebuffer_cursor)
#define FT_MIN_X (g_render_lookup_span_cursor.minimum_x)
#define FT_MAX_X (g_render_lookup_maximum_x)
#define FT_BUFFER_A g_render_lookup_upper_edge
#define FT_BUFFER_B g_render_lookup_long_edge
#define FT_BUFFER_C g_render_lookup_lower_edge
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_FRAMEBUFFER g_render_mirror_buffer
#define FT_EDGE_X0 (g_render_lookup_edge_input.x0)
#define FT_EDGE_Y0 (g_render_lookup_edge_input.y0)
#define FT_EDGE_X1 (g_render_lookup_edge_input.x1)
#define FT_EDGE_Y1 (g_render_lookup_edge_input.y1)
#define FT_EDGE_A0 (g_render_lookup_edge_input.a0)
#define FT_EDGE_B0 (g_render_lookup_edge_input.b0)
#define FT_EDGE_A1 (g_render_lookup_edge_input.a1)
#define FT_EDGE_B1 (g_render_lookup_edge_input.b1)
/** Parcourt l'arête haute avec le noyau d'arête échantillonnée. */
static __inline void run_lookup_sampled_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_upper_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue avec le noyau d'arête échantillonnée. */
static __inline void run_lookup_sampled_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_long_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse avec le noyau d'arête échantillonnée. */
static __inline void run_lookup_sampled_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_lower_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête haute avec le noyau d'arête mélangée. */
static __inline void run_lookup_blend_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_upper_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue avec le noyau d'arête mélangée. */
static __inline void run_lookup_blend_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_long_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse avec le noyau d'arête mélangée. */
static __inline void run_lookup_blend_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_lower_edge
        mov esi, offset g_render_lookup_edge_input
        call ft_raster_walk_blend_edge_kernel
        mov edi, edi
    }
}

/** Appelle le noyau de début de triangle. */
static __inline void begin_lookup_triangle(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call ft_raster_begin_sample_triangle_kernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }
}
/* Origine : 0x0045CB80 RasterizeSoftwareTriangleLookup. */
#undef FT_BUFFER_A
#define FT_BUFFER_A g_render_lookup_upper_edge
/**
 * @brief Trace un triangle « lookup » : tri des sommets, découpe au besoin, arêtes puis les deux demi-
 *        triangles (voir software_lookup_rasterization.h).
 */
void ft_render_rasterize_software_triangle_lookup(
    const FtRasterLookupTriangle *triangle)
{
    /* Local order preserves the closer MSVC 4.2 allocation in this unit. */
    FtRasterSampleEdgeEntry *blend;
    int x;
    int carried_offset;
    int32_t long_slope;
    int offset;
    int second_rows;
    int rows;
    int32_t swap_x;
    int32_t swap_y;
    /* L'échantillon pointe sur un en-tête de ligne (mots en +8, +12, +16) ; le mélange pointe
     * directement sur l'entrée passée au noyau de ligne. */
    FtRasterSampleEdgeEntry *sample;
    int32_t coordinate;
    int swap_a;
    int32_t short_slope;
    int32_t swap_b;

    FT_V0_X = triangle->x0_04;
    FT_V0_Y = triangle->y0_08;
    FT_V1_X = triangle->x1_0c;
    FT_V1_Y = triangle->y1_10;
    FT_V2_X = triangle->x2_14;
    FT_V2_Y = triangle->y2_18;
    FT_V0_A = triangle->sample0_a_1c;
    FT_V0_B = triangle->sample0_b_20;
    FT_V1_A = triangle->sample1_a_24;
    FT_V1_B = triangle->sample1_b_28;
    FT_V2_A = triangle->sample2_a_2c;
    FT_V2_B = triangle->sample2_b_30;
    FT_SAMPLE_SOURCE = triangle->source_34;
    FT_FRAMEBUFFER_CURSOR = FT_FRAMEBUFFER;

    /* Keep endpoint reads before bounds stores; their order affects MSVC. */
    if (FT_V0_X > FT_V1_X) {
        FT_MAX_X = FT_V0_X;
        FT_MIN_X = FT_V1_X;
    } else {
        FT_MAX_X = FT_V1_X;
        FT_MIN_X = FT_V0_X;
    }
    if (FT_V2_X > FT_MAX_X) {
        FT_MAX_X = FT_V2_X;
    } else if (FT_V2_X < FT_MIN_X) {
        FT_MIN_X = FT_V2_X;
    }

    if (FT_V0_Y > FT_V2_Y) {
        swap_y = FT_V2_Y;
        FT_V2_Y = FT_V0_Y;
        FT_V0_Y = swap_y;
        swap_b = FT_V2_B;
        FT_V2_B = FT_V0_B;
        FT_V0_B = swap_b;
        swap_x = FT_V2_X;
        FT_V2_X = FT_V0_X;
        FT_V0_X = swap_x;
        swap_a = FT_V2_A;
        FT_V2_A = FT_V0_A;
        FT_V0_A = swap_a;
    }
    if (FT_V0_Y > FT_V1_Y) {
        swap_y = FT_V1_Y;
        FT_V1_Y = FT_V0_Y;
        FT_V0_Y = swap_y;
        swap_b = FT_V1_B;
        FT_V1_B = FT_V0_B;
        FT_V0_B = swap_b;
        swap_x = FT_V1_X;
        FT_V1_X = FT_V0_X;
        FT_V0_X = swap_x;
        swap_a = FT_V1_A;
        FT_V1_A = FT_V0_A;
        FT_V0_A = swap_a;
    } else if (FT_V2_Y < FT_V1_Y) {
        swap_y = FT_V1_Y;
        FT_V1_Y = FT_V2_Y;
        FT_V2_Y = swap_y;
        swap_b = FT_V1_B;
        FT_V1_B = FT_V2_B;
        FT_V2_B = swap_b;
        swap_x = FT_V1_X;
        FT_V1_X = FT_V2_X;
        FT_V2_X = swap_x;
        swap_a = FT_V1_A;
        FT_V1_A = FT_V2_A;
        FT_V2_A = swap_a;
    }

    if ((int32_t)FT_VIEW_TOP > FT_V0_Y) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if ((int32_t)FT_VIEW_BOTTOM < FT_V2_Y) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if ((int32_t)FT_VIEW_RIGHT < FT_MAX_X) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if (FT_MIN_X < (int32_t)FT_VIEW_LEFT) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }

    begin_lookup_triangle();
    ft_render_configure_software_rasterizer_lookup_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE, triangle->lookup_38);
    long_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V1_X, FT_V1_Y);

    if (long_slope > short_slope) {
        *(int32_t *)&FT_EDGE_X0 = FT_V0_X;
        *(int32_t *)&FT_EDGE_Y0 = FT_V0_Y;
        *(int32_t *)&FT_EDGE_X1 = FT_V1_X;
        *(int32_t *)&FT_EDGE_Y1 = FT_V1_Y;
        *(int32_t *)&FT_EDGE_A0 = FT_V0_A;
        *(int32_t *)&FT_EDGE_B0 = FT_V0_B;
        *(int32_t *)&FT_EDGE_A1 = FT_V1_A;
        *(int32_t *)&FT_EDGE_B1 = FT_V1_B;
        run_lookup_blend_edge_upper();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_lookup_sampled_edge_long();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_lookup_blend_edge_lower();
        /* L'original n'avance l'image à sa première ligne qu'une fois. */
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row * FT_PITCH;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->row_count) {
            sample = ft_raster_edge_entry(FT_BUFFER_B, rows);
            blend = ft_raster_edge_entry(FT_BUFFER_A, rows);
            coordinate = sample->source_coordinate;
            rows += 1;
            x = blend->x;
            ft_render_draw_software_rasterizer_blended_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x - x - 1,
                (sample->sample & 0xFFFFu) + ((uint32_t)coordinate << 24),
                (uint32_t)(coordinate >> 8),
                blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* Continue at the rows actually processed by the first loop. */
        second_rows = 0;
        if (((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count > 0) {
            carried_offset = rows;
            offset = 0;
            do {
                sample = ft_raster_edge_entry(FT_BUFFER_B, carried_offset);
                blend = ft_raster_edge_entry(FT_BUFFER_C, offset);
                ++carried_offset;
                second_rows++;
                x = blend->x;
                coordinate = sample->source_coordinate;
                ++offset;
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)coordinate << 24),
                    (uint32_t)(coordinate >> 8),
                    blend);
                FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            } while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count);
        }
    } else {
        *(int32_t *)&FT_EDGE_X0 = FT_V0_X;
        *(int32_t *)&FT_EDGE_Y0 = FT_V0_Y;
        *(int32_t *)&FT_EDGE_X1 = FT_V1_X;
        *(int32_t *)&FT_EDGE_Y1 = FT_V1_Y;
        *(int32_t *)&FT_EDGE_A0 = FT_V0_A;
        *(int32_t *)&FT_EDGE_B0 = FT_V0_B;
        *(int32_t *)&FT_EDGE_A1 = FT_V1_A;
        *(int32_t *)&FT_EDGE_B1 = FT_V1_B;
        run_lookup_sampled_edge_upper();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_lookup_blend_edge_long();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_lookup_sampled_edge_lower();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row * FT_PITCH;
        rows = 0;
        offset = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->row_count) {
            sample = ft_raster_edge_entry(FT_BUFFER_A, offset);
            blend = ft_raster_edge_entry(FT_BUFFER_B, offset);
            ++offset;
            coordinate = sample->source_coordinate;
            rows += 1;
            x = blend->x;
            ft_render_draw_software_rasterizer_blended_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x - x - 1,
                (sample->sample & 0xFFFFu) + ((uint32_t)coordinate << 24),
                (uint32_t)(coordinate >> 8),
                blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* Continue at the rows actually processed by the first loop. */
        second_rows = 0;
        if (((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count > 0) {
            carried_offset = rows;
            offset = 0;
            do {
                sample = ft_raster_edge_entry(FT_BUFFER_C, offset);
                blend = ft_raster_edge_entry(FT_BUFFER_B, carried_offset);
                ++offset;
                ++carried_offset;
                ++second_rows;
                coordinate = sample->source_coordinate;
                x = blend->x;
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)coordinate << 24),
                    (uint32_t)(coordinate >> 8),
                    blend);
                FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            } while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count);
        }
    }
}
#undef FT_V0_X
#undef FT_V0_Y
#undef FT_V1_X
#undef FT_V1_Y
#undef FT_V2_X
#undef FT_V2_Y
#undef FT_V0_A
#undef FT_V0_B
#undef FT_V1_A
#undef FT_V1_B
#undef FT_V2_A
#undef FT_V2_B
#undef FT_SAMPLE_DELTA_A
#undef FT_SAMPLE_DELTA_B
#undef FT_SAMPLE_SOURCE
#undef FT_FRAMEBUFFER_CURSOR
#undef FT_MIN_X
#undef FT_MAX_X
#undef FT_BUFFER_A
#undef FT_BUFFER_B
#undef FT_BUFFER_C
#undef FT_VIEW_TOP
#undef FT_VIEW_BOTTOM
#undef FT_VIEW_LEFT
#undef FT_VIEW_RIGHT
#undef FT_PITCH
#undef FT_FRAMEBUFFER
#undef FT_EDGE_X0
#undef FT_EDGE_Y0
#undef FT_EDGE_X1
#undef FT_EDGE_Y1
#undef FT_EDGE_A0
#undef FT_EDGE_B0
#undef FT_EDGE_A1
#undef FT_EDGE_B1

#define FT_V0_X g_raster_sample_vertex0_x
#define FT_V0_Y g_raster_sample_vertex0_y
#define FT_V1_X g_raster_sample_vertex1_x
#define FT_V1_Y g_raster_sample_vertex1_y
#define FT_V2_X g_raster_sample_vertex2_x
#define FT_V2_Y g_raster_sample_vertex2_y
#define FT_V0_A g_raster_sample_vertex0_a
#define FT_V0_B g_raster_sample_vertex0_b
#define FT_V1_A g_raster_sample_vertex1_a
#define FT_V1_B g_raster_sample_vertex1_b
#define FT_V2_A g_raster_sample_vertex2_a
#define FT_V2_B g_raster_sample_vertex2_b
#define FT_SAMPLE_DELTA_A g_raster_sample_delta_a
#define FT_SAMPLE_DELTA_B g_raster_sample_delta_b
#define FT_SAMPLE_SOURCE (g_render_lookup_triangle_source)
#define FT_FRAMEBUFFER_CURSOR (g_render_lookup_span_cursor.framebuffer_cursor)
#define FT_MIN_X (g_render_lookup_span_cursor.minimum_x)
#define FT_MAX_X (g_render_lookup_maximum_x)
#define FT_BUFFER_A g_render_lookup_upper_edge
#define FT_BUFFER_B g_render_lookup_long_edge
#define FT_BUFFER_C g_render_lookup_lower_edge
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_FRAMEBUFFER g_render_mirror_buffer
#define FT_EDGE_X0 (g_render_lookup_clipped_edge_input.edge.x0)
#define FT_EDGE_Y0 (g_render_lookup_clipped_edge_input.edge.y0)
#define FT_EDGE_X1 (g_render_lookup_clipped_edge_input.edge.x1)
#define FT_EDGE_Y1 (g_render_lookup_clipped_edge_input.edge.y1)
#define FT_EDGE_A0 (g_render_lookup_clipped_edge_input.edge.a0)
#define FT_EDGE_B0 (g_render_lookup_clipped_edge_input.edge.b0)
#define FT_EDGE_A1 (g_render_lookup_clipped_edge_input.edge.a1)
#define FT_EDGE_B1 (g_render_lookup_clipped_edge_input.edge.b1)
#define FT_EDGE_ROW(buffer, byte_offset)  ((FtRasterSampleEdgeBuffer *)((buffer) + (byte_offset)))
#define FT_CLIP_LEFT ((int32_t)g_render_mirror_viewport_left)
/** Parcourt l'arête haute découpée (arête échantillonnée). */
static __inline void run_clipped_lookup_sampled_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_upper_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue découpée (arête échantillonnée). */
static __inline void run_clipped_lookup_sampled_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_long_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse découpée (arête échantillonnée). */
static __inline void run_clipped_lookup_sampled_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_lower_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_sampled_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête haute découpée (arête mélangée). */
static __inline void run_clipped_lookup_blend_edge_upper(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_upper_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête longue découpée (arête mélangée). */
static __inline void run_clipped_lookup_blend_edge_long(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_long_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Parcourt l'arête basse découpée (arête mélangée). */
static __inline void run_clipped_lookup_blend_edge_lower(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_render_lookup_lower_edge
        mov esi, offset g_render_lookup_clipped_edge_input
        call ft_raster_walk_clipped_blend_edge_kernel
        mov edi, edi
    }
}

/** Appelle le noyau de début de triangle (tracé découpé). */
static __inline void begin_clipped_lookup_triangle(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call ft_raster_begin_sample_triangle_kernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }
}

/* Origine : 0x0045D2A0 RasterizeClippedSoftwareTriangleLookup. */
/**
 * @brief Trace un triangle « lookup » qui déborde de la découpe (0x0045D2A0)
 *        (voir software_lookup_rasterization.h).
 */
void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle)
{
    int32_t long_slope;
    int32_t short_slope;
    /* offset before rows: measured register order in the else loops. */
    int32_t offset;
    int32_t rows;
    int32_t second_rows;
    FtRasterSampleEdgeEntry *blend;
    FtRasterSampleEdgeEntry *sample;
    int32_t x;

    if (FT_V2_Y < (int32_t)FT_VIEW_TOP) return;
    if (FT_V0_Y > (int32_t)FT_VIEW_BOTTOM) return;
    if (FT_MIN_X > (int32_t)FT_VIEW_RIGHT) return;
    if (FT_MAX_X < (int32_t)FT_VIEW_LEFT) return;

    begin_clipped_lookup_triangle();
    ft_render_configure_software_rasterizer_lookup_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE, triangle->lookup_38);
    long_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V1_X, FT_V1_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V1_X, FT_V1_Y);

    if (long_slope > short_slope) {
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V1_X;
        FT_EDGE_Y1 = FT_V1_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V1_A;
        FT_EDGE_B1 = FT_V1_B;
        run_clipped_lookup_blend_edge_upper();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_clipped_lookup_sampled_edge_long();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_clipped_lookup_blend_edge_lower();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row * FT_PITCH;
        /* Row indexes are scaled here; the compiler strength-reduces them. */
        for (rows = 0; rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->row_count; rows++) {
            blend = ft_raster_edge_entry(FT_BUFFER_A, rows);
            x = blend->x;
            /* Chaque branche relit le pointeur de la zone d'échantillons, comme l'original. */
            if (FT_CLIP_LEFT > x) {
                sample = ft_raster_edge_entry(FT_BUFFER_B, rows);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->x - FT_CLIP_LEFT,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8));
            } else {
                sample = ft_raster_edge_entry(FT_BUFFER_B, rows);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8),
                    blend);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* The long edge continues at the rows actually processed above. */
        for (second_rows = 0; second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count; rows++, second_rows++) {
            blend = ft_raster_edge_entry(FT_BUFFER_C, second_rows);
            x = blend->x;
            if (FT_CLIP_LEFT > x) {
                sample = ft_raster_edge_entry(FT_BUFFER_B, rows);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->x - FT_CLIP_LEFT,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8));
            } else {
                sample = ft_raster_edge_entry(FT_BUFFER_B, rows);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8),
                    blend);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
    } else {
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V1_X;
        FT_EDGE_Y1 = FT_V1_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V1_A;
        FT_EDGE_B1 = FT_V1_B;
        run_clipped_lookup_sampled_edge_upper();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_clipped_lookup_blend_edge_long();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        run_clipped_lookup_sampled_edge_lower();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row * FT_PITCH;
        offset = 0;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->row_count) {
            blend = ft_raster_edge_entry(FT_BUFFER_B, offset);
            x = blend->x;
            if (FT_CLIP_LEFT > x) {
                sample = ft_raster_edge_entry(FT_BUFFER_A, offset);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->x - FT_CLIP_LEFT,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8));
            } else {
                sample = ft_raster_edge_entry(FT_BUFFER_A, offset);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8),
                    blend);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            ++offset;
            rows++;
        }
        offset = 0;
        second_rows = 0;
        while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->row_count) {
            blend = ft_raster_edge_entry(FT_BUFFER_B, rows);
            x = blend->x;
            if (FT_CLIP_LEFT > x) {
                sample = ft_raster_edge_entry(FT_BUFFER_C, offset);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->x - FT_CLIP_LEFT,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8));
            } else {
                sample = ft_raster_edge_entry(FT_BUFFER_C, offset);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->x - x - 1,
                    (sample->sample & 0xFFFFu) + ((uint32_t)sample->source_coordinate << 24),
                    (uint32_t)(sample->source_coordinate >> 8),
                    blend);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            rows++;
            ++offset;
            second_rows++;
        }
    }
}
#undef FT_V0_X
#undef FT_V0_Y
#undef FT_V1_X
#undef FT_V1_Y
#undef FT_V2_X
#undef FT_V2_Y
#undef FT_V0_A
#undef FT_V0_B
#undef FT_V1_A
#undef FT_V1_B
#undef FT_V2_A
#undef FT_V2_B
#undef FT_SAMPLE_DELTA_A
#undef FT_SAMPLE_DELTA_B
#undef FT_SAMPLE_SOURCE
#undef FT_FRAMEBUFFER_CURSOR
#undef FT_MIN_X
#undef FT_MAX_X
#undef FT_BUFFER_A
#undef FT_BUFFER_B
#undef FT_BUFFER_C
#undef FT_VIEW_TOP
#undef FT_VIEW_BOTTOM
#undef FT_VIEW_LEFT
#undef FT_VIEW_RIGHT
#undef FT_PITCH
#undef FT_FRAMEBUFFER
#undef FT_EDGE_X0
#undef FT_EDGE_Y0
#undef FT_EDGE_X1
#undef FT_EDGE_Y1
#undef FT_EDGE_A0
#undef FT_EDGE_B0
#undef FT_EDGE_A1
#undef FT_EDGE_B1
#undef FT_CLIP_LEFT
#undef FT_EDGE_ROW


/* Origine : 0x0045D8D0 ComputeRasterEdgeSlopeQ8. */
/** @brief Pente d'une arête en virgule fixe 8 bits (0x0045D8D0) (voir software_lookup_rasterization.h). */
int32_t ft_render_compute_raster_edge_slope_q8(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1)
{
    if (y1 == y0) {
        if (x1 < x0) {
            return (int32_t)0x80010000u;
        }
        return (int32_t)0x7FFF0000u;
    }

    return ((x0 - x1) << 8) / (y0 - y1);
}
