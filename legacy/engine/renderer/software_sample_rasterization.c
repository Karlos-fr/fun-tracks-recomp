/* Audit 2026-10-17: reconstructed bodies 0x0045D910-0x0045E734 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Canonical software sample rasterization routines.
 * Reconstructed grouping; original object boundary remains unproven.
 * Compiler profile: MSVC 4.2 /O2. */
#include "renderer/software_sample_rasterization.h"


/* Origine : 0x0045D910 ConfigureSoftwareRasterizerSampling. */
void ft_render_configure_software_rasterizer_sampling(
    int32_t first_delta,
    int32_t second_delta,
    FtAddress32 source)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov eax, first_delta
        mov ebx, second_delta
        mov ecx, source
        call FtRuntimeConfigureSoftwareRasterizerSamplingKernel
        mov esi, esi
        mov edi, edi
    }

}
#undef FT_RASTERIZER_LOOKUP_CARRY
#undef FT_RASTERIZER_LOOKUP_STEP
#undef FT_RASTERIZER_LOOKUP_SOURCE
#undef FT_RASTERIZER_LOOKUP_TABLE
#undef FT_RASTERIZER_SAMPLE_CARRY
#undef FT_RASTERIZER_SAMPLE_STEP
#undef FT_RASTERIZER_SAMPLE_SOURCE


/* Origine : 0x0045D930 DrawSoftwareRasterizerBlendedSampleSpan. */
void ft_render_draw_software_rasterizer_blended_sample_span(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    FtAddress32 blend_edge_state)
{

    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, sampling_accumulator
        mov ebx, source_coordinate
        mov eax, blend_edge_state
        call DrawSoftwareRasterizerBlendedSampleSpanRegisterKernel
    }

}


/* Origine : 0x0045D950 DrawSoftwareRasterizerSampleSpan. */
void ft_render_draw_software_rasterizer_sample_span(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate)
{

    __asm {
        mov edi, destination
        mov esi, pixel_count
        mov ecx, sampling_accumulator
        mov ebx, source_coordinate
        call DrawSoftwareRasterizerSampleSpanRegisterKernel
    }

}

#define FT_RENDERER_SCRATCH_STATE_ALT g_FtRendererScratchStateByOffset51AA50
#define FT_RENDERER_SCRATCH_INITIALIZED_ALT g_FtRendererScratchInitializedByOffset4BACE0
#define FT_RENDERER_SCRATCH_BUFFER_ALT_A g_FtRendererScratchBufferByOffset51AA5C
#define FT_RENDERER_SCRATCH_BUFFER_ALT_B g_FtRendererScratchBufferByOffset51AA60
#define FT_RENDERER_SCRATCH_BUFFER_ALT_C g_FtRendererScratchBufferByOffset51AA64

// FUNCTION: FUNWIN 0x0045D970
void InitializeRendererScratchBuffersByOffset51AA5C(void)
{
    FT_RENDERER_SCRATCH_STATE_ALT = 0;

    if (FT_RENDERER_SCRATCH_INITIALIZED_ALT == 0) {
        FT_RENDERER_SCRATCH_BUFFER_ALT_A = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_ALT_B = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_BUFFER_ALT_C = malloc(0x20D8u);
        FT_RENDERER_SCRATCH_INITIALIZED_ALT = 1;
    }
}
#undef FT_RENDERER_SCRATCH_STATE
#undef FT_RENDERER_SCRATCH_INITIALIZED
#undef FT_RENDERER_SCRATCH_BUFFER_A
#undef FT_RENDERER_SCRATCH_BUFFER_B
#undef FT_RENDERER_SCRATCH_BUFFER_C
#undef FT_RENDERER_SCRATCH_STATE_ALT
#undef FT_RENDERER_SCRATCH_INITIALIZED_ALT
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_A
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_B
#undef FT_RENDERER_SCRATCH_BUFFER_ALT_C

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
#define FT_EDGE_X0 (g_render_raster_sample_edge_x0[0])
#define FT_EDGE_Y0 (g_render_raster_sample_edge_x0[1])
#define FT_EDGE_X1 (g_render_raster_sample_edge_x0[2])
#define FT_EDGE_Y1 (g_render_raster_sample_edge_x0[3])
#define FT_EDGE_A0 (g_render_raster_sample_edge_x0[4])
#define FT_EDGE_B0 (g_render_raster_sample_edge_x0[5])
#define FT_EDGE_A1 (g_render_raster_sample_edge_x0[6])
#define FT_EDGE_B1 (g_render_raster_sample_edge_x0[7])
#define FT_SAMPLE_SOURCE g_render_raster_sample_triangle_source
#define FT_FRAMEBUFFER_CURSOR g_render_raster_sample_framebuffer_cursor
#define FT_MIN_X g_render_raster_sample_minimum_x
#define FT_MAX_X g_render_raster_sample_maximum_x
#define FT_BUFFER_A g_FtRendererScratchBufferByOffset51AA5C
#define FT_BUFFER_B g_FtRendererScratchBufferByOffset51AA60
#define FT_BUFFER_C g_FtRendererScratchBufferByOffset51AA64
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_FRAMEBUFFER g_render_mirror_buffer
static __inline void FtRunRasterSampleEdgeKernelC00A_0045D9D0(void)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA5C
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }

}

static __inline void FtRunRasterSampleEdgeKernelC40A_0045D9D0(void)
{

    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA5C
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }

}

static __inline void FtRunRasterSampleEdgeKernelC00B_0045D9D0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA60
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC40B_0045D9D0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA60
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC00C_0045D9D0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA64
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC00Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterSampleEdgeKernelC40C_0045D9D0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA64
        mov esi, offset g_render_raster_sample_edge_x0
        call FtRuntimeRasterSampleEdgeC40Kernel
        mov edi, edi
    }
}

static __inline void FtBeginRasterSampleTriangle_0045D9D0(void)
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
/* Origine : 0x0045D9D0 RasterizeSoftwareSampleTriangle. */
void ft_render_rasterize_software_sample_triangle(
    const FtRasterSampleTriangle *triangle)
{
    long swap_x;
    int rows;
    long offset;
    long carried_offset;
    long x;
    long second_rows;
    FtRasterSampleEdgeEntry *blend;
    long short_slope;
    FtRasterSampleEdgeEntry *sample;
    long coordinate;
    long min_x;
    long long_slope;
    long swap_y;
    long swap_a;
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

    if (FT_V0_X > FT_V1_X) {
        min_x = FT_V1_X;
        FT_MAX_X = FT_V0_X;
    } else {
        FT_MAX_X = FT_V1_X;
        min_x = FT_V0_X;
    }
    FT_MIN_X = min_x;
    if (FT_MAX_X < FT_V2_X) {
        FT_MAX_X = FT_V2_X;
    } else if (FT_V2_X < FT_MIN_X) {
        FT_MIN_X = FT_V2_X;
    }

    if (FT_V0_Y > FT_V2_Y) {
        swap_y = FT_V0_Y;
        FT_V0_Y = FT_V2_Y;
        FT_V2_Y = swap_y;
        swap_x = FT_V0_X;
        FT_V0_X = FT_V2_X;
        FT_V2_X = swap_x;
        swap_b = FT_V0_B;
        FT_V0_B = FT_V2_B;
        FT_V2_B = swap_b;
        swap_a = FT_V0_A;
        FT_V0_A = FT_V2_A;
        FT_V2_A = swap_a;
    }
    if (FT_V0_Y > FT_V1_Y) {
        swap_y = FT_V0_Y;
        FT_V0_Y = FT_V1_Y;
        FT_V1_Y = swap_y;
        swap_x = FT_V0_X;
        FT_V0_X = FT_V1_X;
        FT_V1_X = swap_x;
        swap_b = FT_V0_B;
        FT_V0_B = FT_V1_B;
        FT_V1_B = swap_b;
        swap_a = FT_V0_A;
        FT_V0_A = FT_V1_A;
        FT_V1_A = swap_a;
    } else if (FT_V2_Y < FT_V1_Y) {
        swap_y = FT_V1_Y;
        FT_V1_Y = FT_V2_Y;
        FT_V2_Y = swap_y;
        swap_x = FT_V1_X;
        FT_V1_X = FT_V2_X;
        FT_V2_X = swap_x;
        swap_b = FT_V1_B;
        FT_V1_B = FT_V2_B;
        FT_V2_B = swap_b;
        swap_a = FT_V1_A;
        FT_V1_A = FT_V2_A;
        FT_V2_A = swap_a;
    }

    if ((long)FT_VIEW_TOP > FT_V0_Y) {
        ft_render_rasterize_clipped_software_sample_triangle(triangle);
        return;
    }
    if ((long)FT_VIEW_BOTTOM < FT_V2_Y) {
        ft_render_rasterize_clipped_software_sample_triangle(triangle);
        return;
    }
    if ((long)FT_VIEW_RIGHT < FT_MAX_X) {
        ft_render_rasterize_clipped_software_sample_triangle(triangle);
        return;
    }
    if (FT_MIN_X < (long)FT_VIEW_LEFT) {
        ft_render_rasterize_clipped_software_sample_triangle(triangle);
        return;
    }

    FtBeginRasterSampleTriangle_0045D9D0();
    ft_render_configure_software_rasterizer_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE);
    long_slope = ft_render_compute_raster_sample_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_sample_edge_slope_q8(
        FT_V0_X, FT_V0_Y, FT_V1_X, FT_V1_Y);

    /* The first edge state stores Y before X in the original. */
    FT_EDGE_Y0 = FT_V0_Y;
    FT_EDGE_X0 = FT_V0_X;
    FT_EDGE_X1 = FT_V1_X;
    FT_EDGE_Y1 = FT_V1_Y;
    FT_EDGE_A0 = FT_V0_A;
    FT_EDGE_B0 = FT_V0_B;
    FT_EDGE_A1 = FT_V1_A;
    FT_EDGE_B1 = FT_V1_B;
    // W12 PHASE: branche d'orientation gauche/droite BEGIN
    if (short_slope < long_slope) {
        FtRunRasterSampleEdgeKernelC40A_0045D9D0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC00B_0045D9D0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC40C_0045D9D0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row_00 * FT_PITCH;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_A + rows * 12 + 8);
            sample = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + rows * 12 + 8);
            x = blend->x_08;
            coordinate = sample->source_coordinate_04;
            ft_render_draw_software_rasterizer_blended_sample_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x_08 - x - 1,
                (sample->sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8), (FtAddress32)blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            rows++;
        }
        second_rows = 0;
        while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04) {
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_C + second_rows * 12 + 8);
            sample = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + rows * 12 + 8);
            x = blend->x_08;
            coordinate = sample->source_coordinate_04;
            ft_render_draw_software_rasterizer_blended_sample_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x_08 - x - 1,
                (sample->sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8), (FtAddress32)blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            rows++;
            second_rows++;
        }
    } else {
        FtRunRasterSampleEdgeKernelC00A_0045D9D0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC40B_0045D9D0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterSampleEdgeKernelC00C_0045D9D0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row_00 * FT_PITCH;
        offset = 0;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + offset + 8);
            sample = (FtRasterSampleEdgeEntry *)(FT_BUFFER_A + offset + 8);
            x = blend->x_08;
            coordinate = sample->source_coordinate_04;
            ft_render_draw_software_rasterizer_blended_sample_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x_08 - x - 1,
                (sample->sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8), (FtAddress32)blend);
            FT_FRAMEBUFFER_CURSOR += FT_PITCH;
            offset += 12;
            rows++;
        }
        offset = 0;
        second_rows = 0;
        while (second_rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_C)->count_04) {
            blend = (FtRasterSampleEdgeEntry *)(FT_BUFFER_B + rows * 12 + 8);
            sample = (FtRasterSampleEdgeEntry *)(FT_BUFFER_C + offset + 8);
            x = blend->x_08;
            coordinate = sample->source_coordinate_04;
            ft_render_draw_software_rasterizer_blended_sample_span(
                FT_FRAMEBUFFER_CURSOR + x + 1,
                sample->x_08 - x - 1,
                (sample->sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                (unsigned long)(coordinate >> 8), (FtAddress32)blend);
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
#undef FT_EDGE_X0
#undef FT_EDGE_Y0
#undef FT_EDGE_X1
#undef FT_EDGE_Y1
#undef FT_EDGE_A0
#undef FT_EDGE_B0
#undef FT_EDGE_A1
#undef FT_EDGE_B1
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
#define FT_SAMPLE_SOURCE g_render_raster_sample_triangle_source
#define FT_FRAMEBUFFER_CURSOR g_render_raster_sample_framebuffer_cursor
#define FT_MIN_X g_render_raster_sample_minimum_x
#define FT_MAX_X g_render_raster_sample_maximum_x
#define FT_BUFFER_B g_FtRendererScratchBufferByOffset51AA60
#define FT_BUFFER_C g_FtRendererScratchBufferByOffset51AA64
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_CLIP_LEFT ((long)g_render_mirror_viewport_left)
static __inline void FtRunRasterLookupEdgeKernel7FA0A_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA5C
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel7FA0B_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA60
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel7FA0C_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA64
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge7FA0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0A_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA5C
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0B_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA60
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtRunRasterLookupEdgeKernel80C0C_0045E0E0(void)
{
    /* Recomp (étape 3) : le noyau appelé peut écraser EBX, ESI et EDI sans les rendre. Les
     * nommer dans le bloc (instructions sans effet) dit au compilateur qu'ils changent : il n'y
     * garde plus de variable pendant l'appel. Les valeurs ne changent pas (des noyaux se passent
     * des registres d'un bloc au suivant). */
    __asm {
        mov ebx, g_FtRendererScratchBufferByOffset51AA64
        mov esi, offset g_FtObservedAbsoluteData_0051AA80
        call FtRuntimeRasterLookupEdge80C0Kernel
        mov edi, edi
    }
}

static __inline void FtBeginRasterSampleTriangle_0045E0E0(void)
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
/* Origine : 0x0045E0E0 RasterizeClippedSoftwareSampleTriangle. */
#undef FT_BUFFER_A
#define FT_BUFFER_A g_FtRendererScratchBufferByOffset51AA5C
#undef FT_EDGE_X0
#define FT_EDGE_X0 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 0))
#undef FT_EDGE_Y0
#define FT_EDGE_Y0 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 4))
#undef FT_EDGE_X1
#define FT_EDGE_X1 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 8))
#undef FT_EDGE_Y1
#define FT_EDGE_Y1 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 12))
#undef FT_EDGE_A0
#define FT_EDGE_A0 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 16))
#undef FT_EDGE_B0
#define FT_EDGE_B0 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 20))
#undef FT_EDGE_A1
#define FT_EDGE_A1 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 24))
#undef FT_EDGE_B1
#define FT_EDGE_B1 (*(long *)(g_FtObservedAbsoluteData_0051AA80 + 28))
void __cdecl ft_render_rasterize_clipped_software_sample_triangle(const FtRasterSampleTriangle *triangle)
{
    int short_slope;
    /* Byte offsets retain the original 32-bit address arithmetic. */
    unsigned long offset;
    long rows;
    long x;
    FtRasterSampleEdgeBuffer *blend;
    long second_rows;
    FtRasterSampleEdgeBuffer *sample;
    int long_slope;
    long coordinate;
    unsigned int carried_offset;

    if (FT_V2_Y < (long)FT_VIEW_TOP) return;
    if (FT_V0_Y > (long)FT_VIEW_BOTTOM) return;
    if (FT_MIN_X > (long)FT_VIEW_RIGHT) return;
    if ((long)FT_VIEW_LEFT > FT_MAX_X) return;

    (void)triangle;
    FtBeginRasterSampleTriangle_0045E0E0();
    ft_render_configure_software_rasterizer_sampling(
        FT_SAMPLE_DELTA_B, FT_SAMPLE_DELTA_A, FT_SAMPLE_SOURCE);
    long_slope = ft_render_compute_raster_sample_edge_slope_q8(
        FT_V1_X, FT_V1_Y, FT_V2_X, FT_V2_Y);
    short_slope = ft_render_compute_raster_sample_edge_slope_q8(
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
        FtRunRasterLookupEdgeKernel80C0A_0045E0E0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel7FA0B_0045E0E0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel80C0C_0045E0E0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->first_row_00 * FT_PITCH;
        /* Row indexes are scaled here; the compiler strength-reduces them. */
        for (rows = 0; rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04; rows++) {
            blend = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_A + (rows * 12));
            x = blend->entries_08[0].x_08;
            /* Each branch rereads the sample buffer pointer, as in the original. */
            if (FT_CLIP_LEFT > x) {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (rows * 12));
                ft_render_draw_software_rasterizer_sample_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (rows * 12));
                ft_render_draw_software_rasterizer_blended_sample_span(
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
            blend = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_C + (second_rows * 12));
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (rows * 12));
                /* This coordinate has its own lifetime in the second plain span;
                 * MSVC keeps the sample pointer in ECX and its coordinate in EDX. */
                coordinate = sample->entries_08[0].source_coordinate_04;
                ft_render_draw_software_rasterizer_sample_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)coordinate << 24),
                    (unsigned long)(coordinate >> 8));
            } else {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (rows * 12));
                ft_render_draw_software_rasterizer_blended_sample_span(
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
        FtRunRasterLookupEdgeKernel7FA0A_0045E0E0();
        FT_EDGE_X0 = FT_V0_X;
        FT_EDGE_Y0 = FT_V0_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V0_A;
        FT_EDGE_B0 = FT_V0_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel80C0B_0045E0E0();
        FT_EDGE_X0 = FT_V1_X;
        FT_EDGE_Y0 = FT_V1_Y;
        FT_EDGE_X1 = FT_V2_X;
        FT_EDGE_Y1 = FT_V2_Y;
        FT_EDGE_A0 = FT_V1_A;
        FT_EDGE_B0 = FT_V1_B;
        FT_EDGE_A1 = FT_V2_A;
        FT_EDGE_B1 = FT_V2_B;
        FtRunRasterLookupEdgeKernel7FA0C_0045E0E0();
        FT_FRAMEBUFFER_CURSOR += ((FtRasterSampleEdgeBuffer *)FT_BUFFER_B)->first_row_00 * FT_PITCH;
        /* This branch keeps explicit byte offsets: the original zeroes both
         * counters before the first loop guard. */
        offset = 0;
        rows = 0;
        while (rows < ((FtRasterSampleEdgeBuffer *)FT_BUFFER_A)->count_04) {
            blend = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (offset));
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_A + (offset));
                ft_render_draw_software_rasterizer_sample_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_A + (offset));
                ft_render_draw_software_rasterizer_blended_sample_span(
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
            blend = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_B + (rows * 12));
            x = blend->entries_08[0].x_08;
            if (FT_CLIP_LEFT > x) {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_C + (offset));
                ft_render_draw_software_rasterizer_sample_span(
                    FT_FRAMEBUFFER_CURSOR + FT_CLIP_LEFT,
                    sample->entries_08[0].x_08 - FT_CLIP_LEFT,
                    (sample->entries_08[0].sample_00 & 0xFFFFu) + ((unsigned long)sample->entries_08[0].source_coordinate_04 << 24),
                    (unsigned long)(sample->entries_08[0].source_coordinate_04 >> 8));
            } else {
                sample = (FtRasterSampleEdgeBuffer *)(FT_BUFFER_C + (offset));
                ft_render_draw_software_rasterizer_blended_sample_span(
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

/* Origine : 0x0045E700 ComputeRasterSampleEdgeSlopeQ8. */
long ft_render_compute_raster_sample_edge_slope_q8(long x0,long y0,long x1,long y1)
{
    if (y1 == y0) {
        if (x0 > x1) return (long)0x80010000u;
        return (long)0x7FFF0000u;
    }
    return ((x0-x1)<<8)/(y0-y1);
}
// GLOBAL: FUNWIN 0x004BACE0
long g_FtRendererScratchInitializedByOffset4BACE0 = 0;
