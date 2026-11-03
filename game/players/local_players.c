/**
 * @file local_players.c
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 2) : joueurs d'un même poste, leurs appareils et leurs
 *        commandes (voir local_players.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/players/local_players.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/application/update_and_render_main_menu.h"
#include "platform/ft_input.h"
#include "platform/ft_settings.h"

/** Noms des actions dans fun_tracks_recomp.ini (`playerN_<action>`). */
static const char *const k_action_names[FT_PLAYER_ACTION_COUNT] = {
    "left", "right", "accelerate", "brake", "gear_up", "gear_down", "turbo", "rear_view", "pause",
    "headlights"
};

static FtLocalPlayer s_players[FT_LOCAL_PLAYER_MAX];
/** Joueurs de la prochaine course : 1 en solo. */
static int s_player_count = 1;
static int s_is_loaded;

/** Plus grande de deux valeurs. */
#define MAX_OF(a, b) ((a) > (b) ? (a) : (b))

/**
 * @brief Compare deux textes sans tenir compte des majuscules (ASCII).
 * @param left Premier texte.
 * @param right Second texte.
 * @return 1 s'ils sont égaux, 0 sinon.
 */
static int same_text(const char *left, const char *right)
{
    while (*left != '\0' && tolower((unsigned char)*left) == tolower((unsigned char)*right)) {
        ++left;
        ++right;
    }
    return *left == '\0' && *right == '\0';
}

/**
 * @brief Copie un texte en le coupant à la taille de la destination.
 * @param destination Destination.
 * @param source Texte copié.
 * @param size Taille de destination.
 */
static void copy_text(char *destination, const char *source, size_t size)
{
    snprintf(destination, size, "%s", source);
}

/**
 * @brief Commande d'une touche du clavier.
 * @param key_code Code de la touche (FtKeyCode).
 * @return La commande ; aucune pour un code nul ou un ancien bouton de manette (FT_KEY_PAD_*).
 */
static FtInputControl key_control(int key_code)
{
    FtInputControl control = { FT_INPUT_CONTROL_NONE, 0 };

    if (key_code > 0 && key_code < FT_KEY_PAD_A) {
        control.kind = FT_INPUT_CONTROL_KEY;
        control.code = (uint8_t)key_code;
    }
    return control;
}

/**
 * @brief Commande d'un bouton de manette.
 * @param button Bouton (FtInputButton).
 * @return La commande.
 */
static FtInputControl button_control(int button)
{
    FtInputControl control;

    control.kind = FT_INPUT_CONTROL_BUTTON;
    control.code = (uint8_t)button;
    return control;
}

/**
 * @brief Commande d'un sens d'axe de manette.
 * @param axis Axe (FtInputAxis).
 * @param is_positive Non nul : vers le positif.
 * @return La commande.
 */
static FtInputControl axis_control(int axis, int is_positive)
{
    FtInputControl control;

    control.kind = (uint8_t)(is_positive ? FT_INPUT_CONTROL_AXIS_POSITIVE : FT_INPUT_CONTROL_AXIS_NEGATIVE);
    control.code = (uint8_t)axis;
    return control;
}

/**
 * @brief Commandes par défaut d'une manette.
 * @param controls Reçoit les commandes.
 */
static void default_gamepad_controls(FtInputControl controls[FT_PLAYER_ACTION_COUNT][FT_PLAYER_ACTION_CONTROLS])
{
    controls[FT_PLAYER_ACTION_LEFT][0] = axis_control(FT_INPUT_AXIS_LEFT_X, 0);
    controls[FT_PLAYER_ACTION_LEFT][1] = button_control(FT_INPUT_BUTTON_DPAD_LEFT);
    controls[FT_PLAYER_ACTION_RIGHT][0] = axis_control(FT_INPUT_AXIS_LEFT_X, 1);
    controls[FT_PLAYER_ACTION_RIGHT][1] = button_control(FT_INPUT_BUTTON_DPAD_RIGHT);
    controls[FT_PLAYER_ACTION_ACCELERATE][0] = axis_control(FT_INPUT_AXIS_RIGHT_TRIGGER, 1);
    controls[FT_PLAYER_ACTION_ACCELERATE][1] = button_control(FT_INPUT_BUTTON_SOUTH);
    controls[FT_PLAYER_ACTION_BRAKE][0] = axis_control(FT_INPUT_AXIS_LEFT_TRIGGER, 1);
    controls[FT_PLAYER_ACTION_BRAKE][1] = button_control(FT_INPUT_BUTTON_EAST);
    controls[FT_PLAYER_ACTION_GEAR_UP][0] = button_control(FT_INPUT_BUTTON_RIGHT_SHOULDER);
    controls[FT_PLAYER_ACTION_GEAR_DOWN][0] = button_control(FT_INPUT_BUTTON_LEFT_SHOULDER);
    controls[FT_PLAYER_ACTION_TURBO][0] = button_control(FT_INPUT_BUTTON_WEST);
    controls[FT_PLAYER_ACTION_REAR_VIEW][0] = button_control(FT_INPUT_BUTTON_NORTH);
    controls[FT_PLAYER_ACTION_PAUSE][0] = button_control(FT_INPUT_BUTTON_START);
    controls[FT_PLAYER_ACTION_HEADLIGHTS][0] = button_control(FT_INPUT_BUTTON_DPAD_UP);
}

/** @brief Commandes par défaut d'un appareil (voir local_players.h). */
void ft_local_players_default_controls(int device, FtInputControl controls[FT_PLAYER_ACTION_COUNT][FT_PLAYER_ACTION_CONTROLS])
{
    /* Touches d'origine des joueurs 1 (moitié droite) et 2 (moitié gauche), comme les réglages remis à
     * zéro du jeu (render_main_menu_screen.c). */
    static const uint8_t k_right_keys[8] = { FT_KEY_LEFT, FT_KEY_RIGHT, FT_KEY_UP, FT_KEY_DOWN,
                                             FT_KEY_SLASH, FT_KEY_PERIOD, FT_KEY_RSHIFT, FT_KEY_APOSTROPHE };
    static const uint8_t k_left_keys[8] = { FT_KEY_C, FT_KEY_B, FT_KEY_F, FT_KEY_V,
                                            FT_KEY_LSHIFT, FT_KEY_LCTRL, FT_KEY_Z, FT_KEY_S };
    int action;

    memset(controls, 0, sizeof(FtInputControl) * FT_PLAYER_ACTION_COUNT * FT_PLAYER_ACTION_CONTROLS);
    if (ft_input_device_kind(device) == FT_INPUT_DEVICE_KIND_GAMEPAD) {
        default_gamepad_controls(controls);
        return;
    }
    for (action = 0; action < 8; ++action) {
        controls[action][0] = key_control(device == FT_INPUT_DEVICE_KEYBOARD_LEFT ? k_left_keys[action] : k_right_keys[action]);
    }
    controls[FT_PLAYER_ACTION_PAUSE][0] = key_control(FT_KEY_ESCAPE);
    /* Phares : L pour la moitié droite, X pour la gauche (près des autres touches de chacune). */
    controls[FT_PLAYER_ACTION_HEADLIGHTS][0] = key_control(device == FT_INPUT_DEVICE_KEYBOARD_LEFT ? FT_KEY_X : FT_KEY_L);
}

/**
 * @brief Appareil d'un joueur par défaut : moitié droite du clavier pour le joueur 1, gauche pour le
 *        joueur 2, puis les manettes dans l'ordre.
 * @param player Rang du joueur.
 * @return Place de l'appareil.
 */
static int default_device(int player)
{
    if (player == 0) {
        return FT_INPUT_DEVICE_KEYBOARD_RIGHT;
    }
    if (player == 1) {
        return FT_INPUT_DEVICE_KEYBOARD_LEFT;
    }
    return FT_INPUT_DEVICE_FIRST_GAMEPAD + player - 2;
}

/**
 * @brief Clé du fichier de réglages d'un champ d'un joueur.
 * @param player Rang du joueur.
 * @param field Nom du champ.
 * @param key Reçoit la clé (`playerN_<champ>`).
 * @param size Taille de key.
 */
static void player_key(int player, const char *field, char *key, size_t size)
{
    snprintf(key, size, "player%d_%s", player + 1, field);
}

/** @brief Relit les touches des joueurs 1 et 2 dans les réglages du jeu (voir local_players.h). */
void ft_local_players_import_game_keys(void)
{
    int player;
    int action;

    for (player = 0; player < 2; ++player) {
        FtLocalPlayer *entry = &s_players[player];

        if (ft_input_device_kind(entry->device) != FT_INPUT_DEVICE_KIND_KEYBOARD) {
            continue;
        }
        for (action = 0; action < 8; ++action) {
            FtInputControl control = key_control(g_settings_menu.key_bindings[player][action]);

            if (control.kind != FT_INPUT_CONTROL_NONE) {
                entry->controls[action][0] = control;
            }
        }
    }
}

/** @brief Lit les joueurs (voir local_players.h). */
void ft_local_players_load(void)
{
    int player;

    if (s_is_loaded) {
        return;
    }
    s_is_loaded = 1;
    ft_input_devices_initialize();
    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        FtLocalPlayer *entry = &s_players[player];
        char key[48];
        const char *value;
        int action;
        int slot;

        memset(entry, 0, sizeof(*entry));
        entry->race_car = -1;
        entry->gearbox = 1;
        player_key(player, "device", key, sizeof(key));
        value = ft_settings_get(key, "");
        entry->device = value[0] != '\0' ? ft_input_device_find(value) : -1;
        if (entry->device < 0) {
            entry->device = default_device(player);
        }
        copy_text(entry->device_identity, value[0] != '\0' ? value : ft_input_device_identity(entry->device),
                    sizeof(entry->device_identity));
        ft_local_players_default_controls(entry->device, entry->controls);
        for (action = 0; action < FT_PLAYER_ACTION_COUNT; ++action) {
            for (slot = 0; slot < FT_PLAYER_ACTION_CONTROLS; ++slot) {
                char field[32];
                FtInputControl control;

                snprintf(field, sizeof(field), "%s%s", k_action_names[action], slot == 0 ? "" : "_2");
                player_key(player, field, key, sizeof(key));
                value = ft_settings_get(key, "");
                if (same_text(value, "none")) {
                    memset(&entry->controls[action][slot], 0, sizeof(entry->controls[action][slot]));
                } else if (ft_input_control_parse(value, &control)) {
                    entry->controls[action][slot] = control;
                }
            }
        }
        player_key(player, "name", key, sizeof(key));
        copy_text(entry->name, ft_settings_get(key, ""), sizeof(entry->name));
        player_key(player, "car", key, sizeof(key));
        entry->car = atoi(ft_settings_get(key, "0"));
        player_key(player, "gearbox", key, sizeof(key));
        entry->gearbox = same_text(ft_settings_get(key, "automatic"), "manual") ? 0 : 1;
        player_key(player, "auto_accelerate", key, sizeof(key));
        entry->auto_accelerate = same_text(ft_settings_get(key, "no"), "yes");
    }
    /* Les touches du clavier des joueurs 1 et 2 sont celles des pages des touches du jeu. */
    ft_local_players_import_game_keys();
}

/** @brief Écrit un joueur (voir local_players.h). */
void ft_local_players_save(int player)
{
    FtLocalPlayer *entry = ft_local_player(player);
    char key[48];
    char value[48];
    int action;
    int slot;

    if (entry == NULL) {
        return;
    }
    /* Toutes les clés du joueur, écrites en une fois. */
    ft_settings_begin_changes();
    player_key(player, "device", key, sizeof(key));
    ft_settings_set(key, entry->device_identity);
    for (action = 0; action < FT_PLAYER_ACTION_COUNT; ++action) {
        for (slot = 0; slot < FT_PLAYER_ACTION_CONTROLS; ++slot) {
            char field[32];

            snprintf(field, sizeof(field), "%s%s", k_action_names[action], slot == 0 ? "" : "_2");
            player_key(player, field, key, sizeof(key));
            ft_input_control_format(entry->controls[action][slot], value, (int)sizeof(value));
            ft_settings_set(key, value);
        }
    }
    player_key(player, "name", key, sizeof(key));
    ft_settings_set(key, entry->name);
    player_key(player, "car", key, sizeof(key));
    snprintf(value, sizeof(value), "%d", entry->car);
    ft_settings_set(key, value);
    player_key(player, "gearbox", key, sizeof(key));
    ft_settings_set(key, entry->gearbox == 0 ? "manual" : "automatic");
    player_key(player, "auto_accelerate", key, sizeof(key));
    ft_settings_set(key, entry->auto_accelerate ? "yes" : "no");
    ft_settings_end_changes();
    /* Touches du clavier des joueurs 1 et 2 : aussi dans les pages des touches du jeu. */
    if (player < 2 && ft_input_device_kind(entry->device) == FT_INPUT_DEVICE_KIND_KEYBOARD) {
        for (action = 0; action < 8; ++action) {
            if (entry->controls[action][0].kind == FT_INPUT_CONTROL_KEY) {
                g_settings_menu.key_bindings[player][action] = entry->controls[action][0].code;
            }
        }
    }
}

/** @brief Un joueur du poste (voir local_players.h). */
FtLocalPlayer *ft_local_player(int player)
{
    ft_local_players_load();
    return player >= 0 && player < FT_LOCAL_PLAYER_MAX ? &s_players[player] : NULL;
}

/** @brief Donne un appareil à un joueur (voir local_players.h). */
void ft_local_players_set_device(int player, int device)
{
    FtLocalPlayer *entry = ft_local_player(player);

    if (entry == NULL || ft_input_device_kind(device) == FT_INPUT_DEVICE_KIND_NONE) {
        return;
    }
    entry->device = device;
    copy_text(entry->device_identity, ft_input_device_identity(device), sizeof(entry->device_identity));
    ft_local_players_default_controls(device, entry->controls);
}

/**
 * @brief Première manette branchée qu'aucun autre joueur du poste n'utilise.
 * @param player Joueur qui la cherche.
 * @return L'appareil, ou -1 sans manette libre.
 */
static int free_gamepad(int player)
{
    int device;
    int other;

    for (device = FT_INPUT_DEVICE_FIRST_GAMEPAD; device < FT_INPUT_DEVICE_MAX; ++device) {
        int is_free = ft_input_device_is_connected(device);

        for (other = 0; other < FT_LOCAL_PLAYER_MAX && is_free; ++other) {
            if (other != player && other < MAX_OF(s_player_count, 2) && s_players[other].device == device) {
                is_free = 0;
            }
        }
        if (is_free) {
            return device;
        }
    }
    return -1;
}

/** @brief Ligne COMMANDES et appareil des joueurs 1 et 2 d'accord (voir local_players.h). */
int ft_local_players_sync_game_controls(int is_opening)
{
    int changed = 0;
    int player;

    ft_local_players_load();
    for (player = 0; player < 2; ++player) {
        int32_t *line = &g_settings_menu.player_controls[player];
        int is_gamepad = ft_input_device_kind(s_players[player].device) == FT_INPUT_DEVICE_KIND_GAMEPAD;
        int wants_gamepad = *line != 0;

        if (*line > 1) {
            *line = 1;
            changed = 1;
        }
        if (wants_gamepad == is_gamepad) {
            continue;
        }
        if (is_opening && is_gamepad) {
            *line = 1;
            changed = 1;
            continue;
        }
        if (wants_gamepad) {
            int device = free_gamepad(player);

            if (device < 0) {
                *line = 0;
                changed = 1;
                continue;
            }
            ft_local_players_set_device(player, device);
        } else {
            /* Joueur 1 sur la moitié droite du clavier, joueur 2 sur la gauche, avec leurs touches
             * des pages du jeu. */
            ft_local_players_set_device(player, player == 0 ? FT_INPUT_DEVICE_KEYBOARD_RIGHT
                                                            : FT_INPUT_DEVICE_KEYBOARD_LEFT);
            ft_local_players_import_game_keys();
        }
        ft_local_players_save(player);
        changed = 1;
    }
    return changed;
}

/** @brief Nombre de joueurs de la prochaine course (voir local_players.h). */
int ft_local_players_count(void)
{
    return s_player_count;
}

/** @brief Solo ou plusieurs joueurs (voir local_players.h). */
void ft_local_players_set_count(int count)
{
    int player;

    ft_local_players_load();
    s_player_count = count < 1 ? 1 : count > FT_LOCAL_PLAYER_MAX ? FT_LOCAL_PLAYER_MAX : count;
    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        s_players[player].is_joined = player < s_player_count;
    }
}

/**
 * @brief Valeur d'une action lue sur un appareil avec des commandes données.
 * @param device Place de l'appareil.
 * @param controls Commandes de l'action.
 * @return La plus forte valeur des commandes, de 0 à 1.
 */
static float read_action(int device, const FtInputControl controls[FT_PLAYER_ACTION_CONTROLS])
{
    float value = 0.0f;
    int slot;

    for (slot = 0; slot < FT_PLAYER_ACTION_CONTROLS; ++slot) {
        if (controls[slot].kind != FT_INPUT_CONTROL_NONE) {
            value = MAX_OF(value, ft_input_device_control_value(device, controls[slot]));
        }
    }
    return value;
}

/** @brief Valeur d'une action d'un joueur sur ses manettes (voir local_players.h). */
float ft_local_player_gamepad_action_value(int player, FtPlayerAction action)
{
    FtLocalPlayer *entry = ft_local_player(player);
    float value = 0.0f;
    int device;

    if (entry == NULL || action < 0 || action >= FT_PLAYER_ACTION_COUNT) {
        return 0.0f;
    }
    if (ft_input_device_kind(entry->device) == FT_INPUT_DEVICE_KIND_GAMEPAD) {
        value = read_action(entry->device, entry->controls[action]);
    }
    /* Solo : toutes les manettes conduisent aussi le joueur 1, avec leurs commandes par défaut. */
    if (player == 0 && s_player_count == 1) {
        FtInputControl defaults[FT_PLAYER_ACTION_COUNT][FT_PLAYER_ACTION_CONTROLS];

        memset(defaults, 0, sizeof(defaults));
        default_gamepad_controls(defaults);
        for (device = FT_INPUT_DEVICE_FIRST_GAMEPAD; device < FT_INPUT_DEVICE_MAX; ++device) {
            if (device != entry->device) {
                value = MAX_OF(value, read_action(device, defaults[action]));
            }
        }
    }
    return value;
}

/** @brief Dit si un joueur lit le clavier (voir local_players.h). */
int ft_local_player_reads_keyboard(int player)
{
    FtLocalPlayer *entry = ft_local_player(player);

    return entry != NULL && ft_input_device_kind(entry->device) == FT_INPUT_DEVICE_KIND_KEYBOARD;
}

/** @brief Valeur d'une action d'un joueur (voir local_players.h). */
float ft_local_player_action_value(int player, FtPlayerAction action)
{
    FtLocalPlayer *entry = ft_local_player(player);
    float value;

    if (entry == NULL || action < 0 || action >= FT_PLAYER_ACTION_COUNT) {
        return 0.0f;
    }
    value = ft_local_player_gamepad_action_value(player, action);
    if (ft_local_player_reads_keyboard(player)) {
        value = MAX_OF(value, read_action(entry->device, entry->controls[action]));
    }
    return value;
}

/** @brief Dit si une action d'un joueur est tenue (voir local_players.h). */
int ft_local_player_action_held(int player, FtPlayerAction action)
{
    return ft_local_player_action_value(player, action) > 0.5f;
}

/** @brief Joueur qui vient de mettre la course en pause (voir local_players.h). */
int ft_local_players_find_pausing_player(int count)
{
    int player;

    for (player = 0; player < count && player < FT_LOCAL_PLAYER_MAX; ++player) {
        if (ft_input_device_kind(s_players[player].device) == FT_INPUT_DEVICE_KIND_GAMEPAD &&
            ft_local_player_gamepad_action_value(player, FT_PLAYER_ACTION_PAUSE) > 0.5f) {
            return player;
        }
    }
    for (player = 0; player < count && player < FT_LOCAL_PLAYER_MAX; ++player) {
        if (ft_input_device_kind(s_players[player].device) == FT_INPUT_DEVICE_KIND_KEYBOARD) {
            return player;
        }
    }
    return 0;
}

/** @brief Joueur qui conduit une voiture (voir local_players.h). */
int ft_local_player_of_car(int car)
{
    int player;

    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        if (s_players[player].race_car == car && car >= 0) {
            return player;
        }
    }
    return -1;
}

/** @brief Voitures des joueurs pour la course qui commence (voir local_players.h). */
void ft_local_players_assign_race_cars(int count)
{
    int player;

    ft_local_players_load();
    for (player = 0; player < FT_LOCAL_PLAYER_MAX; ++player) {
        s_players[player].race_car = player < count ? player : -1;
    }
}
