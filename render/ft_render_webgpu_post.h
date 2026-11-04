/**
 * @file ft_render_webgpu_post.h
 * @brief Passes sur l'image de la scène 3D : anticrénelage (FXAA ou MSAA 4×), netteté à la manière
 * de CAS (contraste adaptatif), docs/GRAPHICS_PLAN.md, étapes 3 et 9, et reflets du décor sur le sol
 * mouillé, docs/MATERIALS_PLAN.md, étape 3.
 *
 * Quand l'une d'elles est demandée, l'image du jeu et la scène 3D sont tracées dans une texture
 * intermédiaire à la taille de la surface. En MSAA, la scène est tracée dans une texture à quatre
 * échantillons par pixel, qui reçoit d'abord l'image du jeu et se ramène ensuite dans la texture
 * intermédiaire. Celle-ci est enfin recopiée sur la surface : lissée par FXAA si demandé (bords des
 * faces repérés au contraste), puis renforcée par la netteté, chaque pixel d'après ses quatre voisins,
 * d'autant moins que le contraste local est déjà fort (pas de halo). L'interface, posée ensuite, n'est
 * pas touchée.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_POST_H
#define FT_RENDER_WEBGPU_POST_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre d'échantillons par pixel de l'anticrénelage MSAA. */
#define FT_RENDER_WEBGPU_POST_SAMPLES 4

/**
 * @brief Prépare les passes sur l'image de la scène.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param format Format de la surface (et des textures intermédiaires).
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_post_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format);

/** @brief Libère les passes sur l'image de la scène et leurs textures intermédiaires. */
void ft_render_webgpu_post_destroy(void);

/**
 * @brief Texture intermédiaire où tracer l'image du jeu et la scène, à la taille de la surface.
 * @param width Largeur de la surface en pixels.
 * @param height Hauteur de la surface en pixels.
 * @return Vue de la texture (gardée par le module), ou NULL si elle ne peut être créée.
 */
WGPUTextureView ft_render_webgpu_post_target(int width, int height);

/**
 * @brief Texture à quatre échantillons par pixel où tracer la scène (MSAA), remplie de l'image déjà
 *        posée dans la texture intermédiaire (ft_render_webgpu_post_target, appelée avant).
 * @param encoder Encodeur de commandes de l'image.
 * @return Vue de la texture (gardée par le module), ou NULL si elle ne peut être créée.
 */
WGPUTextureView ft_render_webgpu_post_multisampled(WGPUCommandEncoder encoder);

/**
 * @brief Prépare le tracé anticrénelé des aperçus des voitures des menus, posés sur l'interface : une
 *        texture à quatre échantillons vidée (transparente) où les tracer, ramenée dans une texture
 *        transparente autour d'eux (ft_render_webgpu_post_target appelée avant).
 * @param encoder Encodeur de commandes de l'image.
 * @param resolve_view Reçoit la texture où ramener les quatre échantillons.
 * @return Vue de la texture à quatre échantillons, ou NULL (aperçus tracés sans anticrénelage).
 */
WGPUTextureView ft_render_webgpu_post_overlay_begin(WGPUCommandEncoder encoder, WGPUTextureView *resolve_view);

/**
 * @brief Pose sur l'image les aperçus tracés depuis ft_render_webgpu_post_overlay_begin, leurs bords
 *        adoucis (alpha prémultiplié).
 * @param encoder Encodeur de commandes de l'image.
 * @param surface_view Image de la surface (son contenu est gardé).
 */
void ft_render_webgpu_post_overlay_end(WGPUCommandEncoder encoder, WGPUTextureView surface_view);

/**
 * @brief Recopie la texture intermédiaire sur la surface, lissée puis renforcée selon les réglages.
 * @param encoder Encodeur de commandes de l'image.
 * @param surface_view Image de la surface, entièrement réécrite.
 * @param is_fxaa Non nul pour lisser les bords des faces (FXAA).
 * @param sharpness Force de la netteté, de 0 (aucune) à 1.
 * @param is_reflecting Reflets du décor sur le sol mouillé et l'eau, marqués par la scène dans l'alpha
 *        de l'image : 0 aucun, 1 traînées des lumières (docs/MATERIALS_PLAN.md, étape 3), 2 reflets
 *        en espace écran (docs/SSR_PLAN.md).
 * @param is_16bit Non nul pour réduire l'image à 16 bits tramés, comme une carte Voodoo
 *        (docs/3DFX_PLAN.md).
 */
void ft_render_webgpu_post_apply(WGPUCommandEncoder encoder, WGPUTextureView surface_view, int is_fxaa,
                                 float sharpness, int is_reflecting, int is_16bit);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_POST_H */
