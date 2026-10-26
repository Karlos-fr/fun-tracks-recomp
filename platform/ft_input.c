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
    {SDL_SCANCODE_ESCAPE, FT_KEY_ESCAPE}, {SDL_SCANCODE_1, FT_KEY_1}, {SDL_SCANCODE_2, FT_KEY_2},
    {SDL_SCANCODE_3, FT_KEY_3}, {SDL_SCANCODE_4, FT_KEY_4}, {SDL_SCANCODE_5, FT_KEY_5},
    {SDL_SCANCODE_6, FT_KEY_6}, {SDL_SCANCODE_7, FT_KEY_7}, {SDL_SCANCODE_8, FT_KEY_8},
    {SDL_SCANCODE_9, FT_KEY_9}, {SDL_SCANCODE_0, FT_KEY_0}, {SDL_SCANCODE_MINUS, FT_KEY_MINUS},
    {SDL_SCANCODE_EQUALS, FT_KEY_EQUALS}, {SDL_SCANCODE_BACKSPACE, FT_KEY_BACKSPACE}, {SDL_SCANCODE_TAB, FT_KEY_TAB},
    {SDL_SCANCODE_Q, FT_KEY_Q}, {SDL_SCANCODE_W, FT_KEY_W}, {SDL_SCANCODE_E, FT_KEY_E},
    {SDL_SCANCODE_R, FT_KEY_R}, {SDL_SCANCODE_T, FT_KEY_T}, {SDL_SCANCODE_Y, FT_KEY_Y},
    {SDL_SCANCODE_U, FT_KEY_U}, {SDL_SCANCODE_I, FT_KEY_I}, {SDL_SCANCODE_O, FT_KEY_O},
    {SDL_SCANCODE_P, FT_KEY_P}, {SDL_SCANCODE_LEFTBRACKET, FT_KEY_LEFTBRACKET}, {SDL_SCANCODE_RIGHTBRACKET, FT_KEY_RIGHTBRACKET},
    {SDL_SCANCODE_RETURN, FT_KEY_RETURN}, {SDL_SCANCODE_LCTRL, FT_KEY_LCTRL}, {SDL_SCANCODE_A, FT_KEY_A},
    {SDL_SCANCODE_S, FT_KEY_S}, {SDL_SCANCODE_D, FT_KEY_D}, {SDL_SCANCODE_F, FT_KEY_F},
    {SDL_SCANCODE_G, FT_KEY_G}, {SDL_SCANCODE_H, FT_KEY_H}, {SDL_SCANCODE_J, FT_KEY_J},
    {SDL_SCANCODE_K, FT_KEY_K}, {SDL_SCANCODE_L, FT_KEY_L}, {SDL_SCANCODE_SEMICOLON, FT_KEY_SEMICOLON},
    {SDL_SCANCODE_APOSTROPHE, FT_KEY_APOSTROPHE}, {SDL_SCANCODE_GRAVE, FT_KEY_GRAVE}, {SDL_SCANCODE_LSHIFT, FT_KEY_LSHIFT},
    {SDL_SCANCODE_BACKSLASH, FT_KEY_BACKSLASH}, {SDL_SCANCODE_NONUSHASH, FT_KEY_BACKSLASH}, {SDL_SCANCODE_Z, FT_KEY_Z},
    {SDL_SCANCODE_X, FT_KEY_X}, {SDL_SCANCODE_C, FT_KEY_C}, {SDL_SCANCODE_V, FT_KEY_V},
    {SDL_SCANCODE_B, FT_KEY_B}, {SDL_SCANCODE_N, FT_KEY_N}, {SDL_SCANCODE_M, FT_KEY_M},
    {SDL_SCANCODE_COMMA, FT_KEY_COMMA}, {SDL_SCANCODE_PERIOD, FT_KEY_PERIOD}, {SDL_SCANCODE_SLASH, FT_KEY_SLASH},
    {SDL_SCANCODE_RSHIFT, FT_KEY_RSHIFT}, {SDL_SCANCODE_KP_MULTIPLY, FT_KEY_KP_MULTIPLY}, {SDL_SCANCODE_LALT, FT_KEY_LALT},
    {SDL_SCANCODE_SPACE, FT_KEY_SPACE}, {SDL_SCANCODE_CAPSLOCK, FT_KEY_CAPSLOCK}, {SDL_SCANCODE_F1, FT_KEY_F1},
    {SDL_SCANCODE_F2, FT_KEY_F2}, {SDL_SCANCODE_F3, FT_KEY_F3}, {SDL_SCANCODE_F4, FT_KEY_F4},
    {SDL_SCANCODE_F5, FT_KEY_F5}, {SDL_SCANCODE_F6, FT_KEY_F6}, {SDL_SCANCODE_F7, FT_KEY_F7},
    {SDL_SCANCODE_F8, FT_KEY_F8}, {SDL_SCANCODE_F9, FT_KEY_F9}, {SDL_SCANCODE_F10, FT_KEY_F10},
    {SDL_SCANCODE_NUMLOCKCLEAR, FT_KEY_NUMLOCK}, {SDL_SCANCODE_SCROLLLOCK, FT_KEY_SCROLLLOCK}, {SDL_SCANCODE_KP_7, FT_KEY_KP_7},
    {SDL_SCANCODE_KP_8, FT_KEY_KP_8}, {SDL_SCANCODE_KP_9, FT_KEY_KP_9}, {SDL_SCANCODE_KP_MINUS, FT_KEY_KP_MINUS},
    {SDL_SCANCODE_KP_4, FT_KEY_KP_4}, {SDL_SCANCODE_KP_5, FT_KEY_KP_5}, {SDL_SCANCODE_KP_6, FT_KEY_KP_6},
    {SDL_SCANCODE_KP_PLUS, FT_KEY_KP_PLUS}, {SDL_SCANCODE_KP_1, FT_KEY_KP_1}, {SDL_SCANCODE_KP_2, FT_KEY_KP_2},
    {SDL_SCANCODE_KP_3, FT_KEY_KP_3}, {SDL_SCANCODE_KP_0, FT_KEY_KP_0}, {SDL_SCANCODE_KP_PERIOD, FT_KEY_KP_PERIOD},
    {SDL_SCANCODE_NONUSBACKSLASH, FT_KEY_OEM_102}, {SDL_SCANCODE_F11, FT_KEY_F11}, {SDL_SCANCODE_F12, FT_KEY_F12},
    {SDL_SCANCODE_KP_ENTER, FT_KEY_KP_ENTER}, {SDL_SCANCODE_RCTRL, FT_KEY_RCTRL}, {SDL_SCANCODE_KP_DIVIDE, FT_KEY_KP_DIVIDE},
    {SDL_SCANCODE_PRINTSCREEN, FT_KEY_PRINTSCREEN}, {SDL_SCANCODE_RALT, FT_KEY_RALT}, {SDL_SCANCODE_PAUSE, FT_KEY_PAUSE},
    {SDL_SCANCODE_HOME, FT_KEY_HOME}, {SDL_SCANCODE_UP, FT_KEY_UP}, {SDL_SCANCODE_PAGEUP, FT_KEY_PAGEUP},
    {SDL_SCANCODE_LEFT, FT_KEY_LEFT}, {SDL_SCANCODE_RIGHT, FT_KEY_RIGHT}, {SDL_SCANCODE_END, FT_KEY_END},
    {SDL_SCANCODE_DOWN, FT_KEY_DOWN}, {SDL_SCANCODE_PAGEDOWN, FT_KEY_PAGEDOWN}, {SDL_SCANCODE_INSERT, FT_KEY_INSERT},
    {SDL_SCANCODE_DELETE, FT_KEY_DELETE}, {SDL_SCANCODE_LGUI, FT_KEY_LWIN}, {SDL_SCANCODE_RGUI, FT_KEY_RWIN},
    {SDL_SCANCODE_APPLICATION, FT_KEY_APPS},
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
