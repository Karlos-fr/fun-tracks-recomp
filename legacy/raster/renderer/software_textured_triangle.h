#ifndef FUNTRACKS_SOFTWARE_TEXTURED_TRIANGLE_H
#define FUNTRACKS_SOFTWARE_TEXTURED_TRIANGLE_H

#include "base_types.h"
#include "renderer/software_rasterizer_buffers.h"

/* Clip rectangle of the software renderer, 16.16 fixed point. */
extern long g_FtRendererClipMinimumXFixed;
extern long g_FtRendererClipMinimumYFixed;
extern long g_FtRendererClipMaximumXFixed;
extern long g_FtRendererClipMaximumYFixed;
/** Octets d'une ligne du tampon d'image du rasteriseur (données du module assembleur). */
extern long g_raster_framebuffer_pitch;

/* Words of the rasterizer assembler modules (public labels there). */
extern long FtKernelAddress_005C4324;
extern long FtKernelAddress_005C42B0;
extern long FtKernelAddress_005C4300;
extern long FtKernelAddress_005C4320;
extern long FtKernelAddress_005C42E4;
extern long FtKernelAddress_005C42C0[8];
extern long FtKernelAddress_005C42E0;
/** Adresse du tampon d'image du rasteriseur. */
extern long g_raster_framebuffer;
/*
 * Triangle texturé en cours, dans l'espace de travail des noyaux (données du module assembleur) :
 * sommets a, b, c (a en haut), coordonnées de texture sur 14 bits multipliées par 4, texture, et
 * largeur signée du triangle à la ligne du sommet du milieu (calculée par le noyau de préparation).
 */
extern long g_raster_triangle_a_x;
extern long g_raster_triangle_a_y;
extern long g_raster_triangle_b_x;
extern long g_raster_triangle_b_y;
extern long g_raster_triangle_c_x;
extern long g_raster_triangle_c_y;
extern long g_raster_triangle_a_u;
extern long g_raster_triangle_a_v;
extern long g_raster_triangle_b_u;
extern long g_raster_triangle_b_v;
extern long g_raster_triangle_c_u;
extern long g_raster_triangle_c_v;
extern long g_raster_triangle_texture;
extern long g_raster_triangle_middle_span;

/* Register-ABI kernels of the assembler modules. */
extern void FtKernelAddress_005D7000(void);
extern void FtKernelAddress_005D7200(void);
extern void FtKernelAddress_005D7240(void);
extern void FtKernelAddress_005D7270(void);
extern void FtKernelAddress_005D7380(void);
/** Trace les lignes d'un demi-triangle texturé, de droite à gauche (ABI registres). */
extern void ft_raster_draw_textured_spans(void);

void ft_raster_initialize_textured_triangle_edge_rows(void);
void ft_raster_rasterize_textured_triangle(long *vertex);

#endif
