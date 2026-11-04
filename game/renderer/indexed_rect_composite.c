/**
 * @file indexed_rect_composite.c
 * @brief Composition d'un rectangle d'image par table de correspondance (0x00446370-0x004463F7).
 */
#include "game/renderer/indexed_rect_composite.h"

#include "render/ft_render.h"

/* Origine : 0x00446370 CompositeIndexedRectWithLookup. */
/**
 * @brief Compose un rectangle de pixels source sur la destination par une table de 65 536 octets (indice
 *        source × 256 + destination) (voir indexed_rect_composite.h).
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

    /* Recomp (mode 3D) : ces pixels sont de l'interface, jamais des trous du calque sur la scène. */
    if (source_bottom > source_y && source_right > source_x) {
        ft_render_mark_interface_pixels(destination + destination_y * destination_stride + destination_x,
                                        destination_stride, source + source_y * source_stride + source_x,
                                        source_stride, source_right - source_x, source_bottom - source_y);
        /* Recomp : les sprites des menus en attente suivent la copie (docs/TEXTURE_PACKS_PLAN.md). */
        ft_render_copy_menu_sprites(source + source_y * source_stride + source_x, source_stride,
                                    source_right - source_x, source_bottom - source_y,
                                    destination + destination_y * destination_stride + destination_x,
                                    destination_stride);
    }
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

