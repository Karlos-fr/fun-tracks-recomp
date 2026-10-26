/**
 * @file renderer_resource_pair_cleanup.h
 * @brief Images des entrées de la page active du menu.
 */
/**
 * @file renderer_resource_pair_cleanup.h
 * @brief Données globales définies par renderer_resource_pair_cleanup.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_RESOURCE_PAIR_CLEANUP_H
#define FT_GAME_RENDERER_RENDERER_RESOURCE_PAIR_CLEANUP_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Entrée choisie à l'image précédente. */
extern int32_t g_menu_previous_entry_index;
/** Page affichée à l'image précédente. */
extern FtMenuObjectRecord *g_menu_previous_page;
/** Allocation des images des entrées. */
extern void *g_menu_resource_pair_allocation;
/** Images des entrées de la page active (50 paires). */
extern FtRendererResourcePair g_menu_resource_pairs[50];

#ifdef __cplusplus
}
#endif

#endif
