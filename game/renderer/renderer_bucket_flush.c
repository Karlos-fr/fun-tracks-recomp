/**
 * @file renderer_bucket_flush.c
 * @brief Têtes des listes de rendu par case spatiale.
 */
#include "game/base_types.h"
#include "render/world/world_scene.h"
#include "game/renderer/renderer_bucket_flush.h"

/* Origine : 0x005C43B8 g_FtSpatialBucketHeadTableBase. */
FtRendererBucketNode **g_gfx_spatial_bucket_head_table_base;
