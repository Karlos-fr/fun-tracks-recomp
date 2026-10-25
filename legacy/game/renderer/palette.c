/* Audit 2026-10-17: reconstructed bodies 0x00402320-0x0040296C inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Palette grids, search tables, color arithmetic and nearest-color searches.
 * Audited reconstructed range: 0x00402320-0x0040296C (boundary retained). */
#include "renderer/palette.h"

// FUNCTION: FUNWIN 0x00402320
/*
 * Builds a transposed grid of nearest palette indices for RGB midpoints.
 *
 * Parameters:
 *   column_rgb: first RGB table, advanced by three bytes per column.
 *   column_count: number of column colors to process.
 *   row_rgb: second RGB table, advanced by three bytes per row.
 *   row_count: number of row colors and output stride.
 *   output_indices: byte table filled at column-major physical offsets.
 *   palette_rgb: palette used by the nearest-color search.
 *   unused_context: forwarded to the nearest-color routine.
 * Returns: nothing.
 */
void BuildRgbMidpointPaletteIndexGrid(
    const FtPaletteByte *column_rgb,
    FtPaletteWord column_count,
    const FtPaletteByte *row_rgb,
    short row_count,
    FtPaletteByte *output_indices,
    const FtPaletteByte *palette_rgb,
    const void *unused_context)
{
    FtPaletteWord midpoint_rgb[3];
    long row;
    long column;
    FtPaletteByte nearest;

    InitializeSecondarySignedSquareLookupTable();
    for (row = 0; row < row_count; row++) {
        for (column = 0; column < column_count; column++) {
            ComputeClampedRgbMidpoint(column_rgb + column * 3, row_rgb + row * 3, midpoint_rgb);
            nearest = (FtPaletteByte)FindNearestRgbPaletteIndex(midpoint_rgb, palette_rgb, unused_context);
            output_indices[row + column * row_count] = nearest;
        }
    }
}

// FUNCTION: FUNWIN 0x004023B0
/*
 * Builds the midpoint grid after preparing the fast palette search tables.
 *
 * Parameters:
 *   column_rgb: first RGB table, advanced by three bytes per column.
 *   column_count: number of column colors to process.
 *   row_rgb: second RGB table, advanced by three bytes per row.
 *   row_count: number of row colors and output stride.
 *   output_indices: byte table filled at column-major physical offsets.
 *   palette_rgb: palette used by the fast nearest-color search.
 *   search_context: forwarded to the fallback nearest-color routine.
 * Returns: nothing.
 */
void BuildRgbMidpointFastPaletteIndexGrid(
    const FtPaletteByte *column_rgb,
    FtPaletteWord column_count,
    const FtPaletteByte *row_rgb,
    short row_count,
    FtPaletteByte *output_indices,
    const FtPaletteByte *palette_rgb,
    const void *search_context)
{
    FtPaletteWord midpoint_rgb[3];
    long row;
    long column;
    FtPaletteByte nearest;

    BuildRgbPaletteSearchTables(palette_rgb);
    InitializeSecondarySignedSquareLookupTable();
    for (row = 0; row < row_count; row++) {
        for (column = 0; column < column_count; column++) {
            ComputeClampedRgbMidpoint(column_rgb + column * 3, row_rgb + row * 3, midpoint_rgb);
            nearest = (FtPaletteByte)FindNearestRgbPaletteIndexFast(midpoint_rgb, palette_rgb, search_context);
            output_indices[row + column * row_count] = nearest;
        }
    }
}

// FUNCTION: FUNWIN 0x00402450
/* Build a 256x256 lookup table.
 * Entry [second_color * 256 + first_color] is the nearest palette index
 * to the RGB blend of those two palette colors at blend_weight_256.
 * palette_rgb: 256 RGB entries; palette_blend_index_table: 65536 output
 * indices; blend_weight_256: weight of the second RGB input (0..256).
 * Returns nothing. */
void BuildRgbBlendPaletteIndexGrid(
    const unsigned char *palette_rgb,
    unsigned char *palette_blend_index_table,
    long blend_weight_256)
{
    long first_color_rgb_index;
    long remaining_second_color_rgbs;
    long blended_rgb[3];
    const unsigned char *first_color_rgb;
    const unsigned char *second_color_rgb;
    unsigned char *blend_table_cursor;

    BuildRgbPaletteSearchTables(palette_rgb);
    first_color_rgb = palette_rgb;
    InitializeSecondarySignedSquareLookupTable();

    first_color_rgb_index = 0;
    do {
        blend_table_cursor = palette_blend_index_table + first_color_rgb_index;
        second_color_rgb = palette_rgb;
        remaining_second_color_rgbs = 256;
        do {
            BlendRgbBytesToDwords(second_color_rgb, first_color_rgb, blended_rgb, blend_weight_256);
            blend_table_cursor[0] = (unsigned char)FindNearestRgbPaletteIndex(
                blended_rgb, palette_rgb, palette_rgb);
            blend_table_cursor += 256;
            second_color_rgb += 3;
            --remaining_second_color_rgbs;
        } while (remaining_second_color_rgbs != 0);

        first_color_rgb += 3;
        ++first_color_rgb_index;
    } while (first_color_rgb_index < 256);
}

// FUNCTION: FUNWIN 0x004024E0
/* Prepare four contiguous luma candidate lists and red/green share tables.
 * palette_rgb: 256 three-byte RGB entries. Returns nothing.
 * Each candidate list ends with -1. */
void BuildRgbPaletteSearchTables(const FtPaletteByte *palette_rgb)
{
    FtPaletteWord band_entry_count;
    FtPaletteWord palette_index;
    FtPaletteWord mean_rgb_intensity;

    band_entry_count = 0;
    for (palette_index = 0; palette_index < 256; palette_index++) {
        mean_rgb_intensity = ComputeRgbMeanIntensity(palette_rgb + palette_index * 3);
        if (mean_rgb_intensity < 96) {
            g_PaletteIndicesLumaBelow96[band_entry_count++] = palette_index;
        }
    }
    g_PaletteIndicesLumaBelow96[band_entry_count] = -1;

    band_entry_count = 0;
    for (palette_index = 0; palette_index < 256; palette_index++) {
        mean_rgb_intensity = ComputeRgbMeanIntensity(palette_rgb + palette_index * 3);
        if ((mean_rgb_intensity < 160) & (mean_rgb_intensity > 32)) {
            g_PaletteIndicesLuma33To159[band_entry_count++] = palette_index;
        }
    }
    g_PaletteIndicesLuma33To159[band_entry_count] = -1;

    band_entry_count = 0;
    for (palette_index = 0; palette_index < 256; palette_index++) {
        mean_rgb_intensity = ComputeRgbMeanIntensity(palette_rgb + palette_index * 3);
        if ((mean_rgb_intensity < 224) & (mean_rgb_intensity > 96)) {
            g_PaletteIndicesLuma97To223[band_entry_count++] = palette_index;
        }
    }
    g_PaletteIndicesLuma97To223[band_entry_count] = -1;

    band_entry_count = 0;
    for (palette_index = 0; palette_index < 256; palette_index++) {
        mean_rgb_intensity = ComputeRgbMeanIntensity(palette_rgb + palette_index * 3);
        if (mean_rgb_intensity > 160) {
            g_PaletteIndicesLumaAbove160[band_entry_count++] = palette_index;
        }
    }
    g_PaletteIndicesLumaAbove160[band_entry_count] = -1;

    /* Share of red and green in each color, scaled to 0..255. The channel
     * sum is written out again in the green division: the original reloads
     * the three bytes there instead of reusing the first sum. */
    for (palette_index = 0; palette_index < 256; palette_index++) {
        if (palette_rgb[palette_index * 3] + palette_rgb[palette_index * 3 + 1]
                + palette_rgb[palette_index * 3 + 2] == 0) {
            g_PaletteRedShareByIndex[palette_index] = 85;
            g_PaletteGreenShareByIndex[palette_index] = 85;
        } else {
            g_PaletteRedShareByIndex[palette_index] = (FtPaletteByte)(palette_rgb[palette_index * 3] * 255
                / (palette_rgb[palette_index * 3] + palette_rgb[palette_index * 3 + 1]
                    + palette_rgb[palette_index * 3 + 2]));
            g_PaletteGreenShareByIndex[palette_index] = (FtPaletteByte)(palette_rgb[palette_index * 3 + 1] * 255
                / (palette_rgb[palette_index * 3] + palette_rgb[palette_index * 3 + 1]
                    + palette_rgb[palette_index * 3 + 2]));
        }
    }
}

/* Cached address of the center of the secondary square lookup table:
 * initialized data at 0x0047C67C, right after the VGA tables of the cursor
 * file and before the menu texts, so the first datum of this file (read by
 * the palette routines and by 0x00402260). */
// GLOBAL: FUNWIN 0x0047C67C
FtPaletteWord *g_FtSecondarySignedSquareLookupCenterPointer = 0;


// FUNCTION: FUNWIN 0x00402690
/*
 * Returns the integer mean of one RGB palette entry.
 *
 * Parameters:
 *   rgb: three-byte RGB entry.
 * Returns: arithmetic mean of the three color channels.
 */
FtPaletteWord ComputeRgbMeanIntensity(const FtPaletteByte *rgb)
{
    return (rgb[0] + rgb[1] + rgb[2]) / 3;
}

// FUNCTION: FUNWIN 0x004026C0
/* Search prepared luma/chroma candidates, with a full-scan fallback.
 * rgb: three long channel values; palette_rgb: 256 RGB entries;
 * context: forwarded to the fallback without being read here.
 * Returns the nearest palette index. */
FtPaletteWord FindNearestRgbPaletteIndexFast(const FtPaletteWord *rgb,const FtPaletteByte *palette_rgb,const void *context)
{
    FtPaletteWord red;
    FtPaletteWord green;
    FtPaletteWord blue;
    FtPaletteWord ratio;
    FtPaletteWord lower;
    FtPaletteWord upper;
    FtPaletteWord sum;
    FtPaletteWord bucket;
    FtPaletteWord *candidates;
    FtPaletteWord best_distance;
    FtPaletteWord best_index;
    FtPaletteWord palette_index;
    FtPaletteWord palette_ratio;
    const FtPaletteByte *entry;
    FtPaletteWord distance;

    green = rgb[1];
    blue = rgb[2];
    red = rgb[0];
    sum = green + blue + red;
    if (sum != 0) ratio = ((red << 8) - red) / sum;
    else ratio = 0x55;
    upper = ratio + 20;
    if (ratio < 20) lower = 0; else lower = ratio - 20;
    bucket = sum >> 1;
    bucket += bucket >> 1;
    bucket >>= 6;
    if (bucket > 3) bucket = 3;
    /* The four luma lists are consecutive 256-entry tables. */
    candidates = g_PaletteIndicesLumaBelow96 + bucket * 256;
    best_distance = 0x7f000000;
    while (*candidates > -1) {
        palette_index = *candidates;
        palette_ratio = g_PaletteRedShareByIndex[palette_index];
        if (palette_ratio > lower && palette_ratio < upper) {
            entry = palette_rgb + palette_index * 3;
            distance = g_FtSecondarySignedSquareLookupCenterPointer[red - entry[0]];
            if (distance < best_distance) {
                distance += g_FtSecondarySignedSquareLookupCenterPointer[green - entry[1]];
                if (distance < best_distance) {
                    distance += g_FtSecondarySignedSquareLookupCenterPointer[blue - entry[2]];
                    if (distance < best_distance) {
                        best_index = palette_index;
                        best_distance = distance;
                    }
                }
            }
        }
        ++candidates;
    }
    if (best_distance > 0x800) best_index = FindNearestRgbPaletteIndex(rgb, palette_rgb, context);
    return best_index;
}

// FUNCTION: FUNWIN 0x00402810
/*
 * Computes a clamped midpoint between two RGB entries.
 *
 * Parameters:
 *   first_rgb: first three-byte RGB entry.
 *   second_rgb: second three-byte RGB entry.
 *   midpoint_rgb: three long output channel values.
 * Returns: nothing.
 */
void ComputeClampedRgbMidpoint(
    const FtPaletteByte *first_rgb,
    const FtPaletteByte *second_rgb,
    FtPaletteWord *midpoint_rgb)
{
    FtPaletteWord channel;
    FtPaletteWord value;

    channel = 0;
    do {
        value = (second_rgb[channel] + first_rgb[channel]) / 2;
        if (value > 265) {
            value = 265;
        }
        midpoint_rgb[channel] = value;
        ++channel;
    } while (channel < 3);
}

// FUNCTION: FUNWIN 0x00402850
/*
 * Blends two RGB entries into three long channel values.
 *
 * Parameters:
 *   left_rgb: first three-byte RGB entry.
 *   right_rgb: second three-byte RGB entry.
 *   result_rgb: three long output channel values.
 *   weight: 0..256 blend weight applied to right_rgb.
 * Returns: nothing.
 */
void BlendRgbBytesToDwords(
    const FtPaletteByte *left_rgb,
    const FtPaletteByte *right_rgb,
    FtPaletteWord *result_rgb,
    FtPaletteWord weight)
{
    FtPaletteWord index;
    FtPaletteWord inverse_weight;

    inverse_weight = 256 - weight;
    for (index = 0; index < 3; index++) {
        result_rgb[index] = (right_rgb[index] * weight + left_rgb[index] * inverse_weight) / 256;
    }
}

// FUNCTION: FUNWIN 0x004028A0
/*
 * Searches all 256 palette colors for the closest squared RGB distance.
 *
 * Parameters:
 *   rgb: three long RGB channel values.
 *   palette_rgb: source palette, three bytes per color.
 *   unused_context: accepted for caller ABI compatibility; not read.
 * Returns: nearest palette index.
 */
FtPaletteWord FindNearestRgbPaletteIndex(
    const FtPaletteWord *rgb,
    const FtPaletteByte *palette_rgb,
    const void *unused_context)
{
    FtPaletteWord palette_index;
    FtPaletteWord palette_offset;
    FtPaletteWord distance;
    FtPaletteWord best_index;
    FtPaletteWord best_distance;

    best_distance = 2130706432;
    palette_offset = 0;
    palette_index = 0;

    do {
        distance = g_FtSecondarySignedSquareLookupCenterPointer[rgb[0] - palette_rgb[palette_offset]];
        if (distance < best_distance) {
            distance += g_FtSecondarySignedSquareLookupCenterPointer[rgb[1] - palette_rgb[palette_offset + 1]];
            if (distance < best_distance) {
                distance += g_FtSecondarySignedSquareLookupCenterPointer[rgb[2] - palette_rgb[palette_offset + 2]];
                if (distance < best_distance) {
                    best_index = palette_index;
                    best_distance = distance;
                }
            }
        }
        palette_offset += 3;
        ++palette_index;
    } while (palette_index < 256);

    return best_index;
}

// FUNCTION: FUNWIN 0x00402940
/* Initializes 65536 bytes: entry[row * 256 + column] selects row when
 * nonzero, otherwise column. The table is passed as an address and the
 * final cursor is returned, as its caller expects. */
unsigned long InitializeByteSelectionLookupTable(unsigned long table)
{
    unsigned char *entry;
    long row;
    long column;

    column = 0;
    do {
        entry = (unsigned char *)table + column;
        row = 0;
        do {
            *entry = (unsigned char)column;
            if (row != 0) {
                *entry = (unsigned char)row;
            }
            entry += 256;
            ++row;
        } while (row < 256);
        ++column;
    } while (column < 256);

    return (unsigned long)entry;
}
