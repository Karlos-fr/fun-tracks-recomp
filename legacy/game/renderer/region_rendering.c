/*
 * Loads the background, builds and draws the linked list of menu regions.
 *
 * Probable original compilation unit: 0x00401000-0x0040183B (eight routines,
 * the first object of the image; its end is not proven).
 * Compiler profile: MSVC 4.2 /O2 /G5
 *
 * Everything the file needs is declared here: the original had no header
 * of its own before this code (declaring the five routines called by other
 * files ahead of the code changes the size of 0x00401730), and its data is
 * used by this file only (static in .bss; kept as plain globals here because
 * MSVC 4.2 orders the statics of .bss by name and the original names are
 * unknown).
 * 0x004011C0 and 0x00401730 keep the original flow, not its registers.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base_types.h"

/* Layout of MenuBkg.dat, loaded whole by ft_gfx_load_menu_background_data: four corner
 * blocks of 16x19 pixels, 27 left and 31 right edge blocks of 32x19 pixels
 * (one per horizontal offset to a neighbouring region), four far/overlap
 * blocks of 16x19 pixels and the 24 fill values of a region body. */
typedef struct FtMenuBackgroundFile {
    unsigned char top_left[304];
    unsigned char top_right[304];
    unsigned char bottom_left[304];
    unsigned char bottom_right[304];
    unsigned char left_edges[27][608];
    unsigned char right_edges[31][608];
    unsigned char left_far[304];
    unsigned char right_far[304];
    unsigned char left_overlap[304];
    unsigned char right_overlap[304];
    unsigned char fill_values[24];
} FtMenuBackgroundFile;

typedef struct FtRegionNode {
    int left;
    int right;
    int row;
    int vertical_offset;
    int remap_mode;
    struct FtRegionNode *next;
} FtRegionNode;

/* Routines of this file called before their definition. */
void ft_gfx_release_region_node_chain(FtRegionNode *node);
void ft_gfx_render_region_node_with_neighbor_masks(FtRegionNode *node);
void ft_gfx_fill_region_span_with_byte(
    unsigned char *destination,
    int count,
    unsigned char value);
void ft_gfx_blit_vertically_flipped_masked_region_block(
    const unsigned char *source,
    int source_row_stride,
    int source_row_count,
    unsigned char *destination,
    int destination_row_stride);

/* Byte offsets of the blocks of MenuBkg.dat (see FtMenuBackgroundFile): the
 * left edges start at left_edges[0], shifted left edges at left_edges[13],
 * the right edges at right_edges[0] and shifted right edges at
 * right_edges[15]. MSVC 4.2 rejects offsetof in enumerator values. */
enum {
    FT_REGION_ROW_HEIGHT = 19,
    FT_REGION_FILL_ROWS = 24,
    FT_MENU_FILL_VALUES_OFFSET = 37696,
    FT_MENU_LEFT_NEAR_OFFSET = 1216,
    FT_MENU_LEFT_SHIFTED_OFFSET = 9120,
    FT_MENU_LEFT_FAR_OFFSET = 36480,
    FT_MENU_RIGHT_NEAR_OFFSET = 17632,
    FT_MENU_RIGHT_SHIFTED_OFFSET = 26752,
    FT_MENU_RIGHT_FAR_OFFSET = 36784,
    FT_MENU_LEFT_OVERLAP_OFFSET = 37088,
    FT_MENU_RIGHT_OVERLAP_OFFSET = 37392,
    FT_MENU_BOTTOM_LEFT_OFFSET = 608,
    FT_MENU_TOP_RIGHT_OFFSET = 304,
    FT_MENU_BOTTOM_RIGHT_OFFSET = 912
};

// GLOBAL: FUNWIN 0x0047C030
/* First region waiting to be rendered. */
FtRegionNode *g_FtRegionNodeChainHead = NULL;

/* Uninitialized state. The first uninitialized block of the image starts
 * right after the initialized data, at 0x004BCC40, as expected for the first
 * object linked. The literals "MenuBkg.dat" and "rb" of ft_gfx_load_menu_background_data
 * land at 0x0047C034 and 0x0047C040; the linker keeps this copy of "rb" for
 * every object that uses the same literal. */

// GLOBAL: FUNWIN 0x004BCC40
/* Number of destination bytes between two rendered rows. */
int g_FtRegionRenderTargetRowStrideBytes;

// GLOBAL: FUNWIN 0x004BCC44
/* First byte of the active menu rendering surface. */
unsigned char *g_FtRegionRenderTarget;

// GLOBAL: FUNWIN 0x004BCC48
/* Converts menu character and pixel indices to their display indices. */
unsigned char g_FtMenuCharacterRemapTable[256];

// GLOBAL: FUNWIN 0x004BCD48
/* Remapping mode used for the lower half of a region block. */
int g_FtRegionLowerRemapMode;

// GLOBAL: FUNWIN 0x004BCD4C
/* Address of the link that will receive the next appended region. */
FtRegionNode **g_FtRegionNodeChainInsertionCursor;

// GLOBAL: FUNWIN 0x004BCD50
/* Loaded bytes from MenuBkg.dat. */
unsigned char *g_FtMenuBackgroundBuffer;

// GLOBAL: FUNWIN 0x004BCD54
/* Remapping mode used for the upper half of a region block. */
int g_FtRegionUpperRemapMode;

// GLOBAL: FUNWIN 0x004BCD58
/* Remapping mode of the region currently being rendered. */
int g_FtCurrentRegionRemapMode;

/* Origine : 0x00401000 LoadMenuBackgroundData. */
/*
 * Loads MenuBkg.dat and initializes the menu character remapping table.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_gfx_load_menu_background_data(void)
{
    char remap_pairs[17] = {
        '\301', '\365', '\303', '\275', '\304', '\276',
        '\325', '\264', '\326', '\273', '\375', '\274',
        '\300', '\275', '\302', '\364', '\0'
    };
    FILE *stream;
    int index;
    char source_character;

    g_FtRegionNodeChainHead = NULL;
    g_FtRegionNodeChainInsertionCursor = &g_FtRegionNodeChainHead;

    stream = fopen("MenuBkg.dat", "rb");
    if (stream != NULL) {
        g_FtMenuBackgroundBuffer = (unsigned char *)calloc(sizeof(FtMenuBackgroundFile), 1);
        fread(g_FtMenuBackgroundBuffer, sizeof(FtMenuBackgroundFile), 1, stream);
        fclose(stream);
    }

    for (index = 0; index < 256; ++index) {
        g_FtMenuCharacterRemapTable[index] = index;
    }

    index = 0;
    do {
        g_FtMenuCharacterRemapTable[(unsigned char)remap_pairs[index]] =
            remap_pairs[index + 1];
        index += 2;
        source_character = remap_pairs[index];
    } while (source_character != '\0');
}

/* Origine : 0x004010F0 ResetRegionNodeChain. */
/*
 * Releases every registered region and resets the insertion cursor.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_gfx_reset_region_node_chain(void)
{
    ft_gfx_release_region_node_chain(g_FtRegionNodeChainHead);
    g_FtRegionNodeChainHead = NULL;
    g_FtRegionNodeChainInsertionCursor = &g_FtRegionNodeChainHead;
}

/* Origine : 0x00401120 ReleaseRegionNodeChain. */
/*
 * Recursively releases a region and every region linked after it.
 *
 * Parameters:
 *   node: first region to release; NULL is accepted.
 * Returns: nothing.
 */
void ft_gfx_release_region_node_chain(FtRegionNode *node)
{
    if (node != NULL) {
        ft_gfx_release_region_node_chain(node->next);
        free(node);
    }
}

/* Origine : 0x00401140 AppendRegionNode. */
/*
 * Adds one rectangular menu region to the rendering chain.
 *
 * Parameters:
 *   x: horizontal coordinate of the left edge.
 *   logical_row: logical menu row containing the region.
 *   width: width of the region in pixels.
 *   vertical_offset: additional vertical displacement in pixels.
 *   remap_mode: nonzero when palette indices must be remapped.
 * Returns: nothing.
 */
void ft_gfx_append_region_node(
    int x,
    int logical_row,
    int width,
    int vertical_offset,
    int remap_mode)
{
    FtRegionNode *node;

    node = (FtRegionNode *)calloc(sizeof(FtRegionNode), 1);
    node->left = x;
    node->row = logical_row;
    node->right = x + width;
    node->vertical_offset = vertical_offset;
    node->remap_mode = remap_mode;
    node->next = NULL;

    *g_FtRegionNodeChainInsertionCursor =
        node;
    g_FtRegionNodeChainInsertionCursor =
        &node->next;
}

/* Origine : 0x00401190 RenderRegionNodeChainToBuffer. */
/*
 * Renders every registered menu region into a destination surface.
 *
 * Parameters:
 *   target_base: first byte of the destination surface.
 *   row_stride_bytes: number of bytes between destination rows.
 * Returns: nothing.
 */
void ft_gfx_render_region_node_chain_to_buffer(
    unsigned char *target_base,
    int row_stride_bytes)
{
    FtRegionNode *node;

    g_FtRegionRenderTarget = target_base;
    g_FtRegionRenderTargetRowStrideBytes = row_stride_bytes;

    node = g_FtRegionNodeChainHead;
    while (node != NULL) {
        ft_gfx_render_region_node_with_neighbor_masks(node);
        node = node->next;
    }
}

/* Origine : 0x004011C0 RenderRegionNodeWithNeighborMasks. */
/*
 * Draws one region and selects edge masks from its neighbouring regions.
 *
 * Parameters:
 *   node: region to draw; it must belong to the active region chain.
 * Returns: nothing.
 */
void ft_gfx_render_region_node_with_neighbor_masks(FtRegionNode *node)
{
    int has_top_right;
    int has_top_left;
    int has_bottom_left;
    int has_bottom_right;
    int index;

    has_top_left = 0;
    has_bottom_left = 0;
    has_top_right = 0;
    has_bottom_right = 0;
    g_FtCurrentRegionRemapMode = node->remap_mode;

    for (index = 0; index < FT_REGION_FILL_ROWS; ++index) {
        ft_gfx_fill_region_span_with_byte(
            g_FtRegionRenderTarget
                + (node->row * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset + index + 8)
                    * g_FtRegionRenderTargetRowStrideBytes
                + node->left + 13,
            node->right - node->left,
            g_FtMenuBackgroundBuffer[FT_MENU_FILL_VALUES_OFFSET + index]);
    }

    {
        /* Declaration order keeps deltas in EBX/EDI and the neighbor in EBP. */
        int right_delta;
        int left_delta;
        FtRegionNode *other;

        other = g_FtRegionNodeChainHead;
        while (other != NULL) {
            if (other != node) {
                left_delta = other->left - node->left;
                right_delta = other->right - node->right;

                if (node->row - other->row == 1) {
                    g_FtRegionUpperRemapMode = other->remap_mode;
                    g_FtRegionLowerRemapMode = g_FtCurrentRegionRemapMode;

                    if (left_delta >= -13 && left_delta <= 13 && !has_top_left) {
                        if (left_delta < 0) {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_FtMenuBackgroundBuffer + FT_MENU_LEFT_SHIFTED_OFFSET
                                    - left_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTarget
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_FtRegionRenderTargetRowStrideBytes
                                    + node->left - FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTargetRowStrideBytes);
                        } else {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_FtMenuBackgroundBuffer + FT_MENU_LEFT_NEAR_OFFSET
                                    + left_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTarget
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_FtRegionRenderTargetRowStrideBytes
                                    + node->left + left_delta
                                    - FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTargetRowStrideBytes);
                        }
                        has_top_left = 1;
                    }

                    if (left_delta < -13
                        && node->left - other->right < -2) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_FtMenuBackgroundBuffer + FT_MENU_LEFT_FAR_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_FtRegionRenderTarget
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_FtRegionRenderTargetRowStrideBytes
                                + node->left,
                            g_FtRegionRenderTargetRowStrideBytes);
                        has_top_left = 1;
                    }

                    if (left_delta > 13
                        && other->left - node->right < -2) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_FtMenuBackgroundBuffer + FT_MENU_LEFT_OVERLAP_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_FtRegionRenderTarget
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_FtRegionRenderTargetRowStrideBytes
                                + node->left + left_delta,
                            g_FtRegionRenderTargetRowStrideBytes);
                    }

                    if (right_delta >= -15 && right_delta <= 15 && !has_top_right) {
                        if (right_delta < 0) {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_FtMenuBackgroundBuffer + FT_MENU_RIGHT_SHIFTED_OFFSET
                                    - right_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTarget
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_FtRegionRenderTargetRowStrideBytes
                                    + node->right + right_delta + 13,
                                g_FtRegionRenderTargetRowStrideBytes);
                        } else {
                            ft_gfx_blit_vertically_flipped_masked_region_block(
                                g_FtMenuBackgroundBuffer + FT_MENU_RIGHT_NEAR_OFFSET
                                    + right_delta * FT_REGION_ROW_HEIGHT * 32,
                                32, FT_REGION_ROW_HEIGHT,
                                g_FtRegionRenderTarget
                                    + (node->row * FT_REGION_ROW_HEIGHT
                                        + node->vertical_offset)
                                        * g_FtRegionRenderTargetRowStrideBytes
                                    + node->right + 13,
                                g_FtRegionRenderTargetRowStrideBytes);
                        }
                        has_top_right = 1;
                    }

                    if (right_delta > 15
                        && node->right - other->left > -1) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_FtMenuBackgroundBuffer + FT_MENU_RIGHT_FAR_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_FtRegionRenderTarget
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_FtRegionRenderTargetRowStrideBytes
                                + node->right + 13,
                            g_FtRegionRenderTargetRowStrideBytes);
                        has_top_right = 1;
                    }

                    if (right_delta < -15
                        && other->right - node->left > -1) {
                        ft_gfx_blit_vertically_flipped_masked_region_block(
                            g_FtMenuBackgroundBuffer + FT_MENU_RIGHT_OVERLAP_OFFSET,
                            16, FT_REGION_ROW_HEIGHT,
                            g_FtRegionRenderTarget
                                + (node->row * FT_REGION_ROW_HEIGHT
                                    + node->vertical_offset)
                                    * g_FtRegionRenderTargetRowStrideBytes
                                + node->right + right_delta + 13,
                            g_FtRegionRenderTargetRowStrideBytes);
                    }
                }

                /* The original evaluates this independently of the test above. */
                if (node->row - other->row == -1) {
                    if (left_delta >= -13 && left_delta <= 13 && !has_bottom_left) {
                        has_bottom_left = 1;
                    }
                    if (right_delta >= -15 && right_delta <= 15 && !has_top_right) {
                        has_bottom_right = 1;
                    }
                }
            }
            other = other->next;
        }
    }

    g_FtRegionUpperRemapMode = g_FtCurrentRegionRemapMode;
    g_FtRegionLowerRemapMode = g_FtCurrentRegionRemapMode;

    if (!has_top_left) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_FtMenuBackgroundBuffer,
            16, FT_REGION_ROW_HEIGHT,
            g_FtRegionRenderTarget
                + (node->row * FT_REGION_ROW_HEIGHT + node->vertical_offset)
                    * g_FtRegionRenderTargetRowStrideBytes
                + node->left - 3,
            g_FtRegionRenderTargetRowStrideBytes);
    }
    if (!has_bottom_left) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_FtMenuBackgroundBuffer + FT_MENU_BOTTOM_LEFT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_FtRegionRenderTarget
                + ((node->row + 1) * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset)
                    * g_FtRegionRenderTargetRowStrideBytes
                + node->left - 3,
            g_FtRegionRenderTargetRowStrideBytes);
    }
    if (!has_top_right) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_FtMenuBackgroundBuffer + FT_MENU_TOP_RIGHT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_FtRegionRenderTarget
                + (node->row * FT_REGION_ROW_HEIGHT + node->vertical_offset)
                    * g_FtRegionRenderTargetRowStrideBytes
                + node->right + 13,
            g_FtRegionRenderTargetRowStrideBytes);
    }
    if (!has_bottom_right) {
        ft_gfx_blit_vertically_flipped_masked_region_block(
            g_FtMenuBackgroundBuffer + FT_MENU_BOTTOM_RIGHT_OFFSET,
            16, FT_REGION_ROW_HEIGHT,
            g_FtRegionRenderTarget
                + ((node->row + 1) * FT_REGION_ROW_HEIGHT
                    + node->vertical_offset)
                    * g_FtRegionRenderTargetRowStrideBytes
                + node->right + 13,
            g_FtRegionRenderTargetRowStrideBytes);
    }
}

/* Pixel conventions shared by the two drawing primitives below: remap mode 1
 * sends every palette index through g_FtMenuCharacterRemapTable, index 0 is
 * transparent in a block, and a block is split into 10 upper and 9 lower rows
 * with their own remap modes. */
enum {
    FT_REGION_REMAP_CHARACTERS = 1,
    FT_REGION_TRANSPARENT_INDEX = 0,
    FT_REGION_UPPER_ROWS = 10
};

/* Origine : 0x004016D0 FillRegionSpanWithByte. */
/*
 * Fills a horizontal span with one palette index.
 *
 * Parameters:
 *   destination: first byte to write.
 *   count: number of bytes to write.
 *   value: palette index written before optional remapping.
 * Returns: nothing.
 */
void ft_gfx_fill_region_span_with_byte(
    unsigned char *destination,
    int count,
    unsigned char value)
{
    if (g_FtCurrentRegionRemapMode == FT_REGION_REMAP_CHARACTERS) {
        if (count > 0) {
            do {
                destination[0] = g_FtMenuCharacterRemapTable[value];
                ++destination;
                --count;
            } while (count != 0);
        }
        return;
    }

    if (count > 0) {
        memset(destination, (signed char)value, (size_t)count);
    }
}

/* Origine : 0x00401730 BlitVerticallyFlippedMaskedRegionBlock. */
/*
 * Copies a masked image block from bottom to top into the render target.
 *
 * Parameters:
 *   source: first byte of the source block.
 *   source_row_stride: number of source bytes per row.
 *   source_row_count: number of rows in the source block.
 *   destination: first byte of the destination block.
 *   destination_row_stride: number of bytes between destination rows.
 * Returns: nothing.
 */
void ft_gfx_blit_vertically_flipped_masked_region_block(
    const unsigned char *source,
    int source_row_stride,
    int source_row_count,
    unsigned char *destination,
    int destination_row_stride)
{
    int row;
    int column;
    const unsigned char *input;
    unsigned char pixel;

    source += (source_row_count - 1) * source_row_stride;
    if (g_FtRegionUpperRemapMode == FT_REGION_REMAP_CHARACTERS) {
        for (row = 0; row < FT_REGION_UPPER_ROWS; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] =
                        g_FtMenuCharacterRemapTable[pixel];
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    } else {
        for (row = 0; row < FT_REGION_UPPER_ROWS; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] = pixel;
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    }

    if (g_FtRegionLowerRemapMode == FT_REGION_REMAP_CHARACTERS) {
        for (; row < FT_REGION_ROW_HEIGHT; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] =
                        g_FtMenuCharacterRemapTable[pixel];
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    } else {
        for (; row < FT_REGION_ROW_HEIGHT; ++row) {
            column = 0;
            while (column < source_row_stride) {
                input = source + column;
                pixel = *input;
                if (pixel != FT_REGION_TRANSPARENT_INDEX) {
                    destination[column] = pixel;
                }
                ++column;
            }
            destination += destination_row_stride;
            source -= source_row_stride;
        }
    }
}

/* Origine : 0x00401840 ReleaseMenuBackgroundData. */
/*
 * Releases the loaded menu background data.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_gfx_release_menu_background_data(void)
{
    free(g_FtMenuBackgroundBuffer);
}
