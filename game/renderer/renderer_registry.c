/**
 * @file renderer_registry.c
 * @brief Données du rangement des images du moteur de rendu dans des pages de 64 Kio.
 *
 * Chaque page fait 256 lignes de 256 octets ; un bloc décrit une page ou une plage de lignes
 * d'une page. Les routines sont dans resource_memory.c.
 */
#include "render/software/resource_memory.h"
#include "game/renderer/renderer_registry.h"

/** Bloc vide (tout à zéro) recopié dans chaque nouveau bloc de page avant de le remplir. */
/* Origine : 0x0051FC00 g_FtRendererRegistryStateByOffset51FC00. */
FtRendererRegistryBlock g_render_image_page_block_template;

/** Première page de la liste des pages d'images (FtRendererRegistryBlock), 0 si aucune. */
/* Origine : 0x0051FE40 g_FtRendererRegistryHeadByOffset51FE40. */
FtRendererRegistryBlock *g_render_image_page_list_head;
