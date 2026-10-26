/**
 * @file ft_window_icon.h
 * @brief Icône de la fenêtre : l'icône du jeu d'origine, intégrée au programme (usage interne de
 * ft_window).
 */
#ifndef FT_WINDOW_ICON_H
#define FT_WINDOW_ICON_H

struct SDL_Window;

/**
 * @brief Donne à la fenêtre l'icône du jeu, sa plus grande image (sans effet sans FT_ICON_FILE).
 * @param window Fenêtre de SDL.
 */
void ft_window_icon_apply(struct SDL_Window *window);

#endif /* FT_WINDOW_ICON_H */
