/**
 * @file ft_input_devices.c
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 1) : inventaire des appareils de jeu et état propre à
 *        chacun (voir ft_input_devices.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "platform/input/ft_input_devices.h"

#include <SDL3/SDL.h>
#include <string.h>

#include "platform/ft_input.h"

SDL_COMPILE_TIME_ASSERT(button_south, (int)FT_INPUT_BUTTON_SOUTH - (int)SDL_GAMEPAD_BUTTON_SOUTH == 0);
SDL_COMPILE_TIME_ASSERT(button_start, (int)FT_INPUT_BUTTON_START - (int)SDL_GAMEPAD_BUTTON_START == 0);
SDL_COMPILE_TIME_ASSERT(button_dpad_right, (int)FT_INPUT_BUTTON_DPAD_RIGHT - (int)SDL_GAMEPAD_BUTTON_DPAD_RIGHT == 0);
SDL_COMPILE_TIME_ASSERT(axis_right_trigger, (int)FT_INPUT_AXIS_RIGHT_TRIGGER - (int)SDL_GAMEPAD_AXIS_RIGHT_TRIGGER == 0);

/** Nombre de commandes suivies par appareil : touches (256), boutons, puis deux sens par axe. */
#define CONTROL_SLOTS (256 + SDL_GAMEPAD_BUTTON_COUNT + 2 * SDL_GAMEPAD_AXIS_COUNT)
/** Premier numéro SDL des manettes simulées (les vrais numéros sont petits). */
#define SIMULATED_INSTANCE_BASE 0x7F000000u
/** Course au-delà de laquelle un axe est tenu (sur 1). */
#define AXIS_HELD 0.5f

/** Un appareil de l'inventaire. */
typedef struct Device {
    FtInputDeviceKind kind;                         /**< Genre ; FT_INPUT_DEVICE_KIND_NONE : place libre. */
    SDL_Gamepad *gamepad;                           /**< Manette ouverte, ou NULL (débranchée, clavier). */
    SDL_JoystickID instance;                        /**< Numéro de la manette branchée pour SDL. */
    int is_simulated;                               /**< Manette simulée (harnais). */
    char identity[FT_INPUT_DEVICE_TEXT_CAPACITY];   /**< Identité stable. */
    char name[FT_INPUT_DEVICE_TEXT_CAPACITY];       /**< Nom donné par SDL. */
    float simulated[CONTROL_SLOTS];                 /**< Valeurs d'une manette simulée. */
    uint8_t held[CONTROL_SLOTS];                    /**< Commandes tenues à la dernière mise à jour. */
    uint8_t pending[CONTROL_SLOTS];                 /**< Commandes enfoncées depuis le dernier relevé. */
    uint8_t pressed[CONTROL_SLOTS];                 /**< Commandes enfoncées entre les deux derniers relevés. */
} Device;

static Device s_devices[FT_INPUT_DEVICE_MAX];
static FtInputKeyStateReader s_key_reader;
static int s_is_initialized;
static int s_is_simulation;
static FtInputSimulationSource s_simulation_source;

/** Noms des boutons et des axes pour le fichier de réglages, dans l'ordre de SDL. */
static const char *const k_button_names[SDL_GAMEPAD_BUTTON_COUNT] = {
    "A", "B", "X", "Y", "BACK", "GUIDE", "START", "LS", "RS", "LB", "RB", "UP", "DOWN", "LEFT", "RIGHT",
    "MISC1", "RPADDLE1", "LPADDLE1", "RPADDLE2", "LPADDLE2", "TOUCHPAD", "MISC2", "MISC3", "MISC4",
    "MISC5", "MISC6"
};
static const char *const k_axis_names[SDL_GAMEPAD_AXIS_COUNT] = {
    "LEFTX", "LEFTY", "RIGHTX", "RIGHTY", "LT", "RT"
};

/**
 * @brief Rang d'une commande dans les tableaux d'état d'un appareil.
 * @param control Commande.
 * @return Rang, ou -1 pour une commande inconnue.
 */
static int control_slot(FtInputControl control)
{
    switch (control.kind) {
    case FT_INPUT_CONTROL_KEY:
        return control.code;
    case FT_INPUT_CONTROL_BUTTON:
        return control.code < SDL_GAMEPAD_BUTTON_COUNT ? 256 + control.code : -1;
    case FT_INPUT_CONTROL_AXIS_NEGATIVE:
        return control.code < SDL_GAMEPAD_AXIS_COUNT ? 256 + SDL_GAMEPAD_BUTTON_COUNT + 2 * control.code : -1;
    case FT_INPUT_CONTROL_AXIS_POSITIVE:
        return control.code < SDL_GAMEPAD_AXIS_COUNT ? 256 + SDL_GAMEPAD_BUTTON_COUNT + 2 * control.code + 1 : -1;
    default:
        return -1;
    }
}

/**
 * @brief Commande d'un rang des tableaux d'état.
 * @param slot Rang (control_slot).
 * @return La commande.
 */
static FtInputControl control_of_slot(int slot)
{
    FtInputControl control;

    if (slot < 256) {
        control.kind = FT_INPUT_CONTROL_KEY;
        control.code = (uint8_t)slot;
    } else if (slot < 256 + SDL_GAMEPAD_BUTTON_COUNT) {
        control.kind = FT_INPUT_CONTROL_BUTTON;
        control.code = (uint8_t)(slot - 256);
    } else {
        slot -= 256 + SDL_GAMEPAD_BUTTON_COUNT;
        control.kind = (uint8_t)((slot & 1) != 0 ? FT_INPUT_CONTROL_AXIS_POSITIVE : FT_INPUT_CONTROL_AXIS_NEGATIVE);
        control.code = (uint8_t)(slot / 2);
    }
    return control;
}

/** @brief Lecture des touches du clavier (voir ft_input_devices.h). */
void ft_input_devices_set_key_reader(FtInputKeyStateReader reader)
{
    s_key_reader = reader;
}

/**
 * @brief Rang d'une manette parmi les manettes connues du même modèle, pour son identité.
 * @param guid Modèle de la manette (texte du GUID).
 * @return Nombre de places de manettes déjà connues avec ce modèle.
 */
static int count_same_model(const char *guid)
{
    size_t length = SDL_strlen(guid);
    int count = 0;
    int index;

    for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
        const char *identity = s_devices[index].identity;

        if (s_devices[index].kind == FT_INPUT_DEVICE_KIND_GAMEPAD && SDL_strncmp(identity, "gamepad:", 8) == 0 &&
            SDL_strncmp(identity + 8, guid, length) == 0) {
            ++count;
        }
    }
    return count;
}

/**
 * @brief Range une manette qui vient d'être branchée : à la place de la même manette débranchée si
 *        elle était connue, sinon à la première place libre.
 * @param instance Numéro de la manette pour SDL.
 */
static void add_gamepad(SDL_JoystickID instance)
{
    char guid[40];
    char identity[FT_INPUT_DEVICE_TEXT_CAPACITY];
    SDL_Gamepad *gamepad;
    int index;
    int rank;

    for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
        if (s_devices[index].gamepad != NULL && s_devices[index].instance == instance) {
            return;
        }
    }
    SDL_GUIDToString(SDL_GetGamepadGUIDForID(instance), guid, (int)sizeof(guid));
    /* Même modèle débranché : la première place qu'il occupait le reprend. */
    for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
        Device *device = &s_devices[index];

        if (device->kind == FT_INPUT_DEVICE_KIND_GAMEPAD && device->gamepad == NULL &&
            SDL_strncmp(device->identity + 8, guid, SDL_strlen(guid)) == 0) {
            break;
        }
    }
    rank = count_same_model(guid);
    if (index == FT_INPUT_DEVICE_MAX) {
        for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
            if (s_devices[index].kind == FT_INPUT_DEVICE_KIND_NONE) {
                break;
            }
        }
        if (index == FT_INPUT_DEVICE_MAX) {
            return;
        }
        SDL_snprintf(identity, sizeof(identity), "gamepad:%s:%d", guid, rank);
        SDL_strlcpy(s_devices[index].identity, identity, sizeof(s_devices[index].identity));
    }
    gamepad = SDL_OpenGamepad(instance);
    if (gamepad == NULL) {
        return;
    }
    s_devices[index].kind = FT_INPUT_DEVICE_KIND_GAMEPAD;
    s_devices[index].gamepad = gamepad;
    s_devices[index].instance = instance;
    SDL_strlcpy(s_devices[index].name, SDL_GetGamepadName(gamepad) != NULL ? SDL_GetGamepadName(gamepad) : "",
                sizeof(s_devices[index].name));
}

/** @brief Place d'une manette branchée (voir ft_input_devices.h). */
int ft_input_device_of_gamepad_instance(uint32_t instance)
{
    int index;

    for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
        if ((s_devices[index].gamepad != NULL || s_devices[index].is_simulated) &&
            s_devices[index].instance == (SDL_JoystickID)instance) {
            return index;
        }
    }
    return -1;
}

/** @brief Prépare l'inventaire (voir ft_input_devices.h). */
void ft_input_devices_initialize(void)
{
    SDL_JoystickID *ids;
    int count = 0;
    int index;

    if (s_is_initialized) {
        return;
    }
    s_is_initialized = 1;
    s_devices[FT_INPUT_DEVICE_KEYBOARD_LEFT].kind = FT_INPUT_DEVICE_KIND_KEYBOARD;
    SDL_strlcpy(s_devices[FT_INPUT_DEVICE_KEYBOARD_LEFT].identity, "keyboard_left", FT_INPUT_DEVICE_TEXT_CAPACITY);
    s_devices[FT_INPUT_DEVICE_KEYBOARD_RIGHT].kind = FT_INPUT_DEVICE_KIND_KEYBOARD;
    SDL_strlcpy(s_devices[FT_INPUT_DEVICE_KEYBOARD_RIGHT].identity, "keyboard_right", FT_INPUT_DEVICE_TEXT_CAPACITY);
    if (s_is_simulation || !SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        return;
    }
    ids = SDL_GetGamepads(&count);
    if (ids != NULL) {
        for (index = 0; index < count; ++index) {
            add_gamepad(ids[index]);
        }
        SDL_free(ids);
    }
}

/** @brief Branchements et débranchements des manettes (voir ft_input_devices.h). */
void ft_input_devices_handle_event(const SDL_Event *event)
{
    int index;

    if (s_is_simulation) {
        return;
    }
    ft_input_devices_initialize();
    if (event->type == SDL_EVENT_GAMEPAD_ADDED) {
        add_gamepad(event->gdevice.which);
    } else if (event->type == SDL_EVENT_GAMEPAD_REMOVED) {
        /* La place garde son identité : la manette rebranchée la retrouve. */
        for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
            if (s_devices[index].gamepad != NULL && s_devices[index].instance == event->gdevice.which) {
                SDL_CloseGamepad(s_devices[index].gamepad);
                s_devices[index].gamepad = NULL;
                SDL_zeroa(s_devices[index].held);
                SDL_zeroa(s_devices[index].pending);
                SDL_zeroa(s_devices[index].pressed);
            }
        }
    }
}

/**
 * @brief Valeur brute d'une commande d'un appareil, sans contrôle de la place.
 * @param device Appareil.
 * @param control Commande.
 * @return Valeur de 0 à 1.
 */
static float read_control(const Device *device, FtInputControl control)
{
    int slot = control_slot(control);
    float value;

    if (slot < 0) {
        return 0.0f;
    }
    if (control.kind == FT_INPUT_CONTROL_KEY) {
        return device->kind == FT_INPUT_DEVICE_KIND_KEYBOARD && s_key_reader != NULL && s_key_reader(control.code) ? 1.0f
                                                                                                                 : 0.0f;
    }
    if (device->kind != FT_INPUT_DEVICE_KIND_GAMEPAD) {
        return 0.0f;
    }
    if (device->is_simulated) {
        return device->simulated[slot];
    }
    if (device->gamepad == NULL) {
        return 0.0f;
    }
    if (control.kind == FT_INPUT_CONTROL_BUTTON) {
        return SDL_GetGamepadButton(device->gamepad, (SDL_GamepadButton)control.code) ? 1.0f : 0.0f;
    }
    value = (float)SDL_GetGamepadAxis(device->gamepad, (SDL_GamepadAxis)control.code);
    return control.kind == FT_INPUT_CONTROL_AXIS_POSITIVE ? SDL_max(value, 0.0f) / 32767.0f
                                                          : SDL_max(-value, 0.0f) / 32768.0f;
}

/** @brief Note l'état de toutes les commandes (voir ft_input_devices.h). */
void ft_input_devices_update(void)
{
    int index;
    int slot;

    ft_input_devices_initialize();
    if (s_simulation_source != NULL) {
        int gamepad;
        FtInputControl control;
        float value;

        while (s_simulation_source(&gamepad, &control, &value)) {
            ft_input_devices_simulate(gamepad, control, value);
        }
    }
    for (index = 0; index < FT_INPUT_DEVICE_MAX; ++index) {
        Device *device = &s_devices[index];
        /* Le clavier est lu une fois, pour sa moitié gauche ; la droite en reprend l'état. */
        int first = device->kind == FT_INPUT_DEVICE_KIND_KEYBOARD ? 0 : 256;
        int last = device->kind == FT_INPUT_DEVICE_KIND_KEYBOARD ? 256 : CONTROL_SLOTS;

        if (device->kind == FT_INPUT_DEVICE_KIND_NONE || index == FT_INPUT_DEVICE_KEYBOARD_RIGHT) {
            continue;
        }
        for (slot = first; slot < last; ++slot) {
            FtInputControl control = control_of_slot(slot);
            uint8_t is_held = (uint8_t)(read_control(device, control) > AXIS_HELD);

            device->pending[slot] |= (uint8_t)(is_held && !device->held[slot]);
            device->held[slot] = is_held;
        }
    }
}

/** @brief Relève les commandes enfoncées (voir ft_input_devices.h). */
void ft_input_devices_latch(void)
{
    int index;

    for (index = 0; index < FT_INPUT_DEVICE_MAX; ++index) {
        memcpy(s_devices[index].pressed, s_devices[index].pending, sizeof(s_devices[index].pressed));
        SDL_zeroa(s_devices[index].pending);
    }
}

/** @brief Genre de l'appareil d'une place (voir ft_input_devices.h). */
FtInputDeviceKind ft_input_device_kind(int device)
{
    return device >= 0 && device < FT_INPUT_DEVICE_MAX ? s_devices[device].kind : FT_INPUT_DEVICE_KIND_NONE;
}

/** @brief Dit si l'appareil est branché (voir ft_input_devices.h). */
int ft_input_device_is_connected(int device)
{
    if (device < 0 || device >= FT_INPUT_DEVICE_MAX) {
        return 0;
    }
    return s_devices[device].kind == FT_INPUT_DEVICE_KIND_KEYBOARD ||
           (s_devices[device].kind == FT_INPUT_DEVICE_KIND_GAMEPAD &&
            (s_devices[device].gamepad != NULL || s_devices[device].is_simulated));
}

/** @brief Nom de l'appareil (voir ft_input_devices.h). */
const char *ft_input_device_name(int device)
{
    return device >= 0 && device < FT_INPUT_DEVICE_MAX ? s_devices[device].name : "";
}

/** @brief Identité stable de l'appareil (voir ft_input_devices.h). */
const char *ft_input_device_identity(int device)
{
    return device >= 0 && device < FT_INPUT_DEVICE_MAX ? s_devices[device].identity : "";
}

/** @brief Place d'un appareil par son identité (voir ft_input_devices.h). */
int ft_input_device_find(const char *identity)
{
    int index;

    ft_input_devices_initialize();
    for (index = 0; index < FT_INPUT_DEVICE_MAX; ++index) {
        if (s_devices[index].kind != FT_INPUT_DEVICE_KIND_NONE && SDL_strcmp(s_devices[index].identity, identity) == 0) {
            return index;
        }
    }
    return -1;
}

/** @brief Valeur d'une commande d'un appareil (voir ft_input_devices.h). */
float ft_input_device_control_value(int device, FtInputControl control)
{
    if (!ft_input_device_is_connected(device)) {
        return 0.0f;
    }
    return read_control(&s_devices[device], control);
}

/** @brief Dit si une commande est tenue (voir ft_input_devices.h). */
int ft_input_device_control_held(int device, FtInputControl control)
{
    return ft_input_device_control_value(device, control) > AXIS_HELD;
}

/** @brief Moitié du clavier d'une touche (voir ft_input_devices.h). */
int ft_input_keyboard_half_of_key(int key_code)
{
    /* Touches à gauche des colonnes 6, Y, H, N : la moitié gauche ; tout le reste (pavé, flèches,
     * pavé numérique), la droite. */
    static const uint8_t k_left_keys[] = {
        FT_KEY_ESCAPE, FT_KEY_GRAVE, FT_KEY_1, FT_KEY_2, FT_KEY_3, FT_KEY_4, FT_KEY_5, FT_KEY_TAB, FT_KEY_Q,
        FT_KEY_W, FT_KEY_E, FT_KEY_R, FT_KEY_T, FT_KEY_CAPSLOCK, FT_KEY_A, FT_KEY_S, FT_KEY_D, FT_KEY_F,
        FT_KEY_G, FT_KEY_LSHIFT, FT_KEY_OEM_102, FT_KEY_Z, FT_KEY_X, FT_KEY_C, FT_KEY_V, FT_KEY_B,
        FT_KEY_LCTRL, FT_KEY_LWIN, FT_KEY_LALT, FT_KEY_SPACE, FT_KEY_F1, FT_KEY_F2, FT_KEY_F3, FT_KEY_F4,
        FT_KEY_F5
    };
    size_t index;

    for (index = 0; index < SDL_arraysize(k_left_keys); ++index) {
        if (k_left_keys[index] == key_code) {
            return FT_INPUT_DEVICE_KEYBOARD_LEFT;
        }
    }
    return FT_INPUT_DEVICE_KEYBOARD_RIGHT;
}

/** @brief Dit si une commande vient d'être enfoncée (voir ft_input_devices.h). */
int ft_input_device_control_pressed(int device, FtInputControl control)
{
    int slot = control_slot(control);

    if (!ft_input_device_is_connected(device) || slot < 0) {
        return 0;
    }
    if (s_devices[device].kind == FT_INPUT_DEVICE_KIND_KEYBOARD) {
        return control.kind == FT_INPUT_CONTROL_KEY && s_devices[FT_INPUT_DEVICE_KEYBOARD_LEFT].pressed[slot];
    }
    return control.kind != FT_INPUT_CONTROL_KEY && s_devices[device].pressed[slot];
}

/** @brief Commande nouvellement enfoncée (voir ft_input_devices.h). */
int ft_input_device_capture(int device, FtInputControl *control)
{
    const Device *entry;
    int slot;

    if (!ft_input_device_is_connected(device)) {
        return 0;
    }
    /* Les deux moitiés du clavier partagent l'état noté sur la gauche. */
    entry = &s_devices[s_devices[device].kind == FT_INPUT_DEVICE_KIND_KEYBOARD ? FT_INPUT_DEVICE_KEYBOARD_LEFT : device];
    for (slot = 0; slot < CONTROL_SLOTS; ++slot) {
        if (entry->pressed[slot]) {
            *control = control_of_slot(slot);
            return 1;
        }
    }
    return 0;
}

/** @brief Dit si une commande de l'appareil vient d'être enfoncée (voir ft_input_devices.h). */
int ft_input_device_any_pressed(int device)
{
    const Device *left = &s_devices[FT_INPUT_DEVICE_KEYBOARD_LEFT];
    int slot;

    if (!ft_input_device_is_connected(device)) {
        return 0;
    }
    if (s_devices[device].kind != FT_INPUT_DEVICE_KIND_KEYBOARD) {
        FtInputControl control;

        return ft_input_device_capture(device, &control);
    }
    for (slot = 1; slot < 256; ++slot) {
        if (left->pressed[slot] && ft_input_keyboard_half_of_key(slot) == device) {
            return 1;
        }
    }
    return 0;
}

/** @brief Nom court d'une commande (voir ft_input_devices.h). */
void ft_input_control_format(FtInputControl control, char *text, int size)
{
    switch (control.kind) {
    case FT_INPUT_CONTROL_KEY:
        SDL_snprintf(text, (size_t)size, "key:%d", control.code);
        break;
    case FT_INPUT_CONTROL_BUTTON:
        SDL_snprintf(text, (size_t)size, "button:%s",
                     control.code < SDL_GAMEPAD_BUTTON_COUNT ? k_button_names[control.code] : "?");
        break;
    case FT_INPUT_CONTROL_AXIS_NEGATIVE:
    case FT_INPUT_CONTROL_AXIS_POSITIVE:
        SDL_snprintf(text, (size_t)size, "axis:%s%c",
                     control.code < SDL_GAMEPAD_AXIS_COUNT ? k_axis_names[control.code] : "?",
                     control.kind == FT_INPUT_CONTROL_AXIS_POSITIVE ? '+' : '-');
        break;
    default:
        SDL_strlcpy(text, "none", (size_t)size);
        break;
    }
}

/** @brief Relit une commande (voir ft_input_devices.h). */
int ft_input_control_parse(const char *text, FtInputControl *control)
{
    int index;

    if (SDL_strncasecmp(text, "key:", 4) == 0) {
        int code = SDL_atoi(text + 4);

        if (code <= 0 || code > 255) {
            return 0;
        }
        control->kind = FT_INPUT_CONTROL_KEY;
        control->code = (uint8_t)code;
        return 1;
    }
    if (SDL_strncasecmp(text, "button:", 7) == 0) {
        for (index = 0; index < SDL_GAMEPAD_BUTTON_COUNT; ++index) {
            if (SDL_strcasecmp(text + 7, k_button_names[index]) == 0) {
                control->kind = FT_INPUT_CONTROL_BUTTON;
                control->code = (uint8_t)index;
                return 1;
            }
        }
        return 0;
    }
    if (SDL_strncasecmp(text, "axis:", 5) == 0) {
        size_t length = SDL_strlen(text + 5);

        if (length < 2) {
            return 0;
        }
        for (index = 0; index < SDL_GAMEPAD_AXIS_COUNT; ++index) {
            if (SDL_strlen(k_axis_names[index]) == length - 1 &&
                SDL_strncasecmp(text + 5, k_axis_names[index], length - 1) == 0) {
                char sign = text[5 + length - 1];

                if (sign != '+' && sign != '-') {
                    return 0;
                }
                control->kind = (uint8_t)(sign == '+' ? FT_INPUT_CONTROL_AXIS_POSITIVE : FT_INPUT_CONTROL_AXIS_NEGATIVE);
                control->code = (uint8_t)index;
                return 1;
            }
        }
    }
    return 0;
}

/** @brief Manettes simulées à la place des vraies (voir ft_input_devices.h). */
void ft_input_devices_use_simulation(void)
{
    int index;

    s_is_simulation = 1;
    for (index = FT_INPUT_DEVICE_FIRST_GAMEPAD; index < FT_INPUT_DEVICE_MAX; ++index) {
        Device *device = &s_devices[index];

        if (device->gamepad != NULL) {
            SDL_CloseGamepad(device->gamepad);
        }
        SDL_zerop(device);
        device->kind = FT_INPUT_DEVICE_KIND_GAMEPAD;
        device->is_simulated = 1;
        /* Numéro hors de ceux que SDL donne : les événements simulés désignent leur manette. */
        device->instance = (SDL_JoystickID)(SIMULATED_INSTANCE_BASE + index);
        SDL_snprintf(device->identity, sizeof(device->identity), "gamepad:simulated:%d",
                     index - FT_INPUT_DEVICE_FIRST_GAMEPAD);
        SDL_snprintf(device->name, sizeof(device->name), "Simulated gamepad %d",
                     index - FT_INPUT_DEVICE_FIRST_GAMEPAD + 1);
    }
}

/** @brief Source des commandes des manettes simulées (voir ft_input_devices.h). */
void ft_input_devices_set_simulation_source(FtInputSimulationSource source)
{
    s_simulation_source = source;
}

/**
 * @brief Donne aux touches des menus (ft_input) le changement d'une commande d'une manette simulée,
 *        par l'événement qu'une vraie manette aurait produit : les manettes simulées pilotent les
 *        menus et la pause comme les vraies.
 * @param device Manette simulée.
 * @param control Bouton ou sens d'axe changé.
 * @param value Sa nouvelle valeur, de 0 à 1.
 */
static void emit_simulated_event(const Device *device, FtInputControl control, float value)
{
    SDL_Event event;

    SDL_zero(event);
    event.common.timestamp = SDL_GetTicksNS();
    if (control.kind == FT_INPUT_CONTROL_BUTTON) {
        event.type = value >= 0.5f ? SDL_EVENT_GAMEPAD_BUTTON_DOWN : SDL_EVENT_GAMEPAD_BUTTON_UP;
        event.gbutton.which = device->instance;
        event.gbutton.button = control.code;
        event.gbutton.down = value >= 0.5f;
    } else {
        event.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
        event.gaxis.which = device->instance;
        event.gaxis.axis = control.code;
        event.gaxis.value = (Sint16)((control.kind == FT_INPUT_CONTROL_AXIS_NEGATIVE ? -value : value) * 32767.0f);
    }
    ft_input_handle_gamepad_event(&event);
}

/** @brief Change une commande d'une manette simulée (voir ft_input_devices.h). */
void ft_input_devices_simulate(int gamepad, FtInputControl control, float value)
{
    int index = FT_INPUT_DEVICE_FIRST_GAMEPAD + gamepad;
    int slot = control_slot(control);
    float clamped = SDL_clamp(value, 0.0f, 1.0f);

    if (!s_is_simulation || index < FT_INPUT_DEVICE_FIRST_GAMEPAD || index >= FT_INPUT_DEVICE_MAX || slot < 256) {
        return;
    }
    if (s_devices[index].simulated[slot] != clamped) {
        s_devices[index].simulated[slot] = clamped;
        emit_simulated_event(&s_devices[index], control, clamped);
    }
}
