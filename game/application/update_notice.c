/**
 * @file update_notice.c
 * @brief Recomp : proposition de la nouvelle version publiée, dans les menus (voir update_notice.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/update_notice.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_text_tables.h"
#include "game/application/render_main_menu_screen.h"
#include "game/application/script_player_runtime.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/renderer/menu_pills.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "platform/ft_settings.h"
#include "platform/ft_update.h"
#include "render/ft_render.h"
#include "tests/harness/ft_harness.h"

/** Panneau : largeur au plus, rangées au plus (titre, notes, ligne vide, choix), hauteur et position. */
#define PANEL_MAX_WIDTH 600
#define PANEL_MAX_ROWS 16
#define PANEL_HEIGHT FT_MENU_PILL_ROWS_HEIGHT(PANEL_MAX_ROWS)
#define PANEL_Y 44
/** Marge des notes de chaque côté du panneau, en pixels. */
#define NOTE_MARGIN 12
/** Lignes des notes gardées au plus, et longueur d'une ligne. */
#define MAX_NOTE_LINES 160
#define NOTE_LINE_CAPACITY 160

/** Choix du panneau, côte à côte sur sa dernière rangée. */
typedef enum NoticeChoice {
    CHOICE_INSTALL,
    CHOICE_LATER,
    CHOICE_COUNT
} NoticeChoice;

static uint8_t s_panel[PANEL_MAX_WIDTH * PANEL_HEIGHT];
static uint8_t s_surface[PANEL_MAX_WIDTH * PANEL_HEIGHT];
static FtMenuPills s_pills;
/** Vérification lancée, panneau refermé par PLUS TARD, choix en cours, sortie du jeu demandée. */
static int s_is_started;
static int s_is_dismissed;
static int s_choice;
static int s_is_leaving;
/** Notes de la version, coupées à la largeur du panneau (codage des polices), et première montrée. */
static char s_note_lines[MAX_NOTE_LINES][NOTE_LINE_CAPACITY];
static int s_note_count;
static int s_notes_width;
static int s_first_note;
/** Touches des menus tenues à l'image précédente : un appui ne compte qu'une fois. */
static uint8_t s_held[256];

/**
 * @brief Texte d'un identifiant dans la langue des menus.
 * @param id Identifiant (FT_TEXT_*).
 * @return Le texte.
 */
static const char *text(int id)
{
    return ft_text(id, g_menu_language_index);
}

/**
 * @brief Dit si une touche des menus vient d'être enfoncée (touches du jeu, manettes comprises).
 * @param key Code de la touche (FtKeyCode).
 * @return 1 si oui, 0 sinon.
 */
static int pressed(int key)
{
    int is_held = g_input_state_byte_table_base[key] != 0;
    int is_new = is_held && !s_held[key];

    s_held[key] = (uint8_t)is_held;
    return is_new;
}

/** @brief Dit si la vérification au lancement est en service (voir update_notice.h). */
int ft_update_notice_is_check_enabled(void)
{
    const char *value = ft_settings_get("check_updates", "yes");

    return !(tolower((unsigned char)value[0]) == 'n' && tolower((unsigned char)value[1]) == 'o' && value[2] == '\0');
}

/** @brief Dit si le panneau est à l'écran (voir update_notice.h). */
int ft_update_notice_is_open(void)
{
    FtUpdateState state = ft_update_state();

    return !s_is_dismissed && (state == FT_UPDATE_AVAILABLE || state == FT_UPDATE_DOWNLOADING ||
                               state == FT_UPDATE_READY || state == FT_UPDATE_FAILED);
}

/**
 * @brief Nettoie une ligne des notes écrites en Markdown : titres (`#`) et puces (`*`) ramenés au texte
 *        ou à un tiret, gras et code retirés, liens réduits à leur texte, en majuscules (les polices des
 *        menus n'ont qu'elles).
 * @param line Ligne en UTF-8.
 * @param out Reçoit la ligne nettoyée, en UTF-8.
 * @param size Taille de out.
 */
static void clean_note_line(const char *line, char *out, size_t size)
{
    size_t used = 0;

    while (*line == ' ') {
        ++line;
    }
    while (*line == '#') {
        ++line;
    }
    if ((line[0] == '*' || line[0] == '-') && line[1] == ' ') {
        if (used + 2 < size) {
            out[used++] = '-';
            out[used++] = ' ';
        }
        line += 2;
    }
    while (*line == ' ') {
        ++line;
    }
    for (; *line != '\0' && used + 1 < size; ++line) {
        if (*line == '*' || *line == '`' || *line == '[' || *line == ']') {
            continue;
        }
        /* Lien : son adresse, entre parenthèses après le texte, est retirée. */
        if (line[0] == '(' && strncmp(line + 1, "http", 4) == 0) {
            const char *end = strchr(line, ')');

            if (end != NULL) {
                line = end;
                continue;
            }
        }
        out[used++] = (char)toupper((unsigned char)*line);
    }
    while (used > 0 && out[used - 1] == ' ') {
        --used;
    }
    out[used] = '\0';
}

/**
 * @brief Ajoute une ligne des notes, coupée aux espaces pour tenir dans width pixels.
 * @param font_text Ligne dans le codage des polices.
 * @param width Largeur disponible.
 */
static void add_wrapped_note(const char *font_text, int width)
{
    const char *at = font_text;

    if (*at == '\0') {
        /* Une seule ligne vide entre deux paragraphes, aucune en tête. */
        if (s_note_count > 0 && s_note_lines[s_note_count - 1][0] != '\0' && s_note_count < MAX_NOTE_LINES) {
            s_note_lines[s_note_count++][0] = '\0';
        }
        return;
    }
    while (*at != '\0' && s_note_count < MAX_NOTE_LINES) {
        char *line = s_note_lines[s_note_count];
        size_t fit = 0;
        size_t length = 0;

        /* Le plus de mots qui tiennent ; un mot trop long est coupé où il faut. */
        while (at[length] != '\0' && length + 1 < NOTE_LINE_CAPACITY) {
            memcpy(line, at, length + 1);
            line[length + 1] = '\0';
            if (ft_menu_pill_text_width(line, FT_MENU_PILL_FONT_NORMAL) > width) {
                break;
            }
            ++length;
            if (at[length] == ' ' || at[length] == '\0') {
                fit = length;
            }
        }
        if (fit == 0) {
            fit = length > 0 ? length : 1;
        }
        memcpy(line, at, fit);
        line[fit] = '\0';
        ++s_note_count;
        at += fit;
        while (*at == ' ') {
            ++at;
        }
    }
}

/**
 * @brief Prépare les notes de la version proposée pour une largeur de panneau : nettoyées, mises dans
 *        le codage des polices et coupées en lignes.
 * @param width Largeur du panneau.
 */
static void prepare_notes(int width)
{
    const char *notes = ft_update_notes();

    s_note_count = 0;
    s_first_note = 0;
    s_notes_width = width;
    while (*notes != '\0') {
        const char *end = strchr(notes, '\n');
        size_t length = end != NULL ? (size_t)(end - notes) : strlen(notes);
        char raw[NOTE_LINE_CAPACITY * 2];
        char clean[NOTE_LINE_CAPACITY * 2];
        char font_text[NOTE_LINE_CAPACITY * 2];

        if (length >= sizeof(raw)) {
            length = sizeof(raw) - 1;
        }
        memcpy(raw, notes, length);
        raw[length] = '\0';
        clean_note_line(raw, clean, sizeof(clean));
        ft_text_encode_for_font(clean, font_text, (int)sizeof(font_text));
        add_wrapped_note(font_text, width - 2 * NOTE_MARGIN);
        notes = end != NULL ? end + 1 : notes + length;
    }
    while (s_note_count > 0 && s_note_lines[s_note_count - 1][0] == '\0') {
        --s_note_count;
    }
}

/**
 * @brief Touches du panneau : haut et bas font défiler les notes, gauche et droite choisissent,
 *        Entrée valide, Échap referme. Seul le défilement pendant le téléchargement.
 * @param shown Lignes des notes montrées.
 */
static void handle_keys(int shown)
{
    int up = pressed(FT_KEY_UP);
    int down = pressed(FT_KEY_DOWN);
    int left = pressed(FT_KEY_LEFT);
    int right = pressed(FT_KEY_RIGHT);
    int confirm = pressed(FT_KEY_RETURN);
    int back = pressed(FT_KEY_ESCAPE);
    FtUpdateState state = ft_update_state();

    if (up && s_first_note > 0) {
        --s_first_note;
    }
    if (down && s_first_note + shown < s_note_count) {
        ++s_first_note;
    }
    if (state != FT_UPDATE_AVAILABLE && state != FT_UPDATE_FAILED) {
        return;
    }
    if (back) {
        s_is_dismissed = 1;
        return;
    }
    if (left && s_choice > 0) {
        --s_choice;
    }
    if (right && s_choice < CHOICE_COUNT - 1) {
        ++s_choice;
    }
    if (!confirm) {
        return;
    }
    if (s_choice == CHOICE_LATER) {
        s_is_dismissed = 1;
    } else {
        ft_update_start_download();
    }
}

/**
 * @brief Pose les textes du panneau : titre et version, notes, puis le message du téléchargement ou
 *        les deux choix.
 * @param width Largeur du panneau.
 * @param rows Rangées du panneau.
 */
static void add_pills(int width, int rows)
{
    FtUpdateState state = ft_update_state();
    int shown = rows - 3;
    int last = rows - 1;
    char title[96];
    int index;

    snprintf(title, sizeof(title), "%s %s", text(FT_TEXT_UPDATE_AVAILABLE), ft_update_version());
    for (index = 0; title[index] != '\0'; ++index) {
        title[index] = (char)toupper((unsigned char)title[index]);
    }
    ft_menu_pills_add(&s_pills, title, FT_MENU_PILL_FONT_CHOSEN, width / 2, 0, FT_MENU_PILL_ALIGN_CENTER);
    for (index = 0; index < shown && s_first_note + index < s_note_count; ++index) {
        const char *line = s_note_lines[s_first_note + index];

        if (line[0] != '\0') {
            ft_menu_pills_add(&s_pills, line, FT_MENU_PILL_FONT_NORMAL, NOTE_MARGIN, 1 + index, FT_MENU_PILL_ALIGN_LEFT);
        }
    }
    if (state == FT_UPDATE_DOWNLOADING || state == FT_UPDATE_READY) {
        ft_menu_pills_add(&s_pills, text(FT_TEXT_UPDATE_DOWNLOADING), FT_MENU_PILL_FONT_VALUE, width / 2, last,
                          FT_MENU_PILL_ALIGN_CENTER);
        return;
    }
    if (state == FT_UPDATE_FAILED) {
        ft_menu_pills_add(&s_pills, text(FT_TEXT_UPDATE_FAILED), FT_MENU_PILL_FONT_VALUE_CHOSEN, width / 2, last - 1,
                          FT_MENU_PILL_ALIGN_CENTER);
    }
    ft_menu_pills_add(&s_pills, text(FT_TEXT_UPDATE_INSTALL),
                      s_choice == CHOICE_INSTALL ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL, width / 3, last,
                      FT_MENU_PILL_ALIGN_CENTER);
    ft_menu_pills_add(&s_pills, text(FT_TEXT_UPDATE_LATER),
                      s_choice == CHOICE_LATER ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL, width * 5 / 6, last,
                      FT_MENU_PILL_ALIGN_CENTER);
}

/** @brief Vérification, puis panneau de la version proposée (voir update_notice.h). */
void ft_update_notice_update(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];
    int width = 320 + 2 * ft_menu_canvas_margin_x();
    int rows;

    if (!s_is_started) {
        s_is_started = 1;
        /* Le harnais rejoue des parties fixées d'avance : rien n'y vient du réseau. */
        if (ft_update_notice_is_check_enabled() && !ft_harness_is_active()) {
            ft_update_start_check();
        }
    }
    if (!ft_update_notice_is_open()) {
        return;
    }
    if (width > PANEL_MAX_WIDTH) {
        width = PANEL_MAX_WIDTH;
    }
    /* Rangées qui tiennent sous le titre des menus, jusqu'au bas de l'image. */
    rows = (display->height + ft_menu_canvas_margin() - PANEL_Y - 16) / FT_MENU_PILL_ROW_HEIGHT;
    if (rows > PANEL_MAX_ROWS) {
        rows = PANEL_MAX_ROWS;
    }
    if (width != s_notes_width) {
        prepare_notes(width);
    }
    /* Version prête : le jeu se ferme comme par QUITTER ; elle est installée et lancée à la sortie. */
    if (ft_update_state() == FT_UPDATE_READY) {
        if (!s_is_leaving) {
            s_is_leaving = 1;
            ft_sys_set_input_counter_and_rate_a_on_code6(0, 6);
        }
    } else {
        /* Le panneau prend les touches des menus. */
        ft_app_set_menu_input_lock_time(54);
        handle_keys(rows - 3);
        if (!ft_update_notice_is_open()) {
            return;
        }
    }
    ft_menu_pills_begin(&s_pills, s_panel, s_surface, width, FT_MENU_PILL_ROWS_HEIGHT(rows));
    add_pills(width, rows);
    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(),
                                               display->width, display->height + ft_menu_canvas_margin(), 8);
    ft_menu_pills_copy(&s_pills, FT_MENU_PILL_ROWS_HEIGHT(rows),
                       g_gfx_software_framebuffer + (ptrdiff_t)PANEL_Y * ft_menu_canvas_pitch() + (160 - width / 2),
                       ft_menu_canvas_pitch());
}
