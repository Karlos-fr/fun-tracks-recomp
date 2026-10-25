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
 * @return Nombre d'événements rendus ; avec le harnais, les touches de son scénario dues à ce pas.
 */
int ft_input_read_key_events(FtInputKeyEvent *events, int capacity);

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

#ifdef __cplusplus
}
#endif

#endif /* FT_INPUT_H */
