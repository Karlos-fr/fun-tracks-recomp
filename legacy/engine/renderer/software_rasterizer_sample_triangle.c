#include "reconstruction/absolute_symbols.h"
#include "renderer/renderer.h"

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

extern void ft_render_configure_software_rasterizer_sampling(
    int32_t first_delta,
    int32_t second_delta,
    FtAddress32 source);
extern void ft_render_draw_software_rasterizer_blended_sample_span(
    FtAddress32 destination,
    int32_t pixel_count,
    uint32_t sampling_accumulator,
    uint32_t source_coordinate,
    FtAddress32 blend_edge_state);
extern int32_t ft_render_compute_raster_sample_edge_slope_q8(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1);
extern void ft_render_rasterize_clipped_software_sample_triangle(
    const FtRasterSampleTriangle *triangle);
extern int32_t g_render_raster_sample_edge_x0[8];
extern void FtRuntimeRasterSampleBeginKernel(void);
extern void FtRuntimeRasterSampleEdgeC00Kernel(void);
extern void FtRuntimeRasterSampleEdgeC40Kernel(void);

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
extern int32_t g_render_raster_sample_edge_x0[8];
extern FtAddress32 g_render_raster_sample_triangle_source;
extern FtAddress32 g_render_raster_sample_framebuffer_cursor;
extern int32_t g_render_raster_sample_minimum_x;
extern int32_t g_render_raster_sample_maximum_x;
extern uint32_t g_render_mirror_viewport_top_fixed8;
extern uint32_t g_render_mirror_viewport_bottom_fixed8;
extern uint32_t g_render_mirror_viewport_left_fixed8;
extern uint32_t g_render_mirror_viewport_right_fixed8;
extern uint32_t g_render_mirror_pitch;
extern FtAddress32 g_render_mirror_buffer;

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
/* These eight words are consumed by the runtime ASM kernels.
 * Volatile preserves every store across their register-ABI calls. */
#define FT_EDGE_X0 (*(volatile long *)&g_render_raster_sample_edge_x0)
#define FT_EDGE_Y0 (*(volatile long *)&g_render_raster_sample_edge_x0[1])
#define FT_EDGE_X1 (*(volatile long *)&g_render_raster_sample_edge_x0[2])
#define FT_EDGE_Y1 (*(volatile long *)&g_render_raster_sample_edge_x0[3])
#define FT_EDGE_A0 (*(volatile long *)&g_render_raster_sample_edge_x0[4])
#define FT_EDGE_B0 (*(volatile long *)&g_render_raster_sample_edge_x0[5])
#define FT_EDGE_A1 (*(volatile long *)&g_render_raster_sample_edge_x0[6])
#define FT_EDGE_B1 (*(volatile long *)&g_render_raster_sample_edge_x0[7])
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


/*
 * The three targets below are raster edge kernels generated into the fixed
 * renderer code arena at runtime.  Their complete callsites prove the same
 * register ABI: EBX is an output buffer and ESI is the eight-DWORD edge state
 * beginning at 0x0051AA28.  No calculation is performed in assembly here.
 */




#if defined(_MSC_VER) && defined(_M_IX86)







#else




#endif



/* Canonical routine moved to the renderer compilation unit. */
/*
 * Sorts the three vertices, prepares the three sample edges and draws spans.
 * Parameters: triangle, three screen vertices and their sampling values.
 * Returns: nothing; clipped triangles use the separate clipping routine.
 */


/* Triangle bodies are owned by software_sample_rasterization.c. */

/*
 * Runtime kernels generated into the original renderer code arena. Public
 * kernels keep their original byte bodies; direct calls to private helpers are
 * symbolic so the linker can relocate them safely.
 */
/* The standalone build links these routines from the original `code`
 * section, rebuilt as relocatable MASM in raster_code_section_5D7A80_asm.asm
 * (same names); these byte copies keep absolute original addresses. */

/* In the .data of raster_code_section_data_asm (0x004BAD6C). */
extern int32_t g_FtRasterSampleVertex0X;
/* In the .data of raster_code_section_data_asm (0x004BAD70). */
extern int32_t g_FtRasterSampleVertex0Y;
/* In the .data of raster_code_section_data_asm (0x004BAD74). */
extern int32_t g_FtRasterSampleVertex1X;
/* In the .data of raster_code_section_data_asm (0x004BAD78). */
extern int32_t g_FtRasterSampleVertex1Y;
/* In the .data of raster_code_section_data_asm (0x004BAD7C). */
extern int32_t g_FtRasterSampleVertex2X;
/* In the .data of raster_code_section_data_asm (0x004BAD80). */
extern int32_t g_FtRasterSampleVertex2Y;
/* In the .data of raster_code_section_data_asm (0x004BAD84). */
extern int32_t g_FtRasterSampleVertex0A;
/* In the .data of raster_code_section_data_asm (0x004BAD88). */
extern int32_t g_FtRasterSampleVertex0B;
/* In the .data of raster_code_section_data_asm (0x004BAD8C). */
extern int32_t g_FtRasterSampleVertex1A;
/* In the .data of raster_code_section_data_asm (0x004BAD90). */
extern int32_t g_FtRasterSampleVertex1B;
/* In the .data of raster_code_section_data_asm (0x004BAD94). */
extern int32_t g_FtRasterSampleVertex2A;
/* In the .data of raster_code_section_data_asm (0x004BAD98). */
extern int32_t g_FtRasterSampleVertex2B;
/* In the .data of raster_code_section_data_asm (0x004BAD9C). */
extern int32_t g_FtRasterSampleDeltaA;
/* In the .data of raster_code_section_data_asm (0x004BADA0). */
extern int32_t g_FtRasterSampleDeltaB;

/* Sample edge block read by the edge kernels through one pointer:
 * x0, y0, x1, y1, a0, b0, a1, b1. It keeps the name of its first word. */
/* Origine : 0x0051AA28 g_FtRasterSampleEdgeX0. */
int32_t g_render_raster_sample_edge_x0[8];
/* Origine : 0x0051AA48 g_FtRasterSampleTriangleSource. */
FtAddress32 g_render_raster_sample_triangle_source;
/* Origine : 0x0051AA54 g_FtRasterSampleFramebufferCursor. */
FtAddress32 g_render_raster_sample_framebuffer_cursor;
/* Origine : 0x0051AA58 g_FtRasterSampleMinimumX. */
int32_t g_render_raster_sample_minimum_x;
/* Origine : 0x0051AA78 g_FtRasterSampleMaximumX. */
int32_t g_render_raster_sample_maximum_x;

/* In the .data of raster_code_section_data_asm (0x004BADA4). */
extern long g_FtObservedAbsoluteData_004BADA4;
/* In the .data of raster_code_section_data_asm (0x004BADA8). */
extern long g_FtObservedAbsoluteData_004BADA8;
