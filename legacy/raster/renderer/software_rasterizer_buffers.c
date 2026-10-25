#include "renderer/software_rasterizer_buffers.h"

/* The span kernel branch table 0x005C42F0..0x005C431F lives with the
 * assembler state (software_rasterizer_bss_asm.asm): the kernel indexes it
 * across all its entries. */

/* Existing storage owner; original contiguous data contribution remains unproven. */
/* In the .data of the rasterizer assembly module (0x004B3CDC). */
extern int32_t g_FtSoftwareRasterizerScratchInitialized;
// GLOBAL: FUNWIN 0x005C42E8
FtAddress32 g_FtSoftwareRasterizerScratchBufferByOffset5C42E8;
// GLOBAL: FUNWIN 0x005C42EC
FtAddress32 g_FtSoftwareRasterizerScratchBufferByOffset5C42EC;
