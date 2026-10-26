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

extern int32_t g_render_raster_sample_edge_x0[8];
extern uint8_t *g_render_raster_sample_framebuffer_cursor;
extern int32_t g_render_raster_sample_maximum_x;
extern int32_t g_render_raster_sample_minimum_x;
extern uint8_t *g_render_raster_sample_triangle_source;

#ifdef __cplusplus
}
#endif

#endif
