#ifndef FUNTRACKS_RENDERER_H
#define FUNTRACKS_RENDERER_H

#include "game/base_types.h"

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
    uint8_t *buffer_24;            /* +0x24 */
} FtSoftwareRendererConfig;



#endif /* FUNTRACKS_RENDERER_H */
