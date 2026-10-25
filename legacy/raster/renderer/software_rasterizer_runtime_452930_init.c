/*
 * Scratch-buffer initializer 0x004528A0: a file of its own. It is compiled
 * code (FPO record) placed between two assembler sections of the
 * rasterizer library, right before 0x00452930 (software_rasterizer_runtime_452930_asm.asm);
 * LINK keeps an object's code in one piece, so no other C routine of
 * the library can share its object.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "renderer/software_rasterizer_runtime_452930_init.h"
#include <stdlib.h>

/* Origine : 0x004528A0 InitializeSoftwareRasterizerScratchBuffersAndBranchTables. */
/* Initialize scratch buffers and eight runtime branch targets.
 * Parameters: none.
 * Returns: nothing.
 * The targets are entries of the assembler block 0x00454678
 * (software_rasterizer_runtime_454678_asm.asm), public labels there. */
void ft_raster_initialize_software_rasterizer_scratch_buffers_and_branch_tables(void)
{
    extern char FtKernelAddress_00455B32[];
    extern char FtKernelAddress_00455B41[];
    extern char FtKernelAddress_00455B4E[];
    extern char FtKernelAddress_00455B66[];
    extern char FtKernelAddress_00455B9C[];
    extern char FtKernelAddress_00455BA2[];
    extern char FtKernelAddress_00455BAE[];
    extern char FtKernelAddress_00455BB9[];

    if (g_FtSoftwareRasterizerScratchInitialized == 0) {
        g_FtSoftwareRasterizerScratchBufferByOffset5C42EC = (FtAddress32)malloc(7208);
        g_FtSoftwareRasterizerScratchBufferByOffset5C42E8 = (FtAddress32)malloc(2408);
        g_FtSoftwareRasterizerScratchInitialized = 1;
    }

    g_FtSoftwareRasterizerBranchTargetByOffset5C42F0 = (FtCodePtr32)FtKernelAddress_00455BB9;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42F4 = (FtCodePtr32)FtKernelAddress_00455B9C;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42F8 = (FtCodePtr32)FtKernelAddress_00455BAE;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42FC = (FtCodePtr32)FtKernelAddress_00455BA2;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4310 = (FtCodePtr32)FtKernelAddress_00455B66;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4314 = (FtCodePtr32)FtKernelAddress_00455B32;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4318 = (FtCodePtr32)FtKernelAddress_00455B4E;
    g_FtSoftwareRasterizerBranchTargetByOffset5C431C = (FtCodePtr32)FtKernelAddress_00455B41;
}
