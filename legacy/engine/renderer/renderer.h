#ifndef FUNTRACKS_RENDERER_H
#define FUNTRACKS_RENDERER_H

#include "base_types.h"

/*
 * Snapshot written by 0x00457240 and consumed by 0x004572A0.
 *
 * ft_render_configure_software_renderer_state (0x00457090) establishes the backing globals
 * from (buffer, pitch, width, height, bpp). ft_render_set_software_renderer_viewport
 * (0x00457150) establishes the four viewport fields.
 */
typedef struct FtSoftwareRendererConfig {
    uint32_t width_00;             /* +0x00 */
    uint32_t height_04;            /* +0x04 */
    uint32_t bits_per_pixel_08;    /* +0x08 */
    int32_t viewport_left_0c;      /* +0x0C */
    int32_t viewport_top_10;       /* +0x10 */
    int32_t viewport_right_14;     /* +0x14 */
    int32_t viewport_bottom_18;    /* +0x18 */
    uint32_t pitch_1c;             /* +0x1C */
    uint32_t mode_20;              /* +0x20; getter writes constant 3 */
    FtAddress32 buffer_24;         /* +0x24 */
} FtSoftwareRendererConfig;


typedef struct FtRasterSampleTriangle {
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
} FtRasterSampleTriangle;


#endif /* FUNTRACKS_RENDERER_H */
