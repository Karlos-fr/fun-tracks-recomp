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

/** Moteur WebGPU (wgpu-native : Direct3D 12 sous Windows). */
extern const FtRenderEngine g_render_engine_webgpu;

#ifdef __cplusplus
}
#endif

#endif
