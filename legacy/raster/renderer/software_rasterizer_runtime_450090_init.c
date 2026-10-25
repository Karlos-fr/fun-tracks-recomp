/*
 * Scratch-buffer initializer 0x00450050: a file of its own. It is compiled
 * code (FPO record) placed between two assembler sections of the
 * rasterizer library, right before 0x00450090 (software_rasterizer_runtime_450090_asm.asm);
 * LINK keeps an object's code in one piece, so no other C routine of
 * the library can share its object.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "renderer/software_rasterizer_runtime_450090_init.h"
#include <stdlib.h>

/* Origine : 0x00450050 InitializeSoftwareRasterizerScratchBuffers. */
/* Allocate the two shared scratch buffers once.
 * Parameters: none.
 * Returns: nothing.
 */
void ft_raster_initialize_software_rasterizer_scratch_buffers(void)
{
    if (g_FtSoftwareRasterizerScratchInitialized == 0) {
        g_FtSoftwareRasterizerScratchBufferByOffset5C42EC = (FtAddress32)malloc(7208);
        g_FtSoftwareRasterizerScratchBufferByOffset5C42E8 = (FtAddress32)malloc(2408);
        g_FtSoftwareRasterizerScratchInitialized = 1;
    }
}
