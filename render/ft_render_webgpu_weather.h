/**
 * @file ft_render_webgpu_weather.h
 * @brief Météo ajoutée par le rendu 3D : pluie, orage, neige (docs/GRAPHICS_PLAN.md, étape 6).
 *
 * Un décor seulement : des gouttes ou des flocons tombent autour de la caméra de chaque vue de course,
 * cachés par le décor (tampon de profondeur de la scène), et la scène prend une teinte (assombrie sous
 * la pluie, blanchie sous la neige, éclairs de l'orage). Rien n'entre dans le jeu : ni sa simulation
 * ni ses tirages au hasard (le module a les siens), ni sa propre météo, qui reste celle du circuit.
 * Le mouvement suit le nombre d'images (60 par seconde), pour que le banc d'essai reste reproductible.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_WEATHER_H
#define FT_RENDER_WEBGPU_WEATHER_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de vues que la météo suit dans une image. */
#define FT_WEBGPU_WEATHER_MAX_VIEWS 4

/**
 * @brief Prépare le tracé des particules.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param frame_layout Disposition du groupe 0 du tracé 3D (liaison 0 : vues).
 * @param color_format Format de la surface.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_weather_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout,
                                    WGPUTextureFormat color_format);

/** @brief Libère le tracé des particules. */
void ft_render_webgpu_weather_destroy(void);

/**
 * @brief Prépare les particules d'une image : celles de chaque vue de course, autour de sa caméra.
 * @param weather Météo demandée (FT_RENDER_OPTION_WEATHER : 0 celle du jeu seule, 1 pluie, 2 orage,
 *        3 neige).
 * @param camera_positions Position de la caméra de chaque vue, dans le monde (x, y, z).
 * @param is_race_views Non nul pour une vue de course (les autres n'ont pas de météo).
 * @param view_count Nombre de vues (au plus FT_WEBGPU_WEATHER_MAX_VIEWS sont suivies).
 */
void ft_render_webgpu_weather_prepare(int weather, const double (*camera_positions)[3], const int *is_race_views,
                                      int view_count);

/**
 * @brief Teinte de la scène d'une vue pour l'image : multiplicateur de ses couleurs (rgb) et voile
 *        blanc ajouté (a) ; (1, 1, 1, 0) sans météo.
 * @param view_index Rang de la vue.
 * @param tint Reçoit les quatre composantes.
 */
void ft_render_webgpu_weather_tint(int view_index, float tint[4]);

/**
 * @brief Trace les particules d'une vue dans la passe de sa scène (après les faces mélangées).
 * @param pass Passe de la vue, groupe 0 et tampon de profondeur de la scène en place.
 * @param frame_group Groupe 0 du tracé 3D de l'image.
 * @param view_index Rang de la vue.
 */
void ft_render_webgpu_weather_draw(WGPURenderPassEncoder pass, WGPUBindGroup frame_group, int view_index);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_WEATHER_H */
