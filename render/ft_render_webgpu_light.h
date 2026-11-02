/**
 * @file ft_render_webgpu_light.h
 * @brief Lumière sur l'image de la scène 3D : halo, rayons du soleil et recoins assombris
 *        (docs/ATMOSPHERE_PLAN.md, étapes 3, 6 et 7).
 *
 * Passes sur l'image de la scène, avant l'anticrénelage et l'interface, à mi-résolution puis mêlées
 * à l'image :
 * - halo : ce qui est presque blanc (soleil sur l'eau, phares, ciel près du soleil) déborde en flou
 *   autour (seuil, flou horizontal puis vertical) ;
 * - rayons : depuis la place du soleil à l'écran, chaque pixel compte le ciel visible sur le chemin
 *   vers le soleil (cible des positions : pas de surface) ; décor et voitures y découpent des rayons ;
 * - recoins : d'après les positions des pixels voisins, la part de surfaces qui dominent chaque point
 *   (occlusion ambiante en espace écran) l'assombrit.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_LIGHT_H
#define FT_RENDER_WEBGPU_LIGHT_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prépare les passes de lumière sur l'image.
 * @param device Appareil WebGPU.
 * @param queue File de commandes.
 * @param format Format des textures de la chaîne des passes sur l'image.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_light_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format);

/** @brief Libère les passes de lumière sur l'image. */
void ft_render_webgpu_light_destroy(void);

/**
 * @brief Dit si une passe de lumière est demandée (halo, rayons ou recoins).
 * @return Non nul si l'image de la scène doit passer par ft_render_webgpu_light_draw.
 */
int ft_render_webgpu_light_is_enabled(void);

/**
 * @brief Dit si les passes demandées lisent la cible des positions du tracé 3D (rayons, recoins).
 * @return Non nul si la scène doit écrire ses positions.
 */
int ft_render_webgpu_light_needs_positions(void);

/**
 * @brief Trace l'image avec son halo, ses rayons et ses recoins assombris.
 * @param encoder Encodeur de commandes de l'image.
 * @param scene_view Image de la scène, lue.
 * @param target_view Image écrite, entièrement réécrite (même taille).
 * @param width Largeur des images en pixels.
 * @param height Hauteur des images en pixels.
 * @return 1 si l'image a été écrite, 0 sinon (rien n'est écrit).
 */
int ft_render_webgpu_light_draw(WGPUCommandEncoder encoder, WGPUTextureView scene_view, WGPUTextureView target_view,
                                int width, int height);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_LIGHT_H */
