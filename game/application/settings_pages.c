/**
 * @file settings_pages.c
 * @brief Recomp : pages de réglages communes aux menus et au menu pause (voir settings_pages.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/settings_pages.h"

#include <stddef.h>
#include <stdio.h>

#include "game/application/menu_captions.h"
#include "game/application/menu_object_records.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_scroll.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/renderer/menu_pills.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "render/ft_render.h"
#include "render/ft_render_options.h"
#include "render/ft_render_texture_pack.h"

/** Lignes d'une page, au plus. */
#define MAX_LINES 32

/** Genres de lignes. */
typedef enum LineKind {
    LINE_ITEM,   /**< Entrée du jeu de la page OPTIONS D'AFFICHAGE (FtMenuItem, ses libellés). */
    LINE_OPTION, /**< Amélioration du rendu (FtRenderOption), libellés de menu_captions.h. */
    LINE_3DFX,   /**< Réglage du sous-menu 3DFX : valeurs ORIGINE / 3DFX (ou 24 / 16 BITS). */
    LINE_PRESET, /**< Préréglage du sous-menu 3DFX : toutes les lignes du jeu, ou du 3dfx. */
    LINE_PACK,   /**< Pack de textures : ORIGINE, puis les packs du dossier packs (docs/TEXTURE_PACKS_PLAN.md). */
    LINE_PAGE    /**< Sous-page à ouvrir. */
} LineKind;

/** Une ligne : son genre, et l'entrée, le réglage ou la sous-page qu'elle montre. */
typedef struct Line {
    int kind;  /**< Un LineKind. */
    int index; /**< Rang de l'entrée (LINE_ITEM), FtRenderOption, ou FtSettingsPage (LINE_PAGE). */
} Line;

/** Préréglages du sous-menu 3DFX. */
typedef enum Preset3dfx {
    PRESET_ORIGINAL,
    PRESET_3DFX,
    PRESET_CUSTOM
} Preset3dfx;

/** Libellés des lignes 3DFX, de FT_RENDER_OPTION_FIRST_3DFX à FT_RENDER_OPTION_COUNT - 1. */
static const int k_3dfx_labels[FT_RENDER_OPTION_COUNT - FT_RENDER_OPTION_FIRST_3DFX] = {
    FT_TEXT_3DFX_EFFECTS, FT_TEXT_3DFX_SCENERY, FT_TEXT_3DFX_RAIN, FT_TEXT_3DFX_SHADOWS, FT_TEXT_3DFX_COLORS
};

static FtMenuPills s_pills;

/**
 * @brief Entrées de la page OPTIONS D'AFFICHAGE du jeu (moteur, résolution… et améliorations du rendu).
 * @return Les entrées.
 */
static FtMenuItem *display_items(void)
{
    return g_menu_pages[FT_MENU_PAGE_DISPLAY_OPTIONS]->items;
}

/**
 * @brief Lignes d'une page.
 * @param page Un FtSettingsPage.
 * @param lines Reçoit les lignes (MAX_LINES places).
 * @return Nombre de lignes.
 */
static int page_lines(int page, Line *lines)
{
    int count = 0;
    int index;

    switch (page) {
    case FT_SETTINGS_PAGE_DISPLAY:
        for (index = 0; index < FT_MENU_DISPLAY_OPTIONS_FIRST_RENDER_OPTION; ++index) {
            lines[count].kind = LINE_ITEM;
            lines[count++].index = index;
        }
        for (index = 0; index < FT_RENDER_OPTION_GRAPHICS_COUNT; ++index) {
            lines[count].kind = LINE_OPTION;
            lines[count++].index = index;
            /* La ligne TEXTURES suit l'interface lissée, à la place de l'ancien réglage HD 2X / HD 4X. */
            if (index == FT_RENDER_OPTION_SMOOTH_INTERFACE) {
                lines[count].kind = LINE_PACK;
                lines[count++].index = -1;
            }
        }
        lines[count].kind = LINE_PAGE;
        lines[count++].index = FT_SETTINGS_PAGE_ATMOSPHERE;
        lines[count].kind = LINE_PAGE;
        lines[count++].index = FT_SETTINGS_PAGE_3DFX;
        break;
    case FT_SETTINGS_PAGE_ATMOSPHERE:
        for (index = FT_RENDER_OPTION_FIRST_ATMOSPHERE; index < FT_RENDER_OPTION_FIRST_3DFX; ++index) {
            lines[count].kind = LINE_OPTION;
            lines[count++].index = index;
        }
        break;
    default:
        lines[count].kind = LINE_PRESET;
        lines[count++].index = -1;
        for (index = FT_RENDER_OPTION_FIRST_3DFX; index < FT_RENDER_OPTION_COUNT; ++index) {
            lines[count].kind = LINE_3DFX;
            lines[count++].index = index;
        }
        break;
    }
    return count;
}

/**
 * @brief Titre d'une page.
 * @param page Un FtSettingsPage.
 * @return Identifiant du texte (FT_TEXT_*).
 */
static int page_title(int page)
{
    return page == FT_SETTINGS_PAGE_DISPLAY ? FT_TEXT_MENU_GFX_OPTIONS :
           page == FT_SETTINGS_PAGE_ATMOSPHERE ? FT_TEXT_ATMOSPHERE_TITLE : FT_TEXT_3DFX_TITLE;
}

/**
 * @brief Préréglage qui correspond aux lignes 3DFX en service.
 * @return Un Preset3dfx.
 */
static int current_preset(void)
{
    int on = 0;
    int option;

    for (option = FT_RENDER_OPTION_FIRST_3DFX; option < FT_RENDER_OPTION_COUNT; ++option) {
        on += ft_render_option_get(option) != 0;
    }
    return on == 0 ? PRESET_ORIGINAL : on == FT_RENDER_OPTION_COUNT - FT_RENDER_OPTION_FIRST_3DFX ? PRESET_3DFX :
                                                                                                PRESET_CUSTOM;
}

/**
 * @brief Change un réglage du rendu ; la ligne des options graphiques des menus suit (sinon elle
 *        remettrait l'ancienne valeur).
 * @param option Un FtRenderOption.
 * @param value Nouvelle valeur.
 */
static void set_option(int option, int value)
{
    ft_render_option_set(option, value);
    if (option < FT_RENDER_OPTION_GRAPHICS_COUNT) {
        g_menu_render_option_choices[option] = value;
    }
}

/**
 * @brief Pose un préréglage 3DFX : toutes les lignes ; le 3dfx ajoute le filtrage de la carte Voodoo
 *        (lissé, sans mipmaps, docs/analysis/3dfx).
 * @param preset PRESET_ORIGINAL ou PRESET_3DFX.
 */
static void apply_preset(int preset)
{
    int option;

    for (option = FT_RENDER_OPTION_FIRST_3DFX; option < FT_RENDER_OPTION_COUNT; ++option) {
        set_option(option, preset == PRESET_3DFX);
    }
    if (preset == PRESET_3DFX) {
        set_option(FT_RENDER_OPTION_FILTERING, 1);
        set_option(FT_RENDER_OPTION_MIPMAPS, 0);
    }
}

/**
 * @brief Dit si une ligne a un effet. Dans le menu pause, les lignes du jeu (moteur, résolution,
 *        format…) ne changent pas en course.
 * @param view Pages ouvertes.
 * @param line La ligne.
 * @return Non nul si elle a un effet.
 */
static int is_available(const FtSettingsView *view, const Line *line)
{
    switch (line->kind) {
    case LINE_ITEM:
        return view->place == FT_SETTINGS_PLACE_MENUS && display_items()[line->index].is_enabled != 0;
    case LINE_OPTION:
    case LINE_3DFX:
        return ft_render_option_is_available(line->index);
    case LINE_PACK:
        /* Les packs ne servent qu'au moteur 3D. */
        return ft_render_get_engine() != FT_RENDER_ENGINE_SOFTWARE && ft_render_texture_pack_count() > 0;
    default:
        return 1;
    }
}

/**
 * @brief Nombre de valeurs d'une ligne (0 pour une sous-page).
 * @param line La ligne.
 * @return Le nombre.
 */
static int value_count(const Line *line)
{
    switch (line->kind) {
    case LINE_ITEM: {
        const FtMenuItem *item = &display_items()[line->index];

        return item->maximum - item->minimum + 1;
    }
    case LINE_OPTION:
    case LINE_3DFX:
        return ft_render_option_value_count(line->index);
    case LINE_PRESET:
        return 2;
    case LINE_PACK:
        return 1 + ft_render_texture_pack_count();
    default:
        return 0;
    }
}

/**
 * @brief Dit si une ligne se montre en curseur (docs/ATMOSPHERE_PLAN.md).
 * @param line La ligne.
 * @return Non nul pour un réglage du rendu en curseur.
 */
static int is_slider(const Line *line)
{
    return line->kind == LINE_OPTION && ft_render_option_slider_step(line->index) > 0;
}

/**
 * @brief Valeur d'une ligne, de 0 à value_count - 1.
 * @param line La ligne.
 * @return La valeur (le préréglage mêlé compte comme ORIGINE pour avancer vers 3DFX).
 */
static int line_value(const Line *line)
{
    switch (line->kind) {
    case LINE_ITEM: {
        const FtMenuItem *item = &display_items()[line->index];

        return *item->value - item->minimum;
    }
    case LINE_OPTION:
    case LINE_3DFX:
        return ft_render_option_get(line->index);
    case LINE_PRESET:
        return current_preset() == PRESET_3DFX;
    case LINE_PACK:
        return ft_render_texture_pack_selected() + 1;
    default:
        return 0;
    }
}

/**
 * @brief Change la valeur d'une ligne.
 * @param line La ligne.
 * @param value Nouvelle valeur, de 0 à value_count - 1.
 */
static void set_line_value(const Line *line, int value)
{
    switch (line->kind) {
    case LINE_ITEM: {
        /* La page des menus applique le choix (update_and_render_main_menu.c). */
        FtMenuItem *item = &display_items()[line->index];

        *item->value = item->minimum + value;
        break;
    }
    case LINE_OPTION:
    case LINE_3DFX:
        set_option(line->index, value);
        break;
    case LINE_PRESET:
        apply_preset(value != 0 ? PRESET_3DFX : PRESET_ORIGINAL);
        break;
    case LINE_PACK:
        ft_render_texture_pack_select(value - 1);
        break;
    default:
        break;
    }
}

/**
 * @brief Texte de l'entrée d'une ligne.
 * @param line La ligne.
 * @param language Langue des textes.
 * @return Le texte.
 */
static const char *label_text(const Line *line, int language)
{
    switch (line->kind) {
    case LINE_ITEM: {
        const char *text = display_items()[line->index].captions[0].text;

        return text != NULL ? text : "";
    }
    case LINE_OPTION:
        return ft_text(ft_menu_render_option_text(line->index, -1), language);
    case LINE_3DFX:
        return ft_text(k_3dfx_labels[line->index - FT_RENDER_OPTION_FIRST_3DFX], language);
    case LINE_PRESET:
        return ft_text(FT_TEXT_3DFX_PRESET, language);
    case LINE_PACK:
        return ft_text(FT_TEXT_MENU_TEXTURES, language);
    default:
        return ft_text(line->index == FT_SETTINGS_PAGE_ATMOSPHERE ? FT_TEXT_MENU_OPTIONS_ATMOSPHERE :
                                                                  FT_TEXT_MENU_OPTIONS_3DFX, language);
    }
}

/**
 * @brief Texte d'une valeur d'une ligne.
 * @param line La ligne.
 * @param value Valeur, ou -1 pour la valeur en service.
 * @param language Langue des textes.
 * @return Le texte ("" pour une sous-page).
 */
static const char *value_text(const Line *line, int value, int language)
{
    int shown = value >= 0 ? value : line_value(line);

    switch (line->kind) {
    case LINE_ITEM: {
        const FtMenuItem *item = &display_items()[line->index];
        const char *text = item->captions[2 + 2 * shown].text;

        return text != NULL ? text : "";
    }
    case LINE_OPTION:
        if (is_slider(line) && shown > 0) {
            static char number[16];

            snprintf(number, sizeof(number), "%d", shown * ft_render_option_slider_step(line->index));
            return number;
        }
        return ft_text(ft_menu_render_option_text(line->index, shown), language);
    case LINE_3DFX:
        if (line->index == FT_RENDER_OPTION_3DFX_COLORS) {
            return ft_text(shown ? FT_TEXT_3DFX_16_BIT : FT_TEXT_3DFX_24_BIT, language);
        }
        return ft_text(shown ? FT_TEXT_3DFX_3DFX : FT_TEXT_3DFX_ORIGINAL, language);
    case LINE_PRESET:
        if (value < 0 && current_preset() == PRESET_CUSTOM) {
            return ft_text(FT_TEXT_3DFX_CUSTOM, language);
        }
        return ft_text(shown ? FT_TEXT_3DFX_3DFX : FT_TEXT_3DFX_ORIGINAL, language);
    case LINE_PACK:
        if (shown > 0) {
            /* Nom du dossier du pack, en majuscules comme les autres valeurs, raccourci s'il est long. */
            static char name[24];
            int character;

            snprintf(name, sizeof(name), "%s", ft_render_texture_pack_name(shown - 1));
            for (character = 0; name[character] != 0; ++character) {
                if (name[character] >= 'a' && name[character] <= 'z') {
                    name[character] = (char)(name[character] - 'a' + 'A');
                }
            }
            return name;
        }
        return ft_text(FT_TEXT_MENU_TEXTURES_ORIGINAL, language);
    default:
        return "";
    }
}

/** @brief Ouvre une page sur sa première ligne (voir settings_pages.h). */
void ft_settings_view_open(FtSettingsView *view, int page, int place)
{
    view->place = place;
    view->depth = 1;
    view->pages[0] = page;
    view->selection[0] = 0;
    view->first[0] = 0;
}

/** @brief Touche appuyée dans la page ouverte (voir settings_pages.h). */
int ft_settings_view_press(FtSettingsView *view, int key)
{
    Line lines[MAX_LINES];
    int level = view->depth - 1;
    int count;
    const Line *line;
    int values;

    if (view->depth <= 0) {
        return 1;
    }
    count = page_lines(view->pages[level], lines);
    line = &lines[view->selection[level]];
    values = value_count(line);
    switch (key) {
    case FT_KEY_UP:
        view->selection[level] = view->selection[level] > 0 ? view->selection[level] - 1 : 0;
        break;
    case FT_KEY_DOWN:
        view->selection[level] = view->selection[level] < count - 1 ? view->selection[level] + 1 : count - 1;
        break;
    case FT_KEY_LEFT:
        if (values > 0 && is_available(view, line) && line_value(line) > 0) {
            set_line_value(line, line_value(line) - 1);
        }
        break;
    case FT_KEY_RIGHT:
    case FT_KEY_RETURN:
    case FT_KEY_KP_ENTER:
        if (line->kind == LINE_PAGE) {
            if (view->depth < FT_SETTINGS_DEPTH) {
                view->pages[view->depth] = line->index;
                view->selection[view->depth] = 0;
                view->first[view->depth] = 0;
                ++view->depth;
            }
        } else if (values > 0 && is_available(view, line)) {
            /* Droite s'arrête à la dernière valeur, Entrée repart de la première. */
            if (line_value(line) < values - 1) {
                set_line_value(line, line_value(line) + 1);
            } else if (key != FT_KEY_RIGHT) {
                set_line_value(line, 0);
            }
        }
        break;
    case FT_KEY_ESCAPE:
        --view->depth;
        return view->depth == 0;
    default:
        break;
    }
    return 0;
}

/**
 * @brief Fait suivre la ligne choisie par la partie montrée : une flèche prend la première case quand
 *        des lignes sont cachées au-dessus, la dernière quand il en reste au-dessous (comme les menus,
 *        menu_scroll.h).
 * @param view Pages ouvertes.
 * @param count Nombre de lignes de la page.
 * @param slots Cases pour les lignes.
 * @param shown Reçoit le nombre de lignes montrées.
 * @param has_up Reçoit 1 si la flèche du haut est montrée.
 * @param has_down Reçoit 1 si la flèche du bas est montrée.
 */
static void follow_selection(FtSettingsView *view, int count, int slots, int *shown, int *has_up, int *has_down)
{
    int level = view->depth - 1;
    int first = view->first[level];
    int selection = view->selection[level];
    int tries;

    for (tries = 0; tries < 2 * MAX_LINES; ++tries) {
        int up = first > 0;
        int fit = slots - up;
        int down = first + fit < count;

        fit -= down;
        if (fit < 1) {
            fit = 1;
        }
        if (selection < first) {
            --first;
        } else if (selection >= first + fit) {
            ++first;
        } else {
            *shown = fit;
            *has_up = up;
            *has_down = down;
            view->first[level] = first;
            return;
        }
    }
    *shown = slots;
    *has_up = 0;
    *has_down = 0;
}

/** @brief Dessine la page ouverte (voir settings_pages.h). */
void ft_settings_view_draw(FtSettingsView *view, uint8_t *panel, uint8_t *surface, int width, int rows, int language,
                           uint8_t *destination, int destination_pitch)
{
    Line lines[MAX_LINES];
    int level = view->depth - 1;
    int count;
    int label_column = 0;
    int value_column = 0;
    int label_x;
    int value_x;
    int shown = 0;
    int has_up = 0;
    int has_down = 0;
    int height = FT_MENU_PILL_ROWS_HEIGHT(rows);
    /* En-tête : titre, une rangée vide. */
    int header_rows = 2;
    int index;
    int row;

    if (view->depth <= 0) {
        return;
    }
    count = page_lines(view->pages[level], lines);
    /* Colonnes : l'entrée la plus longue, puis la valeur la plus longue (toutes ses valeurs). */
    for (index = 0; index < count; ++index) {
        int text_width = ft_menu_pill_text_width(label_text(&lines[index], language), FT_MENU_PILL_FONT_CHOSEN);
        int value;

        label_column = text_width > label_column ? text_width : label_column;
        for (value = 0; value < value_count(&lines[index]); ++value) {
            text_width = ft_menu_pill_text_width(value_text(&lines[index], value, language), FT_MENU_PILL_FONT_VALUE);
            if (is_slider(&lines[index])) {
                text_width += FT_MENU_PILL_SLIDER_WIDTH + FT_MENU_PILL_SLIDER_GAP;
            }
            value_column = text_width > value_column ? text_width : value_column;
        }
        if (lines[index].kind == LINE_PRESET) {
            text_width = ft_menu_pill_text_width(value_text(&lines[index], -1, language), FT_MENU_PILL_FONT_VALUE);
            value_column = text_width > value_column ? text_width : value_column;
        }
    }
    label_x = (width - (label_column + FT_MENU_PILL_GAP + value_column)) / 2;
    label_x = label_x < FT_MENU_PILL_MARGIN ? FT_MENU_PILL_MARGIN : label_x;
    value_x = label_x + label_column + FT_MENU_PILL_GAP;
    follow_selection(view, count, rows - header_rows, &shown, &has_up, &has_down);

    ft_menu_pills_begin(&s_pills, panel, surface, width, height);
    ft_menu_pills_add(&s_pills, ft_text(page_title(view->pages[level]), language), FT_MENU_PILL_FONT_CHOSEN, width / 2, 0,
                      FT_MENU_PILL_ALIGN_CENTER);
    for (row = 0; row < shown && view->first[level] + row < count; ++row) {
        const Line *line = &lines[view->first[level] + row];
        int is_chosen = view->first[level] + row == view->selection[level];
        int is_on = is_available(view, line);
        int pill_row = header_rows + has_up + row;

        ft_menu_pills_add(&s_pills, label_text(line, language),
                          !is_on ? FT_MENU_PILL_FONT_GREY : is_chosen ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL,
                          label_x, pill_row, FT_MENU_PILL_ALIGN_LEFT);
        if (is_slider(line)) {
            ft_menu_pills_add_slider(&s_pills, value_text(line, -1, language),
                                     !is_on ? FT_MENU_PILL_FONT_VALUE_GREY :
                                     is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_VALUE,
                                     value_x, pill_row, line_value(line), value_count(line));
        } else if (line->kind != LINE_PAGE) {
            ft_menu_pills_add(&s_pills, value_text(line, -1, language),
                              !is_on ? FT_MENU_PILL_FONT_VALUE_GREY :
                              is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_VALUE,
                              value_x, pill_row, FT_MENU_PILL_ALIGN_LEFT);
        }
    }
    ft_menu_pills_draw(&s_pills);
    /* Flèches des lignes cachées, au milieu de leur case, sur la colonne des entrées. */
    if (has_up) {
        ft_menu_scroll_draw_arrow_at(panel, surface, width, height, width / 2,
                                     FT_MENU_PILL_TEXT_Y(header_rows) + FT_MENU_PILL_ROW_HEIGHT / 2 - 4, 0);
    }
    if (has_down) {
        ft_menu_scroll_draw_arrow_at(panel, surface, width, height, width / 2,
                                     FT_MENU_PILL_TEXT_Y(header_rows + has_up + shown) + FT_MENU_PILL_ROW_HEIGHT / 2 - 4, 1);
    }
    ft_menu_pills_copy(&s_pills, height, destination, destination_pitch);
}
