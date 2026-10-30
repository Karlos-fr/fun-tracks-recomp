/**
 * @file network_lobby.c
 * @brief Recomp : salon du jeu en réseau (voir network_lobby.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/NETWORK_PLAN.md, étape 2). En 1997, l'entrée JEU EN
 * RÉSEAU appelait ReinitializeRuntimeSubsystemsForModeChange (0x004045F0), qui ouvrait le dialogue
 * Windows de DirectPlay ; le salon fait ce choix dans le jeu, puis appelle la même routine, qui
 * ouvre la session demandée (ft_net_choose_session).
 */
#include "game/application/network_lobby.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_text_tables.h"
#include "game/application/render_main_menu_screen.h"
#include "game/application/script_player_runtime.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/input/reset_menu_input_and_selection_state.h"
#include "game/renderer/menu_pills.h"
#include "game/settings/game_settings.h"
#include "game/text/ft_text.h"
#include "platform/engine/directplay.h"
#include "platform/engine/directplay_session_shutdown.h"
#include "platform/ft_input.h"
#include "platform/ft_net.h"
#include "platform/ft_settings.h"
#include "platform/ft_window.h"
#include "render/ft_render.h"

/** Panneau : largeur au plus, parties montrées au plus, lignes (titre, aide sur une ou deux lignes,
 *  une ligne vide, quatre entrées, une ligne vide, titre de la liste, parties), hauteur et position
 *  sur la page. */
#define PANEL_MAX_WIDTH 600
#define MAX_SHOWN_GAMES 4
#define PANEL_ROWS (10 + MAX_SHOWN_GAMES)
#define PANEL_HEIGHT FT_MENU_PILL_ROWS_HEIGHT(PANEL_ROWS)
#define PANEL_Y 44
/** Longueur d'une adresse saisie, zéro compris. */
#define ADDRESS_LENGTH 64

/** Entrées du salon ; les parties trouvées suivent. */
typedef enum LobbyLine {
    LINE_NAME,
    LINE_CREATE,
    LINE_ADDRESS,
    LINE_JOIN,
    LINE_FIRST_GAME
} LobbyLine;

/** Genres des rangées du panneau. */
typedef enum RowKind {
    ROW_TITLE,      /**< Titre, au milieu. */
    ROW_CONNECTING, /**< « Connexion... ». */
    ROW_HELP,       /**< Aide, au milieu. */
    ROW_BLANK,      /**< Ligne vide. */
    ROW_HEADING,    /**< Titre de la liste des parties. */
    ROW_ENTRY       /**< Une entrée. */
} RowKind;

/** Une rangée du panneau. */
typedef struct LobbyRow {
    RowKind kind; /**< Genre. */
    int line;     /**< Entrée (ROW_ENTRY) ; partie de l'aide (ROW_HELP : 0 entière, 1 et 2 coupée) ;
                       -1 sinon. */
} LobbyRow;

/** Lettres de la saisie à la manette (et seules acceptées au clavier) : nom et adresse. */
static const char k_name_letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789- ";
static const char k_address_letters[] = "0123456789.ABCDEFGHIJKLMNOPQRSTUVWXYZ-:";

static uint8_t s_panel[PANEL_MAX_WIDTH * PANEL_HEIGHT];
static uint8_t s_surface[PANEL_MAX_WIDTH * PANEL_HEIGHT];
static FtMenuPills s_pills;
/** Salon ouvert, entrée choisie, entrée en cours de saisie (-1 : aucune) et texte d'avant. */
static int s_is_open;
static int s_line;
static int s_editing = -1;
static char s_backup[ADDRESS_LENGTH];
/** Adresse à rejoindre (réglage network_address). */
static char s_address[ADDRESS_LENGTH];
/** Parties trouvées sur le réseau local. */
static FtNetFoundGame s_games[MAX_SHOWN_GAMES];
static int s_game_count;
/** Session choisie, ouverte à l'image suivante (après l'image « connexion... »). */
static FtNetSessionRequest s_request;
static int s_is_connecting;
/** Message d'échec montré à la place de l'aide (FT_TEXT_*), -1 : aucun ; effacé à la touche suivante. */
static int s_error = -1;
/** Touches des menus tenues à l'image précédente : un appui ne compte qu'une fois. */
static uint8_t s_held[256];

static void open_lobby(int error);
static int failure_text(FtNetFailure failure);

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

/**
 * @brief Port des parties (réglage network_port).
 * @return Le port.
 */
static unsigned short session_port(void)
{
    int port = atoi(ft_settings_get("network_port", "17970"));

    return port > 0 && port < 65535 ? (unsigned short)port : FT_NET_DEFAULT_PORT;
}

/**
 * @brief Texte saisi d'une entrée : nom du joueur 1 ou adresse.
 * @param line LINE_NAME ou LINE_ADDRESS.
 * @param capacity Reçoit sa taille, zéro compris.
 * @return Le texte, modifiable.
 */
static char *field_of(int line, size_t *capacity)
{
    if (line == LINE_NAME) {
        *capacity = sizeof(g_settings_menu.participant_names[0]);
        return g_settings_menu.participant_names[0];
    }
    *capacity = sizeof(s_address);
    return s_address;
}

/**
 * @brief Lettres permises d'une entrée.
 * @param line LINE_NAME ou LINE_ADDRESS.
 * @return Les lettres.
 */
static const char *letters_of(int line)
{
    return line == LINE_NAME ? k_name_letters : k_address_letters;
}

/**
 * @brief Ajoute une lettre à la fin du texte saisi, si elle est permise et s'il reste de la place.
 * @param letter Lettre (une minuscule devient majuscule : les polices du jeu n'en ont pas).
 */
static void append_letter(char letter)
{
    size_t capacity;
    char *field = field_of(s_editing, &capacity);
    size_t length = strlen(field);

    letter = (char)toupper((unsigned char)letter);
    if (letter != '\0' && strchr(letters_of(s_editing), letter) != NULL && length + 1 < capacity) {
        field[length] = letter;
        field[length + 1] = '\0';
    }
}

/**
 * @brief Change la dernière lettre du texte saisi (saisie à la manette), ou en pose une.
 * @param step 1 : lettre suivante ; -1 : précédente.
 */
static void cycle_last_letter(int step)
{
    size_t capacity;
    char *field = field_of(s_editing, &capacity);
    const char *letters = letters_of(s_editing);
    size_t count = strlen(letters);
    size_t length = strlen(field);
    const char *found;

    if (length == 0) {
        append_letter(letters[0]);
        return;
    }
    found = strchr(letters, field[length - 1]);
    field[length - 1] = letters[found == NULL ? 0 : ((size_t)(found - letters) + count + (size_t)step) % count];
}

/** @brief Ajoute le texte tapé au clavier (ou au clavier de l'écran). */
static void add_typed_text(void)
{
    char typed[64];
    int index;
    int length = ft_input_read_text(typed, (int)sizeof(typed));

    for (index = 0; index < length; ++index) {
        append_letter(typed[index]);
    }
}

/**
 * @brief Commence la saisie d'une entrée.
 * @param line LINE_NAME ou LINE_ADDRESS.
 */
static void begin_edit(int line)
{
    size_t capacity;
    char typed[64];

    s_editing = line;
    snprintf(s_backup, sizeof(s_backup), "%s", field_of(line, &capacity));
    ft_window_set_text_input(1);
    /* Le texte tapé avant l'ouverture de la saisie n'en fait pas partie. */
    ft_input_read_text(typed, (int)sizeof(typed));
}

/**
 * @brief Finit la saisie en cours.
 * @param is_kept Non nul : le texte saisi est gardé ; nul : celui d'avant revient.
 */
static void end_edit(int is_kept)
{
    size_t capacity;
    char *field;

    if (s_editing < 0) {
        return;
    }
    field = field_of(s_editing, &capacity);
    if (!is_kept) {
        snprintf(field, capacity, "%s", s_backup);
    } else if (s_editing == LINE_ADDRESS) {
        ft_settings_set("network_address", s_address);
    }
    ft_window_set_text_input(0);
    s_editing = -1;
}

/** @brief Ferme le salon et arrête la recherche des parties. */
static void close_lobby(void)
{
    end_edit(0);
    ft_net_discovery_stop();
    s_is_open = 0;
    s_is_connecting = 0;
    g_menu_needs_redraw = 1;
}

/**
 * @brief Choisit une session ; elle s'ouvre à l'image suivante, après l'image « connexion... ».
 * @param kind FT_NET_REQUEST_HOST ou FT_NET_REQUEST_JOIN.
 * @param address Adresse de l'hôte (FT_NET_REQUEST_JOIN).
 * @param port Port de la partie.
 */
static void choose_session(FtNetRequestKind kind, const char *address, unsigned short port)
{
    memset(&s_request, 0, sizeof(s_request));
    s_request.kind = kind;
    snprintf(s_request.address, sizeof(s_request.address), "%s", address);
    s_request.port = port;
    snprintf(s_request.player_name, sizeof(s_request.player_name), "%s", g_settings_menu.participant_names[0]);
    s_is_connecting = 1;
}

/**
 * @brief Ferme le salon et ouvre la session choisie (ou aucune) par la routine d'origine : sans
 *        session, elle revient au menu, comme « Sans réseau » dans le dialogue de 1997.
 * @param request Session choisie, ou NULL.
 */
static void leave_to_session(const FtNetSessionRequest *request)
{
    close_lobby();
    ft_net_set_session_request(request);
    /* La page suivante (session, ou retour au menu) prend les touches tout de suite. */
    ft_app_set_menu_input_lock_time(0);
    ft_sys_reinitialize_runtime_subsystems_for_mode_change(0, 6);
    /* Échec : le salon revient avec sa raison, au lieu du retour au menu (Échap posé par la routine
     * d'origine, effacé). */
    if (request != NULL && g_net_session_mode != FT_NET_MODE_HOST && g_net_session_mode != FT_NET_MODE_JOINED) {
        g_input_state_byte_table_base[FT_KEY_ESCAPE] = 0;
        open_lobby(failure_text(ft_net_last_failure()));
    }
}

/**
 * @brief Ouvre le salon sur CRÉER UNE PARTIE et lance la recherche des parties.
 * @param error Message d'échec à montrer (FT_TEXT_*), ou -1.
 */
static void open_lobby(int error)
{
    int key;

    s_is_open = 1;
    s_line = LINE_CREATE;
    s_editing = -1;
    s_is_connecting = 0;
    s_game_count = 0;
    s_error = error;
    snprintf(s_address, sizeof(s_address), "%s", ft_settings_get("network_address", ""));
    ft_net_discovery_start(session_port());
    /* Les touches tenues à l'ouverture ne comptent pas dans le salon. */
    for (key = 0; key < 256; ++key) {
        s_held[key] = g_input_state_byte_table_base[key] != 0;
    }
}

/**
 * @brief Message du salon pour la raison d'un échec de session.
 * @param failure Raison (FtNetFailure).
 * @return Identifiant du texte.
 */
static int failure_text(FtNetFailure failure)
{
    switch (failure) {
    case FT_NET_FAILURE_CLOSED:
        return FT_TEXT_NET_CLOSED;
    case FT_NET_FAILURE_VERSION:
        return FT_TEXT_NET_VERSION;
    case FT_NET_FAILURE_PORT_BUSY:
        return FT_TEXT_NET_PORT_BUSY;
    case FT_NET_FAILURE_NOT_FOUND:
    case FT_NET_FAILURE_NONE:
    default:
        return FT_TEXT_NET_NOT_FOUND;
    }
}

/** @brief Rouvre le salon avec un message (voir network_lobby.h). */
void ft_network_lobby_show_error(int text_id)
{
    ft_net_shutdown_direct_play_session();
    open_lobby(text_id);
}

/** @brief Dit si le salon est ouvert (voir network_lobby.h). */
int ft_network_lobby_is_open(void)
{
    return s_is_open;
}

/** @brief Rappel de l'entrée JEU EN RÉSEAU (voir network_lobby.h). */
void __cdecl ft_network_lobby_callback(int32_t argument, unsigned char code)
{
    if (code != 6 || ft_net_has_session_request()) {
        ft_sys_reinitialize_runtime_subsystems_for_mode_change(argument, code);
        return;
    }
    ft_net_shutdown_direct_play_session();
    open_lobby(-1);
}

/** @brief Touches pendant la saisie d'une entrée. */
static void handle_edit_keys(void)
{
    int up = pressed(FT_KEY_UP);
    int down = pressed(FT_KEY_DOWN);
    int left = pressed(FT_KEY_LEFT);
    int right = pressed(FT_KEY_RIGHT);
    int erase = pressed(FT_KEY_BACKSPACE);
    int confirm = pressed(FT_KEY_RETURN);
    int back = pressed(FT_KEY_ESCAPE);
    size_t capacity;
    char *field;
    size_t length;

    add_typed_text();
    if (confirm || back) {
        end_edit(confirm);
        return;
    }
    if (up || down) {
        cycle_last_letter(up ? 1 : -1);
    }
    if (right) {
        append_letter(letters_of(s_editing)[0]);
    }
    field = field_of(s_editing, &capacity);
    length = strlen(field);
    if ((left || erase) && length > 0) {
        field[length - 1] = '\0';
    }
}

/**
 * @brief Touches du salon : entrées, saisie, choix d'une session, retour.
 * @return 1 si le salon vient d'être fermé, 0 sinon.
 */
static int handle_keys(void)
{
    int up;
    int down;
    int confirm;
    int back;

    if (s_editing >= 0) {
        handle_edit_keys();
        return 0;
    }
    up = pressed(FT_KEY_UP);
    down = pressed(FT_KEY_DOWN);
    confirm = pressed(FT_KEY_RETURN);
    back = pressed(FT_KEY_ESCAPE);
    if (up || down || confirm || back) {
        s_error = -1;
    }
    if (back) {
        leave_to_session(NULL);
        return 1;
    }
    if (up && s_line > 0) {
        --s_line;
    }
    if (down && s_line < LINE_FIRST_GAME + s_game_count - 1) {
        ++s_line;
    }
    if (!confirm) {
        return 0;
    }
    if (s_line == LINE_NAME || s_line == LINE_ADDRESS) {
        begin_edit(s_line);
    } else if (s_line == LINE_CREATE) {
        choose_session(FT_NET_REQUEST_HOST, "", session_port());
    } else if (s_line == LINE_JOIN) {
        if (s_address[0] != '\0') {
            choose_session(FT_NET_REQUEST_JOIN, s_address, session_port());
        }
    } else {
        const FtNetFoundGame *game = &s_games[s_line - LINE_FIRST_GAME];

        choose_session(FT_NET_REQUEST_JOIN, game->address, game->port);
    }
    return 0;
}

/**
 * @brief Texte montré d'une entrée saisie : le texte, avec un curseur pendant la saisie.
 * @param line LINE_NAME ou LINE_ADDRESS.
 * @param shown Reçoit le texte.
 * @param size Taille de shown.
 */
static void field_text(int line, char *shown, size_t size)
{
    size_t capacity;

    snprintf(shown, size, "%s%s", field_of(line, &capacity), line == s_editing ? "_" : "");
    if (shown[0] == '\0') {
        snprintf(shown, size, "-");
    }
}

/**
 * @brief Largeur d'un libellé et de son texte côte à côte.
 * @param label Libellé.
 * @param font Police du libellé.
 * @param value Texte.
 * @param value_font Police du texte.
 * @return Largeur en pixels.
 */
static int pair_width(const char *label, int font, const char *value, int value_font)
{
    return ft_menu_pill_text_width(label, font) + FT_MENU_PILL_GAP + ft_menu_pill_text_width(value, value_font);
}

/**
 * @brief Pose un libellé et son texte : le libellé finit au milieu du panneau et le texte y
 *        commence ; si cela déborde, la paire est centrée ; si elle reste trop large, le début du
 *        texte laisse place à « .. » (la fin d'une adresse saisie reste visible).
 * @param label Libellé.
 * @param font Police du libellé.
 * @param value Texte.
 * @param value_font Police du texte.
 * @param row Rangée du panneau.
 * @param width Largeur du panneau.
 */
static void add_pair_pills(const char *label, int font, const char *value, int value_font, int row, int width)
{
    char shown[ADDRESS_LENGTH + 16];
    int label_width = ft_menu_pill_text_width(label, font);
    int label_x = width / 2 - FT_MENU_PILL_GAP / 2 - label_width;
    size_t skipped = 0;

    snprintf(shown, sizeof(shown), "%s", value);
    while (pair_width(label, font, shown, value_font) > width - 2 * FT_MENU_PILL_MARGIN && strlen(value + skipped) > 1) {
        ++skipped;
        snprintf(shown, sizeof(shown), "..%s", value + skipped);
    }
    if (label_x < FT_MENU_PILL_MARGIN ||
        width / 2 + FT_MENU_PILL_GAP / 2 + ft_menu_pill_text_width(shown, value_font) > width - FT_MENU_PILL_MARGIN) {
        label_x = (width - pair_width(label, font, shown, value_font)) / 2;
    }
    ft_menu_pills_add(&s_pills, label, font, label_x, row, FT_MENU_PILL_ALIGN_LEFT);
    ft_menu_pills_add(&s_pills, shown, value_font, label_x + label_width + FT_MENU_PILL_GAP, row, FT_MENU_PILL_ALIGN_LEFT);
}

/**
 * @brief Pose une entrée : NOM et ADRESSE (et chaque partie trouvée) en libellé à gauche du milieu
 *        et texte à droite ; CRÉER et REJOINDRE au milieu.
 * @param line Entrée (LobbyLine, ou une partie trouvée).
 * @param row Rangée du panneau.
 * @param width Largeur du panneau.
 */
static void add_entry_pills(int line, int row, int width)
{
    char shown[ADDRESS_LENGTH + 16];
    int is_chosen = line == s_line;
    int font = is_chosen ? FT_MENU_PILL_FONT_CHOSEN : FT_MENU_PILL_FONT_NORMAL;
    int value_font = is_chosen ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_VALUE;
    const char *label;

    if (line == LINE_CREATE || line == LINE_JOIN) {
        int is_usable = line != LINE_JOIN || s_address[0] != '\0';

        ft_menu_pills_add(&s_pills, text(line == LINE_CREATE ? FT_TEXT_LOBBY_CREATE : FT_TEXT_LOBBY_JOIN),
                          is_usable ? font : FT_MENU_PILL_FONT_GREY, width / 2, row, FT_MENU_PILL_ALIGN_CENTER);
        return;
    }
    if (line == LINE_NAME || line == LINE_ADDRESS) {
        label = text(line == LINE_NAME ? FT_TEXT_LOBBY_NAME : FT_TEXT_LOBBY_ADDRESS);
        field_text(line, shown, sizeof(shown));
    } else {
        /* Partie trouvée : nom de l'hôte, joueurs et adresse. */
        const FtNetFoundGame *game = &s_games[line - LINE_FIRST_GAME];
        char *letter;

        label = game->host_name[0] != '\0' ? game->host_name : "?";
        snprintf(shown, sizeof(shown), "%d/6  %s", game->player_count, game->address);
        for (letter = shown; *letter != '\0'; ++letter) {
            *letter = (char)toupper((unsigned char)*letter);
        }
        /* Image étroite (moteur logiciel) : l'adresse avant le nombre de joueurs. */
        if (pair_width(label, font, shown, value_font) > width - 2 * FT_MENU_PILL_MARGIN) {
            snprintf(shown, sizeof(shown), "%s", game->address);
        }
    }
    add_pair_pills(label, font, shown, value_font, row, width);
}

/**
 * @brief Ajoute une rangée.
 * @param rows Rangées.
 * @param count Nombre de rangées, augmenté de un.
 * @param kind Genre.
 * @param line Entrée (ROW_ENTRY), -1 sinon.
 */
static void add_row(LobbyRow *rows, int *count, RowKind kind, int line)
{
    rows[*count].kind = kind;
    rows[*count].line = line;
    ++*count;
}

/**
 * @brief Aide du salon, ou message d'échec à sa place.
 * @return Le texte.
 */
static const char *help_text(void)
{
    if (s_error >= 0) {
        return text(s_error);
    }
    return text(s_editing >= 0 ? FT_TEXT_LOBBY_EDIT_HELP : FT_TEXT_LOBBY_HELP);
}

/**
 * @brief Police de l'aide, ou du message d'échec à sa place.
 * @return La police (FtMenuPillFont).
 */
static int help_font(void)
{
    return s_error >= 0 ? FT_MENU_PILL_FONT_VALUE_CHOSEN : FT_MENU_PILL_FONT_NORMAL;
}

/**
 * @brief Partie de l'aide : entière, ou coupée en deux à son tiret (« ENTREE : CHOISIR - ECHAP :
 *        RETOUR ») quand elle déborde du panneau (image 4:3 de 320 pixels).
 * @param part 0 : entière ; 1 : avant le tiret ; 2 : après.
 * @param shown Reçoit le texte.
 * @param size Taille de shown.
 */
static void help_part(int part, char *shown, size_t size)
{
    const char *help = help_text();
    const char *dash = strstr(help, " - ");

    if (part == 0 || dash == NULL) {
        snprintf(shown, size, "%s", part == 2 ? "" : help);
    } else if (part == 1) {
        snprintf(shown, size, "%.*s", (int)(dash - help), help);
    } else {
        snprintf(shown, size, "%s", dash + 3);
    }
}

/**
 * @brief Rangées du salon, dans l'ordre : titre, aide, entrées, liste des parties. L'aide trop large
 *        pour le panneau prend deux lignes. Quand la place manque (image des menus de 200 lignes du
 *        moteur logiciel), les lignes vides, puis l'aide, sont retirées.
 * @param rows Reçoit les rangées (PANEL_ROWS places).
 * @param max_rows Rangées qui tiennent sur la page.
 * @param width Largeur du panneau.
 * @return Nombre de rangées.
 */
static int build_rows(LobbyRow *rows, int max_rows, int width)
{
    int is_help_split = ft_menu_pill_text_width(help_text(), help_font()) + 2 * FT_MENU_PILL_MARGIN > width &&
                        strstr(help_text(), " - ") != NULL;
    int count = 0;
    int pass;
    int index;

    for (pass = 0; pass < 3; ++pass) {
        int has_blanks = pass == 0;
        int has_help = pass < 2;

        count = 0;
        add_row(rows, &count, ROW_TITLE, -1);
        if (s_is_connecting) {
            add_row(rows, &count, ROW_CONNECTING, -1);
            return count;
        }
        if (has_help && is_help_split) {
            add_row(rows, &count, ROW_HELP, 1);
            add_row(rows, &count, ROW_HELP, 2);
        } else if (has_help) {
            add_row(rows, &count, ROW_HELP, 0);
        }
        if (has_blanks) {
            add_row(rows, &count, ROW_BLANK, -1);
        }
        for (index = LINE_NAME; index < LINE_FIRST_GAME; ++index) {
            add_row(rows, &count, ROW_ENTRY, index);
        }
        if (has_blanks) {
            add_row(rows, &count, ROW_BLANK, -1);
        }
        add_row(rows, &count, ROW_HEADING, -1);
        for (index = 0; index < s_game_count; ++index) {
            add_row(rows, &count, ROW_ENTRY, LINE_FIRST_GAME + index);
        }
        if (count <= max_rows) {
            break;
        }
    }
    return count;
}

/**
 * @brief Pose les capsules du salon. Si les rangées ne tiennent pas, le titre reste en haut et les
 *        suivantes défilent pour montrer l'entrée choisie.
 * @param width Largeur du panneau.
 * @param max_rows Rangées qui tiennent sur la page.
 */
static void add_pills(int width, int max_rows)
{
    LobbyRow rows[PANEL_ROWS];
    int count = build_rows(rows, max_rows, width);
    int first = 1;
    int chosen = 1;
    int row;
    int index;

    for (index = 1; index < count; ++index) {
        if (rows[index].kind == ROW_ENTRY && rows[index].line == s_line) {
            chosen = index;
        }
    }
    if (count > max_rows && chosen > max_rows - 1) {
        first = chosen - (max_rows - 2);
    }
    for (index = 0, row = 0; index < count && row < max_rows; index = index == 0 ? first : index + 1, ++row) {
        switch (rows[index].kind) {
        case ROW_TITLE:
            ft_menu_pills_add(&s_pills, text(FT_TEXT_MENU_NETWORK_GAME), FT_MENU_PILL_FONT_CHOSEN, width / 2, row,
                              FT_MENU_PILL_ALIGN_CENTER);
            break;
        case ROW_CONNECTING:
            ft_menu_pills_add(&s_pills, text(FT_TEXT_LOBBY_CONNECTING), FT_MENU_PILL_FONT_VALUE, width / 2, row + 1,
                              FT_MENU_PILL_ALIGN_CENTER);
            break;
        case ROW_HELP: {
            char shown[128];

            help_part(rows[index].line, shown, sizeof(shown));
            ft_menu_pills_add(&s_pills, shown, help_font(), width / 2, row, FT_MENU_PILL_ALIGN_CENTER);
            break;
        }
        case ROW_HEADING:
            ft_menu_pills_add(&s_pills, text(s_game_count > 0 ? FT_TEXT_LOBBY_FOUND : FT_TEXT_LOBBY_SEARCHING),
                              FT_MENU_PILL_FONT_NORMAL, width / 2, row, FT_MENU_PILL_ALIGN_CENTER);
            break;
        case ROW_ENTRY:
            add_entry_pills(rows[index].line, row, width);
            break;
        case ROW_BLANK:
        default:
            break;
        }
    }
}

/** @brief Avance et dessine le salon ouvert (voir network_lobby.h). */
void ft_network_lobby_update(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];
    int width = 320 + 2 * ft_menu_canvas_margin_x();
    int max_rows;

    if (!s_is_open) {
        return;
    }
    /* L'image « connexion... » est montrée : la session s'ouvre (la connexion attend l'hôte). */
    if (s_is_connecting == 2) {
        FtNetSessionRequest request = s_request;

        leave_to_session(&request);
        return;
    }
    /* Le salon prend les touches des menus et remplace la page à l'écran. */
    ft_app_set_menu_input_lock_time(54);
    s_game_count = ft_net_discovery_poll(s_games, MAX_SHOWN_GAMES);
    if (s_line >= LINE_FIRST_GAME + s_game_count) {
        s_line = LINE_FIRST_GAME + s_game_count - 1;
    }
    if (!s_is_connecting && handle_keys()) {
        return;
    }
    if (s_is_connecting) {
        s_is_connecting = 2;
    }
    if (width > PANEL_MAX_WIDTH) {
        width = PANEL_MAX_WIDTH;
    }
    /* Rangées qui tiennent sous le titre des menus, jusqu'au bas de l'image. */
    max_rows = (display->height + ft_menu_canvas_margin() - PANEL_Y - 16) / FT_MENU_PILL_ROW_HEIGHT;
    if (max_rows > PANEL_ROWS) {
        max_rows = PANEL_ROWS;
    }
    ft_menu_pills_begin(&s_pills, s_panel, s_surface, width, PANEL_HEIGHT);
    add_pills(width, max_rows);
    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(),
                                               display->width, display->height + ft_menu_canvas_margin(), 8);
    ft_menu_pills_copy(&s_pills, PANEL_HEIGHT,
                       g_gfx_software_framebuffer + (ptrdiff_t)PANEL_Y * ft_menu_canvas_pitch() + (160 - width / 2),
                       ft_menu_canvas_pitch());
}
