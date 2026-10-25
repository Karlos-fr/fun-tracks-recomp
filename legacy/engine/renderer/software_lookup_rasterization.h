#ifndef FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H
#define FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H

#include "base_types.h"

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

void InitializeRendererScratchBuffersByOffset51A9D8(void);

extern void FtRuntimeConfigureSoftwareRasterizerLookupSamplingKernel(void);

extern void DrawSoftwareRasterizerBlendedSpanRegisterKernel(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate,
    FtAddress32 blend_edge_state);

extern void DrawSoftwareRasterizerLookupSpanRegisterKernel(
    FtAddress32 destination,
    long pixel_count,
    unsigned long lookup_accumulator,
    unsigned long source_coordinate);

extern FtAddress32 malloc(unsigned long size);

extern long g_FtRendererScratchStateByOffset51A9CC;

extern long g_FtRendererScratchInitializedByOffset4BACDC;

extern FtAddress32 g_FtRendererScratchBufferByOffset51A9D8;

extern FtAddress32 g_FtRendererScratchBufferByOffset51A9DC;

extern FtAddress32 g_FtRendererScratchBufferByOffset51A9E0;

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

typedef struct FtRasterSampleEdgeEntry {
    uint32_t sample_00;
    int32_t source_coordinate_04;
    int32_t x_08;
} FtRasterSampleEdgeEntry;

typedef struct FtRasterSampleEdgeBuffer {
    int32_t first_row_00;
    int32_t count_04;
    FtRasterSampleEdgeEntry entries_08[1];
} FtRasterSampleEdgeBuffer;

extern void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle);

extern long __cdecl ft_render_compute_raster_edge_slope_q8(long x0,long y0,long x1,long y1);

extern void __cdecl ft_render_configure_software_rasterizer_lookup_sampling(long first_delta,long second_delta,FtAddress32 source,FtAddress32 lookup_table);

extern void __cdecl ft_render_draw_software_rasterizer_blended_span(FtAddress32 destination,long pixel_count,unsigned long lookup_accumulator,unsigned long source_coordinate,FtAddress32 blend_edge_state);

extern void __cdecl FtRuntimeRasterSampleBeginKernel(void);

extern void __cdecl FtRuntimeRasterSampleEdgeC00Kernel(void);

extern void __cdecl FtRuntimeRasterSampleEdgeC40Kernel(void);

extern int32_t g_FtRasterSampleVertex1X;

extern int32_t g_FtRasterSampleVertex1Y;

extern int32_t g_FtRasterSampleVertex0X;

extern int32_t g_FtRasterSampleVertex2Y;

extern long g_FtObservedAbsoluteData_0051A9F8;

extern int32_t g_FtRasterSampleVertex0Y;

extern int32_t g_FtRasterSampleVertex0A;

extern int32_t g_FtRasterSampleVertex0B;

extern int32_t g_FtRasterSampleVertex1A;

extern int32_t g_FtRasterSampleVertex1B;

extern int32_t g_FtRasterSampleVertex2A;

extern int32_t g_FtRasterSampleVertex2B;

extern int32_t g_FtRasterSampleDeltaA;

extern int32_t g_FtRasterSampleDeltaB;

extern unsigned long g_FtObservedAbsoluteData_0051A9C4;

extern int32_t g_FtRasterSampleVertex2X;

extern unsigned char g_FtObservedAbsoluteData_0051A9D0[];

extern uint32_t g_FtRendererMirrorViewportTopFixed8;

extern uint32_t g_FtRendererMirrorViewportBottomFixed8;

extern uint32_t g_FtRendererMirrorViewportLeftFixed8;

extern uint32_t g_FtRendererMirrorViewportRightFixed8;

extern uint32_t g_FtRendererMirrorPitch;

extern FtAddress32 g_FtRendererMirrorBuffer;

extern unsigned char g_FtObservedAbsoluteData_0051A9A0[];

void ft_render_rasterize_software_triangle_lookup(
    const FtRasterLookupTriangle *triangle);

extern void __cdecl FtRuntimeRasterLookupEdge7FA0Kernel(void);

extern void __cdecl FtRuntimeRasterLookupEdge80C0Kernel(void);

extern unsigned char g_FtObservedAbsoluteData_0051AA00[];

extern int32_t g_FtRendererMirrorViewportLeft;

extern void __cdecl ft_render_draw_software_rasterizer_lookup_span(FtAddress32 destination,long pixel_count,unsigned long lookup_accumulator,unsigned long source_coordinate);

void __cdecl ft_render_rasterize_clipped_software_triangle_lookup(const FtRasterLookupTriangle *triangle);

int32_t ft_render_compute_raster_edge_slope_q8(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1);

#endif /* FUNTRACKS_SOFTWARE_LOOKUP_RASTERIZATION_H */
