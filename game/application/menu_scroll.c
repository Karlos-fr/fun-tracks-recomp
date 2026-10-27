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

#include "game/application/menu_text_tables.h"
#include "game/data/global_data_links.h"
#include "game/ui/lft_file.h"
#include "platform/ft_fs.h"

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

/** @brief Hauteur de l'écran des menus, en pixels. */
static int32_t screen_height(void)
{
    return (int32_t)g_display_dimensions[g_gfx_display_mode_index].height;
}

/** @brief Ordonnée à l'écran du haut des lignes de la page (règle de 0x00409F90). */
static int32_t rows_top(const FtMenuObjectRecord *page)
{
    return page->items[0].captions->image_y + screen_height() / 2 - 4;
}

/** @brief Nombre d'entrées de la page qui tiennent à l'écran. */
int32_t ft_menu_scroll_visible_count(const FtMenuObjectRecord *page)
{
    int32_t count;

    if (page == NULL || page->item_count <= 0 || page->items[0].captions == NULL) {
        return page != NULL ? page->item_count : 0;
    }
    count = (screen_height() - 1 - 5 - rows_top(page)) / FT_MENU_SCROLL_ROW_HEIGHT;
    if (count >= page->item_count) {
        return page->item_count;
    }
    return count < 1 ? 1 : count;
}

/** @brief Fait suivre l'entrée choisie par la partie affichée ; non nul si elle change. */
int ft_menu_scroll_update(const FtMenuObjectRecord *page)
{
    int32_t visible = ft_menu_scroll_visible_count(page);
    int32_t first;
    int32_t low;
    int32_t high;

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
    while (low > 0 && page->items[low - 1].is_enabled == 0 && page->selected_item - (low - 1) < visible) {
        --low;
    }
    while (high + 1 < page->item_count && page->items[high + 1].is_enabled == 0 && high + 1 - low < visible) {
        ++high;
    }
    first = s_first;
    if (visible >= page->item_count) {
        first = 0;
    } else if (low < first) {
        first = low;
    } else if (high >= first + visible) {
        first = high - visible + 1;
    }
    if (first > page->item_count - visible) {
        first = page->item_count - visible;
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

/** @brief Non nul si l'entrée index est dans la partie affichée. */
int ft_menu_scroll_is_visible(const FtMenuObjectRecord *page, int32_t index)
{
    int32_t first = page == s_page ? s_first : 0;

    return index >= first && index < first + ft_menu_scroll_visible_count(page);
}

/** @brief Décalage vertical des entrées de la page, en pixels. */
int32_t ft_menu_scroll_offset(const FtMenuObjectRecord *page)
{
    return page == s_page ? -s_first * FT_MENU_SCROLL_ROW_HEIGHT : 0;
}

/** @brief Non nul si le texel est un bleu de la bulle des valeurs. */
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

/** @brief Lit le glyphe de la flèche dans la police des valeurs, une fois. */
static int load_arrow(void)
{
    size_t size = 0;
    void *data;
    FtLftFile font;
    int32_t glyph = ARROW_GLYPH - 0x20;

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
 * @brief Pose le glyphe de la flèche comme le noyau de copie des sprites (0x00465CE5) :
 *        pixel = table[texel × 256 + pixel à l'écran] ; retourné de haut en bas si is_down.
 */
static void draw_arrow(uint8_t *framebuffer, int32_t width, int32_t height, const uint8_t *lookup,
                       int32_t x, int32_t y, int is_down)
{
    int32_t row;
    int32_t column;
    uint8_t texel;

    for (row = 0; row < s_arrow_height; ++row) {
        int32_t source_row = is_down ? s_arrow_height - 1 - row : row;

        if (y + row < 0 || y + row >= height) {
            continue;
        }
        for (column = 0; column < s_arrow_width; ++column) {
            uint8_t *pixel;

            if (x + column < 0 || x + column >= width) {
                continue;
            }
            /* Le fond du glyphe (texel 0, bleus de la bulle) est transparent. */
            texel = s_arrow_pixels[source_row * s_arrow_width + column];
            if (texel == 0 || s_arrow_is_background[source_row * s_arrow_width + column]) {
                continue;
            }
            pixel = &framebuffer[(y + row) * width + x + column];
            *pixel = lookup[texel * 256 + *pixel];
        }
    }
}

/** @brief Dessine les flèches des lignes cachées dans l'image du menu. */
void ft_menu_scroll_draw_arrows(const FtMenuObjectRecord *page, uint8_t *framebuffer, int32_t width,
                                int32_t height, const uint8_t *lookup)
{
    int32_t visible = ft_menu_scroll_visible_count(page);
    int32_t first = page == s_page ? s_first : 0;
    int32_t x;
    int32_t top;

    if (page == NULL || visible >= page->item_count || !load_arrow()) {
        return;
    }
    /* Centrées sur l'écran : au-dessus de la première ligne (sous le titre), au-dessous de la
     * dernière (en bas de l'écran). */
    x = width / 2 - s_arrow_width / 2;
    top = rows_top(page);
    if (first > 0) {
        draw_arrow(framebuffer, width, height, lookup, x, top - s_arrow_height - 1, 0);
    }
    if (first + visible < page->item_count) {
        draw_arrow(framebuffer, width, height, lookup, x, top + visible * FT_MENU_SCROLL_ROW_HEIGHT + 3, 1);
    }
}
