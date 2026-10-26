/**
 * @file renderer_state_initialization.h
 * @brief Données globales définies par renderer_state_initialization.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_STATE_INITIALIZATION_H
#define FT_GAME_RENDERER_RENDERER_STATE_INITIALIZATION_H

#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "render/software/resource_memory.h"

#ifdef __cplusplus
extern "C" {
#endif

/** 1 quand le joueur revient en arrière depuis la page de départ : l'image suivante quitte les
 *  menus (résultat -1). */
extern int32_t g_menu_is_exit_requested;
/** 1 de l'initialisation de la navigation des menus jusqu'à la fin de la première image ;
 *  à 0, chaque image remet à zéro le compteur d'octets sauvegardés de la page. */
extern int32_t g_menu_is_first_navigation_frame;
/** Page de menu de départ de la navigation (FtMenuObjectRecord : la page des langues). */
extern FtMenuObjectRecord *g_menu_root_page;
/** Nombre de caractères du texte en cours de saisie dans un champ de menu (nom du joueur). */
extern int32_t g_menu_text_input_length;
/** Table de hachage du moteur de rendu (état FtHashTableState de 16 octets : 16 entrées).
 *  Bizarrerie d'origine : initialisée au démarrage du moteur, jamais consultée. */
extern FtHashTableState g_render_unread_hash_table;

#ifdef __cplusplus
}
#endif

#endif
