/* Renderer storage owner retained during command-unit regrouping.
 * COMMON/external layout and original object boundary remain unproven. */
#include "base_types.h"

/* Defined by world_scene.c (0x0049C9A0). */
extern int32_t g_render_triangle_orientation_xor_mask;

/* In the .data of the rasterizer assembly module (0x0049CA24). */
extern int32_t g_FtRendererClipMinimumXFixed;

/* In the .data of the rasterizer assembly module (0x0049CA28). */
extern int32_t g_FtRendererClipMinimumYFixed;

/* In the .data of the rasterizer assembly module (0x0049CA2C). */
extern int32_t g_FtRendererClipMaximumXFixed;

/* In the .data of the rasterizer assembly module (0x0049CA30). */
extern int32_t g_FtRendererClipMaximumYFixed;
