/**
 * @file ft_render_webgpu.h
 * @brief Données globales définies par ft_render_webgpu.c.
 */
#ifndef FT_RENDER_FT_RENDER_WEBGPU_H
#define FT_RENDER_FT_RENDER_WEBGPU_H

#include "game/base_types.h"
#include "render/ft_render_engine.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Moteur WebGPU (wgpu-native : Direct3D 12, Vulkan ou Metal). */
extern const FtRenderEngine g_render_engine_webgpu;

/**
 * @brief Choisit le dorsal de la carte graphique du prochain create (avant ft_render_create).
 * @param engine_kind FT_RENDER_ENGINE_DIRECT3D, FT_RENDER_ENGINE_VULKAN ou FT_RENDER_ENGINE_METAL
 *        (ft_render.h).
 */
void ft_render_webgpu_set_backend(int engine_kind);

/**
 * @brief Source des captures d'écran (harnais) : sans FT_RENDER_SCREENSHOT_EVERY, seules les images
 *        qu'elle demande sont capturées dans FT_RENDER_SCREENSHOT, avec l'heure de son horloge.
 * @param is_capture_frame Dit si l'image en cours est à capturer, ou NULL.
 * @param clock_ms Horloge notée dans frames.txt, ou NULL.
 */
void ft_render_webgpu_set_capture_source(int (*is_capture_frame)(void), long (*clock_ms)(void));

#ifdef __cplusplus
}
#endif

#endif
