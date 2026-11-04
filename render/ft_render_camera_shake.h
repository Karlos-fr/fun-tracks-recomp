/**
 * @file ft_render_camera_shake.h
 * @brief Secousses de la caméra en 3D (réglage SECOUSSES CAMÉRA, curseur de force) : la caméra tremble
 *        quand la voiture du joueur subit un choc (collision, réception de saut, grosse bosse), d'autant
 *        plus que le choc est fort. Image seule : la course ne change pas.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_CAMERA_SHAKE_H
#define FT_RENDER_CAMERA_SHAKE_H

#include "render/ft_render_scene.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Fait avancer les secousses selon le mouvement des voitures des joueurs du poste
 *        (ft_render_scene_set_car, ft_render_scene_is_player_car) depuis l'image précédente ; une fois
 *        par image présentée.
 */
void ft_render_camera_shake_update(void);

/**
 * @brief Secoue la caméra des vues de course : chacune suit la voiture de joueur la plus proche de sa
 *        caméra (la sienne, aussi en écran partagé) ; sans voiture de joueur, rien ne bouge.
 * @param views Vues de l'image (copies : celles de la scène ne changent pas).
 * @param view_count Nombre de vues.
 */
void ft_render_camera_shake_apply(FtRenderSceneView *views, int view_count);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_CAMERA_SHAKE_H */
