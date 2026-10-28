/**
 * @file ft_render_webgpu_lens.h
 * @brief Gouttes et flocons sur l'objectif de la caméra (docs/GRAPHICS_PLAN.md, étape 10).
 *
 * Avec la pluie, l'orage ou la neige ajoutés (étape 6) et le réglage GOUTTES, des gouttes frappent
 * l'objectif de chaque vue de course, d'autant plus vite que la caméra avance. Chaque goutte est une
 * petite lentille : elle montre la scène renversée, réduite et floue, avec un bord sombre et un reflet.
 * Les grosses gouttes glissent vers le bas en s'étirant, avalent celles qu'elles touchent et laissent
 * une traînée de petites gouttes ; les autres sèchent peu à peu. Sous la neige, les flocons se posent,
 * restent blancs un moment, puis fondent en gouttes. Tout est posé sur l'image de la scène, sous
 * l'interface. Rien n'entre dans le jeu : le module a ses propres tirages au hasard et son horloge est
 * le nombre d'images (le banc d'essai reste reproductible).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_LENS_H
#define FT_RENDER_WEBGPU_LENS_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Nombre de vues suivies (écran partagé : deux vues de course). */
#define FT_WEBGPU_LENS_MAX_VIEWS 2

/**
 * @brief Prépare le tracé des gouttes.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param format Format de la surface.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_lens_create(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat format);

/** @brief Libère le tracé des gouttes. */
void ft_render_webgpu_lens_destroy(void);

/**
 * @brief Dit si les gouttes sont demandées : réglage GOUTTES en service (il demande une météo ajoutée).
 * @return Non nul si l'image de la scène doit passer par la texture intermédiaire pour les gouttes.
 */
int ft_render_webgpu_lens_is_enabled(void);

/**
 * @brief Avance les gouttes d'une image et les envoie à la carte graphique.
 * @param weather Météo ajoutée (FT_RENDER_OPTION_WEATHER : 0 aucune, 1 pluie, 2 orage, 3 neige).
 * @param viewports Rectangle de chaque vue sur la surface, en pixels (gauche, haut, largeur, hauteur).
 * @param camera_positions Position de la caméra de chaque vue, dans le monde (sa vitesse en vient).
 * @param is_race_views Non nul pour une vue de course tracée en 3D (les autres n'ont pas de gouttes).
 * @param view_count Nombre de vues (au plus FT_WEBGPU_LENS_MAX_VIEWS sont suivies).
 */
void ft_render_webgpu_lens_prepare(int weather, const float (*viewports)[4], const double (*camera_positions)[3],
                                   const int *is_race_views, int view_count);

/**
 * @brief Pose les gouttes de l'image sur la surface.
 * @param encoder Encodeur de commandes de l'image.
 * @param surface_view Image de la surface (son contenu est gardé).
 * @param scene_view Image de la scène vue à travers les gouttes (texture intermédiaire), ou NULL.
 * @param surface_width Largeur de la surface en pixels.
 * @param surface_height Hauteur de la surface en pixels.
 */
void ft_render_webgpu_lens_draw(WGPUCommandEncoder encoder, WGPUTextureView surface_view, WGPUTextureView scene_view,
                                int surface_width, int surface_height);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_LENS_H */
