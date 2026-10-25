#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_RUNTIME_452180_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_RUNTIME_452180_H

#include "base_types.h"
#include "renderer/software_rasterizer_buffers.h"

/* Clip rectangle of the software renderer, 16.16 fixed point. */
extern long g_FtRendererClipMinimumXFixed;
extern long g_FtRendererClipMinimumYFixed;
extern long g_FtRendererClipMaximumXFixed;
extern long g_FtRendererClipMaximumYFixed;
extern long g_FtKernelScalar_0049CA34;

/* Words of the rasterizer assembler modules (public labels there). */
extern long FtKernelAddress_005C4324;
extern long FtKernelAddress_005C42B0;
extern long FtKernelAddress_005C4300;
extern long FtKernelAddress_005C4320;
extern long FtKernelAddress_005C42E4;
extern long FtKernelAddress_005C42C0[8];
extern long FtKernelAddress_005C42E0;
extern long FtKernelAddress_0049C9E8;
extern long FtKernelAddress_004BA57C;
extern long FtKernelAddress_004BA580;
extern long FtKernelAddress_004BA584;
extern long FtKernelAddress_004BA588;
extern long FtKernelAddress_004BA58C;
extern long FtKernelAddress_004BA590;
extern long FtKernelAddress_004BA594;
extern long FtKernelAddress_004BA598;
extern long FtKernelAddress_004BA59C;
extern long FtKernelAddress_004BA5A0;
extern long FtKernelAddress_004BA5A4;
extern long FtKernelAddress_004BA5A8;
extern long FtKernelAddress_004BA5B4;
extern long FtKernelAddress_004BA5C8;

/* Register-ABI kernels of the assembler modules. */
extern void FtKernelAddress_005D7000(void);
extern void FtKernelAddress_005D7200(void);
extern void FtKernelAddress_005D7240(void);
extern void FtKernelAddress_005D7270(void);
extern void FtKernelAddress_005D7380(void);
extern void FtKernelAddress_00455AD8(void);

void InitializeSoftwareRasterizerScratchBuffersByOffset452140(void);
void RasterizeTexturedTriangleByOffset452180(long *vertex);

#endif
