/**
 * @file ft_input_devices.h
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 1) : inventaire des appareils de jeu et état propre à
 *        chacun.
 *
 * Origine : aucune ; ajout de la recomp. Le clavier compte pour deux appareils, sa moitié gauche et
 * sa moitié droite (deux joueurs au plus au clavier) ; chaque manette SDL est un appareil, reconnu par
 * son identité (modèle et rang parmi les manettes du même modèle) : débranchée puis rebranchée, elle
 * retrouve sa place. Chaque appareil donne la valeur de ses commandes (touches, boutons, axes), lues
 * à la demande, sans file commune : une manette ne se fait plus passer pour le clavier. Même code sous
 * Windows et Android. Avec le harnais, des manettes simulées remplacent les vraies (commandes « pad »
 * des scénarios).
 */
#ifndef FT_INPUT_DEVICES_H
#define FT_INPUT_DEVICES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Places d'appareils : les deux moitiés du clavier, puis les manettes. */
#define FT_INPUT_DEVICE_MAX 10
/** Place de la moitié gauche du clavier. */
#define FT_INPUT_DEVICE_KEYBOARD_LEFT 0
/** Place de la moitié droite du clavier. */
#define FT_INPUT_DEVICE_KEYBOARD_RIGHT 1
/** Première place des manettes. */
#define FT_INPUT_DEVICE_FIRST_GAMEPAD 2
/** Longueur maximale d'une identité ou d'un nom d'appareil, zéro compris. */
#define FT_INPUT_DEVICE_TEXT_CAPACITY 96

/** Genres d'appareils. */
typedef enum FtInputDeviceKind {
    FT_INPUT_DEVICE_KIND_NONE,     /**< Place libre. */
    FT_INPUT_DEVICE_KIND_KEYBOARD, /**< Une moitié du clavier. */
    FT_INPUT_DEVICE_KIND_GAMEPAD   /**< Une manette. */
} FtInputDeviceKind;

/** Genres de commandes d'un appareil. */
typedef enum FtInputControlKind {
    FT_INPUT_CONTROL_NONE,          /**< Aucune commande. */
    FT_INPUT_CONTROL_KEY,           /**< Touche du clavier ; code : FtKeyCode (DIK). */
    FT_INPUT_CONTROL_BUTTON,        /**< Bouton de manette ; code : SDL_GamepadButton. */
    FT_INPUT_CONTROL_AXIS_NEGATIVE, /**< Axe de manette vers le négatif ; code : SDL_GamepadAxis. */
    FT_INPUT_CONTROL_AXIS_POSITIVE  /**< Axe de manette vers le positif (gâchettes) ; code : SDL_GamepadAxis. */
} FtInputControlKind;

/** Boutons de manette, mêmes valeurs que SDL_GamepadButton (le jeu ne voit pas SDL). */
typedef enum FtInputButton {
    FT_INPUT_BUTTON_SOUTH = 0,          /**< A (en bas). */
    FT_INPUT_BUTTON_EAST = 1,           /**< B (à droite). */
    FT_INPUT_BUTTON_WEST = 2,           /**< X (à gauche). */
    FT_INPUT_BUTTON_NORTH = 3,          /**< Y (en haut). */
    FT_INPUT_BUTTON_BACK = 4,           /**< Select, Back. */
    FT_INPUT_BUTTON_START = 6,          /**< Start. */
    FT_INPUT_BUTTON_LEFT_SHOULDER = 9,  /**< LB. */
    FT_INPUT_BUTTON_RIGHT_SHOULDER = 10, /**< RB. */
    FT_INPUT_BUTTON_DPAD_UP = 11,       /**< Croix, haut. */
    FT_INPUT_BUTTON_DPAD_DOWN = 12,     /**< Croix, bas. */
    FT_INPUT_BUTTON_DPAD_LEFT = 13,     /**< Croix, gauche. */
    FT_INPUT_BUTTON_DPAD_RIGHT = 14     /**< Croix, droite. */
} FtInputButton;

/** Axes de manette, mêmes valeurs que SDL_GamepadAxis. */
typedef enum FtInputAxis {
    FT_INPUT_AXIS_LEFT_X = 0,        /**< Stick gauche, horizontal. */
    FT_INPUT_AXIS_LEFT_Y = 1,        /**< Stick gauche, vertical. */
    FT_INPUT_AXIS_RIGHT_X = 2,       /**< Stick droit, horizontal. */
    FT_INPUT_AXIS_RIGHT_Y = 3,       /**< Stick droit, vertical. */
    FT_INPUT_AXIS_LEFT_TRIGGER = 4,  /**< Gâchette gauche. */
    FT_INPUT_AXIS_RIGHT_TRIGGER = 5  /**< Gâchette droite. */
} FtInputAxis;

/** Une commande d'un appareil : touche, bouton ou sens d'un axe. */
typedef struct FtInputControl {
    uint8_t kind; /**< FtInputControlKind. */
    uint8_t code; /**< Code de la touche, du bouton ou de l'axe. */
} FtInputControl;

union SDL_Event;

/**
 * @brief Prépare l'inventaire : les deux moitiés du clavier, et les manettes déjà branchées.
 */
void ft_input_devices_initialize(void);

/** Lecture de l'état d'une touche du clavier (FtKeyCode) : 1 enfoncée, 0 relâchée. */
typedef int (*FtInputKeyStateReader)(int key_code);

/**
 * @brief Donne la lecture des touches du clavier : celle du jeu, qui suit aussi les touches du
 *        harnais. Sans elle, le clavier ne donne rien.
 * @param reader Lecture des touches, ou NULL.
 */
void ft_input_devices_set_key_reader(FtInputKeyStateReader reader);

/**
 * @brief Suit les branchements et débranchements des manettes (usage interne de ft_window).
 * @param event Événement de SDL ; seuls SDL_EVENT_GAMEPAD_ADDED et _REMOVED sont lus.
 */
void ft_input_devices_handle_event(const union SDL_Event *event);

/**
 * @brief Note l'état de toutes les commandes (à chaque lecture du clavier par le jeu) et retient
 *        celles qui viennent d'être enfoncées jusqu'au prochain relevé (ft_input_devices_latch).
 */
void ft_input_devices_update(void);

/**
 * @brief Relevé des commandes enfoncées, une fois par image de l'écran qui les lit (panneaux des
 *        joueurs) : celles enfoncées depuis le relevé précédent deviennent « nouvelles »
 *        (ft_input_device_control_pressed, ft_input_device_capture, ft_input_device_any_pressed), quel
 *        que soit le nombre de lectures du clavier entre deux relevés.
 */
void ft_input_devices_latch(void);

/**
 * @brief Genre de l'appareil d'une place.
 * @param device Place (0 à FT_INPUT_DEVICE_MAX - 1).
 * @return Son genre ; FT_INPUT_DEVICE_KIND_NONE pour une place libre ou hors bornes.
 */
FtInputDeviceKind ft_input_device_kind(int device);

/**
 * @brief Dit si l'appareil d'une place est branché (le clavier l'est toujours).
 * @param device Place.
 * @return 1 si branché, 0 sinon.
 */
int ft_input_device_is_connected(int device);

/**
 * @brief Nom de l'appareil, pour les menus (« CLAVIER GAUCHE » est rendu par le jeu, pas ici) : le nom
 *        de la manette donné par SDL.
 * @param device Place.
 * @return Le nom, ou une chaîne vide pour le clavier et les places libres.
 */
const char *ft_input_device_name(int device);

/**
 * @brief Identité stable de l'appareil, gardée dans le fichier de réglages : « keyboard_left »,
 *        « keyboard_right », ou « gamepad:<GUID>:<rang> » (rang parmi les manettes du même modèle).
 * @param device Place.
 * @return L'identité, ou une chaîne vide pour une place libre.
 */
const char *ft_input_device_identity(int device);

/**
 * @brief Retrouve la place d'un appareil par son identité.
 * @param identity Identité (ft_input_device_identity).
 * @return Sa place, ou -1 si aucun appareil connu ne la porte.
 */
int ft_input_device_find(const char *identity);

/**
 * @brief Valeur d'une commande d'un appareil : 0 relâchée, 1 enfoncée à fond (les axes donnent les
 *        valeurs entre les deux). Une touche est lue sur tout le clavier, quelle que soit la moitié.
 * @param device Place.
 * @param control Commande.
 * @return Valeur de 0 à 1 ; 0 pour un appareil débranché ou une commande d'un autre genre.
 */
float ft_input_device_control_value(int device, FtInputControl control);

/**
 * @brief Dit si une commande d'un appareil est tenue (au-delà de la moitié de sa course pour un axe).
 * @param device Place.
 * @param control Commande.
 * @return 1 si tenue, 0 sinon.
 */
int ft_input_device_control_held(int device, FtInputControl control);

/**
 * @brief Dit si une commande d'un appareil vient d'être enfoncée (depuis l'image précédente).
 * @param device Place.
 * @param control Commande ; une touche se lit sur tout le clavier.
 * @return 1 si oui, 0 sinon.
 */
int ft_input_device_control_pressed(int device, FtInputControl control);

/**
 * @brief Commande nouvellement enfoncée d'un appareil depuis l'image précédente (saisie d'une touche
 *        dans la configuration d'un joueur). Pour une moitié du clavier, toute touche compte.
 * @param device Place.
 * @param control Reçoit la commande.
 * @return 1 si une commande a été enfoncée, 0 sinon.
 */
int ft_input_device_capture(int device, FtInputControl *control);

/**
 * @brief Dit si une commande de l'appareil vient d'être enfoncée : pour une moitié du clavier, une
 *        touche de sa moitié (rejoindre la partie).
 * @param device Place.
 * @return 1 si oui, 0 sinon.
 */
int ft_input_device_any_pressed(int device);

/**
 * @brief Place d'une manette branchée, d'après son numéro pour SDL.
 * @param instance Numéro de la manette pour SDL (SDL_JoystickID).
 * @return Sa place, ou -1 si aucune manette de l'inventaire ne le porte.
 */
int ft_input_device_of_gamepad_instance(uint32_t instance);

/**
 * @brief Moitié du clavier où se trouve une touche, pour rejoindre la partie.
 * @param key_code Code de la touche (FtKeyCode).
 * @return FT_INPUT_DEVICE_KEYBOARD_LEFT ou FT_INPUT_DEVICE_KEYBOARD_RIGHT.
 */
int ft_input_keyboard_half_of_key(int key_code);

/**
 * @brief Nom court et stable d'une commande, pour le fichier de réglages (« key:30 », « button:A »,
 *        « axis:LEFTX- »).
 * @param control Commande.
 * @param text Reçoit le nom.
 * @param size Taille de text.
 */
void ft_input_control_format(FtInputControl control, char *text, int size);

/**
 * @brief Relit une commande écrite par ft_input_control_format.
 * @param text Texte lu.
 * @param control Reçoit la commande.
 * @return 1 si le texte est reconnu, 0 sinon.
 */
int ft_input_control_parse(const char *text, FtInputControl *control);

/**
 * @brief Remplace les vraies manettes par des manettes simulées (harnais) : FT_INPUT_DEVICE_MAX - 2
 *        manettes toujours branchées, dont l'état vient de ft_input_devices_simulate.
 */
void ft_input_devices_use_simulation(void);

/** Source des commandes des manettes simulées : rend 0 quand aucune n'est due (harnais). */
typedef int (*FtInputSimulationSource)(int *gamepad, FtInputControl *control, float *value);

/**
 * @brief Donne la source des commandes des manettes simulées, lue à chaque ft_input_devices_update
 *        (harnais : les commandes « pad » du scénario dues à ce pas).
 * @param source Source, ou NULL.
 */
void ft_input_devices_set_simulation_source(FtInputSimulationSource source);

/**
 * @brief Change une commande d'une manette simulée (harnais).
 * @param gamepad Rang de la manette simulée (0 : première place des manettes).
 * @param control Bouton ou sens d'axe.
 * @param value Valeur, de 0 à 1.
 */
void ft_input_devices_simulate(int gamepad, FtInputControl control, float value);

#ifdef __cplusplus
}
#endif

#endif /* FT_INPUT_DEVICES_H */
