#include "reconstruction/absolute_symbols.h"
#include "reconstruction/kernel_workspaces.h"

/* Data only. The initialization kernel that fills these tables
 * (0x0044F1A0) is assembler: it has no FPO record and the command
 * dispatcher follows it at an odd address with no fill, so both are one
 * section of software_rasterizer_command_dispatcher_asm.asm. The file of
 * origin of this data is not proven: it lies inside the assembler data
 * block 0x0049C9DC..0x004BA650. */

/* Storage filled by the kernel. The width lives in kernel_workspaces.c
 * (g_raster_framebuffer_pitch); the height, the 600 scanline offsets and the
 * 15002 reciprocals follow it in the original .data section. */
/* In the .data of the rasterizer assembly module (0x0049CA38). */
extern int32_t g_FtSoftwareRasterizerHeight;

/* In the .data of the rasterizer assembly module (0x0049CA3C). */
extern uint32_t g_FtSoftwareRasterizerScanlineOffsets[600];

/* Entry i (1-based) holds floor(65536 / i) - 1; entry 0 is 65535. */
/* In the .data of the rasterizer assembly module (0x0049D3A0). */
extern uint32_t g_FtSoftwareRasterizerReciprocalTable[15002];
