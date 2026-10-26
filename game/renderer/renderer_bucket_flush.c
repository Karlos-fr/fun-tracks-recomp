/* Renderer storage owner retained during command-unit regrouping.
 * COMMON/external layout and original object boundary remain unproven. */
#include "game/base_types.h"
#include "render/world/world_scene.h"
#include "game/renderer/renderer_bucket_flush.h"

/* Origine : 0x005C43B8 g_FtSpatialBucketHeadTableBase. */
FtRendererBucketNode **g_gfx_spatial_bucket_head_table_base;
