/**
 * @file ft_input.h
 * @brief Clavier et manettes du jeu.
 *
 * Remplace DirectInput (clavier : InitializeDirectInput 0x00455BF0, PollDirectInputEvents
 * 0x00456020) et les manettes de winmm (joyGetDevCapsA, joyGetPosEx : 0x004597D0, 0x00459B50).
 * Les touches gardent les codes de DirectInput (DIK_*) que le jeu emploie partout ; les manettes
 * gardent les unités de winmm (axes de 0 à 65535), converties ensuite par le jeu comme en 1997.
 * Le harnais de comparaison remplace ici les touches du clavier par celles de son scénario.
 */
#ifndef FT_INPUT_H
#define FT_INPUT_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre de manettes lues par le jeu. */
#define FT_INPUT_JOYSTICK_COUNT 2

/** Bits de FtInputJoystickCaps::optional_axes (JOYCAPS_HASZ... de winmm). */
enum FtInputJoystickAxis {
    FT_INPUT_JOYSTICK_HAS_Z = 1,   /**< Troisième axe. */
    FT_INPUT_JOYSTICK_HAS_R = 2,   /**< Quatrième axe. */
    FT_INPUT_JOYSTICK_HAS_U = 4,   /**< Cinquième axe. */
    FT_INPUT_JOYSTICK_HAS_V = 8,   /**< Sixième axe. */
    FT_INPUT_JOYSTICK_HAS_POV = 16 /**< Chapeau directionnel. */
};

/** Codes de touches de DirectInput (DIK_*) que le jeu emploie : ils désignent une position
 *  sur le clavier (disposition américaine), pas un caractère. */
enum FtKeyCode {
    FT_KEY_ESCAPE = 1,
    FT_KEY_1 = 2,
    FT_KEY_2 = 3,
    FT_KEY_3 = 4,
    FT_KEY_4 = 5,
    FT_KEY_5 = 6,
    FT_KEY_6 = 7,
    FT_KEY_7 = 8,
    FT_KEY_8 = 9,
    FT_KEY_9 = 10,
    FT_KEY_0 = 11,
    FT_KEY_MINUS = 12,
    FT_KEY_EQUALS = 13,
    FT_KEY_BACKSPACE = 14,
    FT_KEY_TAB = 15,
    FT_KEY_Q = 16,
    FT_KEY_W = 17,
    FT_KEY_E = 18,
    FT_KEY_R = 19,
    FT_KEY_T = 20,
    FT_KEY_Y = 21,
    FT_KEY_U = 22,
    FT_KEY_I = 23,
    FT_KEY_O = 24,
    FT_KEY_P = 25,
    FT_KEY_LEFTBRACKET = 26,
    FT_KEY_RIGHTBRACKET = 27,
    FT_KEY_RETURN = 28,
    FT_KEY_LCTRL = 29,
    FT_KEY_A = 30,
    FT_KEY_S = 31,
    FT_KEY_D = 32,
    FT_KEY_F = 33,
    FT_KEY_G = 34,
    FT_KEY_H = 35,
    FT_KEY_J = 36,
    FT_KEY_K = 37,
    FT_KEY_L = 38,
    FT_KEY_SEMICOLON = 39,
    FT_KEY_APOSTROPHE = 40,
    FT_KEY_GRAVE = 41,
    FT_KEY_LSHIFT = 42,
    FT_KEY_BACKSLASH = 43,
    FT_KEY_Z = 44,
    FT_KEY_X = 45,
    FT_KEY_C = 46,
    FT_KEY_V = 47,
    FT_KEY_B = 48,
    FT_KEY_N = 49,
    FT_KEY_M = 50,
    FT_KEY_COMMA = 51,
    FT_KEY_PERIOD = 52,
    FT_KEY_SLASH = 53,
    FT_KEY_RSHIFT = 54,
    FT_KEY_KP_MULTIPLY = 55,
    FT_KEY_LALT = 56,
    FT_KEY_SPACE = 57,
    FT_KEY_CAPSLOCK = 58,
    FT_KEY_F1 = 59,
    FT_KEY_F2 = 60,
    FT_KEY_F3 = 61,
    FT_KEY_F4 = 62,
    FT_KEY_F5 = 63,
    FT_KEY_F6 = 64,
    FT_KEY_F7 = 65,
    FT_KEY_F8 = 66,
    FT_KEY_F9 = 67,
    FT_KEY_F10 = 68,
    FT_KEY_NUMLOCK = 69,
    FT_KEY_SCROLLLOCK = 70,
    FT_KEY_KP_7 = 71,
    FT_KEY_KP_8 = 72,
    FT_KEY_KP_9 = 73,
    FT_KEY_KP_MINUS = 74,
    FT_KEY_KP_4 = 75,
    FT_KEY_KP_5 = 76,
    FT_KEY_KP_6 = 77,
    FT_KEY_KP_PLUS = 78,
    FT_KEY_KP_1 = 79,
    FT_KEY_KP_2 = 80,
    FT_KEY_KP_3 = 81,
    FT_KEY_KP_0 = 82,
    FT_KEY_KP_PERIOD = 83,
    FT_KEY_OEM_102 = 86,
    FT_KEY_F11 = 87,
    FT_KEY_F12 = 88,
    FT_KEY_KP_ENTER = 156,
    FT_KEY_RCTRL = 157,
    FT_KEY_KP_DIVIDE = 181,
    FT_KEY_PRINTSCREEN = 183,
    FT_KEY_RALT = 184,
    FT_KEY_PAUSE = 197,
    FT_KEY_HOME = 199,
    FT_KEY_UP = 200,
    FT_KEY_PAGEUP = 201,
    FT_KEY_LEFT = 203,
    FT_KEY_RIGHT = 205,
    FT_KEY_END = 207,
    FT_KEY_DOWN = 208,
    FT_KEY_PAGEDOWN = 209,
    FT_KEY_INSERT = 210,
    FT_KEY_DELETE = 211,
    FT_KEY_LWIN = 219,
    FT_KEY_RWIN = 220,
    FT_KEY_APPS = 221,
    /* Anciens boutons de manette (recomp, codes libres de DirectInput) : des réglages enregistrés
     * avant le 2026-10-29 peuvent encore les porter comme touches ; ils ne conduisent plus (les
     * manettes passent par game/players, docs/MULTIPLAYER_PLAN.md). */
    FT_KEY_PAD_A = 240,
    FT_KEY_PAD_B = 241,
    FT_KEY_PAD_X = 242,
    FT_KEY_PAD_Y = 243,
    FT_KEY_PAD_LB = 244,
    FT_KEY_PAD_RB = 245,
    FT_KEY_PAD_LT = 246,
    FT_KEY_PAD_RT = 247,
    FT_KEY_PAD_UP = 248,
    FT_KEY_PAD_DOWN = 249,
    FT_KEY_PAD_LEFT = 250,
    FT_KEY_PAD_RIGHT = 251
};

/** Direction de manette sans touche (FtInputGamepadKeys::up, down, left, right). */
#define FT_INPUT_GAMEPAD_NO_KEY (-1)

/**
 * Touches des menus données aux boutons de la manette (codes FtKeyCode, 0 : aucune). Directions à 0 :
 * les flèches ; à FT_INPUT_GAMEPAD_NO_KEY : aucune touche (en conduite).
 */
typedef struct FtInputGamepadKeys {
    int a;             /**< Bouton A (en bas). */
    int b;             /**< Bouton B (à droite). */
    int x;             /**< Bouton X (à gauche). */
    int y;             /**< Bouton Y (en haut). */
    int left_shoulder;  /**< Gâchette haute gauche (LB). */
    int right_shoulder; /**< Gâchette haute droite (RB). */
    int up;            /**< Croix et stick gauche vers le haut. */
    int down;          /**< Croix et stick gauche vers le bas. */
    int left;          /**< Croix et stick gauche vers la gauche. */
    int right;         /**< Croix et stick gauche vers la droite. */
    int start;         /**< Bouton Start (menu). */
    int select;        /**< Bouton Select (vue). */
    int left_trigger;  /**< Gâchette gauche. */
    int right_trigger; /**< Gâchette droite. */
    int is_one_device; /**< Non nul : seule la manette de la place device donne ces touches (menu de
                        *   pause piloté par l'appareil qui l'a ouvert) ; les autres n'en donnent aucune. */
    int device;        /**< Place de cette manette (ft_input_devices), ou d'un autre appareil : aucune. */
} FtInputGamepadKeys;

/** Changement d'état d'une touche, dans l'ordre d'arrivée. */
typedef struct FtInputKeyEvent {
    int key_code;              /**< Code de touche de DirectInput (DIK_*), 0 à 255. */
    int is_pressed;            /**< Non nul : touche enfoncée ; nul : relâchée. */
    unsigned int timestamp_ms; /**< Instant de l'événement, en millisecondes. */
    unsigned int sequence;     /**< Numéro d'ordre croissant de l'événement. */
} FtInputKeyEvent;

/** Description d'une manette. */
typedef struct FtInputJoystickCaps {
    int optional_axes;         /**< Axes et chapeau en plus de x et y (FtInputJoystickAxis). */
    int button_count;          /**< Nombre de boutons (32 au plus). */
    unsigned long axis_min;    /**< Valeur minimale d'un axe (0). */
    unsigned long axis_max;    /**< Valeur maximale d'un axe (65535). */
} FtInputJoystickCaps;

/** Position d'une manette, dans les unités de winmm. */
typedef struct FtInputJoystickPosition {
    unsigned long axes[6];     /**< x, y, z, r, u, v, de axis_min à axis_max (centre 32768). */
    unsigned long buttons;     /**< Bit n : bouton n enfoncé. */
    unsigned long pov;         /**< Chapeau en centièmes de degré (0 : haut), 65535 : centré. */
} FtInputJoystickPosition;

/**
 * @brief Prépare le clavier et ouvre les manettes branchées ; vide la file des touches.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_input_initialize(void);

/** @brief Oublie les touches en attente (changement de mode graphique, arrêt du jeu). */
void ft_input_release_keyboard(void);

/**
 * @brief Prend les changements de touches arrivés depuis le dernier appel.
 * @param events Reçoit au plus capacity événements, du plus ancien au plus récent.
 * @param capacity Place disponible dans events.
 * @return Nombre d'événements rendus ; avec le harnais, les touches de son scénario dues à ce pas,
 *         puis celles des manettes (simulées).
 */
int ft_input_read_key_events(FtInputKeyEvent *events, int capacity);

/** Source de touches : rend false quand aucune touche n'est due (voir ft_input_set_key_source). */
typedef bool (*FtInputKeySource)(int *key_code, bool *is_pressed, unsigned int *timestamp_ms,
                                 unsigned int *sequence);

/**
 * @brief Remplace le clavier par une source de touches (harnais : les touches du scénario).
 * @param source Source lue par ft_input_read_key_events, ou NULL pour le clavier.
 */
void ft_input_set_key_source(FtInputKeySource source);

/**
 * @brief Décrit une manette.
 * @param index Manette 0 ou 1.
 * @param caps Reçoit sa description.
 * @return 1 si la manette est branchée, 0 sinon.
 */
int ft_input_get_joystick_caps(int index, FtInputJoystickCaps *caps);

/**
 * @brief Lit la position d'une manette.
 * @param index Manette 0 ou 1.
 * @param position Reçoit les axes, les boutons et le chapeau.
 * @return 1 si la manette est branchée, 0 si elle a été débranchée.
 */
int ft_input_read_joystick(int index, FtInputJoystickPosition *position);

/**
 * @brief Range une touche du clavier reçue par la fenêtre (usage interne de ft_window).
 * @param scancode Code de position de SDL (SDL_Scancode).
 * @param is_pressed Non nul : touche enfoncée.
 * @param timestamp_ms Instant de l'événement, en millisecondes.
 */
void ft_input_queue_keyboard_event(int scancode, int is_pressed, unsigned int timestamp_ms);

/**
 * @brief Range du texte tapé reçu par la fenêtre (usage interne de ft_window).
 * @param text Texte en UTF-8.
 */
void ft_input_queue_text(const char *text);

/**
 * @brief Prend le texte tapé depuis le dernier appel (saisie ouverte par ft_window_set_text_input).
 * @param buffer Reçoit le texte en UTF-8, terminé par un zéro.
 * @param capacity Taille de buffer.
 * @return Nombre d'octets rendus, sans le zéro.
 */
int ft_input_read_text(char *buffer, int capacity);

union SDL_Event;

/**
 * @brief Traite un événement de manette de SDL (usage interne de ft_window) : branchement, bouton
 *        ou axe, changé en touches des menus (la conduite lit les manettes par ft_input_devices).
 * @param event Événement de SDL.
 * @note Les manettes ne donnent pas de touches avec le réglage « manette_clavier = 0 ».
 */
void ft_input_handle_gamepad_event(const union SDL_Event *event);

/**
 * @brief Touches des boutons de la manette pour l'état courant du jeu (course, pause, question).
 * @param keys Touches voulues.
 * @note À redonner à chaque image : sans nouvel appel pendant une demi-seconde, les touches des
 *       menus reviennent (A : Entrée, B : Échap, Start : Entrée).
 */
void ft_input_set_gamepad_keys(const FtInputGamepadKeys *keys);

#ifdef __cplusplus
}
#endif

#endif /* FT_INPUT_H */
