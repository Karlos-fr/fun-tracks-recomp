/**
 * @file renderer_state_initialization.c
 * @brief Données de la navigation des pages de menu et une table de hachage du moteur de rendu.
 *
 * Les routines qui les emploient sont dans script_player_runtime.cpp (pages de menu) et
 * resource_memory.c (moteur de rendu) ; ce fichier ne garde que des données, placées ici par
 * l'ordre de l'original.
 */
#include "game/base_types.h"
#include "game/application/menu_object_records.h"
#include "render/software/resource_memory.h"
#include "game/renderer/renderer_state_initialization.h"

/** 1 de l'initialisation de la navigation des menus jusqu'à la fin de la première image ;
 *  à 0, chaque image remet à zéro le compteur d'octets sauvegardés de la page. */
/* Origine : 0x004C4E80 g_FtRendererUpdateActiveByOffset4C4E80. */
int32_t g_menu_is_first_navigation_frame;
/** Page de menu de départ de la navigation (FtMenuObjectRecord : la page des langues). */
/* Origine : 0x004C50D8 g_FtRendererDefaultEntryByOffset4C50D8. */
FtMenuObjectRecord *g_menu_root_page;
/** 1 quand le joueur revient en arrière depuis la page de départ : l'image suivante quitte les
 *  menus (résultat -1). */
/* Origine : 0x004C5134 g_FtRendererAbortRequestedByOffset4C5134. */
int32_t g_menu_is_exit_requested;
/** Nombre de caractères du texte en cours de saisie dans un champ de menu (nom du joueur). */
/* Origine : 0x004C513C g_FtRendererStringLengthByOffset4C513C. */
int32_t g_menu_text_input_length;

/** Table de hachage du moteur de rendu (état FtHashTableState de 16 octets : 16 entrées).
 *  Bizarrerie d'origine : initialisée au démarrage du moteur, jamais consultée. */
/* Origine : 0x0051FC20 g_FtRendererStateByOffset51FC20. */
FtHashTableState g_render_unread_hash_table;
