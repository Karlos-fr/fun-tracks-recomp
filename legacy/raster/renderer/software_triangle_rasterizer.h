#ifndef FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H
#define FUNTRACKS_SOFTWARE_TRIANGLE_RASTERIZER_H

#include "base_types.h"
#include "renderer/software_rasterizer_buffers.h"
#include "renderer/software_triangle_rasterization.h"

/* Native x86 triangle record; only the accessed fields are named. */
typedef struct FtSoftwareTrianglePrimitive {
    long type;
    long field_04;
    unsigned char vertex_and_mapping_data[60];
    long field_44;
} FtSoftwareTrianglePrimitive;


void ft_raster_prepare_software_triangle_edges(void);
void ft_raster_sort_software_triangle_vertices(const FtSoftwareTrianglePrimitive *primitive);
void ft_raster_prepare_software_triangle_scan_conversion(void);
void ft_raster_rasterize_software_triangle(const FtSoftwareTrianglePrimitive *primitive);

extern const unsigned char g_FtRdataConstantBlock_0047AEC0[];
extern unsigned char g_FtSoftwareRasterizerStatePartial5C4338[128];
extern long g_FtObservedAbsoluteData_005C4328;
extern long g_FtObservedAbsoluteData_005C432C;
extern long g_FtObservedAbsoluteData_005C4330;
/* Existing second-span word; storage stays in the previous-span block. */
/* Interior words of the primary scan record; storage remains in its byte block. */
extern long g_FtRendererClipMinimumYFixed;
extern long g_FtRendererClipMaximumYFixed;
void PrepareFpuTriangleScanRuntime45390C(void);
int ft_platform_reset_direct_input_state(void);

#endif
