/**
 * @file renderer_state_snapshot.h
 * @brief État de navigation des pages du menu et sa copie.
 */
/**
 * @file renderer_state_snapshot.h
 * @brief Données globales définies par renderer_state_snapshot.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_STATE_SNAPSHOT_H
#define FT_GAME_RENDERER_RENDERER_STATE_SNAPSHOT_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Entrée choisie dans la page active. */
extern int32_t g_menu_active_entry_index;
/** Page de menu affichée. */
extern FtMenuObjectRecord *g_menu_active_page;
/** Profondeur de la page active dans la pile des pages. */
extern int32_t g_menu_active_slot;
/** Pile des pages ouvertes (16 au plus). */
extern FtMenuObjectRecord *g_menu_entry_by_slot[16];
/** Mode de joueur des menus. */
extern int16_t g_menu_player_mode;
/** Entrée choisie à chaque profondeur de la pile. */
extern int32_t g_menu_selection_by_slot[79];
/** Copie de la pile des pages. */
extern FtMenuObjectRecord *g_menu_snapshot_entry_by_slot[16];
/** Copie de l'entrée choisie. */
extern int32_t g_menu_snapshot_entry_index;
/** Copie de la page affichée. */
extern FtMenuObjectRecord *g_menu_snapshot_page;
/** Copie du mode de joueur. */
extern int16_t g_menu_snapshot_player_mode;
/** Copie de la page précédente. */
extern FtMenuObjectRecord *g_menu_snapshot_previous_page;
/** Copie des entrées choisies à chaque profondeur. */
extern int32_t g_menu_snapshot_selection_by_slot[16];
/** Copie de l'entrée choisie à l'image précédente. */
extern int32_t g_menu_snapshot_selection_index;
/** Copie de la profondeur de la page active. */
extern int32_t g_menu_snapshot_slot;

#ifdef __cplusplus
}
#endif

#endif
