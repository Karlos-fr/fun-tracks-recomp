/**
 * @file indexed_rect_composite.h
 * @brief Composition d'un rectangle d'image par table de correspondance.
 */
#ifndef FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#define FUNTRACKS_INDEXED_RECT_COMPOSITE_H
#include "game/base_types.h"
/**
 * @brief Compose un rectangle de pixels source sur la destination par une table de 65 536 octets (indice
 *        source × 256 + destination).
 * @param source Image source.
 * @param source_x Bord gauche dans la source.
 * @param source_y Bord haut dans la source.
 * @param source_right Bord droit dans la source.
 * @param source_bottom Bord bas dans la source.
 * @param destination Image de destination.
 * @param destination_x Bord gauche dans la destination.
 * @param destination_y Bord haut dans la destination.
 * @param color_lookup Table de composition.
 * @param source_stride Longueur d'une ligne source, en octets.
 * @param destination_stride Longueur d'une ligne de destination, en octets.
 */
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
