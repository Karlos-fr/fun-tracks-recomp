/**
 * @file ft_render_lights.h
 * @brief Lumières du rendu 3D : soleil de chaque circuit (docs/GRAPHICS_PLAN.md, étape 7).
 *
 * Le jeu n'a pas de lumière : son éclairage est peint dans ses tables d'ombre. L'éclairage dynamique
 * du rendu nuance cet éclairage peint par un soleil propre à chaque circuit, réglé à l'œil d'après
 * l'éclairage peint (direction et couleur dans la table de ft_render_lights.c).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FT_RENDER_LIGHTS_H
#define FT_RENDER_LIGHTS_H

#ifdef __cplusplus
extern "C" {
#endif

/** Soleil d'un circuit. */
typedef struct FtRenderSun {
    float direction[3]; /**< Vers le soleil, vecteur unitaire du monde (y vers le haut). */
    float color[3];     /**< Couleur de la lumière directe (1 : neutre). */
    float ambient;      /**< Part de la lumière ambiante (faces à l'ombre). */
} FtRenderSun;

/**
 * @brief Soleil du circuit en cours (ft_render_scene_set_track).
 * @param sun Reçoit le soleil ; un circuit inconnu a un soleil haut et neutre.
 */
void ft_render_lights_sun(FtRenderSun *sun);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_LIGHTS_H */
