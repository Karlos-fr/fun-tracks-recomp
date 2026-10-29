/**
 * @file ft_render_webgpu_ssr.h
 * @brief Reflets en espace écran sur la route mouillée et l'eau (docs/SSR_PLAN.md).
 *
 * Pour chaque pixel mouillé (marqué dans l'alpha de l'image par la scène), on part de sa position par
 * rapport à la caméra (cible des positions du tracé 3D), on suit le rayon réfléchi par le film d'eau,
 * à plat, en le reprojetant pas à pas dans la fenêtre de sa vue ; au premier passage derrière le décor
 * tracé, affiné par dichotomie, la couleur de l'image à cet endroit est le reflet. Sur l'asphalte, des
 * rayons en éventail l'étalent en traînée, puis une passe de mélange le floute en hauteur ; dans les
 * flaques et sur l'eau, il reste net.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_SSR_H
#define FT_RENDER_WEBGPU_SSR_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prépare la passe des reflets en espace écran.
 * @param device Appareil WebGPU.
 * @param queue File de commandes.
 * @param format Format des textures de la chaîne des passes sur l'image.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_ssr_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format);

/** @brief Libère la passe des reflets en espace écran. */
void ft_render_webgpu_ssr_destroy(void);

/**
 * @brief Trace l'image avec ses reflets en espace écran.
 * @param encoder Encodeur de commandes de l'image.
 * @param scene_view Image de la scène (alpha : sol mouillé et eau), lue.
 * @param target_view Image écrite, entièrement réécrite (même taille).
 * @param width Largeur des images en pixels.
 * @param height Hauteur des images en pixels.
 * @return 1 si la passe a été tracée, 0 si la cible des positions manque (rien n'est écrit).
 */
int ft_render_webgpu_ssr_draw(WGPUCommandEncoder encoder, WGPUTextureView scene_view, WGPUTextureView target_view,
                              int width, int height);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_SSR_H */
