/* Audit 2026-10-17: reconstructed bodies 0x0045CAC0-0x0045D904 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Canonical software lookup rasterization routines.
 * Seven routines in image order, 0x0045CAC0..0x0045D8D0: span helpers,
 * scratch setup, rasterizer, clipped body and edge slope. This mirrors the
 * sample rasterizer unit 0x0045D910..0x0045E700; the original object boundary
 * itself remains unproven. Compiler profile: MSVC 4.2 /O2. */
#include "renderer/software_lookup_rasterization.h"

// GLOBAL: FUNWIN 0x004BACDC
long g_FtRendererScratchInitializedByOffset4BACDC = 0;
// GLOBAL: FUNWIN 0x0051A9A0
uint8_t g_FtObservedAbsoluteData_0051A9A0[32];

// GLOBAL: FUNWIN 0x0051A9C4
unsigned long g_FtObservedAbsoluteData_0051A9C4;

// GLOBAL: FUNWIN 0x0051A9D0
uint8_t g_FtObservedAbsoluteData_0051A9D0[8];

// GLOBAL: FUNWIN 0x0051A9F8
long g_FtObservedAbsoluteData_0051A9F8;

// GLOBAL: FUNWIN 0x0051AA00
uint8_t g_FtObservedAbsoluteData_0051AA00[40];


#define FT_RENDERER_SCRATCH_STATE g_FtRendererScratchStateByOffset51A9CC
#define FT_RENDERER_SCRATCH_INITIALIZED     g_FtRendererScratchInitializedByOffset4BACDC
#define FT_RENDERER_SCRATCH_BUFFER_A g_FtRendererScratchBufferByOffset51A9D8
#define FT_RENDERER_SCRATCH_BUFFER_B g_FtRendererScratchBufferByOffset51A9DC
#define FT_RENDERER_SCRATCH_BUFFER_C g_FtRendererScratchBufferByOffset51A9E0

/* Origine : 0x0045CAC0 ConfigureSoftwareRasterizerLookupSampling. */
void ft_render_configure_software_rasterizer_lookup_sampling(
    long first_delta,
    long second_delta,
    FtAddress32 source,
    FtAddress32 lookup_table)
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
        call FtRuntimeConfigureSoftwareRasterizerLookupSamplingKernel
        mov esi, esi
        mov edi, edi
    }
#endif
}

/* Origine : 0x0045CAE0 DrawSoftwareRasterizerBlendedSpan. */
void ft_render_draw_software_rasterizer_blended_span(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate,
    FtAddress32 blend_edge_state)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, lookup_accumulator
        mov ebx, source_coordinate
        mov eax, blend_edge_state
        call DrawSoftwareRasterizerBlendedSpanRegisterKernel
    }
#else
    DrawSoftwareRasterizerBlendedSpanRegisterKernel(
        destination,
        pixel_count,
        lookup_accumulator,
        source_coordinate,
        blend_edge_state);
#endif
}

/* Origine : 0x0045CB00 DrawSoftwareRasterizerLookupSpan. */
void ft_render_draw_software_rasterizer_lookup_span(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate)
{
#if defined(_MSC_VER) && defined(_M_IX86)
    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, lookup_accumulator
        mov ebx, source_coordinate
        call DrawSoftwareRasterizerLookupSpanRegisterKernel
    }
#else
    DrawSoftwareRasterizerLookupSpanRegisterKernel(
        destination,
        pixel_count,
        lookup_accumulator,
        source_coordinate);
#endif
}

// FUNCTION: FUNWIN 0x0045cb20
void InitializeRendererScratchBuffersByOffset51A9D8(void)
{
    FT_RENDERER_SCRATCH_STATE = 0;

    if (FT_RENDERER_SCRATCH_INITIALIZED == 0) {
        FT_RENDERER_SCRATCH_BUFFER_A = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_B = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_C = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_INITIALIZED = 1;
    }
}

#define FT_V0_X g_FtRasterSampleVertex0X
#define FT_V0_Y g_FtRasterSampleVertex0Y
#define FT_V1_X g_FtRasterSampleVertex1X
#define FT_V1_Y g_FtRasterSampleVertex1Y
#define FT_V2_X g_FtRasterSampleVertex2X
#define FT_V2_Y g_FtRasterSampleVertex2Y
#define FT_V0_A g_FtRasterSampleVertex0A
#define FT_V0_B g_FtRasterSampleVertex0B
#define FT_V1_A g_FtRasterSampleVertex1A
#define FT_V1_B g_FtRasterSampleVertex1B
#define FT_V2_A g_FtRasterSampleVertex2A
#define FT_V2_B g_FtRasterSampleVertex2B
#define FT_SAMPLE_DELTA_A g_FtRasterSampleDeltaA
#define FT_SAMPLE_DELTA_B g_FtRasterSampleDeltaB
#define FT_SAMPLE_SOURCE (g_FtObservedAbsoluteData_0051A9C4)
#define FT_FRAMEBUFFER_CURSOR (*(unsigned long *)g_FtObservedAbsoluteData_0051A9D0)
#define FT_MIN_X (*(long *)(g_FtObservedAbsoluteData_0051A9D0 + 4))
#define FT_MAX_X (g_FtObservedAbsoluteData_0051A9F8)
#define FT_BUFFER_A g_FtRendererScratchBufferByOffset51A9D8
#define FT_BUFFER_B g_FtRendererScratchBufferByOffset51A9DC
#define FT_BUFFER_C g_FtRendererScratchBufferByOffset51A9E0
#define FT_VIEW_TOP g_FtRendererMirrorViewportTopFixed8
#define FT_VIEW_BOTTOM g_FtRendererMirrorViewportBottomFixed8
#define FT_VIEW_LEFT g_FtRendererMirrorViewportLeftFixed8
#define FT_VIEW_RIGHT g_FtRendererMirrorViewportRightFixed8
#define FT_PITCH g_FtRendererMirrorPitch
#define FT_FRAMEBUFFER g_FtRendererMirrorBuffer
#define FT_EDGE_X0 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 0))
#define FT_EDGE_Y0 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 4))
#define FT_EDGE_X1 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 8))
#define FT_EDGE_Y1 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 12))
#define FT_EDGE_A0 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 16))
#define FT_EDGE_B0 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 20))
#define FT_EDGE_A1 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 24))
#define FT_EDGE_B1 (*(long *)(g_FtObservedAbsoluteData_0051A9A0 + 28))
static __inline void FtRunRasterSampleEdgeKernelC00A_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9D8
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC00B_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9DC
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC00C_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9E0
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC40A_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9D8
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC40B_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9DC
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC40C_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9E0
        mov esi, offset g_FtObservedAbsoluteData_0051A9A0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }
}

static __inline void FtBeginRasterSampleTriangle_0045CB80(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call FtRuntimeRasterSampleBeginKernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }
}
/* Origine : 0x0045CB80 RasterizeSoftwareTriangleLookup. */
/*
 * Sort the shared triangle vertices, delegate viewport crossings, then prepare
 * lookup edges and draw the two span segments.
 * Parameters: triangle, screen coordinates, sampling words and lookup source.
 * Returns: nothing.
 */
/* Reload the shared A pointer after advancing the framebuffer, as in the
 * original. This view is local to the unclipped rasterizer phase. */
#undef FT_BUFFER_A
#define FT_BUFFER_A (*(FtAddress32 *)&g_FtRendererScratchBufferByOffset51A9D8)
void ft_render_rasterize_software_triangle_lookup(
    const FtRasterLookupTriangle *triangle)
{
    /* Local order preserves the closer MSVC 4.2 allocation in this unit. */
    FtRasterSampleEdgeEntry *blend;
    int x;
    int carried_offset;
    long long_slope;
    int offset;
    int second_rows;
    int rows;
    long swap_x;
    long swap_y;
    /* Sample points to a row header: its words are at +8/+12/+16.
     * Blend points directly to the entry passed to the span kernel. */
    FtRasterSampleEdgeBuffer *sample;
    long coordinate;
    int swap_a;
    long short_slope;
    long swap_b;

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

    /* Keep the two right-to-left exchanges and the final left-to-right
     * exchange: the saved Y and the B/X/A loads then match the original. */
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

    if ((long)FT_VIEW_TOP > FT_V0_Y) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if ((long)FT_VIEW_BOTTOM < FT_V2_Y) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if ((long)FT_VIEW_RIGHT < FT_MAX_X) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }
    if (FT_MIN_X < (long)FT_VIEW_LEFT) {
        ft_render_rasterize_clipped_software_triangle_lookup(triangle);
        return;
    }

    FtBeginRasterSampleTriangle_0045CB80();
    ft_render_configure_software_rasterizer_lookup_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE, triangle->lookup_38);
    long_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V1_X, FT_V1_Y);

    /* Duplicated ordinary first-edge stores let MSVC hoist the common state
     * after CMP and keep its flags live through the eight publications. */
    if (long_slope > short_slope) {
        *(long *)&FT_EDGE_X0 = FT_V0_X;
        *(long *)&FT_EDGE_Y0 = FT_V0_Y;
        *(long *)&FT_EDGE_X1 = FT_V1_X;
        *(long *)&FT_EDGE_Y1 = FT_V1_Y;
        *(long *)&FT_EDGE_A0 = FT_V0_A;
        *(long *)&FT_EDGE_B0 = FT_V0_B;
        *(long *)&FT_EDGE_A1 = FT_V1_A;
        *(long *)&FT_EDGE_B1 = FT_V1_B;
        FtRunRasterSampleEdgeKernelC40A_0045CB80();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC00B_0045CB80();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC40C_0045CB80();
        /* Original advances the framebuffer to its first row only once. */
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row_00 * FT_PITCH;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + rows * 12);
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_A + rows * 12 + 8);
            coordinate = sample->entries_08[0].source_coordinate_04;
            rows += 1;
            x = blend->x_08;
            ft_render_draw_software_rasterizer_blended_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->entries_08[0].x_08 - x - 1,
                (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8),
                (FtAddress32)blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* Continue at the rows actually processed by the first loop. */
        second_rows = 0;
        if (((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04 > 0) {
            carried_offset = rows * 12;
            offset = 0;
            do {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + carried_offset);
                blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_C + offset + 8);
                carried_offset += 12;
                second_rows++;
                x = blend->x_08;
                coordinate = sample->entries_08[0].source_coordinate_04;
                offset += 12;
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                    (unsigned long)(coordinate >> 8),
                    (FtAddress32)blend);
                FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            } while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04);
        }
    } else {
        *(long *)&FT_EDGE_X0 = FT_V0_X;
        *(long *)&FT_EDGE_Y0 = FT_V0_Y;
        *(long *)&FT_EDGE_X1 = FT_V1_X;
        *(long *)&FT_EDGE_Y1 = FT_V1_Y;
        *(long *)&FT_EDGE_A0 = FT_V0_A;
        *(long *)&FT_EDGE_B0 = FT_V0_B;
        *(long *)&FT_EDGE_A1 = FT_V1_A;
        *(long *)&FT_EDGE_B1 = FT_V1_B;
        FtRunRasterSampleEdgeKernelC00A_0045CB80();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC40B_0045CB80();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC00C_0045CB80();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row_00 * FT_PITCH;
        rows = 0;
        offset = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_A + offset);
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + offset + 8);
            offset += 12;
            coordinate = sample->entries_08[0].source_coordinate_04;
            rows += 1;
            x = blend->x_08;
            ft_render_draw_software_rasterizer_blended_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->entries_08[0].x_08 - x - 1,
                (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8),
                (FtAddress32)blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* Continue at the rows actually processed by the first loop. */
        second_rows = 0;
        if (((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04 > 0) {
            carried_offset = rows * 12;
            offset = 0;
            do {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_C + offset);
                blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + carried_offset + 8);
                offset += 12;
                carried_offset += 12;
                ++second_rows;
                coordinate = sample->entries_08[0].source_coordinate_04;
                x = blend->x_08;
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                    (unsigned long)(coordinate >> 8),
                    (FtAddress32)blend);
                FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            } while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04);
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

#define FT_V0_X g_FtRasterSampleVertex0X
#define FT_V0_Y g_FtRasterSampleVertex0Y
#define FT_V1_X g_FtRasterSampleVertex1X
#define FT_V1_Y g_FtRasterSampleVertex1Y
#define FT_V2_X g_FtRasterSampleVertex2X
#define FT_V2_Y g_FtRasterSampleVertex2Y
#define FT_V0_A g_FtRasterSampleVertex0A
#define FT_V0_B g_FtRasterSampleVertex0B
#define FT_V1_A g_FtRasterSampleVertex1A
#define FT_V1_B g_FtRasterSampleVertex1B
#define FT_V2_A g_FtRasterSampleVertex2A
#define FT_V2_B g_FtRasterSampleVertex2B
#define FT_SAMPLE_DELTA_A g_FtRasterSampleDeltaA
#define FT_SAMPLE_DELTA_B g_FtRasterSampleDeltaB
#define FT_SAMPLE_SOURCE (g_FtObservedAbsoluteData_0051A9C4)
#define FT_FRAMEBUFFER_CURSOR (*(unsigned long *)g_FtObservedAbsoluteData_0051A9D0)
#define FT_MIN_X (*(long *)(g_FtObservedAbsoluteData_0051A9D0 + 4))
#define FT_MAX_X (g_FtObservedAbsoluteData_0051A9F8)
#define FT_BUFFER_A (*(FtAddress32 *)&g_FtRendererScratchBufferByOffset51A9D8)
#define FT_BUFFER_B g_FtRendererScratchBufferByOffset51A9DC
#define FT_BUFFER_C g_FtRendererScratchBufferByOffset51A9E0
#define FT_VIEW_TOP g_FtRendererMirrorViewportTopFixed8
#define FT_VIEW_BOTTOM g_FtRendererMirrorViewportBottomFixed8
#define FT_VIEW_LEFT g_FtRendererMirrorViewportLeftFixed8
#define FT_VIEW_RIGHT g_FtRendererMirrorViewportRightFixed8
#define FT_PITCH g_FtRendererMirrorPitch
#define FT_FRAMEBUFFER g_FtRendererMirrorBuffer
#define FT_EDGE_X0 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 0))
#define FT_EDGE_Y0 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 4))
#define FT_EDGE_X1 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 8))
#define FT_EDGE_Y1 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 12))
#define FT_EDGE_A0 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 16))
#define FT_EDGE_B0 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 20))
#define FT_EDGE_A1 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 24))
#define FT_EDGE_B1 (*(long *)(g_FtObservedAbsoluteData_0051AA00 + 28))
#define FT_EDGE_ROW(buffer, byte_offset)  ((FtRasterSampleEdgeBuffer *)((buffer) + (byte_offset)))
#define FT_CLIP_LEFT ((long)g_FtRendererMirrorViewportLeft)
static __inline void FtRunRasterLookupEdgeKernel7FA0A_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9D8
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel7FA0B_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9DC
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel7FA0C_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9E0
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0A_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9D8
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0B_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9DC
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0C_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51A9E0
        mov esi, offset g_FtObservedAbsoluteData_0051AA00
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtBeginRasterSampleTriangle_0045D2A0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        call FtRuntimeRasterSampleBeginKernel
        mov ebx, ebx
        mov esi, esi
        mov edi, edi
    }
}

/* Origine : 0x0045D2A0 RasterizeClippedSoftwareTriangleLookup. */
/*
 * Rasterizes a lookup triangle that crosses the mirror viewport.
 *
 * Parameters:
 *   triangle: only lookup_38 is read; vertices come from the shared state
 *             sorted by 0x0045CB80.
 * Returns: nothing.
 */
void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle)
{
    long long_slope;
    long short_slope;
    /* offset before rows: measured register order in the else loops. */
    long offset;
    long rows;
    long second_rows;
    FtRasterSampleEdgeBuffer *blend;
    FtRasterSampleEdgeBuffer *sample;
    long x;

    if (FT_V2_Y < (long)FT_VIEW_TOP) return;
    if (FT_V0_Y > (long)FT_VIEW_BOTTOM) return;
    if (FT_MIN_X > (long)FT_VIEW_RIGHT) return;
    if (FT_MAX_X < (long)FT_VIEW_LEFT) return;

    FtBeginRasterSampleTriangle_0045D2A0();
    ft_render_configure_software_rasterizer_lookup_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE, triangle->lookup_38);
    long_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V1_X, FT_V1_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V1_X, FT_V1_Y);

    /* Both branches start with the same V0-V1 edge; MSVC hoists these stores
     * above the conditional jump, after the early slope CMP. */
    if (long_slope > short_slope) {
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V1_X;
        FT_EDGE_Y1 = FT_V1_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V1_A;
        FT_EDGE_B1 = FT_V1_B;
        FtRunRasterLookupEdgeKernel80C0A_0045D2A0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel7FA0B_0045D2A0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel80C0C_0045D2A0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row_00 * FT_PITCH;
        /* Row indexes are scaled here; the compiler strength-reduces them. */
        for (rows = 0; rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04; rows++) {
            blend = FT_EDGE_ROW(FT_BUFFER_A, rows * 12);
            x = blend->entries_08[0].x_08;
            /* Each branch rereads the sample buffer pointer, as in the original. */
            if (FT_CLIP_LEFT > x) {
                sample = FT_EDGE_ROW(FT_BUFFER_B, rows * 12);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = FT_EDGE_ROW(FT_BUFFER_B, rows * 12);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8),
                    (FtAddress32)blend->entries_08);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
        }
        /* The long edge continues at the rows actually processed above. */
        for (second_rows = 0; second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04; rows++, second_rows++) {
            blend = FT_EDGE_ROW(FT_BUFFER_C, second_rows * 12);
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = FT_EDGE_ROW(FT_BUFFER_B, rows * 12);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = FT_EDGE_ROW(FT_BUFFER_B, rows * 12);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8),
                    (FtAddress32)blend->entries_08);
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
        FtRunRasterLookupEdgeKernel7FA0A_0045D2A0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel80C0B_0045D2A0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel7FA0C_0045D2A0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row_00 * FT_PITCH;
        /* This branch keeps explicit byte offsets: the original zeroes both
         * counters before the first loop guard. */
        offset = 0;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            blend = FT_EDGE_ROW(FT_BUFFER_B, offset);
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = FT_EDGE_ROW(FT_BUFFER_A, offset);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = FT_EDGE_ROW(FT_BUFFER_A, offset);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8),
                    (FtAddress32)blend->entries_08);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            offset += 12;
            rows++;
        }
        offset = 0;
        second_rows = 0;
        while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04) {
            blend = FT_EDGE_ROW(FT_BUFFER_B, rows * 12);
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = FT_EDGE_ROW(FT_BUFFER_C, offset);
                ft_render_draw_software_rasterizer_lookup_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = FT_EDGE_ROW(FT_BUFFER_C, offset);
                ft_render_draw_software_rasterizer_blended_span(
                    FT_FRAMEBUFFER_CURSOR + x + 1,
                    sample->entries_08[0].x_08 - x - 1,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8),
                    (FtAddress32)blend->entries_08);
            }
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            rows++;
            offset += 12;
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
