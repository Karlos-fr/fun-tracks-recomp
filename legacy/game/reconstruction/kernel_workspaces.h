#ifndef FUNTRACKS_KERNEL_WORKSPACES_H
#define FUNTRACKS_KERNEL_WORKSPACES_H
#include "base_types.h"

/* Opaque mixed x87/integer state. The union supplies the proven qword alignment. */
typedef union FtTriangleScanWorkspace {
    unsigned char bytes[400];
    double alignment;
} FtTriangleScanWorkspace;

extern FtTriangleScanWorkspace g_FtTriangleScanWorkspace;
extern unsigned char g_FtSoftwareRendererBlitWorkspace[32];
extern unsigned char g_FtSoftwareRendererSpanWorkspace[60];
extern unsigned char g_FtSoundVoiceKernelWorkspace[32];
extern int32_t g_FtRasterizerBlendedSpanEdgeState;
extern int32_t g_raster_framebuffer_pitch;
#endif
