/**
 * @file indexed_rect_composite.h
 * @brief Composition d'un rectangle d'image par table de correspondance.
 */
#ifndef FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#define FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#include "game/base_types.h"
/** Compose un rectangle de pixels source sur la destination par une
 *  table de 65 536 octets (indice source × 256 + destination). */
void ft_gfx_composite_indexed_rect_with_lookup(
    const uint8_t *source,
    int source_x,
    int source_y,
    int source_right,
    int source_bottom,
    uint8_t *destination,
    int destination_x,
    int destination_y,
    const uint8_t *color_lookup,
    int source_stride,
    int destination_stride);
#endif
