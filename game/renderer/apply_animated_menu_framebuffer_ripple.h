/**
 * @file apply_animated_menu_framebuffer_ripple.h
 * @brief Textes temporaires et ondulation animée de l'image des menus.
 */
#ifndef FUNTRACKS_RENDERER_APPLY_ANIMATED_MENU_FRAMEBUFFER_RIPPLE_H
#define FUNTRACKS_RENDERER_APPLY_ANIMATED_MENU_FRAMEBUFFER_RIPPLE_H

#include "game/renderer/display_menu_runtime.h"

/** Décompte les textes temporaires actifs et les dessine sur des lignes de
 *  16 pixels. */
void ft_gfx_draw_timed_text_messages(void);
/**
 * @brief Fait onduler l'image des menus : les pixels passent par une bande elliptique animée.
 * @param radius Rayon de la bande.
 */
void ft_gfx_apply_animated_menu_framebuffer_ripple(double radius);

#endif /* FUNTRACKS_RENDERER_APPLY_ANIMATED_MENU_FRAMEBUFFER_RIPPLE_H */
