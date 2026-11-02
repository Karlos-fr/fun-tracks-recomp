/**
 * @file menu_pills.h
 * @brief Recomp : textes posés sur leurs capsules, comme les entrées des pages de menu d'origine.
 *
 * Origine : aucune ; ajout de la recomp, au-dessus des régions du jeu d'origine (region_rendering.h).
 * Les polices des menus sont dessinées pour ces fonds : sans capsule, chaque lettre garde son carré
 * de couleur et le texte devient illisible. Une capsule rouge porte une entrée (polices 0, 1, 4), une
 * bleue une valeur (polices 2, 3, 5). Les textes suivent la grille des pages, une ligne tous les 19
 * pixels ; deux capsules de lignes voisines se raccordent comme dans les menus d'origine.
 *
 * Usage : ft_menu_pills_begin, un ft_menu_pills_add par texte, puis ft_menu_pills_draw (toutes les
 * capsules, puis les textes par-dessus). Les routines d'origine qui composent leurs propres régions
 * gardent leurs appels directs.
 */
#ifndef FUNTRACKS_MENU_PILLS_H
#define FUNTRACKS_MENU_PILLS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Hauteur d'une ligne de la grille des menus et de ses capsules. */
#define FT_MENU_PILL_ROW_HEIGHT 19
/** Marge d'une capsule de chaque côté de son texte. */
#define FT_MENU_PILL_MARGIN 13
/** Écart conseillé entre la capsule d'une entrée et celle de sa valeur. */
#define FT_MENU_PILL_GAP (2 * FT_MENU_PILL_MARGIN + 8)
/** Textes d'une image au plus. */
#define FT_MENU_PILL_TEXT_MAX 32
/** Longueur maximale d'un texte, zéro compris. */
#define FT_MENU_PILL_TEXT_CAPACITY 96

/** Longueur de la barre d'un curseur (docs/ATMOSPHERE_PLAN.md), avant sa valeur écrite. */
#define FT_MENU_PILL_SLIDER_WIDTH 64
/** Écart entre la barre d'un curseur et sa valeur écrite. */
#define FT_MENU_PILL_SLIDER_GAP 6

/** Ligne de base du texte de la ligne row de la grille. */
#define FT_MENU_PILL_TEXT_Y(row) (12 + FT_MENU_PILL_ROW_HEIGHT * (row))
/** Hauteur d'une image de rows lignes, capsules comprises. */
#define FT_MENU_PILL_ROWS_HEIGHT(rows) (FT_MENU_PILL_ROW_HEIGHT * (rows) + 16)

/** Polices des menus (g_app_system_font_handles) et leur capsule. */
typedef enum FtMenuPillFont {
    FT_MENU_PILL_FONT_NORMAL = 0,       /**< Entrée ; capsule rouge. */
    FT_MENU_PILL_FONT_CHOSEN = 1,       /**< Entrée choisie ; capsule rouge. */
    FT_MENU_PILL_FONT_VALUE = 2,        /**< Valeur ; capsule bleue. */
    FT_MENU_PILL_FONT_VALUE_CHOSEN = 3, /**< Valeur choisie ; capsule bleue. */
    FT_MENU_PILL_FONT_GREY = 4,         /**< Entrée sans effet ; capsule rouge. */
    FT_MENU_PILL_FONT_VALUE_GREY = 5    /**< Valeur sans effet ; capsule bleue. */
} FtMenuPillFont;

/** Placement d'un texte sur sa colonne. */
typedef enum FtMenuPillAlign {
    FT_MENU_PILL_ALIGN_LEFT,  /**< x est le bord gauche du texte. */
    FT_MENU_PILL_ALIGN_CENTER /**< x est le centre du texte. */
} FtMenuPillAlign;

/** Un texte en attente de sa capsule. */
typedef struct FtMenuPillText {
    char text[FT_MENU_PILL_TEXT_CAPACITY]; /**< Texte. */
    int font;                              /**< Police (FtMenuPillFont). */
    int x;                                 /**< Bord gauche du texte. */
    int row;                               /**< Ligne de la grille. */
} FtMenuPillText;

/** Barre d'un curseur en attente de sa capsule. */
typedef struct FtMenuPillSlider {
    int x;              /**< Bord gauche de la barre. */
    int row;            /**< Ligne de la grille. */
    int position;       /**< Position du repère, de 0 à position_count - 1. */
    int position_count; /**< Nombre de positions. */
    int is_grey;        /**< Non nul pour un curseur sans effet. */
} FtMenuPillSlider;

/** Image en cours de dessin : ses pixels, sa surface, ses textes et ses curseurs. */
typedef struct FtMenuPills {
    uint8_t *pixels;                              /**< Pixels d'une couleur chacun, 0 transparent. */
    uint8_t *surface;                             /**< Non nul sur les capsules et les images (même
                                                   *   taille que pixels) : la couleur 0 y est du noir. */
    int pitch;                                    /**< Octets d'une ligne. */
    int height;                                   /**< Lignes. */
    int count;                                    /**< Textes ajoutés. */
    FtMenuPillText texts[FT_MENU_PILL_TEXT_MAX];  /**< Textes ajoutés. */
    int slider_count;                             /**< Curseurs ajoutés. */
    FtMenuPillSlider sliders[FT_MENU_PILL_TEXT_MAX]; /**< Curseurs ajoutés. */
} FtMenuPills;

/**
 * @brief Largeur d'un texte dans une police des menus.
 * @param text Texte.
 * @param font Police (FtMenuPillFont).
 * @return Largeur en pixels.
 */
int ft_menu_pill_text_width(const char *text, int font);

/**
 * @brief Commence une image : effacée (transparente), sans capsule ni texte, prise comme cible du
 *        dessin logiciel (les images du jeu, comme les fiches des voitures, peuvent s'y dessiner
 *        avant ft_menu_pills_draw).
 * @param pills Image.
 * @param pixels Pixels (pitch × height octets).
 * @param surface Surface couverte (pitch × height octets), remplie par ft_menu_pills_draw.
 * @param pitch Octets d'une ligne.
 * @param height Lignes.
 */
void ft_menu_pills_begin(FtMenuPills *pills, uint8_t *pixels, uint8_t *surface, int pitch, int height);

/**
 * @brief Ajoute un texte sur sa capsule. Un texte vide n'a pas de capsule.
 * @param pills Image.
 * @param text Texte (recopié).
 * @param font Police (FtMenuPillFont), qui choisit la couleur de la capsule.
 * @param x Colonne (voir align).
 * @param row Ligne de la grille.
 * @param align Placement sur x.
 * @return Largeur du texte en pixels.
 */
int ft_menu_pills_add(FtMenuPills *pills, const char *text, int font, int x, int row, FtMenuPillAlign align);

/**
 * @brief Ajoute un curseur sur une capsule de valeur : une barre de FT_MENU_PILL_SLIDER_WIDTH pixels
 *        avec son repère, puis sa valeur écrite.
 * @param pills Image.
 * @param text Valeur écrite (recopiée).
 * @param font Police de la valeur (FT_MENU_PILL_FONT_VALUE, _CHOSEN ou _GREY).
 * @param x Bord gauche de la barre.
 * @param row Ligne de la grille.
 * @param position Position du repère, de 0 à position_count - 1.
 * @param position_count Nombre de positions (au moins 2).
 * @return Largeur de la barre et de la valeur, en pixels.
 */
int ft_menu_pills_add_slider(FtMenuPills *pills, const char *text, int font, int x, int row, int position,
                             int position_count);

/**
 * @brief Dessine les capsules, les barres des curseurs, puis les textes ajoutés, et retient la surface couverte (capsules et
 *        images déjà dessinées). La cible du dessin logiciel reste l'image : l'appelant rend la sienne.
 * @param pills Image.
 */
void ft_menu_pills_draw(FtMenuPills *pills);

/**
 * @brief Pose l'image dessinée sur une autre : les pixels de sa surface y sont recopiés tels quels et
 *        marqués comme interface en 3D. Le contour noir des lettres a la couleur 0, celle du vide :
 *        seule la surface dit qu'il est opaque (sans elle, le décor 3D passait par les lettres). Pas
 *        de table de composition : faite pour les ombres, elle changerait des pixels des lettres.
 * @param pills Image dessinée.
 * @param height Lignes à poser, depuis la première.
 * @param destination Pixel de destination du coin haut gauche de l'image.
 * @param destination_pitch Octets d'une ligne de la destination.
 */
void ft_menu_pills_copy(const FtMenuPills *pills, int height, uint8_t *destination, int destination_pitch);

#ifdef __cplusplus
}
#endif

#endif /* FUNTRACKS_MENU_PILLS_H */
