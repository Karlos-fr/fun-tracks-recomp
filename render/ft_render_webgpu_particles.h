/**
 * @file ft_render_webgpu_particles.h
 * @brief Particules du rendu 3D : météo ajoutée (pluie, orage, neige, docs/GRAPHICS_PLAN.md, étape 6)
 * et halos des lumières (phares, feux, lampadaires, étape 8).
 *
 * Un décor seulement : des gouttes ou des flocons tombent autour de la caméra de chaque vue de course,
 * cachés par le décor (tampon de profondeur de la scène), et la scène prend une teinte (assombrie sous
 * la pluie, blanchie sous la neige, éclairs de l'orage). Rien n'entre dans le jeu : ni sa simulation
 * ni ses tirages au hasard (le module a les siens), ni sa propre météo, qui reste celle du circuit.
 * Le mouvement suit le nombre d'images (60 par seconde), pour que le banc d'essai reste reproductible.
 * Les halos sont des disques doux, posés en couleur additive sur la scène.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_WEBGPU_PARTICLES_H
#define FT_RENDER_WEBGPU_PARTICLES_H

#include <webgpu/webgpu.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Plus grand nombre de vues que la météo suit dans une image. */
#define FT_WEBGPU_PARTICLES_MAX_VIEWS 4

/**
 * @brief Prépare le tracé des particules.
 * @param device Périphérique WebGPU.
 * @param queue File de commandes.
 * @param frame_layout Disposition du groupe 0 du tracé 3D (liaison 0 : vues).
 * @param color_format Format de la surface.
 * @return 1 en cas de succès, 0 sinon.
 */
int ft_render_webgpu_particles_create(WGPUDevice device, WGPUQueue queue, WGPUBindGroupLayout frame_layout,
                                    WGPUTextureFormat color_format);

/** @brief Libère le tracé des particules. */
void ft_render_webgpu_particles_destroy(void);

/**
 * @brief Commence les particules d'une image : la météo de chaque vue de course, autour de sa caméra ;
 *        les halos s'ajoutent ensuite (ft_render_webgpu_particles_add_halo), puis tout est envoyé
 *        (ft_render_webgpu_particles_upload).
 * @param weather Météo demandée (FT_RENDER_OPTION_WEATHER : 0 celle du jeu seule, 1 pluie, 2 orage,
 *        3 neige).
 * @param camera_positions Position de la caméra de chaque vue, dans le monde (x, y, z).
 * @param is_race_views Non nul pour une vue de course (les autres n'ont pas de météo).
 * @param view_count Nombre de vues (au plus FT_WEBGPU_PARTICLES_MAX_VIEWS sont suivies).
 */
void ft_render_webgpu_particles_prepare(int weather, const double (*camera_positions)[3], const int *is_race_views,
                                      int view_count);

/**
 * @brief Ajoute un halo à une vue (vue après vue, dans l'ordre des vues).
 * @param view_index Rang de la vue.
 * @param position Centre du halo, par rapport à la caméra de la vue (unités du monde).
 * @param size Diamètre en pixels de l'image du jeu.
 * @param color Couleur ajoutée au centre (rgb ; le bord est nul).
 * @param ahead Avance de profondeur de l'objet qui l'émet, en unités (0 pour le décor) : le halo d'un
 *        feu de voiture est testé aussi près que la voiture, que le jeu trace plus près qu'elle n'est.
 */
void ft_render_webgpu_particles_add_halo(int view_index, const float position[3], float size, const float color[3],
                                         float ahead);

/**
 * @brief Ajoute à une vue le halo d'un feu dessiné : un quadrilatère dans le plan du feu, ses coins
 *        projetés comme la carrosserie ; la glace pleine (disque ou rectangle aux bords droits, de la
 *        taille du feu), puis une lueur courte autour (LAMP_BAND_SCALE).
 * @param view_index Rang de la vue.
 * @param corners Coins de la glace, dans l'ordre du tour, par rapport à la caméra de la vue (unités du
 *        monde).
 * @param color Couleur de la glace (rgb) ; la lueur en garde une part.
 * @param ahead Avance de profondeur de la voiture, en unités (voir ft_render_webgpu_particles_add_halo).
 * @param is_rectangle Non nul pour un feu aux bords droits ; sinon le feu est rond (ellipse inscrite).
 */
void ft_render_webgpu_particles_add_lamp_halo(int view_index, const float corners[4][3], const float color[3],
                                              float ahead, int is_rectangle);

/** @brief Envoie à la carte graphique les particules et les halos de l'image. */
void ft_render_webgpu_particles_upload(void);

/**
 * @brief Teinte de la scène d'une vue pour l'image : multiplicateur de ses couleurs (rgb) et voile
 *        blanc ajouté (a) ; (1, 1, 1, 0) sans météo.
 * @param view_index Rang de la vue.
 * @param tint Reçoit les quatre composantes.
 */
void ft_render_webgpu_particles_tint(int view_index, float tint[4]);

/**
 * @brief Trace les particules et les halos d'une vue dans la passe de sa scène (après les faces
 *        mélangées).
 * @param pass Passe de la vue, groupe 0 et tampon de profondeur de la scène en place.
 * @param frame_group Groupe 0 du tracé 3D de l'image.
 * @param view_index Rang de la vue.
 * @param variant Cibles de la passe : 1 si elle trace dans une cible à quatre échantillons par pixel
 *        (anticrénelage MSAA), plus 2 si elle a la cible des positions (docs/SSR_PLAN.md).
 */
void ft_render_webgpu_particles_draw(WGPURenderPassEncoder pass, WGPUBindGroup frame_group, int view_index,
                                     int variant);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_WEBGPU_PARTICLES_H */
