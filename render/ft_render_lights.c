/**
 * @file ft_render_lights.c
 * @brief Lumières du rendu 3D : soleil de chaque circuit (voir ft_render_lights.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/GRAPHICS_PLAN.md, étape 7).
 */
#include "render/ft_render_lights.h"

#include "render/ft_render_options.h"
#include "render/ft_render_scene.h"

#include <math.h>

/** Soleil d'un circuit tel que réglé : angles en degrés, couleur et part ambiante. */
typedef struct SunSetting {
    float azimuth_degrees;   /**< Direction horizontale du soleil (0 : vers +z, 90 : vers +x). */
    float elevation_degrees; /**< Hauteur du soleil au-dessus de l'horizon. */
    float color[3];          /**< Couleur de la lumière directe. */
    float ambient;           /**< Part de la lumière ambiante. */
} SunSetting;

/** Soleil de chaque circuit, dans l'ordre du jeu (g_app_selected_track_index). */
static const SunSetting k_suns[7] = {
    { 135.0f, 40.0f, { 1.00f, 0.95f, 0.85f }, 0.55f }, /* 0 Moosejaw Falls (Canada) : matin. */
    { 200.0f, 45.0f, { 1.00f, 0.93f, 0.80f }, 0.60f }, /* 1 Gold Rush (USA) : désert, plein jour. */
    { 160.0f, 45.0f, { 1.00f, 0.98f, 0.90f }, 0.62f }, /* 2 Snake Island (Caraïbes) : midi. */
    { 120.0f, 45.0f, { 0.96f, 1.00f, 0.90f }, 0.55f }, /* 3 Lost Ruins (Brésil) : jungle. */
    { 210.0f, 35.0f, { 0.95f, 0.97f, 1.00f }, 0.58f }, /* 4 Yodel Peaks (Autriche) : montagne. */
    { 240.0f, 20.0f, { 1.00f, 0.90f, 0.80f }, 0.55f }, /* 5 Cape Thor (Islande) : soleil bas. */
    { 180.0f, 45.0f, { 0.70f, 0.76f, 0.92f }, 0.70f }, /* 6 Tokyo Bullet (Japon) : nuit, lune. */
};

/**
 * @brief Couleurs du ciel clair (docs/SKY_PLAN.md) : bleu de jour, horizon chaud au soleil bas, nuit
 *        bleu-noir étoilée ; l'horizon prend la teinte de la lumière du circuit.
 * @param sun Soleil, dont la couleur est déjà réglée ; reçoit zénith, horizon et étoiles.
 * @param kind 0 jour, 1 soleil bas (crépuscule ou circuit au soleil bas), 2 nuit.
 */
static void set_sky_colors(FtRenderSun *sun, int kind)
{
    static const float k_zenith[3][3] = { { 0.22f, 0.42f, 0.78f }, { 0.20f, 0.24f, 0.45f }, { 0.010f, 0.015f, 0.040f } };
    static const float k_horizon[3][3] = { { 0.70f, 0.80f, 0.92f }, { 1.00f, 0.62f, 0.38f }, { 0.040f, 0.050f, 0.100f } };
    float brightest = sun->color[0] > sun->color[1] ? sun->color[0] : sun->color[1];
    int channel;

    brightest = brightest > sun->color[2] ? brightest : sun->color[2];
    for (channel = 0; channel < 3; ++channel) {
        float tint = kind == 0 && brightest > 0.0f ? 0.8f + 0.2f * sun->color[channel] / brightest : 1.0f;

        sun->zenith[channel] = k_zenith[kind][channel];
        sun->horizon[channel] = k_horizon[kind][channel] * tint;
    }
    sun->stars = kind == 2 ? 1.0f : 0.0f;
}

/**
 * @brief Transition douce de 0 à 1 entre deux bornes (comme smoothstep des shaders).
 * @param low Borne où la transition commence.
 * @param high Borne où elle finit.
 * @param value Valeur.
 * @return 0 sous low, 1 au-dessus de high, une courbe en S entre les deux.
 */
static float smooth_step(float low, float high, float value)
{
    float t = (value - low) / (high - low);

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return t * t * (3.0f - 2.0f * t);
}

/**
 * @brief Lumière réaliste (docs/ATMOSPHERE_PLAN.md, étape 1) : couleur et force du soleil, ambiance du
 *        ciel et du sol, déduites de la hauteur du soleil comme dans la réalité. Soleil haut : blanc
 *        et fort, ciel bleu ; soleil bas : doré puis orangé, ombres longues, ciel chaud. La nuit,
 *        clair de lune : lumière de la lune renforcée, ambiance bleutée venue du ciel.
 * @param sun Soleil, dont la couleur, la force, l'ambiance et le ciel sont remplacés.
 * @param elevation_degrees Hauteur du soleil au-dessus de l'horizon.
 * @param is_night Non nul la nuit.
 */
static void set_realistic_light(FtRenderSun *sun, float elevation_degrees, int is_night)
{
    static const float k_high_sun[3] = { 1.00f, 0.97f, 0.92f };
    static const float k_low_sun[3] = { 1.00f, 0.60f, 0.30f };
    static const float k_blue_sky[3] = { 0.78f, 0.92f, 1.22f };
    static const float k_warm_sky[3] = { 1.05f, 0.84f, 0.86f };
    static const float k_dusk_tint[3] = { 0.85f, 0.58f, 0.52f };
    static const float k_ground[3] = { 1.00f, 0.88f, 0.72f };
    float rise = (float)sin(elevation_degrees * 3.14159265358979 / 180.0);
    /* Chaleur de la lumière : 0 soleil haut, 1 soleil à l'horizon. */
    float warm = 1.0f - smooth_step(4.0f, 35.0f, elevation_degrees);
    /* Exposition, comme un photographe : le sol plat au soleil reçoit 1,15 (ciel et soleil) à toutes les
     * hauteurs ; le ciel en donne une part fixe (les ombres), un peu plus au soleil bas. La force du
     * soleil est bornée pour que les faces tournées vers un soleil rasant ne brûlent pas. */
    float sky_level = 0.45f + 0.05f * warm;
    float intensity;
    int channel;

    rise = rise > 0.17f ? rise : 0.17f;
    intensity = (1.15f - sky_level) / rise;
    intensity = intensity < 2.0f ? intensity : 2.0f;

    if (is_night) {
        /* Clair de lune : plus de lumière directe de la lune, ambiance bleutée venue du ciel. */
        for (channel = 0; channel < 3; ++channel) {
            sun->color[channel] *= 1.8f;
            sun->ambient_sky[channel] = sun->ambient * k_blue_sky[channel];
            sun->ambient_ground[channel] = sun->ambient * 0.4f;
        }
        return;
    }
    for (channel = 0; channel < 3; ++channel) {
        float sky_tint = k_blue_sky[channel] + (k_warm_sky[channel] - k_blue_sky[channel]) * warm;

        sun->color[channel] = intensity * (k_high_sun[channel] + (k_low_sun[channel] - k_high_sun[channel]) * warm);
        sun->ambient_sky[channel] = sky_level * sky_tint;
        sun->ambient_ground[channel] = 0.25f * intensity * rise * k_ground[channel];
        sun->sky[channel] = 1.0f + (k_dusk_tint[channel] - 1.0f) * warm;
    }
    sun->ambient = sky_level;
    sun->strength = 0.92f;
}

/** @brief Soleil du circuit en cours (voir ft_render_lights.h). */
void ft_render_lights_sun(FtRenderSun *sun)
{
    static const SunSetting k_default = { 180.0f, 60.0f, { 1.0f, 1.0f, 1.0f }, 0.6f };
    int track = ft_render_scene_track();
    const SunSetting *setting = track >= 0 && track < 7 ? &k_suns[track] : &k_default;
    int moment = ft_render_option_effective(FT_RENDER_OPTION_TIME_OF_DAY);
    double elevation_degrees = setting->elevation_degrees;
    double azimuth = setting->azimuth_degrees * 3.14159265358979 / 180.0;
    /* Curseurs HAUTEUR et DIRECTION DU SOLEIL, en degrés (hauteur 0 : celle du circuit). */
    int height = ft_render_option_effective(FT_RENDER_OPTION_SUN_HEIGHT) *
                 ft_render_option_slider_step(FT_RENDER_OPTION_SUN_HEIGHT);
    int turn = ft_render_option_effective(FT_RENDER_OPTION_SUN_DIRECTION) *
               ft_render_option_slider_step(FT_RENDER_OPTION_SUN_DIRECTION);
    double elevation;
    int is_night;
    int channel;

    sun->strength = 0.6f;
    sun->sky[0] = sun->sky[1] = sun->sky[2] = 1.0f;
    sun->lights_on = track == 6 ? 2 : 0; /* Tokyo est un circuit de nuit. */
    for (channel = 0; channel < 3; ++channel) {
        sun->color[channel] = setting->color[channel];
    }
    sun->ambient = setting->ambient;
    switch (moment) {
    case 1: /* Jour : soleil haut et blanc. */
        elevation_degrees = elevation_degrees > 50.0 ? elevation_degrees : 50.0;
        sun->color[0] = sun->color[1] = sun->color[2] = 1.0f;
        sun->ambient = 0.62f;
        sun->lights_on = 0;
        break;
    case 2: /* Crépuscule : soleil rasant et orangé, ciel rougi, phares allumés. */
        elevation_degrees = 10.0;
        sun->color[0] = 1.15f;
        sun->color[1] = 0.62f;
        sun->color[2] = 0.35f;
        sun->ambient = 0.32f;
        sun->strength = 1.0f;
        sun->sky[0] = 0.85f;
        sun->sky[1] = 0.58f;
        sun->sky[2] = 0.52f;
        sun->lights_on = 1;
        break;
    case 3: /* Nuit : lune faible et bleutée ; phares, feux et lampadaires éclairent. */
        elevation_degrees = 50.0;
        sun->color[0] = 0.16f;
        sun->color[1] = 0.19f;
        sun->color[2] = 0.30f;
        sun->ambient = 0.10f;
        sun->strength = 1.0f;
        sun->sky[0] = 0.16f;
        sun->sky[1] = 0.18f;
        sun->sky[2] = 0.30f;
        sun->lights_on = 2;
        break;
    default:
        break;
    }
    is_night = moment == 3 || (moment == 0 && track == 6);
    /* La nuit, le curseur règle la hauteur de la lune. */
    if (height > 0) {
        elevation_degrees = height;
    }
    azimuth += turn * 3.14159265358979 / 180.0;
    for (channel = 0; channel < 3; ++channel) {
        sun->ambient_sky[channel] = sun->ambient;
        sun->ambient_ground[channel] = sun->ambient;
    }
    if (ft_render_option_effective(FT_RENDER_OPTION_LIGHT_BALANCE) != 0) {
        set_realistic_light(sun, (float)elevation_degrees, is_night);
    }
    elevation = elevation_degrees * 3.14159265358979 / 180.0;
    set_sky_colors(sun, is_night ? 2 : moment == 2 || elevation_degrees < 25.0 ? 1 : 0);

    sun->direction[0] = (float)(cos(elevation) * sin(azimuth));
    sun->direction[1] = (float)sin(elevation);
    sun->direction[2] = (float)(cos(elevation) * cos(azimuth));
}

/** @brief Vent choisi (voir ft_render_lights.h). */
void ft_render_lights_wind(double wind[2])
{
    /* Direction fixe du monde ; 50 unités par seconde et par position du curseur. */
    double speed = 50.0 * ft_render_option_effective(FT_RENDER_OPTION_WIND);

    wind[0] = 0.82 * speed;
    wind[1] = 0.57 * speed;
}

/** @brief Quantité de pluie ajoutée (voir ft_render_lights.h). */
double ft_render_lights_rain_amount(void)
{
    int amount = ft_render_option_effective(FT_RENDER_OPTION_RAIN_AMOUNT);

    return amount == 0 ? 1.0 : 0.15 + 0.272 * (amount - 1);
}

/** @brief Couverture nuageuse choisie (voir ft_render_lights.h). */
double ft_render_lights_cloud_cover(void)
{
    int clouds = ft_render_option_effective(FT_RENDER_OPTION_CLOUDS);

    return clouds == 0 ? -1.0 : clouds / (double)(ft_render_option_value_count(FT_RENDER_OPTION_CLOUDS) - 1);
}
