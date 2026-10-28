/**
 * @file ft_render_webgpu_sharpen.h
 * @brief Netteté de la scène 3D, à la manière de CAS (contraste adaptatif), docs/GRAPHICS_PLAN.md,
 * étape 3.
 *
 * Quand la netteté est demandée, l'image du jeu et la scène 3D sont tracées dans une texture
 * intermédiaire ; une passe la recopie sur la surface en renforçant chaque pixel d'après ses quatre
 * voisins, d'autant moins que le contraste local est déjà fort (pas de halo). L'interface, posée
 * ensuite, n'est pas touchée.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_SHARPEN_H
#define FT_RENDER_WEBGPU_SHARPEN_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prépare la passe de netteté.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param format Format de la surface (et de la texture intermédiaire).
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_sharpen_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format);

/** @brief Libère la passe de netteté et sa texture intermédiaire. */
void ft_render_webgpu_sharpen_destroy(void);

/**
 * @brief Texture intermédiaire où tracer l'image du jeu et la scène, à la taille de la surface.
 * @param width Largeur de la surface en pixels.
 * @param height Hauteur de la surface en pixels.
 * @return Vue de la texture (gardée par le module), ou NULL si elle ne peut être créée.
 */
WGPUTextureView ft_render_webgpu_sharpen_target(int width, int height);

/**
 * @brief Recopie la texture intermédiaire sur la surface en renforçant la netteté.
 * @param encoder Encodeur de commandes de l'image.
 * @param surface_view Image de la surface, entièrement réécrite.
 * @param strength Force, de 0 (recopie seule) à 1.
 */
void ft_render_webgpu_sharpen_apply(WGPUCommandEncoder encoder, WGPUTextureView surface_view, float strength);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_SHARPEN_H */
