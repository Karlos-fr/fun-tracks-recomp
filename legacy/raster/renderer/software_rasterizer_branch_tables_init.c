/*
 * Scratch-buffer initializer 0x004528A0: a file of its own. It is compiled
 * code (FPO record) placed between two assembler sections of the
 * rasterizer library, right before 0x00452930 (software_rasterizer_dispatch_block_asm.asm);
 * LINK keeps an object's code in one piece, so no other C routine of
 * the library can share its object.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "renderer/software_rasterizer_branch_tables_init.h"
#include <stdlib.h>

/* Origine : 0x004528A0 InitializeSoftwareRasterizerScratchBuffersAndBranchTables. */
/* Initialize scratch buffers and eight runtime branch targets.
 * Parameters: none.
 * Returns: nothing.
 * The targets are entries of the assembler block 0x00454678
 * (software_rasterizer_textured_span_block_asm.asm), public labels there. */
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
        g_raster_textured_edge_rows = (FtAddress32)malloc(7208);
        g_raster_plain_edge_rows = (FtAddress32)malloc(2408);
        g_raster_edge_rows_allocated = 1;
    }

    g_FtSoftwareRasterizerBranchTargetByOffset5C42F0 = (FtCodePtr32)ft_raster_textured_span_next_row;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42F4 = (FtCodePtr32)ft_raster_textured_span_tail_1;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42F8 = (FtCodePtr32)ft_raster_textured_span_tail_2;
    g_FtSoftwareRasterizerBranchTargetByOffset5C42FC = (FtCodePtr32)ft_raster_textured_span_tail_3;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4310 = (FtCodePtr32)ft_raster_textured_span_body;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4314 = (FtCodePtr32)ft_raster_textured_span_head_1;
    g_FtSoftwareRasterizerBranchTargetByOffset5C4318 = (FtCodePtr32)ft_raster_textured_span_head_2;
    g_FtSoftwareRasterizerBranchTargetByOffset5C431C = (FtCodePtr32)ft_raster_textured_span_head_3;
}
