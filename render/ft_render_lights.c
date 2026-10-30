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

/** @brief Soleil du circuit en cours (voir ft_render_lights.h). */
void ft_render_lights_sun(FtRenderSun *sun)
{
    static const SunSetting k_default = { 180.0f, 60.0f, { 1.0f, 1.0f, 1.0f }, 0.6f };
    int track = ft_render_scene_track();
    const SunSetting *setting = track >= 0 && track < 7 ? &k_suns[track] : &k_default;
    int moment = ft_render_option_effective(FT_RENDER_OPTION_TIME_OF_DAY);
    double elevation_degrees = setting->elevation_degrees;
    double azimuth = setting->azimuth_degrees * 3.14159265358979 / 180.0;
    double elevation;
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
    elevation = elevation_degrees * 3.14159265358979 / 180.0;
    set_sky_colors(sun, moment == 3 || (moment == 0 && track == 6) ? 2 : moment == 2 || elevation_degrees < 25.0 ? 1 : 0);

    sun->direction[0] = (float)(cos(elevation) * sin(azimuth));
    sun->direction[1] = (float)sin(elevation);
    sun->direction[2] = (float)(cos(elevation) * cos(azimuth));
}
