/**
 * @file software_rasterizer_scratch_init.c
 * @brief Zones de travail du rastériseur (0x00450050).
 *
 * Fichier d'origine à part : code compilé placé entre deux sections assembleur, juste avant
 * 0x00450090.
 */
#include "render/software/raster/software_rasterizer_scratch_init.h"
#include <stdlib.h>
#include "game/data/absolute_symbols.h"

/* Origine : 0x00450050 InitializeSoftwareRasterizerScratchBuffers. */
/* Allocate the two shared scratch buffers once.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_raster_initialize_software_rasterizer_scratch_buffers(void)
{
    if (g_raster_edge_rows_allocated == 0) {
        g_raster_textured_edge_rows = (uint8_t *)malloc(7208);
        g_raster_plain_edge_rows = (uint8_t *)malloc(2408);
        g_raster_edge_rows_allocated = 1;
    }
}
