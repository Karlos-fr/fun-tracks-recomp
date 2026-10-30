/**
 * @file settings_pages.h
 * @brief Recomp : pages de réglages communes aux menus et au menu pause.
 *
 * Origine : aucune ; ajout de la recomp. Une seule page OPTIONS D'AFFICHAGE, au même code et au même
 * aspect dans les menus (en 3D, à la place de la page d'origine) et dans le menu pause (ligne
 * OPTIONS) : les lignes de la page d'origine (moteur, format, filtrage…, g_menu_display_options_items),
 * puis les sous-pages ATMOSPHÈRE et 3DFX, ouvertes aussi par les entrées de la page OPTIONS. Lignes en
 * capsules : entrée et valeur en deux colonnes, la ligne choisie en clair, les lignes sans effet
 * grisées ; une page trop haute défile, avec les flèches des menus. Haut et bas changent de ligne
 * (sans revenir au début), gauche et droite changent la valeur, Entrée l'avance ou ouvre la sous-page,
 * Échap revient à la page d'avant.
 */
#ifndef FUNTRACKS_APPLICATION_SETTINGS_PAGES_H
#define FUNTRACKS_APPLICATION_SETTINGS_PAGES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Pages de réglages. */
typedef enum FtSettingsPage {
    FT_SETTINGS_PAGE_DISPLAY,    /**< OPTIONS D'AFFICHAGE : lignes du jeu et améliorations du rendu. */
    FT_SETTINGS_PAGE_ATMOSPHERE, /**< Météo, moment et ciel (docs/SKY_PLAN.md). */
    FT_SETTINGS_PAGE_3DFX,       /**< Différences de l'édition 3dfx (docs/3DFX_PLAN.md). */
    FT_SETTINGS_PAGE_COUNT
} FtSettingsPage;

/** Où la page est montrée : les menus, ou le menu pause d'une course. */
typedef enum FtSettingsPlace {
    FT_SETTINGS_PLACE_MENUS,
    FT_SETTINGS_PLACE_PAUSE
} FtSettingsPlace;

/** Plus grand nombre de pages ouvertes l'une sur l'autre. */
#define FT_SETTINGS_DEPTH 3

/** Pages ouvertes : la première, puis ses sous-pages, chacune avec sa ligne choisie. */
typedef struct FtSettingsView {
    int place;                           /**< Un FtSettingsPlace. */
    int depth;                           /**< Pages ouvertes ; 0 : fermée. */
    int pages[FT_SETTINGS_DEPTH];        /**< FtSettingsPage de chaque niveau. */
    int selection[FT_SETTINGS_DEPTH];    /**< Ligne choisie de chaque niveau. */
    int first[FT_SETTINGS_DEPTH];        /**< Première ligne montrée de chaque niveau. */
} FtSettingsView;

/**
 * @brief Ouvre une page sur sa première ligne.
 * @param view Pages ouvertes.
 * @param page Un FtSettingsPage.
 * @param place Un FtSettingsPlace.
 */
void ft_settings_view_open(FtSettingsView *view, int page, int place);

/**
 * @brief Touche appuyée dans la page ouverte.
 * @param view Pages ouvertes.
 * @param key Un FtKeyCode (flèches, Entrée, Échap).
 * @return 1 si Échap a fermé la première page (les pages sont fermées), 0 sinon.
 */
int ft_settings_view_press(FtSettingsView *view, int key);

/**
 * @brief Dessine la page ouverte dans un panneau en capsules (pris comme cible logicielle ; l'appelant
 *        rend la sienne), puis la pose sur une image.
 * @param view Pages ouvertes.
 * @param panel Pixels du panneau (width × FT_MENU_PILL_ROWS_HEIGHT(rows) octets).
 * @param surface Surface couverte du panneau, de même taille.
 * @param width Largeur du panneau.
 * @param rows Rangées du panneau : titre, une rangée vide, puis les lignes.
 * @param language Langue des textes.
 * @param destination Coin du panneau dans l'image.
 * @param destination_pitch Octets d'une ligne de l'image.
 */
void ft_settings_view_draw(FtSettingsView *view, uint8_t *panel, uint8_t *surface, int width, int rows, int language,
                           uint8_t *destination, int destination_pitch);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_APPLICATION_SETTINGS_PAGES_H */
