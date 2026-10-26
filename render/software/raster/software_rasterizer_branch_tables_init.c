/**
 * @file software_rasterizer_branch_tables_init.c
 * @brief Zones de travail et sauts du noyau de ligne texturée (0x004528A0).
 *
 * Fichier d'origine à part : code compilé placé entre deux sections assembleur de la bibliothèque du
 * rastériseur, juste avant 0x00452930.
 */
#include "render/software/raster/software_rasterizer_branch_tables_init.h"
#include <stdlib.h>
#include "game/data/absolute_symbols.h"

/* Origine : 0x004528A0 InitializeSoftwareRasterizerScratchBuffersAndBranchTables. */
/** Alloue les zones de travail et pose les huit sauts du noyau de ligne texturée. */
void ft_raster_initialize_software_rasterizer_scratch_buffers_and_branch_tables(void)
{
    extern char ft_raster_textured_span_head_1[];
    extern char ft_raster_textured_span_head_3[];
    extern char ft_raster_textured_span_head_2[];
    extern char ft_raster_textured_span_body[];
    extern char ft_raster_textured_span_tail_1[];
    extern char ft_raster_textured_span_tail_3[];
    extern char ft_raster_textured_span_tail_2[];
    extern char ft_raster_textured_span_next_row[];

    if (g_raster_edge_rows_allocated == 0) {
        g_raster_textured_edge_rows = (uint8_t *)malloc(7208);
        g_raster_plain_edge_rows = (uint8_t *)malloc(2408);
        g_raster_edge_rows_allocated = 1;
    }

    g_raster_span_tail_jump_0 = ft_raster_textured_span_next_row;
    g_raster_span_tail_jump_1 = ft_raster_textured_span_tail_1;
    g_raster_span_tail_jump_2 = ft_raster_textured_span_tail_2;
    g_raster_span_tail_jump_3 = ft_raster_textured_span_tail_3;
    g_raster_span_head_jump_0 = ft_raster_textured_span_body;
    g_raster_span_head_jump_1 = ft_raster_textured_span_head_1;
    g_raster_span_head_jump_2 = ft_raster_textured_span_head_2;
    g_raster_span_head_jump_3 = ft_raster_textured_span_head_3;
}
