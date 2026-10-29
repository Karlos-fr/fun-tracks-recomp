/**
 * @file car_lamps.c
 * @brief Recomp (docs/GRAPHICS_PLAN.md, feux par véhicule) : feux dessinés sur chaque modèle de voiture.
 *
 * Origine : aucune ; ajout de la recomp. Chaque feu dessiné (doubles phares de la police, trois feux
 * empilés de la jeep, deux feux ronds du bus) a été relevé sur les voitures rendues de face et de dos
 * à partir de CARS/Cars.msh, Cars.plc et Cars.tex : centre et taille de sa tache de couleur. Coordonnées
 * du maillage chargé (x vers l'avant, y vers le bas, z vers la droite) : au chargement, le jeu remonte
 * chaque caisse pour poser son bas à y = 0 (ft_sim_initialize_race_cars_and_wheels). Les clignotants
 * et réflecteurs ne sont pas des feux.
 */
#include "game/application/car_lamps.h"

#include "game/data/global_data_links.h"
#include "render/ft_render_scene.h"

#define HEAD FT_RENDER_CAR_LAMP_HEAD
#define TAIL FT_RENDER_CAR_LAMP_TAIL
#define MARKER FT_RENDER_CAR_LAMP_MARKER
#define ROUND FT_RENDER_CAR_LAMP_ROUND
#define RECTANGLE FT_RENDER_CAR_LAMP_RECTANGLE

/** Mini (modèle 0). */
static const FtRenderCarLamp k_model_0[] = {
    { HEAD, { 36.0f, -12.2f, -12.6f }, { 7.5f, 7.5f }, ROUND },
    { HEAD, { 36.0f, -12.5f, 13.0f }, { 7.5f, 7.5f }, ROUND },
    { TAIL, { -30.0f, -6.4f, -16.2f }, { 3.9f, 4.6f }, RECTANGLE },
    { TAIL, { -30.0f, -6.4f, 14.4f }, { 4.0f, 4.6f }, RECTANGLE },
};
/** Coupé jaune (modèle 10). */
static const FtRenderCarLamp k_model_10[] = {
    { HEAD, { 35.5f, -11.8f, -15.1f }, { 6.5f, 5.0f }, ROUND },
    { HEAD, { 35.3f, -11.8f, 15.3f }, { 6.5f, 5.0f }, ROUND },
    { TAIL, { -40.5f, -8.5f, -15.6f }, { 6.6f, 3.0f }, RECTANGLE },
    { TAIL, { -40.5f, -8.5f, 15.0f }, { 6.4f, 3.0f }, RECTANGLE },
};
/** Jeep (modèle 20) : trois feux empilés de chaque côté à l'arrière. */
static const FtRenderCarLamp k_model_20[] = {
    { HEAD, { 24.0f, -12.5f, -8.5f }, { 4.0f, 3.7f }, ROUND },
    { HEAD, { 24.0f, -12.3f, 6.7f }, { 4.0f, 3.8f }, ROUND },
    { TAIL, { -43.2f, -9.7f, -15.7f }, { 3.4f, 3.6f }, ROUND },
    { TAIL, { -42.4f, -5.9f, -15.7f }, { 3.4f, 4.1f }, ROUND },
    { TAIL, { -41.4f, -1.8f, -15.7f }, { 3.4f, 3.6f }, ROUND },
    { TAIL, { -43.2f, -9.7f, 13.7f }, { 3.4f, 3.6f }, ROUND },
    { TAIL, { -42.4f, -5.9f, 13.7f }, { 3.4f, 4.1f }, ROUND },
    { TAIL, { -41.4f, -1.8f, 13.7f }, { 3.4f, 3.6f }, ROUND },
};
/** Police (modèle 30) : doubles phares. */
static const FtRenderCarLamp k_model_30[] = {
    { HEAD, { 40.0f, -8.6f, -15.2f }, { 4.0f, 2.0f }, RECTANGLE },
    { HEAD, { 40.0f, -8.6f, -11.2f }, { 4.1f, 2.0f }, RECTANGLE },
    { HEAD, { 40.0f, -8.6f, 9.6f }, { 4.0f, 2.0f }, RECTANGLE },
    { HEAD, { 40.0f, -8.6f, 13.6f }, { 4.0f, 2.0f }, RECTANGLE },
    { TAIL, { -36.9f, -13.2f, -15.4f }, { 4.0f, 2.1f }, RECTANGLE },
    { TAIL, { -36.9f, -13.2f, 14.4f }, { 4.0f, 2.1f }, RECTANGLE },
};
/** Voiture à flammes (modèle 40). */
static const FtRenderCarLamp k_model_40[] = {
    { HEAD, { 45.0f, -10.7f, -14.4f }, { 6.0f, 2.4f }, ROUND },
    { HEAD, { 45.0f, -10.7f, 14.4f }, { 6.0f, 2.4f }, ROUND },
    { TAIL, { -36.6f, -11.2f, -13.0f }, { 4.5f, 2.5f }, RECTANGLE },
    { TAIL, { -36.6f, -11.2f, 13.2f }, { 4.5f, 2.5f }, RECTANGLE },
};
/** Bus scolaire (modèle 50) : deux feux ronds de chaque côté à l'arrière, feux de gabarit en haut. */
static const FtRenderCarLamp k_model_50[] = {
    { HEAD, { 47.4f, -15.1f, -9.7f }, { 4.8f, 4.7f }, ROUND },
    { HEAD, { 47.4f, -14.8f, 10.6f }, { 4.8f, 4.6f }, ROUND },
    { MARKER, { 20.0f, -40.2f, -14.3f }, { 2.8f, 2.2f }, ROUND },
    { MARKER, { 20.0f, -40.2f, 15.8f }, { 2.8f, 2.2f }, ROUND },
    { TAIL, { -84.3f, -15.4f, -17.9f }, { 5.2f, 5.0f }, ROUND },
    { TAIL, { -84.3f, -15.6f, -12.8f }, { 5.2f, 5.2f }, ROUND },
    { TAIL, { -84.3f, -15.4f, 12.3f }, { 5.3f, 5.0f }, ROUND },
    { TAIL, { -84.3f, -15.6f, 18.6f }, { 5.3f, 5.2f }, ROUND },
    { MARKER, { -83.1f, -40.8f, -14.6f }, { 2.8f, 2.5f }, ROUND },
    { MARKER, { -83.1f, -40.8f, 15.4f }, { 2.8f, 2.5f }, ROUND },
};
/** Van (modèle 60). */
static const FtRenderCarLamp k_model_60[] = {
    { HEAD, { 43.0f, -35.9f, -17.2f }, { 4.2f, 3.3f }, RECTANGLE },
    { HEAD, { 43.0f, -35.9f, 17.2f }, { 4.2f, 3.3f }, RECTANGLE },
    { TAIL, { -47.1f, -31.5f, -18.6f }, { 4.8f, 3.5f }, RECTANGLE },
    { TAIL, { -47.1f, -31.5f, 17.6f }, { 4.8f, 3.5f }, RECTANGLE },
};
/** Coccinelle (modèle 70). */
static const FtRenderCarLamp k_model_70[] = {
    { HEAD, { 27.7f, -10.1f, -15.2f }, { 4.5f, 3.1f }, ROUND },
    { HEAD, { 28.1f, -10.1f, 16.1f }, { 4.5f, 3.0f }, ROUND },
    { TAIL, { -29.6f, -9.6f, -14.2f }, { 2.6f, 1.5f }, ROUND },
    { TAIL, { -29.6f, -9.6f, 15.1f }, { 2.6f, 1.5f }, ROUND },
};
/** Camion (modèle 80) : feux arrière au bas de la remorque. */
static const FtRenderCarLamp k_model_80[] = {
    { HEAD, { 38.0f, -11.0f, -16.7f }, { 7.0f, 4.0f }, RECTANGLE },
    { HEAD, { 38.0f, -11.0f, 17.2f }, { 7.0f, 4.0f }, RECTANGLE },
    { TAIL, { -86.0f, -3.6f, -13.4f }, { 9.2f, 2.9f }, RECTANGLE },
    { TAIL, { -86.0f, -3.6f, 14.4f }, { 9.2f, 2.9f }, RECTANGLE },
};
/** Voiture noire (modèle 90) : phares escamotés, pris aux deux fentes claires du bas de l'avant. */
static const FtRenderCarLamp k_model_90[] = {
    { HEAD, { 38.6f, -1.9f, -14.3f }, { 3.0f, 1.0f }, RECTANGLE },
    { HEAD, { 38.6f, -1.9f, 13.4f }, { 3.0f, 1.0f }, RECTANGLE },
    { TAIL, { -37.0f, -11.0f, -11.4f }, { 12.7f, 1.8f }, RECTANGLE },
    { TAIL, { -37.0f, -11.0f, 10.8f }, { 12.6f, 1.8f }, RECTANGLE },
};
/** Voiture de course (modèle 100) : deux phares dans le pare-chocs, deux au bord du capot ; feux arrière
 *  dans les coins, sans leur cadre. */
static const FtRenderCarLamp k_model_100[] = {
    { HEAD, { 44.0f, -4.5f, -13.4f }, { 5.0f, 2.5f }, RECTANGLE },
    { HEAD, { 44.0f, -4.5f, 13.4f }, { 5.0f, 2.5f }, RECTANGLE },
    { HEAD, { 42.9f, -10.8f, -13.1f }, { 8.0f, 2.5f }, RECTANGLE },
    { HEAD, { 42.9f, -10.8f, 13.6f }, { 8.0f, 2.5f }, RECTANGLE },
    { TAIL, { -34.5f, -12.3f, -14.0f }, { 4.8f, 3.0f }, RECTANGLE },
    { TAIL, { -34.6f, -12.2f, 14.2f }, { 4.8f, 3.0f }, RECTANGLE },
};

/** Feux d'un modèle et leur nombre. */
typedef struct CarLampModel {
    const FtRenderCarLamp *lamps; /**< Feux du modèle. */
    int count;                    /**< Nombre de feux. */
} CarLampModel;

#define MODEL(table) { table, (int)(sizeof(table) / sizeof(table[0])) }

/** Feux par modèle, dans l'ordre de g_car_mesh_table (modèle 10 × rang). */
static const CarLampModel k_models[] = {
    MODEL(k_model_0), MODEL(k_model_10), MODEL(k_model_20), MODEL(k_model_30),
    MODEL(k_model_40), MODEL(k_model_50), MODEL(k_model_60), MODEL(k_model_70),
    MODEL(k_model_80), MODEL(k_model_90), MODEL(k_model_100),
};

/** @brief Déclare au rendu 3D les feux de chaque modèle de voiture (voir car_lamps.h). */
void ft_app_declare_car_lamps(void)
{
    int model;

    ft_render_scene_clear_car_lamps();
    for (model = 0; model < (int)(sizeof(k_models) / sizeof(k_models[0])); ++model) {
        ft_render_scene_set_car_lamps(g_car_mesh_table[model], k_models[model].lamps, k_models[model].count);
    }
}
