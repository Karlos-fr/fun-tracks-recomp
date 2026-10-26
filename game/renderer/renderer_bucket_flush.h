/**
 * @file renderer_bucket_flush.h
 * @brief Têtes des listes de rendu par case spatiale.
 */
/**
 * @file renderer_bucket_flush.h
 * @brief Données globales définies par renderer_bucket_flush.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_BUCKET_FLUSH_H
#define FT_GAME_RENDERER_RENDERER_BUCKET_FLUSH_H

#include "game/base_types.h"
#include "render/world/world_scene.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Têtes des listes de rendu des 6 000 cases spatiales. */
extern FtRendererBucketNode **g_gfx_spatial_bucket_head_table_base;

#ifdef __cplusplus
}
#endif

#endif
