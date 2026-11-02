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

/** Étape de la préparation du moteur sur un autre fil (docs/FAST_START_PLAN.md). */
typedef enum FtRenderWebgpuPrepare {
    FT_RENDER_WEBGPU_PREPARE_NONE,    /**< Aucune préparation. */
    FT_RENDER_WEBGPU_PREPARE_RUNNING, /**< En cours. */
    FT_RENDER_WEBGPU_PREPARE_READY,   /**< Finie : la création du moteur la reprend. */
    FT_RENDER_WEBGPU_PREPARE_FAILED   /**< Manquée (carte, périphérique ou shaders). */
} FtRenderWebgpuPrepare;

/**
 * @brief Commence à préparer le moteur 3D sur un autre fil, pour la fenêtre du jeu, pendant qu'un
 *        autre moteur s'en sert : la surface n'est configurée qu'à la première image. La création du
 *        moteur (g_render_engine_webgpu.create, même fenêtre) reprend ensuite la préparation.
 * @param window Fenêtre du jeu.
 * @param is_vsync_enabled Non nul : présentation calée sur le balayage.
 * @return 1 si la préparation est lancée, 0 sinon.
 */
int ft_render_webgpu_begin_prepare(struct SDL_Window *window, int is_vsync_enabled);

/**
 * @brief Étape de la préparation du moteur.
 * @param percent Reçoit l'avancement, de 0 à 100 ; peut être NULL.
 * @return Un FtRenderWebgpuPrepare.
 */
FtRenderWebgpuPrepare ft_render_webgpu_prepare_state(int *percent);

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
