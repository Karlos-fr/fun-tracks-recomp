#ifndef FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#define FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#include "base_types.h"
void ft_gfx_composite_indexed_rect_with_lookup(
    FtAddress32 source,
    int source_x,
    int source_y,
    int source_right,
    int source_bottom,
    FtAddress32 destination,
    int destination_x,
    int destination_y,
    FtAddress32 color_lookup,
    int source_stride,
    int destination_stride);
#endif
