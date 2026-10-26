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

#ifdef __cplusplus
}
#endif

#endif
