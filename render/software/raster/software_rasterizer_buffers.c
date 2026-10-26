/**
 * @file software_rasterizer_buffers.c
 * @brief Zones de travail des bords de triangles du rastériseur.
 */
#include "render/software/raster/software_rasterizer_buffers.h"

/* La table des sauts du noyau de ligne (0x005C42F0..0x005C431F) est avec l'état
 * assembleur : le noyau la parcourt en entier. */

/* Existing storage owner; original contiguous data contribution remains unproven. */
/* Origine : 0x005C42E8 g_FtSoftwareRasterizerScratchBufferByOffset5C42E8. */
uint8_t *g_raster_plain_edge_rows;
/* Origine : 0x005C42EC g_FtSoftwareRasterizerScratchBufferByOffset5C42EC. */
uint8_t *g_raster_textured_edge_rows;
