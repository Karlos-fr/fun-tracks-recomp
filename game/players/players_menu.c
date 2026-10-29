/**
 * @file players_menu.c
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 5) : écrans des joueurs dans les menus (voir
 *        players_menu.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/players/players_menu.h"

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "game/application/menu_canvas.h"
#include "game/application/menu_pages.h"
#include "game/application/menu_text_tables.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/render_main_menu_screen.h"
#include "game/renderer/menu_pills.h"
#include "game/application/script_player_runtime.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/update_and_render_main_menu.h"
#include "game/data/global_data_links.h"
#include "game/players/local_players.h"
#include "game/renderer/indexed_rect_composite.h"
#include "game/renderer/renderer_state_snapshot.h"
#include "game/renderer/software_render_frame_advance.h"
#include "game/text/ft_text.h"
#include "platform/ft_input.h"
#include "platform/input/ft_input_devices.h"
#include "render/ft_render.h"
#include "render/software/graphics_dispatch.h"
#include "render/software/lft_font.h"

/** Panneau dessiné hors de l'image puis posé dessus : largeur et plus grande hauteur. */
#define PANEL_WIDTH 600
#define PANEL_HEIGHT 290
/** Polices des menus, chacune sur sa capsule (menu_pills.h). */
#define FONT_NORMAL FT_MENU_PILL_FONT_NORMAL
#define FONT_CHOSEN FT_MENU_PILL_FONT_CHOSEN
#define FONT_VALUE FT_MENU_PILL_FONT_VALUE
#define FONT_VALUE_CHOSEN FT_MENU_PILL_FONT_VALUE_CHOSEN
/** Durée du message « déjà prise », en images des menus. */
#define TAKEN_FRAMES 60

/** Commandes de navigation d'un joueur dans les panneaux. */
typedef enum Nav {
    NAV_LEFT,
    NAV_RIGHT,
    NAV_UP,
    NAV_DOWN,
    NAV_OK,
    NAV_BACK,
    NAV_JOIN,
    NAV_SETTINGS
} Nav;

/** Lignes des réglages d'un joueur : le joueur réglé (ouverts depuis OPTIONS seulement), l'appareil,
 *  les actions, puis trois lignes. */
typedef enum SettingsLine {
    LINE_PLAYER = 0,
    LINE_DEVICE = 1,
    LINE_FIRST_ACTION = 2,
    LINE_DEFAULTS = LINE_FIRST_ACTION + FT_PLAYER_ACTION_COUNT,
    LINE_GEARBOX,
    LINE_AUTO_ACCELERATE,
    LINE_COUNT
} SettingsLine;

static uint8_t s_panel[PANEL_WIDTH * PANEL_HEIGHT];
/** Surface couverte du panneau (menu_pills.h). */
static uint8_t s_panel_surface[PANEL_WIDTH * PANEL_HEIGHT];
/** Textes et capsules du panneau en cours. */
static FtMenuPills s_pills;
/** Appareil de chaque place du panneau « rejoindre » (-1 : libre) ; la place 0 est J1. */
static int s_joined[FT_LOCAL_PLAYER_MAX] = { -1, -1, -1, -1, -1, -1 };
/** Choix des voitures : rang dans la liste des voitures des menus, et joueur prêt. */
static int s_cars[FT_LOCAL_PLAYER_MAX];
static int s_ready[FT_LOCAL_PLAYER_MAX];
/** Le choix est fait : la page du joueur 2 qui suit se valide seule. */
static int s_is_car_choice_done;
/** Images des noms des voitures choisies, une par joueur. */
static FtSpriteDescriptor s_car_pictures[FT_LOCAL_PLAYER_MAX];
static FtSoftwareRendererResourceHandle *s_car_picture_handles[FT_LOCAL_PLAYER_MAX];
static int s_car_picture_cars[FT_LOCAL_PLAYER_MAX] = { -1, -1, -1, -1, -1, -1 };
/** Réglages ouverts : joueur (-1 : fermés), ligne choisie, première ligne affichée, saisie en cours. */
static int s_settings_player = -1;
static int s_settings_line;
static int s_settings_first;
/** Réglages ouverts depuis OPTIONS : on y choisit le joueur, et les touches des menus y naviguent. */
static int s_is_any_player;
/** Réglages fermés par une touche encore tenue : les menus l'attendent relâchée. */
static int s_is_waiting_release;
static int s_is_capturing;
/** Message « déjà prise par » : joueur qui l'a, et images restantes. */
static int s_taken_by;
static int s_taken_frames;

/** Textes des actions, dans l'ordre de FtPlayerAction. */
static const int k_action_texts[FT_PLAYER_ACTION_COUNT] = {
    FT_TEXT_PLAYERS_ACTION_LEFT, FT_TEXT_PLAYERS_ACTION_RIGHT, FT_TEXT_PLAYERS_ACTION_ACCELERATE,
    FT_TEXT_PLAYERS_ACTION_BRAKE, FT_TEXT_PLAYERS_ACTION_GEAR_UP, FT_TEXT_PLAYERS_ACTION_GEAR_DOWN,
    FT_TEXT_PLAYERS_ACTION_TURBO, FT_TEXT_PLAYERS_ACTION_REAR_VIEW, FT_TEXT_PLAYERS_ACTION_PAUSE
};

/**
 * @brief Texte d'un identifiant dans la langue des menus.
 * @param id Identifiant (FT_TEXT_*).
 * @return Le texte.
 */
static const char *text(int id)
{
    return ft_text(id, g_settings_menu.language);
}

/**
 * @brief Commande d'une touche.
 * @param key_code Code de la touche.
 * @return La commande.
 */
static FtInputControl key(int key_code)
{
    FtInputControl control;

    control.kind = FT_INPUT_CONTROL_KEY;
    control.code = (uint8_t)key_code;
    return control;
}

/**
 * @brief Commande d'un bouton ou d'un sens d'axe de manette.
 * @param kind Genre (FT_INPUT_CONTROL_BUTTON ou un sens d'axe).
 * @param code Bouton ou axe.
 * @return La commande.
 */
static FtInputControl pad(int kind, int code)
{
    FtInputControl control;

    control.kind = (uint8_t)kind;
    control.code = (uint8_t)code;
    return control;
}

/**
 * @brief Dit si un joueur vient de demander une navigation, sur son appareil : la croix, le stick
 *        gauche et A, B, Y, Select d'une manette ; au clavier, les flèches, Entrée, Échap pour la moitié
 *        droite, les touches de conduite du joueur pour la moitié gauche ; F1 à F6 ouvrent les réglages.
 * @param player Rang du joueur.
 * @param nav Navigation demandée.
 * @return 1 si oui, 0 sinon.
 */
static int nav_pressed(int player, Nav nav)
{
    const FtLocalPlayer *entry = ft_local_player(player);
    int device = entry->device;

    if (ft_input_device_kind(device) == FT_INPUT_DEVICE_KIND_GAMEPAD) {
        switch (nav) {
        case NAV_LEFT:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_DPAD_LEFT)) ||
                   ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_AXIS_NEGATIVE, FT_INPUT_AXIS_LEFT_X));
        case NAV_RIGHT:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_DPAD_RIGHT)) ||
                   ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_AXIS_POSITIVE, FT_INPUT_AXIS_LEFT_X));
        case NAV_UP:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_DPAD_UP)) ||
                   ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_AXIS_NEGATIVE, FT_INPUT_AXIS_LEFT_Y));
        case NAV_DOWN:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_DPAD_DOWN)) ||
                   ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_AXIS_POSITIVE, FT_INPUT_AXIS_LEFT_Y));
        case NAV_OK:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_SOUTH));
        case NAV_BACK:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_EAST));
        case NAV_JOIN:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_NORTH));
        case NAV_SETTINGS:
            return ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_BACK));
        }
        return 0;
    }
    if (nav == NAV_SETTINGS) {
        return ft_input_device_control_pressed(device, key(FT_KEY_F1 + player));
    }
    if (device == FT_INPUT_DEVICE_KEYBOARD_RIGHT) {
        static const int k_keys[] = { FT_KEY_LEFT, FT_KEY_RIGHT, FT_KEY_UP, FT_KEY_DOWN, FT_KEY_RETURN, FT_KEY_ESCAPE, 0 };

        return nav < NAV_JOIN && ft_input_device_control_pressed(device, key(k_keys[nav]));
    } else {
        static const int k_actions[] = { FT_PLAYER_ACTION_LEFT, FT_PLAYER_ACTION_RIGHT, FT_PLAYER_ACTION_ACCELERATE,
                                         FT_PLAYER_ACTION_BRAKE, FT_PLAYER_ACTION_TURBO, FT_PLAYER_ACTION_REAR_VIEW };

        return nav < NAV_JOIN && entry->controls[k_actions[nav]][0].kind == FT_INPUT_CONTROL_KEY &&
               ft_input_device_control_pressed(device, entry->controls[k_actions[nav]][0]);
    }
}

/**
 * @brief Nom d'un appareil pour les panneaux.
 * @param device Place de l'appareil.
 * @return Son nom.
 */
static const char *device_name(int device)
{
    static char s_device_name[FT_INPUT_DEVICE_TEXT_CAPACITY];
    int index;

    if (device == FT_INPUT_DEVICE_KEYBOARD_LEFT) {
        return text(FT_TEXT_PLAYERS_KEYBOARD_LEFT);
    }
    if (device == FT_INPUT_DEVICE_KEYBOARD_RIGHT) {
        return text(FT_TEXT_PLAYERS_KEYBOARD_RIGHT);
    }
    if (!ft_input_device_is_connected(device)) {
        return text(FT_TEXT_PLAYERS_UNPLUGGED);
    }
    /* Les polices du jeu n'ont que des capitales. */
    snprintf(s_device_name, sizeof(s_device_name), "%s", ft_input_device_name(device));
    for (index = 0; s_device_name[index] != 0; ++index) {
        s_device_name[index] = (char)toupper((unsigned char)s_device_name[index]);
    }
    return s_device_name;
}

/**
 * @brief Nom court d'une commande pour les panneaux : nom de la touche du jeu, ou du bouton.
 * @param control Commande.
 * @param buffer Reçoit le nom.
 * @param size Taille de buffer.
 */
static void control_name(FtInputControl control, char *buffer, size_t size)
{
    static const char *const k_buttons[] = { "A", "B", "X", "Y", "SELECT", "GUIDE", "START", "L3", "R3", "LB", "RB",
                                             "PAD UP", "PAD DOWN", "PAD LEFT", "PAD RIGHT" };
    static const char *const k_axes[] = { "STICK", "STICK", "R-STICK", "R-STICK", "LT", "RT" };
    static const char *const k_directions[][2] = { { "LEFT", "RIGHT" }, { "UP", "DOWN" }, { "LEFT", "RIGHT" },
                                                   { "UP", "DOWN" }, { "", "" }, { "", "" } };

    switch (control.kind) {
    case FT_INPUT_CONTROL_KEY:
        snprintf(buffer, size, "%s", g_keyboard_scan_code_names[control.code] != NULL ?
                                         (const char *)g_keyboard_scan_code_names[control.code] : "?");
        break;
    case FT_INPUT_CONTROL_BUTTON:
        snprintf(buffer, size, "%s", control.code < sizeof(k_buttons) / sizeof(k_buttons[0]) ? k_buttons[control.code] : "?");
        break;
    case FT_INPUT_CONTROL_AXIS_NEGATIVE:
    case FT_INPUT_CONTROL_AXIS_POSITIVE:
        if (control.code < 6) {
            snprintf(buffer, size, "%s %s", k_axes[control.code],
                     k_directions[control.code][control.kind == FT_INPUT_CONTROL_AXIS_POSITIVE]);
        } else {
            snprintf(buffer, size, "?");
        }
        break;
    default:
        snprintf(buffer, size, "-");
        break;
    }
}

/**
 * @brief Commence un panneau : effacé, sans capsule ni texte, pris comme cible du dessin logiciel.
 * @param height Hauteur utile.
 */
static void panel_begin(int height)
{
    ft_menu_pills_begin(&s_pills, s_panel, s_panel_surface, PANEL_WIDTH, height);
}

/**
 * @brief Dessine les capsules et les textes du panneau, et rend aux menus leur cible de dessin.
 */
static void panel_finish(void)
{
    const FtDisplayDimensions *display = &g_display_dimensions[g_gfx_display_mode_index];

    ft_menu_pills_draw(&s_pills);
    ft_render_configure_software_render_target(g_gfx_software_framebuffer, (uint32_t)ft_menu_canvas_pitch(), display->width,
                                               display->height + ft_menu_canvas_margin(), 8);
}

/**
 * @brief Termine le panneau et le pose sur l'image des menus.
 * @param x Colonne du coin du panneau dans la page (peut déborder dans les marges en 3D).
 * @param y Ligne du coin du panneau dans la page.
 * @param height Hauteur utile.
 */
static void panel_end(int x, int y, int height)
{
    panel_finish();
    /* Coin du panneau pris comme origine : il peut déborder de la page dans les marges (coordonnées
     * négatives), ce que la composition ne permet pas autrement. */
    ft_menu_pills_copy(&s_pills, height, g_gfx_software_framebuffer + (ptrdiff_t)y * ft_menu_canvas_pitch() + x,
                       ft_menu_canvas_pitch());
}

/**
 * @brief Dit si la page en cours est la page d'une voiture de joueur.
 * @return 1 si oui, 0 sinon.
 */
static int is_car_page(void)
{
    return g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER1_CAR] ||
           g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR];
}

/**
 * @brief Dit si l'écran partagé est choisi (menu principal : multijoueur ; page multijoueur : écran
 *        partagé), avec le moteur 3D.
 * @return 1 si oui, 0 sinon.
 */
static int is_shared_screen(void)
{
    return ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE && g_menu_pages[FT_MENU_PAGE_MAIN]->selected_item == 1 &&
           g_menu_pages[FT_MENU_PAGE_MULTIPLAYER]->selected_item == 0;
}

/**
 * @brief Nombre de places prises du panneau « rejoindre ».
 * @return De 1 à FT_LOCAL_PLAYER_MAX.
 */
static int joined_count(void)
{
    int count = 0;

    while (count < FT_LOCAL_PLAYER_MAX && s_joined[count] >= 0) {
        ++count;
    }
    return count;
}

/**
 * @brief Place du panneau où joue un appareil.
 * @param device Place de l'appareil.
 * @return Rang du joueur, ou -1.
 */
static int slot_of_device(int device)
{
    int slot;

    for (slot = 0; slot < FT_LOCAL_PLAYER_MAX; ++slot) {
        if (s_joined[slot] == device) {
            return slot;
        }
    }
    return -1;
}

/**
 * @brief Donne un appareil à un joueur, en gardant ses commandes s'il l'avait déjà.
 * @param player Rang du joueur.
 * @param device Place de l'appareil.
 */
static void give_device(int player, int device)
{
    if (strcmp(ft_local_player(player)->device_identity, ft_input_device_identity(device)) != 0) {
        ft_local_players_set_device(player, device);
    }
    ft_local_player(player)->device = device;
}

/** @brief Panneau « rejoindre » de la page multijoueur : arrivées, départs, puis dessin. */
static void update_join(void)
{
    int device;
    int slot;
    int count;
    int row;

    if (s_joined[0] < 0) {
        s_joined[0] = ft_local_player(0)->device;
    }
    /* Arrivées et départs : Y sur une manette, une touche de sa moitié pour le clavier gauche. */
    for (device = FT_INPUT_DEVICE_FIRST_GAMEPAD; device < FT_INPUT_DEVICE_MAX; ++device) {
        if (!ft_input_device_is_connected(device) ||
            !ft_input_device_control_pressed(device, pad(FT_INPUT_CONTROL_BUTTON, FT_INPUT_BUTTON_NORTH))) {
            continue;
        }
        slot = slot_of_device(device);
        if (slot > 0) {
            /* Départ : les suivants avancent d'une place. */
            for (; slot + 1 < FT_LOCAL_PLAYER_MAX; ++slot) {
                s_joined[slot] = s_joined[slot + 1];
                if (s_joined[slot] >= 0) {
                    give_device(slot, s_joined[slot]);
                }
            }
            s_joined[FT_LOCAL_PLAYER_MAX - 1] = -1;
        } else if (slot < 0 && joined_count() < FT_LOCAL_PLAYER_MAX) {
            slot = joined_count();
            s_joined[slot] = device;
            give_device(slot, device);
        }
    }
    if (slot_of_device(FT_INPUT_DEVICE_KEYBOARD_LEFT) < 0 && ft_input_device_any_pressed(FT_INPUT_DEVICE_KEYBOARD_LEFT) &&
        joined_count() < FT_LOCAL_PLAYER_MAX) {
        slot = joined_count();
        s_joined[slot] = FT_INPUT_DEVICE_KEYBOARD_LEFT;
        give_device(slot, FT_INPUT_DEVICE_KEYBOARD_LEFT);
    }
    /* Sans autre joueur, J2 joue à la moitié gauche du clavier, comme dans l'original. */
    count = joined_count();
    if (count == 1) {
        give_device(1, FT_INPUT_DEVICE_KEYBOARD_LEFT);
    }
    ft_local_players_set_count(count < 2 ? 2 : count);
    for (slot = 0; slot < (count < 2 ? 2 : count); ++slot) {
        if (nav_pressed(slot, NAV_SETTINGS)) {
            ft_players_menu_open_settings(slot);
        }
    }

    /* Dessin : une ligne par place (J1 et son appareil, ou l'invitation à rejoindre), puis l'aide ;
     * colonnes centrées sous les entrées de la page. */
    {
        int label_width = ft_menu_pill_text_width("J6", FONT_NORMAL);
        int value_width = 0;
        int left;

        for (row = 0; row < FT_LOCAL_PLAYER_MAX; ++row) {
            int shown = row < count ? s_joined[row] : row == 1 && count == 1 ? FT_INPUT_DEVICE_KEYBOARD_LEFT : -1;
            int width = ft_menu_pill_text_width(shown >= 0 ? device_name(shown) : text(FT_TEXT_PLAYERS_FREE), FONT_VALUE);

            value_width = width > value_width ? width : value_width;
        }
        left = (PANEL_WIDTH - (label_width + FT_MENU_PILL_GAP + value_width)) / 2;
        panel_begin(FT_MENU_PILL_ROWS_HEIGHT(FT_LOCAL_PLAYER_MAX + 2));
        for (row = 0; row < FT_LOCAL_PLAYER_MAX; ++row) {
            int shown = row < count ? s_joined[row] : row == 1 && count == 1 ? FT_INPUT_DEVICE_KEYBOARD_LEFT : -1;
            char label[8];

            snprintf(label, sizeof(label), "J%d", row + 1);
            ft_menu_pills_add(&s_pills, label, shown >= 0 ? FONT_CHOSEN : FONT_NORMAL, left, row, FT_MENU_PILL_ALIGN_LEFT);
            ft_menu_pills_add(&s_pills, shown >= 0 ? device_name(shown) : text(FT_TEXT_PLAYERS_FREE),
                              shown >= 0 ? FONT_VALUE_CHOSEN : FONT_VALUE, left + label_width + FT_MENU_PILL_GAP, row,
                              FT_MENU_PILL_ALIGN_LEFT);
        }
        ft_menu_pills_add(&s_pills, text(FT_TEXT_PLAYERS_JOIN_HELP), FONT_NORMAL, PANEL_WIDTH / 2, FT_LOCAL_PLAYER_MAX + 1,
                          FT_MENU_PILL_ALIGN_CENTER);
        panel_end(160 - PANEL_WIDTH / 2, 104, FT_MENU_PILL_ROWS_HEIGHT(FT_LOCAL_PLAYER_MAX + 2));
    }
}

/** @brief Dit si les pages de voiture montrent le choix à plusieurs (voir players_menu.h). */
int ft_players_menu_is_car_choice(void)
{
    return is_car_page() && is_shared_screen() && ft_local_players_count() >= 2;
}

/**
 * @brief Image du nom d'une voiture pour le cadre d'un joueur (186 × 61, comme la page d'origine).
 * @param player Rang du joueur.
 * @param car Rang de la voiture dans la liste des menus.
 * @return La ressource à dessiner.
 */
static FtSoftwareRendererResourceHandle *car_picture(int player, int car)
{
    if (s_car_picture_cars[player] != car || s_car_picture_handles[player] == NULL) {
        FtSpriteDescriptor *descriptor = &s_car_pictures[player];

        *descriptor = g_menu_resource_descriptor;
        descriptor->width = 186;
        descriptor->pitch = 186;
        descriptor->height = 61;
        descriptor->origin_x = 23808;
        descriptor->origin_y = 7808;
        descriptor->pixels = g_menu_car_pictures + g_menu_available_car_indices[car] * 186 * 61;
        s_car_picture_handles[player] = ft_render_manage_software_resource_handle(descriptor, s_car_picture_handles[player]);
        s_car_picture_cars[player] = car;
    }
    return s_car_picture_handles[player];
}

/** @brief Choix des voitures à plusieurs : chaque joueur avec son appareil, puis la course. */
static void update_car_choice(void)
{
    int count = ft_local_players_count();
    int columns = count < 3 ? count : 3;
    int rows = (count + columns - 1) / columns;
    int frame_width = PANEL_WIDTH / columns;
    int frame_height = 130 / rows;
    int all_ready = 1;
    int player;

    if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_PLAYER2_CAR]) {
        /* Le choix est fait : la page du joueur 2 se valide seule. */
        if (s_is_car_choice_done) {
            s_is_car_choice_done = 0;
            ft_app_set_menu_input_lock_time(0);
            g_input_state_byte_table_base[FT_KEY_RETURN] = 1;
        }
        return;
    }
    if (g_menu_is_page_changed != 0) {
        for (player = 0; player < count; ++player) {
            int car = player < 2 ? g_settings_menu.player_cars[player] : ft_local_player(player)->car;

            s_cars[player] = car >= 0 && car < g_menu_available_car_count ? car : 0;
            s_ready[player] = 0;
        }
        s_is_car_choice_done = 0;
    }
    /* Les touches des menus attendent la fin du choix. */
    ft_app_set_menu_input_lock_time(54);
    if (s_settings_player >= 0) {
        return;
    }
    for (player = 0; player < count; ++player) {
        if (!s_ready[player]) {
            if (nav_pressed(player, NAV_LEFT)) {
                s_cars[player] = (s_cars[player] + g_menu_available_car_count - 1) % g_menu_available_car_count;
            }
            if (nav_pressed(player, NAV_RIGHT)) {
                s_cars[player] = (s_cars[player] + 1) % g_menu_available_car_count;
            }
            if (nav_pressed(player, NAV_OK)) {
                s_ready[player] = 1;
            } else if (nav_pressed(player, NAV_BACK) && player == 0) {
                /* J1 revient à la page d'avant. */
                ft_app_set_menu_input_lock_time(0);
                g_input_state_byte_table_base[FT_KEY_ESCAPE] = 1;
                return;
            }
        } else if (nav_pressed(player, NAV_BACK)) {
            s_ready[player] = 0;
        }
        all_ready &= s_ready[player];
    }

    /* Cadres : le nom de la voiture, la voiture qui tourne, PRÊT. */
    for (player = 0; player < count; ++player) {
        int left = 160 - PANEL_WIDTH / 2 + (player % columns) * frame_width;
        int top = 58 + (player / columns) * frame_height;
        int center_x = left + frame_width / 2;
        float scale = (float)(frame_width - 12) / 186.0f;
        int picture_center_y;
        int picture_bottom;
        int label_row;
        char label[8];

        if (scale > 0.8f) {
            scale = 0.8f;
        }
        /* La fiche est dessinée centrée sur sa position : son haut reste dans le cadre. */
        picture_center_y = 2 + (int)(61.0f * scale / 2.0f);
        picture_bottom = picture_center_y + (int)(61.0f * scale / 2.0f);
        /* De haut en bas : la fiche de la voiture, la voiture qui tourne, le joueur et PRÊT sur la
         * dernière ligne de la grille du cadre. */
        label_row = (frame_height - FT_MENU_PILL_ROWS_HEIGHT(1)) / FT_MENU_PILL_ROW_HEIGHT;
        ft_app_render_menu_world_object_preview(g_menu_available_car_indices[s_cars[player]], 12, rows > 1 ? 0.8 : 1.1,
                                                center_x, top + (picture_bottom + FT_MENU_PILL_TEXT_Y(label_row) - 4) / 2 + 6);
        /* La fiche est dessinée dans le cadre, qui peut déborder dans les marges. */
        panel_begin(frame_height);
        ft_app_draw_software_resource_at_pixel_position_with_transform(car_picture(player, s_cars[player]), frame_width / 2,
                                                                       picture_center_y, scale, 0.0f);
        snprintf(label, sizeof(label), "J%d", player + 1);
        if (s_ready[player]) {
            int label_width = ft_menu_pill_text_width(label, FONT_NORMAL);
            int ready_width = ft_menu_pill_text_width(text(FT_TEXT_PLAYERS_READY), FONT_VALUE_CHOSEN);
            int x = (frame_width - (label_width + FT_MENU_PILL_GAP + ready_width)) / 2;

            ft_menu_pills_add(&s_pills, label, FONT_NORMAL, x, label_row, FT_MENU_PILL_ALIGN_LEFT);
            ft_menu_pills_add(&s_pills, text(FT_TEXT_PLAYERS_READY), FONT_VALUE_CHOSEN, x + label_width + FT_MENU_PILL_GAP,
                              label_row, FT_MENU_PILL_ALIGN_LEFT);
        } else {
            ft_menu_pills_add(&s_pills, label, FONT_CHOSEN, frame_width / 2, label_row, FT_MENU_PILL_ALIGN_CENTER);
        }
        panel_end(left, top, frame_height);
    }
    panel_begin(FT_MENU_PILL_ROWS_HEIGHT(1));
    ft_menu_pills_add(&s_pills, text(FT_TEXT_PLAYERS_CARS_HELP), FONT_NORMAL, PANEL_WIDTH / 2, 0,
                      FT_MENU_PILL_ALIGN_CENTER);
    panel_end(160 - PANEL_WIDTH / 2, 58 + 130, FT_MENU_PILL_ROWS_HEIGHT(1));

    if (all_ready) {
        /* Tous prêts : les voitures des joueurs 1 et 2 vont aux pages d'origine, celles de tous aux
         * joueurs ; la page avance (et celle du joueur 2 se validera seule). */
        for (player = 0; player < count; ++player) {
            if (player < 2) {
                g_settings_menu.player_cars[player] = s_cars[player];
            }
            ft_local_player(player)->car = s_cars[player];
            ft_local_players_save(player);
        }
        s_is_car_choice_done = 1;
        ft_app_set_menu_input_lock_time(0);
        g_input_state_byte_table_base[FT_KEY_RETURN] = 1;
    }
}

/** @brief Dit si les réglages d'un joueur sont ouverts (voir players_menu.h). */
int ft_players_menu_is_settings_open(void)
{
    return s_settings_player >= 0;
}

/** @brief Ouvre les réglages d'un joueur (voir players_menu.h). */
void ft_players_menu_open_settings(int player)
{
    if (player < 0 || player >= FT_LOCAL_PLAYER_MAX) {
        return;
    }
    /* Relevé neuf : les appuis d'avant l'ouverture (celui qui l'a demandée, Échap de la pause) ne
     * comptent pas dans les réglages. */
    ft_input_devices_latch();
    s_settings_player = player;
    s_is_any_player = 0;
    s_settings_line = LINE_DEVICE;
    s_settings_first = LINE_DEVICE;
    s_is_capturing = 0;
    s_taken_frames = 0;
}

/**
 * @brief Joueur qui a déjà une commande (un autre que celui des réglages, parmi les joueurs de la
 *        partie, sur le même appareil ou le clavier).
 * @param control Commande.
 * @return Rang de ce joueur, ou -1.
 */
static int owner_of_control(FtInputControl control)
{
    const FtLocalPlayer *self = ft_local_player(s_settings_player);
    int count = ft_local_players_count();
    int player;
    int action;
    int slot;

    for (player = 0; player < count; ++player) {
        const FtLocalPlayer *other = ft_local_player(player);

        if (player == s_settings_player) {
            continue;
        }
        /* Un bouton n'est partagé que sur la même manette ; une touche, sur tout le clavier. */
        if (control.kind != FT_INPUT_CONTROL_KEY && other->device != self->device) {
            continue;
        }
        for (action = 0; action < FT_PLAYER_ACTION_COUNT; ++action) {
            for (slot = 0; slot < FT_PLAYER_ACTION_CONTROLS; ++slot) {
                if (other->controls[action][slot].kind == control.kind && other->controls[action][slot].code == control.code) {
                    return player;
                }
            }
        }
    }
    return -1;
}

/**
 * @brief Appareil suivant ou précédent pour un joueur : les moitiés du clavier puis les manettes
 *        branchées, sans ceux des autres joueurs de la partie.
 * @param current Appareil actuel.
 * @param step 1 ou -1.
 * @return L'appareil choisi.
 */
static int next_device(int current, int step)
{
    int candidate = current;
    int tries;

    for (tries = 0; tries < FT_INPUT_DEVICE_MAX; ++tries) {
        int player;
        int is_free = 1;

        candidate = (candidate + step + FT_INPUT_DEVICE_MAX) % FT_INPUT_DEVICE_MAX;
        if (!ft_input_device_is_connected(candidate)) {
            continue;
        }
        for (player = 0; player < ft_local_players_count(); ++player) {
            if (player != s_settings_player && ft_local_player(player)->device == candidate) {
                is_free = 0;
            }
        }
        if (is_free) {
            return candidate;
        }
    }
    return current;
}

/**
 * @brief Recopie la boîte et l'accélération automatique des joueurs 1 et 2 dans les réglages du jeu.
 * @param player Rang du joueur.
 */
static void copy_to_game_settings(int player)
{
    const FtLocalPlayer *entry = ft_local_player(player);

    if (player == 0) {
        g_settings_menu.participant_gearboxes[0] = entry->gearbox;
        g_settings_menu.player_auto_accelerate[0] = entry->auto_accelerate;
    } else if (player == 1) {
        g_settings_menu.player2_gearbox = entry->gearbox;
        g_settings_menu.player_auto_accelerate[1] = entry->auto_accelerate;
    }
}

/** @brief Ouvre les réglages depuis OPTIONS (voir players_menu.h). */
void ft_players_menu_open_any_player_settings(void)
{
    ft_players_menu_open_settings(0);
    s_is_any_player = 1;
    s_settings_line = LINE_PLAYER;
    s_settings_first = LINE_PLAYER;
}

/** @brief Rappel de l'entrée JOUEURS de la page OPTIONS (voir players_menu.h). */
void __cdecl ft_players_menu_options_callback(int32_t argument, unsigned char code)
{
    (void)argument;
    /* Code 6 : entrée validée. */
    if (code == 6) {
        ft_players_menu_open_any_player_settings();
    }
}

/**
 * @brief Première ligne des réglages ouverts.
 * @return LINE_PLAYER depuis OPTIONS, LINE_DEVICE sinon.
 */
static int first_settings_line(void)
{
    return s_is_any_player ? LINE_PLAYER : LINE_DEVICE;
}

/**
 * @brief Navigation dans les réglages : l'appareil du joueur réglé ; depuis OPTIONS, aussi les touches
 *        des menus (le joueur choisi peut ne pas avoir son appareil en main). La saisie d'une commande
 *        reste celle de l'appareil du joueur.
 * @param nav Commande de navigation.
 * @return 1 si elle vient d'être enfoncée, 0 sinon.
 */
static int settings_nav(Nav nav)
{
    static const int k_menu_keys[] = { FT_KEY_LEFT, FT_KEY_RIGHT, FT_KEY_UP, FT_KEY_DOWN, FT_KEY_RETURN, FT_KEY_ESCAPE };

    return nav_pressed(s_settings_player, nav) ||
           (s_is_any_player && nav <= NAV_BACK &&
            ft_input_device_control_pressed(FT_INPUT_DEVICE_KEYBOARD_RIGHT, key(k_menu_keys[nav])));
}

/**
 * @brief Textes d'une ligne des réglages : son entrée et sa valeur.
 * @param entry Joueur réglé.
 * @param line Ligne (SettingsLine).
 * @param buffer Reçoit la valeur (vide pour COMMANDES PAR DÉFAUT).
 * @param size Taille de buffer.
 * @return Identifiant du texte de l'entrée (FT_TEXT_*).
 */
static int settings_line_texts(const FtLocalPlayer *entry, int line, char *buffer, size_t size)
{
    if (line == LINE_PLAYER) {
        snprintf(buffer, size, "J%d", s_settings_player + 1);
        return FT_TEXT_PLAYERS_TITLE;
    }
    if (line == LINE_DEVICE) {
        snprintf(buffer, size, "%s", device_name(entry->device));
        return FT_TEXT_PLAYERS_DEVICE;
    }
    if (line < LINE_DEFAULTS) {
        int action = line - LINE_FIRST_ACTION;
        char second[32];

        control_name(entry->controls[action][0], buffer, size);
        if (entry->controls[action][1].kind != FT_INPUT_CONTROL_NONE) {
            control_name(entry->controls[action][1], second, sizeof(second));
            strncat(buffer, " / ", size - strlen(buffer) - 1);
            strncat(buffer, second, size - strlen(buffer) - 1);
        }
        return k_action_texts[action];
    }
    if (line == LINE_DEFAULTS) {
        buffer[0] = '\0';
        return FT_TEXT_PLAYERS_DEFAULTS;
    }
    if (line == LINE_GEARBOX) {
        snprintf(buffer, size, "%s", text(entry->gearbox ? FT_TEXT_PLAYERS_AUTOMATIC : FT_TEXT_PLAYERS_MANUAL));
        return FT_TEXT_PLAYERS_GEARBOX;
    }
    snprintf(buffer, size, "%s", text(entry->auto_accelerate ? FT_TEXT_MENU_YES : FT_TEXT_MENU_NO));
    return FT_TEXT_PLAYERS_AUTO_ACCELERATE;
}

/** @brief Touches et dessin des réglages ouverts (voir players_menu.h). */
void ft_players_menu_update_settings(unsigned char *image, int pitch, int x, int y)
{
    FtLocalPlayer *entry = ft_local_player(s_settings_player);
    int visible = (PANEL_HEIGHT - FT_MENU_PILL_ROWS_HEIGHT(3)) / FT_MENU_PILL_ROW_HEIGHT;
    int label_column = 0;
    int value_column = 0;
    int label_x;
    int value_x;
    int line;
    char buffer[96];

    if (entry == NULL) {
        return;
    }
    /* Saisie d'une commande : la prochaine enfoncée sur l'appareil du joueur ; Échap ou Start annule. */
    if (s_is_capturing) {
        FtInputControl control;

        if (ft_input_device_capture(entry->device, &control)) {
            if ((control.kind == FT_INPUT_CONTROL_KEY && control.code == FT_KEY_ESCAPE) ||
                (control.kind == FT_INPUT_CONTROL_BUTTON && control.code == FT_INPUT_BUTTON_START)) {
                s_is_capturing = 0;
            } else if ((s_taken_by = owner_of_control(control)) >= 0) {
                s_taken_frames = TAKEN_FRAMES;
                s_is_capturing = 0;
            } else {
                entry->controls[s_settings_line - LINE_FIRST_ACTION][0] = control;
                memset(&entry->controls[s_settings_line - LINE_FIRST_ACTION][1], 0, sizeof(FtInputControl));
                s_is_capturing = 0;
            }
        }
    } else {
        if (settings_nav(NAV_UP) && s_settings_line > first_settings_line()) {
            --s_settings_line;
        }
        if (settings_nav(NAV_DOWN) && s_settings_line < LINE_COUNT - 1) {
            ++s_settings_line;
        }
        if (settings_nav(NAV_LEFT) || settings_nav(NAV_RIGHT) ||
            settings_nav(NAV_OK)) {
            int step = settings_nav(NAV_LEFT) ? -1 : 1;

            if (s_settings_line == LINE_PLAYER) {
                /* Le joueur quitté garde ses réglages. */
                copy_to_game_settings(s_settings_player);
                ft_local_players_save(s_settings_player);
                s_settings_player = (s_settings_player + step + FT_LOCAL_PLAYER_MAX) % FT_LOCAL_PLAYER_MAX;
                entry = ft_local_player(s_settings_player);
            } else if (s_settings_line == LINE_DEVICE) {
                int device = next_device(entry->device, step);

                ft_local_players_set_device(s_settings_player, device);
                if (slot_of_device(device) < 0 && s_settings_player < FT_LOCAL_PLAYER_MAX &&
                    s_joined[s_settings_player] >= 0) {
                    s_joined[s_settings_player] = device;
                }
            } else if (s_settings_line < LINE_DEFAULTS) {
                if (settings_nav(NAV_OK)) {
                    s_is_capturing = 1;
                }
            } else if (s_settings_line == LINE_DEFAULTS) {
                if (settings_nav(NAV_OK)) {
                    ft_local_players_default_controls(entry->device, entry->controls);
                }
            } else if (s_settings_line == LINE_GEARBOX) {
                entry->gearbox = !entry->gearbox;
            } else {
                entry->auto_accelerate = !entry->auto_accelerate;
            }
        }
        if (settings_nav(NAV_BACK)) {
            copy_to_game_settings(s_settings_player);
            ft_local_players_save(s_settings_player);
            s_settings_player = -1;
            return;
        }
    }
    if (s_settings_line < s_settings_first) {
        s_settings_first = s_settings_line;
    } else if (s_settings_line >= s_settings_first + visible) {
        s_settings_first = s_settings_line - visible + 1;
    }

    /* Dessin : titre (joueur), aide, puis les lignes en deux colonnes (entrées, valeurs), le bloc
     * centré sur toutes ses lignes (il ne bouge pas quand la liste défile). */
    for (line = first_settings_line(); line < LINE_COUNT; ++line) {
        int label_width = ft_menu_pill_text_width(text(settings_line_texts(entry, line, buffer, sizeof(buffer))),
                                                  FONT_NORMAL);
        int value_width = ft_menu_pill_text_width(buffer, FONT_VALUE);

        label_column = label_width > label_column ? label_width : label_column;
        value_column = value_width > value_column ? value_width : value_column;
    }
    label_x = (PANEL_WIDTH - (label_column + FT_MENU_PILL_GAP + value_column)) / 2;
    value_x = label_x + label_column + FT_MENU_PILL_GAP;
    panel_begin(PANEL_HEIGHT);
    snprintf(buffer, sizeof(buffer), "%s J%d", text(FT_TEXT_PLAYERS_SETTINGS), s_settings_player + 1);
    ft_menu_pills_add(&s_pills, buffer, FONT_CHOSEN, PANEL_WIDTH / 2, 0, FT_MENU_PILL_ALIGN_CENTER);
    if (s_taken_frames > 0) {
        --s_taken_frames;
        snprintf(buffer, sizeof(buffer), "%s J%d", text(FT_TEXT_PLAYERS_TAKEN), s_taken_by + 1);
        ft_menu_pills_add(&s_pills, buffer, FONT_VALUE_CHOSEN, PANEL_WIDTH / 2, 1, FT_MENU_PILL_ALIGN_CENTER);
    } else {
        ft_menu_pills_add(&s_pills, text(s_is_capturing ? FT_TEXT_PLAYERS_PRESS_CONTROL : FT_TEXT_PLAYERS_SETTINGS_HELP),
                          s_is_capturing ? FONT_VALUE_CHOSEN : FONT_NORMAL, PANEL_WIDTH / 2, 1, FT_MENU_PILL_ALIGN_CENTER);
    }
    for (line = s_settings_first; line < LINE_COUNT && line < s_settings_first + visible; ++line) {
        int row = 3 + line - s_settings_first;
        int is_chosen = line == s_settings_line;
        int id = settings_line_texts(entry, line, buffer, sizeof(buffer));

        ft_menu_pills_add(&s_pills, text(id), is_chosen ? FONT_CHOSEN : FONT_NORMAL, label_x, row,
                          FT_MENU_PILL_ALIGN_LEFT);
        ft_menu_pills_add(&s_pills, buffer, is_chosen ? FONT_VALUE_CHOSEN : FONT_VALUE, value_x, row,
                          FT_MENU_PILL_ALIGN_LEFT);
    }
    panel_finish();
    ft_menu_pills_copy(&s_pills, PANEL_HEIGHT, image + (ptrdiff_t)y * pitch + x, pitch);
}

/** @brief Les réglages tiennent-ils dans une image de course (voir players_menu.h). */
int ft_players_menu_settings_fit(int width, int height)
{
    return width >= PANEL_WIDTH && height >= PANEL_HEIGHT;
}

/** @brief Réglages ouverts dans le menu de pause (voir players_menu.h). */
void ft_players_menu_update_pause_settings(unsigned char *image, int width, int height)
{
    if (s_settings_player < 0 || !ft_players_menu_settings_fit(width, height)) {
        return;
    }
    /* Commandes enfoncées depuis l'image précédente de la course. */
    ft_input_devices_latch();
    ft_players_menu_update_settings(image, width, (width - PANEL_WIDTH) / 2, (height - PANEL_HEIGHT) / 2);
}

/**
 * @brief Dit si une touche de validation ou de retour des menus est tenue (clavier, ou manette par
 *        ses touches des menus).
 * @return 1 si oui, 0 sinon.
 */
static int is_menu_key_held(void)
{
    return g_input_state_byte_table_base[FT_KEY_RETURN] != 0 || g_input_state_byte_table_base[FT_KEY_KP_ENTER] != 0 ||
           g_input_state_byte_table_base[FT_KEY_ESCAPE] != 0;
}

/** @brief Panneaux des joueurs de la page en cours (voir players_menu.h). */
void ft_players_menu_update(void)
{
    /* Commandes enfoncées depuis l'image précédente des menus. */
    ft_input_devices_latch();
    if (s_settings_player >= 0) {
        /* Réglages ouverts : ils prennent les touches des menus et remplacent la page à l'écran. */
        ft_app_set_menu_input_lock_time(54);
        /* Sous le titre des menus ; le panneau descend dans la marge du bas de la grande image. */
        ft_players_menu_update_settings(g_gfx_software_framebuffer, ft_menu_canvas_pitch(), 160 - PANEL_WIDTH / 2, 44);
        if (s_settings_player < 0) {
            /* Fermés : la page revient, et la touche qui les a fermés ne compte pas pour elle. */
            g_menu_needs_redraw = 1;
            s_is_waiting_release = 1;
        }
        return;
    }
    if (s_is_waiting_release) {
        if (is_menu_key_held()) {
            ft_app_set_menu_input_lock_time(54);
            return;
        }
        s_is_waiting_release = 0;
    }
    if (g_menu_snapshot_page == g_menu_pages[FT_MENU_PAGE_MULTIPLAYER] && is_shared_screen()) {
        update_join();
    } else if (ft_players_menu_is_car_choice()) {
        update_car_choice();
    }
}
