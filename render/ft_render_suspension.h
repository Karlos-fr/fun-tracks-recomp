/**
 * @file ft_render_suspension.h
 * @brief Suspension des voitures en 3D (réglage SUSPENSION) : la caisse penche dans les virages et
 * plonge au freinage ou se cabre à l'accélération, comme dans la version DOS du jeu. Image seule : la
 * course ne change pas.
 *
 * Origine : aucune ; ajout de la recomp (docs/FEEDBACK_KERNELS_PLAN.md, étape D).
 */
#ifndef FT_RENDER_SUSPENSION_H
#define FT_RENDER_SUSPENSION_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Fait avancer la suspension de chaque voiture déclarée (ft_render_scene_set_car) selon son
 *        mouvement à l'écran depuis l'image précédente ; une fois par image présentée.
 */
void ft_render_suspension_update(void);

/**
 * @brief Inclinaison de la caisse d'une voiture pour l'image en cours.
 * @param car Rang de la voiture (étiquette d'objet moins 100).
 * @param roll Reçoit le roulis, en radians, autour de l'axe avant de la caisse (x du maillage) : la caisse
 *        penche à l'opposé de l'accélération de côté.
 * @param pitch Reçoit le tangage, en radians, autour de l'axe de côté (z du maillage) ; positif : l'avant
 *        plonge.
 * @return Non nul si la caisse est inclinée (réglage actif, voiture suivie).
 */
int ft_render_suspension_tilt(int car, double *roll, double *pitch);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_SUSPENSION_H */
