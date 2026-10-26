/**
 * @file renderer_resource_pair_cleanup.c
 * @brief Images des entrées de la page active du menu ; leur libération (0x00410C60)
 * est dans script_player_runtime.cpp.
 */
#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "game/renderer/renderer_resource_pair_cleanup.h"

/* Origine : 0x004C4CB0 g_FtRendererResourcePairs4C4CB0. */
FtRendererResourcePair g_menu_resource_pairs[50];
/* Origine : 0x004C4E40 g_FtRendererResourcePairsEnd4C4E40 (deux mots après les 50 paires). */
FtMenuObjectRecord *g_menu_previous_page;
int32_t g_menu_previous_entry_index;
/* Origine : 0x004C5108 g_FtRendererResourcePairAllocation4C5108. */
void *g_menu_resource_pair_allocation;
