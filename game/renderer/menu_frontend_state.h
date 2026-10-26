/**
 * @file menu_frontend_state.h
 * @brief Données de la séquence des menus lues seulement par le rendu des menus.
 *
 * Définitions dans legacy/game/reconstruction/global_data_links.c, à leur place d'origine ;
 * lectures dans update_frontend_sequence_frame.cpp et initialize_menu_resources_and_state.cpp.
 */
#ifndef FUNTRACKS_RENDERER_MENU_FRONTEND_STATE_H
#define FUNTRACKS_RENDERER_MENU_FRONTEND_STATE_H

#include "game/base_types.h"
#include "render/software/sprite_descriptor.h"

/** Valeur de g_menu_applied_cd_track_setting avant toute lecture du CD. */
#define FT_MENU_CD_TRACK_SETTING_NONE (-99)
/** Nombre de manettes lues par les menus. */
#define FT_MENU_PAD_COUNT 2
/** Déviation d'un axe de manette au-delà de laquelle les menus y voient une direction. */
#define FT_MENU_PAD_AXIS_THRESHOLD 25

/** Axes de manette déjà traduits en touche fléchée : une direction ne produit qu'un appui tant
 *  que l'axe n'est pas revenu au centre. */
typedef struct FtMenuPadAxisLatches {
    int32_t is_horizontal_held[FT_MENU_PAD_COUNT]; /**< +0x00, gauche ou droite (DIK_LEFT/RIGHT). */
    int32_t is_vertical_held[FT_MENU_PAD_COUNT];   /**< +0x08, haut ou bas (DIK_UP/DOWN). */
} FtMenuPadAxisLatches;

/** Boutons de manette déjà traduits en touche, même principe que FtMenuPadAxisLatches. */
typedef struct FtMenuPadButtonLatches {
    int32_t is_confirm_held[FT_MENU_PAD_COUNT]; /**< +0x00, premier bouton : Entrée. */
    int32_t is_back_held[FT_MENU_PAD_COUNT];    /**< +0x08, deuxième bouton : Échap. */
} FtMenuPadButtonLatches;

/** Palette des menus et cinq ressources du rendu libérées à la fermeture. */
typedef struct FtMenuPaletteResources {
    uint8_t *palette;               /**< +0x00, 768 octets lus de menu.col (décalage 8). */
    FtSoftwareRendererResourceHandle *sprite_handles[5]; /**< +0x04, mis à 0 à l'initialisation, libérés à la
                                         fermeture. Bizarrerie d'origine : rien ne les remplit. */
} FtMenuPaletteResources;

/** Table de couleurs 256×256 des menus (menu.tab), dans une allocation de 128 Kio. */
typedef struct FtMenuColorTable {
    uint8_t *table;                 /**< +0x00, début de la table, aligné sur 64 Kio. */
    uint8_t *allocation;            /**< +0x04, allocation d'origine, libérée à la fermeture. */
} FtMenuColorTable;

/** Axes des manettes déjà traduits en touche fléchée. Origine : 0x004BE5E0. */
extern FtMenuPadAxisLatches g_menu_pad_axis_latches;
/** Palette des menus et ressources libérées à la fermeture. Origine : 0x004BE614. */
extern FtMenuPaletteResources g_menu_palette_resources;
/** Réglage de la musique (g_settings_menu.cd_track) déjà appliqué au lecteur de CD ; -99 au
 *  départ pour forcer la première lecture. Origine : 0x004BE62C. */
extern int32_t g_menu_applied_cd_track_setting;
/** Images de la séquence des menus affichées depuis l'initialisation. Origine : 0x004BE72C. */
extern int32_t g_menu_frame_count;
/** Boutons des manettes déjà traduits en touche. Origine : 0x004BE830. */
extern FtMenuPadButtonLatches g_menu_pad_button_latches;
/** Table de couleurs des menus (menu.tab). Origine : 0x004BE86C. */
extern FtMenuColorTable g_menu_color_table;
/** Image flaggor.pic (drapeaux), 38 796 octets. Origine : 0x004BE8A8. */
extern uint8_t *g_menu_flags_picture;
/** Image ign_logo.pic, 9 861 octets. Origine : 0x004BEB48. */
extern uint8_t *g_menu_ign_logo_picture;

#endif /* FUNTRACKS_RENDERER_MENU_FRONTEND_STATE_H */
