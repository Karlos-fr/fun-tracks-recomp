#ifndef FUNTRACKS_KERNEL_WORKSPACES_H
#define FUNTRACKS_KERNEL_WORKSPACES_H
#include "game/base_types.h"

/* Opaque mixed x87/integer state. The union supplies the proven qword alignment. */
typedef union FtTriangleScanWorkspace {
    unsigned char bytes[400];
    double alignment;
} FtTriangleScanWorkspace;

extern FtTriangleScanWorkspace g_raster_triangle_scan_workspace;
extern unsigned char g_render_blit_workspace[32];
extern unsigned char g_render_span_workspace[60];
extern unsigned char g_audio_voice_kernel_workspace[32];
extern int32_t g_raster_blended_span_edge_state;
extern int32_t g_raster_framebuffer_pitch;
#endif
