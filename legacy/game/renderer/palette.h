#ifndef FUNTRACKS_PALETTE_H
#define FUNTRACKS_PALETTE_H
#include "base_types.h"

/* Palette arithmetic works on longs and RGB bytes. */
typedef int32_t FtPaletteWord;
typedef unsigned char FtPaletteByte;

extern FtPaletteWord g_palette_indices_by_luma_band[4][256];
extern FtPaletteWord g_palette_green_share_by_index[256];
extern FtPaletteWord g_palette_red_share_by_index[256];

/* External dependency, owned by level_mesh_processing.c. */
extern FtPaletteWord *g_gfx_secondary_signed_square_lookup_center_pointer;
void ft_app_initialize_secondary_signed_square_lookup_table(void);

void ft_gfx_build_rgb_midpoint_palette_index_grid(
    const FtPaletteByte *column_rgb, FtPaletteWord column_count,
    const FtPaletteByte *row_rgb, short row_count,
    FtPaletteByte *output_indices, const FtPaletteByte *palette_rgb,
    const void *unused_context);
void ft_gfx_build_rgb_midpoint_fast_palette_index_grid(
    const FtPaletteByte *column_rgb, FtPaletteWord column_count,
    const FtPaletteByte *row_rgb, short row_count,
    FtPaletteByte *output_indices, const FtPaletteByte *palette_rgb,
    const void *search_context);
void ft_gfx_build_rgb_blend_palette_index_grid(
    const unsigned char *palette_rgb, unsigned char *palette_blend_index_table,
    int32_t blend_weight_256);
void ft_gfx_build_rgb_palette_search_tables(const FtPaletteByte *palette_rgb);
FtPaletteWord ft_gfx_compute_rgb_mean_intensity(const FtPaletteByte *rgb);
FtPaletteWord ft_gfx_find_nearest_rgb_palette_index_fast(
    const FtPaletteWord *rgb, const FtPaletteByte *palette_rgb,
    const void *context);
void ft_gfx_compute_clamped_rgb_midpoint(
    const FtPaletteByte *first_rgb, const FtPaletteByte *second_rgb,
    FtPaletteWord *midpoint_rgb);
void ft_gfx_blend_rgb_bytes_to_dwords(
    const FtPaletteByte *left_rgb, const FtPaletteByte *right_rgb,
    FtPaletteWord *result_rgb, FtPaletteWord weight);
FtPaletteWord ft_gfx_find_nearest_rgb_palette_index(
    const FtPaletteWord *rgb, const FtPaletteByte *palette_rgb,
    const void *unused_context);

uint32_t ft_gfx_initialize_byte_selection_lookup_table(uint32_t table);

#endif
