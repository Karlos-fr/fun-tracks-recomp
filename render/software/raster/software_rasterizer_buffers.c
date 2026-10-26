#include "render/software/raster/software_rasterizer_buffers.h"

/* The span kernel branch table 0x005C42F0..0x005C431F lives with the
 * assembler state (software_rasterizer_bss_asm.asm): the kernel indexes it
 * across all its entries. */

/* Existing storage owner; original contiguous data contribution remains unproven. */
/* In the .data of the rasterizer assembly module (0x004B3CDC). */
extern int32_t g_raster_edge_rows_allocated;
/* Origine : 0x005C42E8 g_FtSoftwareRasterizerScratchBufferByOffset5C42E8. */
uint8_t *g_raster_plain_edge_rows;
/* Origine : 0x005C42EC g_FtSoftwareRasterizerScratchBufferByOffset5C42EC. */
uint8_t *g_raster_textured_edge_rows;
