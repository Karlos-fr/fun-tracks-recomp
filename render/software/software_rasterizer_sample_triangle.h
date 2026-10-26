/**
 * @file software_rasterizer_sample_triangle.h
 * @brief Triangle échantillonné du rastériseur et son état.
 */
/**
 * @file software_rasterizer_sample_triangle.h
 * @brief Données globales définies par software_rasterizer_sample_triangle.c.
 */
#ifndef FT_RENDER_SOFTWARE_SOFTWARE_RASTERIZER_SAMPLE_TRIANGLE_H
#define FT_RENDER_SOFTWARE_SOFTWARE_RASTERIZER_SAMPLE_TRIANGLE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Bloc d'arête lu par les noyaux : x0, y0, x1, y1, a0, b0, a1, b1. */
extern int32_t g_render_raster_sample_edge_x0[8];
/** Ligne de l'image en cours de tracé. */
extern uint8_t *g_render_raster_sample_framebuffer_cursor;
/** X maximum du triangle. */
extern int32_t g_render_raster_sample_maximum_x;
/** X minimum du triangle. */
extern int32_t g_render_raster_sample_minimum_x;
/** Image source du triangle. */
extern uint8_t *g_render_raster_sample_triangle_source;

#ifdef __cplusplus
}
#endif

#endif
