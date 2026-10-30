/**
 * @file ft_window.h
 * @brief Fenêtre du jeu et ses événements (fermeture, activation, déplacement, plein écran).
 *
 * Remplace RegisterClassA, CreateWindowExA, la boucle PeekMessage/GetMessage et la procédure de
 * fenêtre de 1997 (WinMain 0x00411FE0, MainWindowProc 0x00412210, création de la fenêtre dans
 * InitializeDirectDrawDisplay 0x0045B870). ft_render y présente l'image du jeu.
 */
#ifndef FT_WINDOW_H
#define FT_WINDOW_H

#ifdef __cplusplus
extern "C" {
#endif

/** Genre d'un événement de fenêtre rendu au jeu. */
typedef enum FtWindowEventKind {
    FT_WINDOW_EVENT_NONE = 0,
    FT_WINDOW_EVENT_CLOSE,             /**< Fermeture demandée (bouton, Alt+F4, ft_window_request_close). */
    FT_WINDOW_EVENT_ACTIVATED,         /**< La fenêtre devient active (WM_ACTIVATEAPP vrai en 1997). */
    FT_WINDOW_EVENT_DEACTIVATED,       /**< La fenêtre perd l'activité : le jeu se met en pause. */
    FT_WINDOW_EVENT_MOVED,             /**< Position ou taille changée : relire ft_window_get_client_rect(). */
    FT_WINDOW_EVENT_TOGGLE_FULLSCREEN, /**< Alt+Entrée : basculer plein écran / fenêtre. */
    FT_WINDOW_EVENT_TOGGLE_RENDER_MODE /**< F11 (touche libre du jeu) : passer du moteur 3D au logiciel, ou l'inverse. */
} FtWindowEventKind;

/** Événement de fenêtre. */
typedef struct FtWindowEvent {
    FtWindowEventKind kind; /**< Genre de l'événement. */
} FtWindowEvent;

/**
 * @brief Prépare SDL (vidéo) ; à appeler une fois au démarrage, avant toute autre fonction.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_window_initialize(void);

/** @brief Libère SDL vidéo ; la fenêtre doit être détruite avant. */
void ft_window_shutdown(void);

/**
 * @brief Crée la fenêtre du jeu, encore cachée (ft_window_show() la montre).
 * @param title Titre de la fenêtre.
 * @param is_fullscreen Non nul : fenêtre sans bord couvrant l'écran, qui garde sa résolution
 *        (ft_render agrandit l'image) ; nul : fenêtre décorée et redimensionnable dont la zone cliente
 *        fait client_width × client_height, centrée sur l'écran.
 * @param client_width Largeur de la zone cliente en mode fenêtré (640 dans le jeu).
 * @param client_height Hauteur de la zone cliente en mode fenêtré (480 dans le jeu).
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_window_create(const char *title, int is_fullscreen, int client_width, int client_height);

/** @brief Montre la fenêtre et lui donne le clavier. */
void ft_window_show(void);

/** @brief Détruit la fenêtre (sans effet s'il n'y en a pas). */
void ft_window_destroy(void);

/**
 * @brief Passe la fenêtre existante en plein écran ou en fenêtre (Alt+Entrée), sans la refaire : le
 *        moteur de rendu garde tout et suit la nouvelle taille.
 * @param is_fullscreen Non nul : sans bord, sur tout l'écran ; nul : décorée, de la zone cliente
 *        donnée, centrée.
 * @param client_width Largeur de la zone cliente en mode fenêtré.
 * @param client_height Hauteur de la zone cliente en mode fenêtré.
 * @return 1 si la fenêtre a changé de mode, 0 s'il n'y a pas de fenêtre.
 */
int ft_window_set_fullscreen(int is_fullscreen, int client_width, int client_height);

/**
 * @brief Fenêtre de SDL, pour les moteurs de rendu bâtis sur SDL (ft_render).
 * @return La fenêtre, ou NULL s'il n'y en a pas.
 */
struct SDL_Window *ft_window_sdl_window(void);

/**
 * @brief Zone cliente en coordonnées d'écran : gauche, haut, droite, bas.
 * @param rectangle Reçoit les quatre bornes ; en plein écran, l'écran entier.
 */
void ft_window_get_client_rect(long rectangle[4]);

/**
 * @brief Montre ou cache le pointeur de la souris au-dessus de la fenêtre.
 * @param is_visible Non nul pour le montrer (mode fenêtré), nul pour le cacher (plein écran).
 */
void ft_window_set_cursor_visible(int is_visible);

/**
 * @brief Ouvre ou ferme la saisie de texte (ft_input_read_text) : sous Android, le clavier de
 *        l'écran se montre tant qu'elle est ouverte.
 * @param is_enabled Non nul pour l'ouvrir.
 */
void ft_window_set_text_input(int is_enabled);

/**
 * @brief Prend le prochain événement de fenêtre sans attendre.
 * @param event Reçoit l'événement.
 * @return 1 si un événement a été rendu, 0 si la file est vide.
 * @note Traite aussi les autres événements de SDL (clavier, manettes) pour ft_input.
 */
int ft_window_poll_event(FtWindowEvent *event);

/** @brief Demande la fermeture : un FT_WINDOW_EVENT_CLOSE suivra (PostMessage WM_CLOSE en 1997). */
void ft_window_request_close(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_WINDOW_H */
