/**
 * @file software_rasterizer_sample_triangle.c
 * @brief Triangle échantillonné du rastériseur.
 */
#include "game/data/absolute_symbols.h"
#include "render/software/software_sample_rasterization.h"
#include "render/software/renderer.h"
#include "render/software/software_rasterizer_sample_triangle.h"


extern void ft_raster_begin_sample_triangle_kernel(void);
extern void ft_raster_walk_sampled_edge_kernel(void);
extern void ft_raster_walk_blend_edge_kernel(void);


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
/* Ces huit mots sont lus par les noyaux assembleur ; volatile garde chaque
 * écriture autour de leurs appels. */
#define FT_EDGE_X0 (*(volatile int32_t *)&g_render_raster_sample_edge_x0)
#define FT_EDGE_Y0 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[1])
#define FT_EDGE_X1 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[2])
#define FT_EDGE_Y1 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[3])
#define FT_EDGE_A0 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[4])
#define FT_EDGE_B0 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[5])
#define FT_EDGE_A1 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[6])
#define FT_EDGE_B1 (*(volatile int32_t *)&g_render_raster_sample_edge_x0[7])
#define FT_SAMPLE_SOURCE g_render_raster_sample_triangle_source
#define FT_FRAMEBUFFER_CURSOR g_render_raster_sample_framebuffer_cursor
#define FT_MIN_X g_render_raster_sample_minimum_x
#define FT_MAX_X g_render_raster_sample_maximum_x
#define FT_BUFFER_A g_render_sample_upper_edge
#define FT_BUFFER_B g_render_sample_long_edge
#define FT_BUFFER_C g_render_sample_lower_edge
#define FT_VIEW_TOP g_render_mirror_viewport_top_fixed8
#define FT_VIEW_BOTTOM g_render_mirror_viewport_bottom_fixed8
#define FT_VIEW_LEFT g_render_mirror_viewport_left_fixed8
#define FT_VIEW_RIGHT g_render_mirror_viewport_right_fixed8
#define FT_PITCH g_render_mirror_pitch
#define FT_FRAMEBUFFER g_render_mirror_buffer


/* Noyaux d'arête : EBX tampon de sortie, ESI état de l'arête (huit mots à partir de 0x0051AA28). */




#if defined(_MSC_VER) && defined(_M_IX86)







#else




#endif








/* Bloc d'arête lu par les noyaux par un seul pointeur : x0, y0, x1, y1, a0, b0, a1, b1. */
/* Origine : 0x0051AA28 g_FtRasterSampleEdgeX0. */
int32_t g_render_raster_sample_edge_x0[8];
/* Origine : 0x0051AA48 g_FtRasterSampleTriangleSource. */
uint8_t *g_render_raster_sample_triangle_source;
/* Origine : 0x0051AA54 g_FtRasterSampleFramebufferCursor. */
uint8_t *g_render_raster_sample_framebuffer_cursor;
/* Origine : 0x0051AA58 g_FtRasterSampleMinimumX. */
int32_t g_render_raster_sample_minimum_x;
/* Origine : 0x0051AA78 g_FtRasterSampleMaximumX. */
int32_t g_render_raster_sample_maximum_x;

/* In the .data of raster_code_section_data_asm (0x004BADA4). */
extern int32_t g_render_raster_unread_word_a;
/* In the .data of raster_code_section_data_asm (0x004BADA8). */
extern int32_t g_render_raster_unread_word_b;
