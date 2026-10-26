/* Audit 2026-10-17: reconstructed bodies 0x00446370-0x004463F7 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "game/renderer/indexed_rect_composite.h"

/* Origine : 0x00446370 CompositeIndexedRectWithLookup. */
/* Composites source pixels into destination pixels through a 65536-byte table.
 * Rectangle bounds and strides are in pixels; lookup index is source*256+destination.
 * Returns: nothing.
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
    int destination_stride)
{
    unsigned char *destination_row;
    const unsigned char *source_row;
    int rows_remaining;
    int x;
    const unsigned char *lookup;
    unsigned int lookup_index;

    if (source_bottom > source_y) {
        source_row = (const unsigned char *)(uintptr_t)source + source_y * source_stride;
        destination_row = (unsigned char *)(uintptr_t)destination + (destination_y * destination_stride - source_x + destination_x);
        lookup = (const unsigned char *)(uintptr_t)color_lookup;
        rows_remaining = source_bottom - source_y;

        do {
            x = source_x;
            while (x < source_right) {
                lookup_index = (unsigned int)source_row[x] << 8;
                lookup_index += destination_row[x];
                destination_row[x] = lookup[lookup_index];
                ++x;
            }
            source_row += source_stride;
            destination_row += destination_stride;
            --rows_remaining;
        } while (rows_remaining != 0);
    }
}

