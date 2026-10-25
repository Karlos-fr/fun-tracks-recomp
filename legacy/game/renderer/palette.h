#ifndef FUNTRACKS_PALETTE_H
#define FUNTRACKS_PALETTE_H

/* Palette arithmetic works on longs and RGB bytes. */
typedef long FtPaletteWord;
typedef unsigned char FtPaletteByte;

extern FtPaletteWord g_PaletteIndicesLumaBelow96[256];
extern FtPaletteWord g_PaletteIndicesLuma33To159[256];
extern FtPaletteWord g_PaletteIndicesLuma97To223[256];
extern FtPaletteWord g_PaletteIndicesLumaAbove160[256];
extern FtPaletteWord g_PaletteGreenShareByIndex[256];
extern FtPaletteWord g_PaletteRedShareByIndex[256];

/* External dependency, owned by level_mesh_processing.c. */
extern FtPaletteWord *g_FtSecondarySignedSquareLookupCenterPointer;
void InitializeSecondarySignedSquareLookupTable(void);

void BuildRgbMidpointPaletteIndexGrid(
    const FtPaletteByte *column_rgb, FtPaletteWord column_count,
    const FtPaletteByte *row_rgb, short row_count,
    FtPaletteByte *output_indices, const FtPaletteByte *palette_rgb,
    const void *unused_context);
void BuildRgbMidpointFastPaletteIndexGrid(
    const FtPaletteByte *column_rgb, FtPaletteWord column_count,
    const FtPaletteByte *row_rgb, short row_count,
    FtPaletteByte *output_indices, const FtPaletteByte *palette_rgb,
    const void *search_context);
void BuildRgbBlendPaletteIndexGrid(
    const unsigned char *palette_rgb, unsigned char *palette_blend_index_table,
    long blend_weight_256);
void BuildRgbPaletteSearchTables(const FtPaletteByte *palette_rgb);
FtPaletteWord ComputeRgbMeanIntensity(const FtPaletteByte *rgb);
FtPaletteWord FindNearestRgbPaletteIndexFast(
    const FtPaletteWord *rgb, const FtPaletteByte *palette_rgb,
    const void *context);
void ComputeClampedRgbMidpoint(
    const FtPaletteByte *first_rgb, const FtPaletteByte *second_rgb,
    FtPaletteWord *midpoint_rgb);
void BlendRgbBytesToDwords(
    const FtPaletteByte *left_rgb, const FtPaletteByte *right_rgb,
    FtPaletteWord *result_rgb, FtPaletteWord weight);
FtPaletteWord FindNearestRgbPaletteIndex(
    const FtPaletteWord *rgb, const FtPaletteByte *palette_rgb,
    const void *unused_context);

unsigned long InitializeByteSelectionLookupTable(unsigned long table);

#endif
