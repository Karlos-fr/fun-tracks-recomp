/**
 * @file renderer_registry.h
 * @brief Données globales définies par renderer_registry.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_REGISTRY_H
#define FT_GAME_RENDERER_RENDERER_REGISTRY_H

#include "game/base_types.h"
#include "render/software/resource_memory.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Bloc vide (tout à zéro) recopié dans chaque nouveau bloc de page avant de le remplir. */
extern FtRendererRegistryBlock g_render_image_page_block_template;
/** Première page de la liste des pages d'images (FtRendererRegistryBlock), 0 si aucune. */
extern FtRendererRegistryBlock *g_render_image_page_list_head;

#ifdef __cplusplus
}
#endif

#endif
