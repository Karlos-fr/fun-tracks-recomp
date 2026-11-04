/**
 * @file ft_window.c
 * @brief Fenêtre du jeu sur SDL3.
 *
 * Origine : FUN_WIN.EXE 0x00411FE0 (WinMain : classe de fenêtre et boucle des messages),
 * 0x00412210 (MainWindowProc), 0x00412470 (RequestMainWindowClose) et la création de la fenêtre
 * dans 0x0045B870 (InitializeDirectDrawDisplay).
 */
#include "platform/ft_window.h"
#include "platform/ft_window_icon.h"

#include "platform/ft_input.h"
#include "platform/ft_net.h"
#include "platform/input/ft_input_devices.h"

#include <SDL3/SDL.h>
/* Le jeu garde son point d'entrée : SDL_main.h sans remplacement de main. */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL_main.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

/** Fenêtre du jeu, ou NULL. */
static SDL_Window *s_window;
/** Non nul si la fenêtre courante couvre l'écran (mode plein écran). */
static int s_is_fullscreen;
/** Type de l'événement SDL propre à ft_window_request_close(). */
static Uint32 s_close_event_type;
/** Type de l'événement SDL d'activation (code 1 : active, 0 : inactive). */
static Uint32 s_activation_event_type;

#ifdef _WIN32
/** Procédure de fenêtre de SDL, appelée après la nôtre. */
static WNDPROC s_sdl_window_proc;

/**
 * @brief Procédure de fenêtre placée devant celle de SDL : relaie WM_ACTIVATEAPP. Le jeu de 1997 se mettait
 *        en pause sur WM_ACTIVATEAPP (MainWindowProc, 0x00412210) ; la recomp continue de tourner et s'en
 *        sert pour le pointeur de la souris. SDL ne signale le focus que pour la fenêtre au premier plan ;
 *        une fenêtre activée sans le premier plan (jeu lancé par un autre programme, comme le harnais) ne
 *        serait jamais active.
 * @param window Fenêtre.
 * @param message Message Windows.
 * @param wparam Premier paramètre du message.
 * @param lparam Second paramètre du message.
 * @return Le résultat de la procédure de SDL.
 */
static LRESULT CALLBACK activation_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (message == WM_ACTIVATEAPP) {
        SDL_Event activation;

        SDL_zero(activation);
        activation.type = s_activation_event_type;
        activation.user.code = wparam != 0;
        SDL_PushEvent(&activation);
    }
    return CallWindowProcW(s_sdl_window_proc, window, message, wparam, lparam);
}
#endif

/**
 * @brief Prépare SDL (vidéo) ; à appeler une fois au démarrage, avant toute autre fonction.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_window_initialize(void)
{
    /* Le jeu garde son propre point d'entrée (WinMain) : SDL n'y installe pas le sien. */
    SDL_SetMainReady();
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        /* Sans affichage (console sans pilote vidéo reconnu), dire pourquoi dans la sortie d'erreur. */
        SDL_Log("Video initialization failed: %s", SDL_GetError());
        return 0;
    }
    s_close_event_type = SDL_RegisterEvents(2);
    s_activation_event_type = s_close_event_type + 1;
    return s_close_event_type != 0;
}

/** @brief Libère SDL vidéo ; la fenêtre doit être détruite avant. */
void ft_window_shutdown(void)
{
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

/**
 * @brief Crée la fenêtre du jeu, encore cachée (ft_window_show() la montre).
 * @param title Titre de la fenêtre.
 * @param is_fullscreen Non nul : fenêtre sans bord couvrant l'écran, qui garde sa résolution
 *        (ft_render agrandit l'image) ; nul : fenêtre décorée dont la zone cliente fait client_width × client_height,
 *        placée en haut à gauche de la zone de travail, comme en 1997.
 * @param client_width Largeur de la zone cliente en mode fenêtré (640 dans le jeu).
 * @param client_height Hauteur de la zone cliente en mode fenêtré (480 dans le jeu).
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_window_create(const char *title, int is_fullscreen, int client_width, int client_height)
{
    SDL_DisplayID display;
    SDL_Rect bounds;

    display = SDL_GetPrimaryDisplay();
    /* Outil de mesure : FT_WINDOW_SIZE=1280x720 ouvre une fenêtre de cette taille (écran large),
     * jamais le plein écran. */
    if (SDL_getenv("FT_WINDOW_SIZE") != NULL) {
        is_fullscreen = 0;
    }
#ifdef SDL_PLATFORM_ANDROID
    /* Android : toujours sur tout l'écran. */
    is_fullscreen = 1;
#endif
    s_is_fullscreen = is_fullscreen;
    if (is_fullscreen) {
        /* Fenêtre sans bord sur tout l'écran (WS_POPUP en 1997) ; l'écran garde sa résolution,
         * ft_render agrandit l'image du jeu (DirectDraw changeait le mode de l'écran). */
        if (!SDL_GetDisplayBounds(display, &bounds)) {
            SDL_Log("Screen size unavailable: %s", SDL_GetError());
            return 0;
        }
        s_window = SDL_CreateWindow(title, bounds.w, bounds.h, SDL_WINDOW_HIDDEN | SDL_WINDOW_BORDERLESS);
        if (s_window == NULL) {
            SDL_Log("Window creation failed: %s", SDL_GetError());
            return 0;
        }
        SDL_SetWindowPosition(s_window, bounds.x, bounds.y);
#ifdef SDL_PLATFORM_ANDROID
        /* Mode immersif : les barres d'état et de navigation d'Android sont cachées. */
        SDL_SetWindowFullscreen(s_window, true);
#endif
    } else {
        const char *size = SDL_getenv("FT_WINDOW_SIZE");
        int width = 0;
        int height = 0;

        if (size != NULL && SDL_sscanf(size, "%dx%d", &width, &height) == 2 && width > 0 && height > 0) {
            client_width = width;
            client_height = height;
        }
        /* Zone cliente de la taille demandée, centrée sur l'écran. SDL place la zone cliente, pas le
         * cadre : collée en haut à gauche de la zone de travail (comme en 1997), la barre de titre
         * sortait de l'écran (ni déplacement, ni réduction, ni agrandissement). Redimensionnable :
         * l'image suit la taille de la fenêtre. */
        s_window = SDL_CreateWindow(title, client_width, client_height, SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE);
        if (s_window == NULL) {
            SDL_Log("Window creation failed: %s", SDL_GetError());
            return 0;
        }
        SDL_SetWindowPosition(s_window, SDL_WINDOWPOS_CENTERED_DISPLAY(display), SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    }
    ft_window_icon_apply(s_window);
#ifdef _WIN32
    s_sdl_window_proc = (WNDPROC)SetWindowLongPtrW(
        (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(s_window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL),
        GWLP_WNDPROC,
        (LONG_PTR)activation_window_proc);
#endif
    return 1;
}

/** @brief Montre la fenêtre et lui donne le clavier. */
void ft_window_show(void)
{
    if (s_window != NULL) {
        SDL_ShowWindow(s_window);
        SDL_RaiseWindow(s_window);
    }
}

/** @brief Détruit la fenêtre (sans effet s'il n'y en a pas). */
void ft_window_destroy(void)
{
    if (s_window != NULL) {
        SDL_DestroyWindow(s_window);
        s_window = NULL;
    }
}

/** @brief Passe la fenêtre en plein écran ou en fenêtre (voir ft_window.h). */
int ft_window_set_fullscreen(int is_fullscreen, int client_width, int client_height)
{
    SDL_DisplayID display = SDL_GetDisplayForWindow(s_window);
    SDL_Rect bounds;

    if (s_window == NULL) {
        return 0;
    }
    s_is_fullscreen = is_fullscreen;
    if (is_fullscreen) {
        /* Comme à la création : sans bord, sur tout l'écran, qui garde sa résolution. */
        SDL_SetWindowResizable(s_window, false);
        SDL_SetWindowBordered(s_window, false);
        if (SDL_GetDisplayBounds(display, &bounds)) {
            SDL_SetWindowSize(s_window, bounds.w, bounds.h);
            SDL_SetWindowPosition(s_window, bounds.x, bounds.y);
        }
    } else {
        SDL_SetWindowBordered(s_window, true);
        SDL_SetWindowResizable(s_window, true);
        SDL_SetWindowSize(s_window, client_width, client_height);
        SDL_SetWindowPosition(s_window, SDL_WINDOWPOS_CENTERED_DISPLAY(display), SDL_WINDOWPOS_CENTERED_DISPLAY(display));
    }
    SDL_SyncWindow(s_window);
    return 1;
}

/** @brief Fenêtre SDL du jeu (voir ft_window.h). */
struct SDL_Window *ft_window_sdl_window(void)
{
    return s_window;
}

/**
 * @brief Zone cliente en coordonnées d'écran : gauche, haut, droite, bas.
 * @param rectangle Reçoit les quatre bornes ; en plein écran, l'écran entier.
 */
void ft_window_get_client_rect(long rectangle[4])
{
    SDL_Rect bounds;
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;

    if (s_is_fullscreen) {
        /* Plein écran : l'écran entier, comme GetSystemMetrics en 1997. */
        if (SDL_GetDisplayBounds(SDL_GetPrimaryDisplay(), &bounds)) {
            x = bounds.x;
            y = bounds.y;
            width = bounds.w;
            height = bounds.h;
        }
    } else if (s_window != NULL) {
        SDL_GetWindowPosition(s_window, &x, &y);
        SDL_GetWindowSize(s_window, &width, &height);
    }
    rectangle[0] = x;
    rectangle[1] = y;
    rectangle[2] = x + width;
    rectangle[3] = y + height;
}

/**
 * @brief Montre ou cache le pointeur de la souris au-dessus de la fenêtre.
 * @param is_visible Non nul pour le montrer (mode fenêtré), nul pour le cacher (plein écran).
 */
void ft_window_set_cursor_visible(int is_visible)
{
    if (is_visible) {
        SDL_ShowCursor();
    } else {
        SDL_HideCursor();
    }
}

/** @brief Ouvre ou ferme la saisie de texte (voir ft_window.h). */
void ft_window_set_text_input(int is_enabled)
{
    if (s_window == NULL) {
        return;
    }
    if (is_enabled) {
        SDL_StartTextInput(s_window);
    } else {
        SDL_StopTextInput(s_window);
    }
}

/**
 * @brief Traduit un événement SDL en événement de fenêtre du jeu.
 * @param source Événement SDL.
 * @param event Reçoit l'événement du jeu.
 * @return 1 si l'événement concerne le jeu (event rempli), 0 sinon.
 */
static int translate_event(const SDL_Event *source, FtWindowEvent *event)
{
    event->kind = FT_WINDOW_EVENT_NONE;
    if (source->type == s_close_event_type) {
        event->kind = FT_WINDOW_EVENT_CLOSE;
        return 1;
    }
    if (source->type == s_activation_event_type) {
        event->kind = source->user.code ? FT_WINDOW_EVENT_ACTIVATED : FT_WINDOW_EVENT_DEACTIVATED;
        return 1;
    }
    switch (source->type) {
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        event->kind = FT_WINDOW_EVENT_CLOSE;
        return 1;
#ifndef _WIN32
    /* Hors Windows, l'activité suit le focus de SDL. */
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        event->kind = FT_WINDOW_EVENT_ACTIVATED;
        return 1;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        event->kind = FT_WINDOW_EVENT_DEACTIVATED;
        return 1;
#endif
    case SDL_EVENT_WINDOW_MOVED:
    case SDL_EVENT_WINDOW_RESIZED:
        event->kind = FT_WINDOW_EVENT_MOVED;
        return 1;
    case SDL_EVENT_GAMEPAD_ADDED:
    case SDL_EVENT_GAMEPAD_REMOVED:
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    case SDL_EVENT_GAMEPAD_BUTTON_UP:
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        /* Manettes : inventaire des appareils de jeu (branchements), et touches des menus (ft_input). */
        ft_input_devices_handle_event(source);
        ft_input_handle_gamepad_event(source);
        return 0;
    case SDL_EVENT_KEY_DOWN:
        /* Les touches vont à ft_input ; les répétitions automatiques sont refaites par le jeu. */
        if (!source->key.repeat) {
            ft_input_queue_keyboard_event((int)source->key.scancode, 1,
                                          (unsigned int)(source->key.timestamp / SDL_NS_PER_MS));
        }
        return 0;
    case SDL_EVENT_TEXT_INPUT:
        ft_input_queue_text(source->text.text);
        return 0;
    case SDL_EVENT_KEY_UP:
        ft_input_queue_keyboard_event((int)source->key.scancode, 0,
                                      (unsigned int)(source->key.timestamp / SDL_NS_PER_MS));
        /* Alt+Entrée (WM_SYSKEYUP de la touche Entrée en 1997). */
        if (source->key.key == SDLK_RETURN && (source->key.mod & SDL_KMOD_ALT) != 0) {
            event->kind = FT_WINDOW_EVENT_TOGGLE_FULLSCREEN;
            return 1;
        }
        /* F11, que le jeu n'emploie pas : bascule du moteur d'affichage (recomp). */
        if (source->key.scancode == SDL_SCANCODE_F11) {
            event->kind = FT_WINDOW_EVENT_TOGGLE_RENDER_MODE;
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

/**
 * @brief Prend le prochain événement de fenêtre sans attendre.
 * @param event Reçoit l'événement.
 * @return 1 si un événement a été rendu, 0 si la file est vide.
 * @note Traite aussi les autres événements de SDL (clavier, manettes) pour ft_input.
 */
int ft_window_poll_event(FtWindowEvent *event)
{
    SDL_Event source;

    while (SDL_PollEvent(&source)) {
        if (translate_event(&source, event)) {
            return 1;
        }
    }
    /* Le réseau tourne aussi à chaque image : connexions et messages arrivés. */
    ft_net_service();
    event->kind = FT_WINDOW_EVENT_NONE;
    return 0;
}

/** @brief Demande la fermeture : un FT_WINDOW_EVENT_CLOSE suivra (PostMessage WM_CLOSE en 1997). */
void ft_window_request_close(void)
{
    SDL_Event close_event;

    SDL_zero(close_event);
    close_event.type = s_close_event_type;
    SDL_PushEvent(&close_event);
}
