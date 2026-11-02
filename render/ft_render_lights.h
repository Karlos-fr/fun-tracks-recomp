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
    float strength;     /**< Poids de l'éclairage dynamique face à l'éclairage peint (1 : lui seul). */
    float sky[3];       /**< Multiplicateur du ciel, du fond et des faces translucides (nuit : sombre). */
    int lights_on;      /**< Sources de lumière allumées : 0 aucune, 1 voitures, 2 voitures et lampadaires. */
    float zenith[3];    /**< Couleur du ciel au zénith, par temps clair (docs/SKY_PLAN.md). */
    float horizon[3];   /**< Couleur du ciel à l'horizon, par temps clair. */
    float stars;        /**< Étoiles : 0 aucune (jour), 1 nuit noire. */
    float ambient_sky[3];    /**< Lumière ambiante venue du ciel, sur les faces tournées vers le haut. */
    float ambient_ground[3]; /**< Lumière ambiante renvoyée par le sol, sur les faces tournées vers le bas. */
} FtRenderSun;

/**
 * @brief Soleil du circuit en cours (ft_render_scene_set_track), au moment de la journée choisi
 *        (FT_RENDER_OPTION_TIME_OF_DAY : celui du circuit, jour, crépuscule ou nuit), à la hauteur et
 *        dans la direction choisies ; en lumière réaliste, couleurs et ambiance déduites de sa hauteur
 *        (docs/ATMOSPHERE_PLAN.md, étape 1).
 * @param sun Reçoit le soleil ; un circuit inconnu a un soleil haut et neutre.
 */
void ft_render_lights_sun(FtRenderSun *sun);

/**
 * @brief Vent choisi (FT_RENDER_OPTION_WIND, docs/ATMOSPHERE_PLAN.md, étape 5) : il penche la pluie,
 *        pousse les gerbes et fait dériver les nuages, toujours dans la même direction du monde.
 * @param wind Reçoit sa vitesse horizontale, en unités du monde par seconde (x, z) ; nulle sans vent.
 */
void ft_render_lights_wind(double wind[2]);

/**
 * @brief Quantité de pluie ajoutée (FT_RENDER_OPTION_RAIN_AMOUNT).
 * @return Facteur du nombre de gouttes : 1 pour celle d'origine, de 0,15 (bruine) à 2,6 (déluge).
 */
double ft_render_lights_rain_amount(void);

/**
 * @brief Couverture nuageuse choisie (FT_RENDER_OPTION_CLOUDS).
 * @return De 0,1 à 1, ou -1 pour celle de la météo.
 */
double ft_render_lights_cloud_cover(void);

#ifdef __cplusplus
}
#endif

#endif /* FT_RENDER_LIGHTS_H */
