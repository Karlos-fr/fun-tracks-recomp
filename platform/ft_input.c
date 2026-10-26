/**
 * @file ft_input.c
 * @brief Clavier et manettes du jeu sur SDL3.
 *
 * Origine : FUN_WIN.EXE 0x00455BF0 (InitializeDirectInput), 0x00456020 (PollDirectInputEvents :
 * lecture du tampon de DirectInput), 0x004597D0 et 0x00459B50 (manettes de winmm).
 */
#include "platform/ft_input.h"

#include <SDL3/SDL.h>

#include "tests/harness/ft_harness.h"

/** Taille de la file des touches (le tampon de DirectInput en tenait 32). */
#define FT_INPUT_KEY_QUEUE_SIZE 64

/** Touches reçues de la fenêtre, pas encore lues par le jeu (file circulaire). */
static FtInputKeyEvent s_key_queue[FT_INPUT_KEY_QUEUE_SIZE];
/** Indice du plus ancien événement de la file. */
static int s_key_queue_head;
/** Nombre d'événements dans la file. */
static int s_key_queue_count;
/** Numéro du prochain événement rangé. */
static unsigned int s_next_sequence;
/** Manettes ouvertes (NULL : absente). */
static SDL_Joystick *s_joysticks[FT_INPUT_JOYSTICK_COUNT];

/** Une correspondance entre code de SDL (position de la touche) et code de DirectInput. */
typedef struct FtInputKeyMapping {
    SDL_Scancode scancode; /**< Code de SDL. */
    unsigned char key_code; /**< Code DIK_* de DirectInput. */
} FtInputKeyMapping;

/** Codes de DirectInput des touches, par leur position sur le clavier (comme DirectInput). */
static const FtInputKeyMapping s_key_mappings[] = {
    {SDL_SCANCODE_ESCAPE, 0x01}, {SDL_SCANCODE_1, 0x02}, {SDL_SCANCODE_2, 0x03},
    {SDL_SCANCODE_3, 0x04}, {SDL_SCANCODE_4, 0x05}, {SDL_SCANCODE_5, 0x06},
    {SDL_SCANCODE_6, 0x07}, {SDL_SCANCODE_7, 0x08}, {SDL_SCANCODE_8, 0x09},
    {SDL_SCANCODE_9, 0x0A}, {SDL_SCANCODE_0, 0x0B}, {SDL_SCANCODE_MINUS, 0x0C},
    {SDL_SCANCODE_EQUALS, 0x0D}, {SDL_SCANCODE_BACKSPACE, 0x0E}, {SDL_SCANCODE_TAB, 0x0F},
    {SDL_SCANCODE_Q, 0x10}, {SDL_SCANCODE_W, 0x11}, {SDL_SCANCODE_E, 0x12},
    {SDL_SCANCODE_R, 0x13}, {SDL_SCANCODE_T, 0x14}, {SDL_SCANCODE_Y, 0x15},
    {SDL_SCANCODE_U, 0x16}, {SDL_SCANCODE_I, 0x17}, {SDL_SCANCODE_O, 0x18},
    {SDL_SCANCODE_P, 0x19}, {SDL_SCANCODE_LEFTBRACKET, 0x1A}, {SDL_SCANCODE_RIGHTBRACKET, 0x1B},
    {SDL_SCANCODE_RETURN, 0x1C}, {SDL_SCANCODE_LCTRL, 0x1D}, {SDL_SCANCODE_A, 0x1E},
    {SDL_SCANCODE_S, 0x1F}, {SDL_SCANCODE_D, 0x20}, {SDL_SCANCODE_F, 0x21},
    {SDL_SCANCODE_G, 0x22}, {SDL_SCANCODE_H, 0x23}, {SDL_SCANCODE_J, 0x24},
    {SDL_SCANCODE_K, 0x25}, {SDL_SCANCODE_L, 0x26}, {SDL_SCANCODE_SEMICOLON, 0x27},
    {SDL_SCANCODE_APOSTROPHE, 0x28}, {SDL_SCANCODE_GRAVE, 0x29}, {SDL_SCANCODE_LSHIFT, 0x2A},
    {SDL_SCANCODE_BACKSLASH, 0x2B}, {SDL_SCANCODE_NONUSHASH, 0x2B}, {SDL_SCANCODE_Z, 0x2C},
    {SDL_SCANCODE_X, 0x2D}, {SDL_SCANCODE_C, 0x2E}, {SDL_SCANCODE_V, 0x2F},
    {SDL_SCANCODE_B, 0x30}, {SDL_SCANCODE_N, 0x31}, {SDL_SCANCODE_M, 0x32},
    {SDL_SCANCODE_COMMA, 0x33}, {SDL_SCANCODE_PERIOD, 0x34}, {SDL_SCANCODE_SLASH, 0x35},
    {SDL_SCANCODE_RSHIFT, 0x36}, {SDL_SCANCODE_KP_MULTIPLY, 0x37}, {SDL_SCANCODE_LALT, 0x38},
    {SDL_SCANCODE_SPACE, 0x39}, {SDL_SCANCODE_CAPSLOCK, 0x3A}, {SDL_SCANCODE_F1, 0x3B},
    {SDL_SCANCODE_F2, 0x3C}, {SDL_SCANCODE_F3, 0x3D}, {SDL_SCANCODE_F4, 0x3E},
    {SDL_SCANCODE_F5, 0x3F}, {SDL_SCANCODE_F6, 0x40}, {SDL_SCANCODE_F7, 0x41},
    {SDL_SCANCODE_F8, 0x42}, {SDL_SCANCODE_F9, 0x43}, {SDL_SCANCODE_F10, 0x44},
    {SDL_SCANCODE_NUMLOCKCLEAR, 0x45}, {SDL_SCANCODE_SCROLLLOCK, 0x46}, {SDL_SCANCODE_KP_7, 0x47},
    {SDL_SCANCODE_KP_8, 0x48}, {SDL_SCANCODE_KP_9, 0x49}, {SDL_SCANCODE_KP_MINUS, 0x4A},
    {SDL_SCANCODE_KP_4, 0x4B}, {SDL_SCANCODE_KP_5, 0x4C}, {SDL_SCANCODE_KP_6, 0x4D},
    {SDL_SCANCODE_KP_PLUS, 0x4E}, {SDL_SCANCODE_KP_1, 0x4F}, {SDL_SCANCODE_KP_2, 0x50},
    {SDL_SCANCODE_KP_3, 0x51}, {SDL_SCANCODE_KP_0, 0x52}, {SDL_SCANCODE_KP_PERIOD, 0x53},
    {SDL_SCANCODE_NONUSBACKSLASH, 0x56}, {SDL_SCANCODE_F11, 0x57}, {SDL_SCANCODE_F12, 0x58},
    {SDL_SCANCODE_KP_ENTER, 0x9C}, {SDL_SCANCODE_RCTRL, 0x9D}, {SDL_SCANCODE_KP_DIVIDE, 0xB5},
    {SDL_SCANCODE_PRINTSCREEN, 0xB7}, {SDL_SCANCODE_RALT, 0xB8}, {SDL_SCANCODE_PAUSE, 0xC5},
    {SDL_SCANCODE_HOME, 0xC7}, {SDL_SCANCODE_UP, 0xC8}, {SDL_SCANCODE_PAGEUP, 0xC9},
    {SDL_SCANCODE_LEFT, 0xCB}, {SDL_SCANCODE_RIGHT, 0xCD}, {SDL_SCANCODE_END, 0xCF},
    {SDL_SCANCODE_DOWN, 0xD0}, {SDL_SCANCODE_PAGEDOWN, 0xD1}, {SDL_SCANCODE_INSERT, 0xD2},
    {SDL_SCANCODE_DELETE, 0xD3}, {SDL_SCANCODE_LGUI, 0xDB}, {SDL_SCANCODE_RGUI, 0xDC},
    {SDL_SCANCODE_APPLICATION, 0xDD},
};

/** @brief Code de DirectInput d'une touche de SDL, ou 0 pour une touche que le jeu ignore. */
static int key_code_of(SDL_Scancode scancode)
{
    size_t index;

    for (index = 0; index < SDL_arraysize(s_key_mappings); ++index) {
        if (s_key_mappings[index].scancode == scancode) {
            return s_key_mappings[index].key_code;
        }
    }
    return 0;
}

/**
 * @brief Prépare le clavier et ouvre les manettes branchées ; vide la file des touches.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_input_initialize(void)
{
    SDL_JoystickID *ids;
    int count = 0;
    int index;

    ft_input_release_keyboard();
    if (s_joysticks[0] != NULL || s_joysticks[1] != NULL) {
        return 1;
    }
    /* Manettes : ouvertes une fois, gardées d'un changement de mode graphique à l'autre. */
    if (!SDL_InitSubSystem(SDL_INIT_JOYSTICK)) {
        return 1;
    }
    ids = SDL_GetJoysticks(&count);
    if (ids != NULL) {
        for (index = 0; index < count && index < FT_INPUT_JOYSTICK_COUNT; ++index) {
            s_joysticks[index] = SDL_OpenJoystick(ids[index]);
        }
        SDL_free(ids);
    }
    return 1;
}

/** @brief Oublie les touches en attente (changement de mode graphique, arrêt du jeu). */
void ft_input_release_keyboard(void)
{
    s_key_queue_head = 0;
    s_key_queue_count = 0;
}

/**
 * @brief Range une touche du clavier reçue par la fenêtre (usage interne de ft_window).
 * @param scancode Code de position de SDL (SDL_Scancode).
 * @param is_pressed Non nul : touche enfoncée.
 * @param timestamp_ms Instant de l'événement, en millisecondes.
 */
void ft_input_queue_keyboard_event(int scancode, int is_pressed, unsigned int timestamp_ms)
{
    FtInputKeyEvent *event;
    int key_code;

    key_code = key_code_of((SDL_Scancode)scancode);
    if (key_code == 0) {
        return;
    }
    /* File pleine : l'événement est perdu, comme au débordement du tampon de DirectInput. */
    if (s_key_queue_count == FT_INPUT_KEY_QUEUE_SIZE) {
        return;
    }
    event = &s_key_queue[(s_key_queue_head + s_key_queue_count) % FT_INPUT_KEY_QUEUE_SIZE];
    event->key_code = key_code;
    event->is_pressed = is_pressed != 0;
    event->timestamp_ms = timestamp_ms;
    event->sequence = s_next_sequence++;
    ++s_key_queue_count;
}

/**
 * @brief Prend les changements de touches arrivés depuis le dernier appel.
 * @param events Reçoit au plus capacity événements, du plus ancien au plus récent.
 * @param capacity Place disponible dans events.
 * @return Nombre d'événements rendus ; avec le harnais, les touches de son scénario dues à ce pas.
 */
int ft_input_read_key_events(FtInputKeyEvent *events, int capacity)
{
    int count = 0;
    bool is_pressed;

    if (ft_harness_is_active()) {
        /* Harnais : les touches du scénario dues à ce pas, à la place du clavier. */
        while (count < capacity &&
               ft_harness_pop_key_event(&events[count].key_code, &is_pressed,
                                        &events[count].timestamp_ms, &events[count].sequence)) {
            events[count].is_pressed = is_pressed;
            ++count;
        }
        return count;
    }
    while (count < capacity && s_key_queue_count > 0) {
        events[count] = s_key_queue[s_key_queue_head];
        s_key_queue_head = (s_key_queue_head + 1) % FT_INPUT_KEY_QUEUE_SIZE;
        --s_key_queue_count;
        ++count;
    }
    return count;
}

/**
 * @brief Décrit une manette.
 * @param index Manette 0 ou 1.
 * @param caps Reçoit sa description.
 * @return 1 si la manette est branchée, 0 sinon.
 */
int ft_input_get_joystick_caps(int index, FtInputJoystickCaps *caps)
{
    SDL_Joystick *joystick;
    int axis_count;

    if (index < 0 || index >= FT_INPUT_JOYSTICK_COUNT || s_joysticks[index] == NULL) {
        return 0;
    }
    joystick = s_joysticks[index];
    axis_count = SDL_GetNumJoystickAxes(joystick);
    caps->optional_axes = 0;
    if (axis_count > 2) caps->optional_axes |= FT_INPUT_JOYSTICK_HAS_Z;
    if (axis_count > 3) caps->optional_axes |= FT_INPUT_JOYSTICK_HAS_R;
    if (axis_count > 4) caps->optional_axes |= FT_INPUT_JOYSTICK_HAS_U;
    if (axis_count > 5) caps->optional_axes |= FT_INPUT_JOYSTICK_HAS_V;
    if (SDL_GetNumJoystickHats(joystick) > 0) caps->optional_axes |= FT_INPUT_JOYSTICK_HAS_POV;
    caps->button_count = SDL_min(SDL_GetNumJoystickButtons(joystick), 32);
    caps->axis_min = 0;
    caps->axis_max = 65535;
    return 1;
}

/**
 * @brief Lit la position d'une manette.
 * @param index Manette 0 ou 1.
 * @param position Reçoit les axes, les boutons et le chapeau.
 * @return 1 si la manette est branchée, 0 si elle a été débranchée.
 */
int ft_input_read_joystick(int index, FtInputJoystickPosition *position)
{
    SDL_Joystick *joystick;
    int axis;
    int button;
    int button_count;
    Uint8 hat;

    if (index < 0 || index >= FT_INPUT_JOYSTICK_COUNT || s_joysticks[index] == NULL ||
        !SDL_JoystickConnected(s_joysticks[index])) {
        return 0;
    }
    joystick = s_joysticks[index];
    for (axis = 0; axis < 6; ++axis) {
        /* -32768..32767 de SDL vers 0..65535 de winmm. */
        position->axes[axis] = axis < SDL_GetNumJoystickAxes(joystick)
            ? (unsigned long)((long)SDL_GetJoystickAxis(joystick, axis) + 32768) : 32768u;
    }
    position->buttons = 0;
    button_count = SDL_min(SDL_GetNumJoystickButtons(joystick), 32);
    for (button = 0; button < button_count; ++button) {
        if (SDL_GetJoystickButton(joystick, button)) {
            position->buttons |= 1ul << button;
        }
    }
    position->pov = 65535u;
    if (SDL_GetNumJoystickHats(joystick) > 0) {
        hat = SDL_GetJoystickHat(joystick, 0);
        switch (hat) {
        case SDL_HAT_UP: position->pov = 0; break;
        case SDL_HAT_RIGHTUP: position->pov = 4500; break;
        case SDL_HAT_RIGHT: position->pov = 9000; break;
        case SDL_HAT_RIGHTDOWN: position->pov = 13500; break;
        case SDL_HAT_DOWN: position->pov = 18000; break;
        case SDL_HAT_LEFTDOWN: position->pov = 22500; break;
        case SDL_HAT_LEFT: position->pov = 27000; break;
        case SDL_HAT_LEFTUP: position->pov = 31500; break;
        default: break;
        }
    }
    return 1;
}
