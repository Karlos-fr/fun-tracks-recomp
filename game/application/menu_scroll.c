/**
 * @file menu_scroll.c
 * @brief Défilement des pages du menu trop hautes pour l'écran (voir menu_scroll.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/WIDESCREEN_PLAN.md, étape 1). Les lignes d'une page
 * suivent la règle de ft_app_update_and_render_main_menu (0x00409F90) : 19 pixels par entrée,
 * sous l'ordonnée de la première, plus 5 pixels de bord.
 */
#include "game/application/menu_scroll.h"

#include <stddef.h>
#include <string.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_text_tables.h"
#include "game/data/global_data_links.h"
#include "game/ui/lft_file.h"
#include "platform/ft_fs.h"
#include "render/ft_render.h"

/** Police des flèches : celle des valeurs choisies (bleu clair). */
#define ARROW_FONT_PATH "baltazar\\data\\bluelite.lft"
/** Glyphe de la flèche vers le haut ; la flèche vers le bas est ce glyphe retourné. */
#define ARROW_GLYPH '^'
/** Taille maximale du glyphe gardé. */
#define ARROW_MAX_PIXELS 1024

/** Page dont la partie affichée est connue. */
static const FtMenuObjectRecord *s_page;
/** Première entrée affichée de s_page. */
static int32_t s_first;
/** Bleus de la bulle des valeurs (fond, reflet, ombres), sur lesquels les glyphes de
 *  bluelite.lft sont dessinés. */
static const uint8_t k_bubble_blues[] = { 180, 187, 188, 190 };

/** Pixels du glyphe de la flèche (0 : pas encore lu ; -1 : police absente). */
static uint8_t s_arrow_pixels[ARROW_MAX_PIXELS];
/** Non nul pour les pixels du fond du glyphe, laissés transparents. */
static uint8_t s_arrow_is_background[ARROW_MAX_PIXELS];
static int32_t s_arrow_width;
static int32_t s_arrow_height;
static int s_arrow_state;

/**
 * @brief Hauteur de l'écran des menus (la bande du jeu), en pixels.
 * @return La hauteur.
 */
static int32_t screen_height(void)
{
    return (int32_t)g_display_dimensions[g_gfx_display_mode_index].height;
}

/**
 * @brief Bas de la place des lignes, en pixels de la bande du jeu : le bas de l'écran des menus, plus
 *        la marge du bas de l'image haute en 3D (menu_canvas.h).
 * @return Ordonnée du bas de la place.
 */
static int32_t rows_bottom(void)
{
    return screen_height() + ft_menu_canvas_margin();
}

/**
 * @brief Ordonnée à l'écran du haut des lignes de la page (règle de 0x00409F90).
 * @param page Page du menu.
 * @return L'ordonnée, en pixels.
 */
static int32_t rows_top(const FtMenuObjectRecord *page)
{
    return page->items[0].captions->image_y + screen_height() / 2 - 4;
}

/**
 * @brief Nombre de cases de la place des lignes de la page (toutes ses entrées si elle tient) : entrées
 *        affichées et flèches (voir menu_scroll.h).
 */
int32_t ft_menu_scroll_visible_count(const FtMenuObjectRecord *page)
{
    int32_t count;

    if (page == NULL || page->item_count <= 0 || page->items[0].captions == NULL) {
        return page != NULL ? page->item_count : 0;
    }
    count = (rows_bottom() - 1 - 5 - rows_top(page)) / FT_MENU_SCROLL_ROW_HEIGHT;
    if (count >= page->item_count) {
        return page->item_count;
    }
    return count < 1 ? 1 : count;
}

/**
 * @brief Entrées affichées quand la première est first : les cases de la place, moins celle de la
 *        flèche du haut (des entrées cachées au-dessus) et celle de la flèche du bas (au-dessous).
 * @param page Page du menu.
 * @param first Première entrée affichée.
 * @return Nombre d'entrées affichées (au moins une).
 */
static int32_t shown_count(const FtMenuObjectRecord *page, int32_t first)
{
    int32_t slots = ft_menu_scroll_visible_count(page);
    int32_t shown;

    if (slots >= page->item_count) {
        return page->item_count;
    }
    shown = slots - (first > 0 ? 1 : 0);
    if (first + shown < page->item_count) {
        --shown;
    }
    return shown < 1 ? 1 : shown;
}

/** @brief Fait suivre l'entrée choisie par la partie affichée (voir menu_scroll.h). */
int ft_menu_scroll_update(const FtMenuObjectRecord *page)
{
    int32_t visible = ft_menu_scroll_visible_count(page);
    int32_t first;
    int32_t low;
    int32_t high;
    int32_t reach;

    if (page != s_page) {
        s_page = page;
        s_first = 0;
    }
    if (page == NULL) {
        return 0;
    }
    /* L'entrée choisie, avec les entrées grisées qui la suivent ou la précèdent : on ne peut pas
     * les choisir, et elles restent visibles (FORMAT, dernière ligne, grisée en logiciel). */
    low = page->selected_item;
    high = page->selected_item;
    /* Place des entrées : les cases, moins les deux des flèches quand la page défile. */
    reach = visible >= page->item_count ? visible : visible - 2;
    while (low > 0 && page->items[low - 1].is_enabled == 0 && page->selected_item - (low - 1) < reach) {
        --low;
    }
    while (high + 1 < page->item_count && page->items[high + 1].is_enabled == 0 && high + 1 - low < reach) {
        ++high;
    }
    first = s_first;
    if (visible >= page->item_count) {
        first = 0;
    } else {
        /* Les flèches prennent des cases : la partie affichée dépend de sa première entrée. */
        if (low < first) {
            first = low;
        }
        while (high >= first + shown_count(page, first) && first < page->item_count - 1) {
            ++first;
        }
        /* Pas de case vide en bas : la dernière entrée reste au bas de la place. */
        while (first > 0 && first - 1 + shown_count(page, first - 1) >= page->item_count && first - 1 <= low) {
            --first;
        }
    }
    if (first < 0) {
        first = 0;
    }
    if (first == s_first) {
        return 0;
    }
    s_first = first;
    return 1;
}

/** @brief Indique si une entrée est dans la partie affichée de la page (voir menu_scroll.h). */
int ft_menu_scroll_is_visible(const FtMenuObjectRecord *page, int32_t index)
{
    int32_t first = page == s_page ? s_first : 0;

    return index >= first && index < first + shown_count(page, first);
}

/**
 * @brief Décalage vertical des entrées de la page, en pixels : la première affichée prend la première
 *        case, ou la deuxième sous la flèche du haut (voir menu_scroll.h).
 */
int32_t ft_menu_scroll_offset(const FtMenuObjectRecord *page)
{
    if (page != s_page || s_first == 0) {
        return 0;
    }
    return -(s_first - 1) * FT_MENU_SCROLL_ROW_HEIGHT;
}

/**
 * @brief Dit si le texel est un bleu de la bulle des valeurs.
 * @param texel Index de couleur.
 * @return Non nul pour un bleu de la bulle.
 */
static int is_bubble_blue(uint8_t texel)
{
    size_t index;

    for (index = 0; index < sizeof(k_bubble_blues); ++index) {
        if (texel == k_bubble_blues[index]) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Marque le fond du glyphe : les bleus de la bulle reliés à ses bords (remplissage depuis
 *        les bords) ; les bleus enfermés dans la flèche restent dessinés.
 */
static void mark_arrow_background(void)
{
    int changed = 1;
    int32_t row;
    int32_t column;

    memset(s_arrow_is_background, 0, sizeof(s_arrow_is_background));
    while (changed) {
        changed = 0;
        for (row = 0; row < s_arrow_height; ++row) {
            for (column = 0; column < s_arrow_width; ++column) {
                int32_t index = row * s_arrow_width + column;
                int is_edge = row == 0 || column == 0 || row == s_arrow_height - 1 || column == s_arrow_width - 1;

                if (s_arrow_is_background[index] || !is_bubble_blue(s_arrow_pixels[index])) {
                    continue;
                }
                if (is_edge || (row > 0 && s_arrow_is_background[index - s_arrow_width]) ||
                    (row < s_arrow_height - 1 && s_arrow_is_background[index + s_arrow_width]) ||
                    s_arrow_is_background[index - 1] || s_arrow_is_background[index + 1]) {
                    s_arrow_is_background[index] = 1;
                    changed = 1;
                }
            }
        }
    }
}

/**
 * @brief Lit le glyphe de la flèche dans la police des valeurs, une fois.
 * @return Non nul si le glyphe est disponible.
 */
static int load_arrow(void)
{
    size_t size = 0;
    void *data;
    FtLftFile font;
    int32_t glyph = ARROW_GLYPH - ' '; /* Le premier glyphe des polices est l'espace. */

    if (s_arrow_state != 0) {
        return s_arrow_state > 0;
    }
    s_arrow_state = -1;
    data = ft_fs_load_file(ARROW_FONT_PATH, &size);
    if (data == NULL) {
        return 0;
    }
    if (ft_lft_file_parse(data, size, &font) == FT_LFT_FILE_OK && font.glyph_offsets[glyph] != -1 &&
        (int32_t)font.glyph_widths[glyph] * font.glyph_height <= ARROW_MAX_PIXELS) {
        s_arrow_width = (int32_t)font.glyph_widths[glyph];
        s_arrow_height = (int32_t)font.glyph_height;
        memcpy(s_arrow_pixels, font.pixels + font.glyph_offsets[glyph], (size_t)(s_arrow_width * s_arrow_height));
        mark_arrow_background();
        s_arrow_state = 1;
    }
    ft_fs_free_file_contents(data);
    return s_arrow_state > 0;
}

/**
 * @brief Pose le glyphe de la flèche dans ses propres couleurs (celles de la police), sans le mêler au
 *        pixel dessous : il reste visible sur le fond transparent de la 3D.
 * @param framebuffer Image du menu, une couleur de palette par octet.
 * @param width Largeur de l'image (pitch) en pixels.
 * @param height Hauteur de l'image en pixels.
 * @param x Colonne du coin haut gauche de la flèche.
 * @param y Ligne du coin haut gauche de la flèche.
 * @param is_down Non nul pour la flèche vers le bas (glyphe retourné de haut en bas).
 */
static void draw_arrow(uint8_t *framebuffer, int32_t width, int32_t height, int32_t x, int32_t y, int is_down)
{
    /* Pixels posés (0 ailleurs) : marqués comme interface pour le moteur 3D, qui sinon les prendrait
     * pour le décor de la course de démo. */
    uint8_t drawn[ARROW_MAX_PIXELS];
    int32_t row;
    int32_t column;
    uint8_t texel;

    memset(drawn, 0, sizeof(drawn));

    for (row = 0; row < s_arrow_height; ++row) {
        int32_t source_row = is_down ? s_arrow_height - 1 - row : row;

        if (y + row < 0 || y + row >= height) {
            continue;
        }
        for (column = 0; column < s_arrow_width; ++column) {
            uint8_t *pixel;

            if (x + column < 0 || x + column >= FT_MENU_CANVAS_BAND_WIDTH) {
                continue;
            }
            /* Le fond du glyphe (texel 0, bleus de la bulle) est transparent. */
            texel = s_arrow_pixels[source_row * s_arrow_width + column];
            if (texel == 0 || s_arrow_is_background[source_row * s_arrow_width + column]) {
                continue;
            }
            pixel = &framebuffer[(y + row) * width + x + column];
            *pixel = texel;
            drawn[row * s_arrow_width + column] = texel;
        }
    }
    if (x >= 0 && y >= 0 && x + s_arrow_width <= FT_MENU_CANVAS_BAND_WIDTH && y + s_arrow_height <= height) {
        ft_render_mark_interface_pixels(&framebuffer[y * width + x], width, drawn, s_arrow_width, s_arrow_width,
                                        s_arrow_height);
    }
}

/** @brief Pose la flèche des menus dans une image à part (voir menu_scroll.h). */
void ft_menu_scroll_draw_arrow_at(uint8_t *pixels, uint8_t *mask, int32_t pitch, int32_t height, int32_t center_x,
                                  int32_t center_y, int is_down)
{
    int32_t x;
    int32_t y;
    int32_t row;
    int32_t column;

    if (!load_arrow()) {
        return;
    }
    x = center_x - s_arrow_width / 2;
    y = center_y - s_arrow_height / 2;
    for (row = 0; row < s_arrow_height; ++row) {
        int32_t source_row = is_down ? s_arrow_height - 1 - row : row;

        if (y + row < 0 || y + row >= height) {
            continue;
        }
        for (column = 0; column < s_arrow_width; ++column) {
            int32_t source = source_row * s_arrow_width + column;

            if (x + column < 0 || x + column >= pitch || s_arrow_pixels[source] == 0 || s_arrow_is_background[source]) {
                continue;
            }
            pixels[(y + row) * pitch + x + column] = s_arrow_pixels[source];
            mask[(y + row) * pitch + x + column] = 1;
        }
    }
}

/** @brief Dessine les flèches des lignes cachées dans l'image du menu (voir menu_scroll.h). */
void ft_menu_scroll_draw_arrows(const FtMenuObjectRecord *page, uint8_t *framebuffer, int32_t width,
                                int32_t height, const uint8_t *lookup)
{
    int32_t slots = ft_menu_scroll_visible_count(page);
    int32_t first = page == s_page ? s_first : 0;
    int32_t x;
    int32_t top;
    int32_t centre;

    (void)lookup;
    if (page == NULL || slots >= page->item_count || !load_arrow()) {
        return;
    }
    /* Centrées sur la colonne des entrées, chacune au milieu de sa case : la première de la place
     * (entrées cachées au-dessus), la dernière (entrées cachées au-dessous). La case commence 4 pixels
     * au-dessus du texte de sa ligne (rows_top). */
    x = FT_MENU_CANVAS_BAND_WIDTH / 2 - s_arrow_width / 2;
    top = rows_top(page);
    centre = (FT_MENU_SCROLL_ROW_HEIGHT - s_arrow_height) / 2 + 2;
    if (first > 0) {
        draw_arrow(framebuffer, width, height, x, top + centre, 0);
    }
    if (first + shown_count(page, first) < page->item_count) {
        draw_arrow(framebuffer, width, height, x, top + (slots - 1) * FT_MENU_SCROLL_ROW_HEIGHT + centre, 1);
    }
}
