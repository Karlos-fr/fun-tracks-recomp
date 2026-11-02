/**
 * @file ft_render_sdl.h
 * @brief Données globales définies par ft_render_sdl.c.
 */
#ifndef FT_RENDER_FT_RENDER_SDL_H
#define FT_RENDER_FT_RENDER_SDL_H

#include "game/base_types.h"
#include "render/ft_render_engine.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Moteur SDL_Renderer (Direct3D 11 sous Windows, choisi par SDL). */
extern const FtRenderEngine g_render_engine_sdl;

/**
 * @brief Pose une image par-dessus celle du jeu, dans l'affichage 4:3 de 640 × 480 (centrée, en bas),
 *        jusqu'au prochain appel : barre de préparation du moteur 3D (docs/FAST_START_PLAN.md).
 * @param pixels Image (0xAARRGGBB, alpha non prémultiplié), ligne après ligne ; NULL : plus d'image.
 * @param width Largeur en pixels de l'affichage.
 * @param height Hauteur en pixels de l'affichage.
 */
void ft_render_sdl_set_widget(const uint32_t *pixels, int width, int height);

#ifdef __cplusplus
}
#endif

#endif
