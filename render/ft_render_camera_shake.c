/**
 * @file ft_render_camera_shake.c
 * @brief Secousses de la caméra en 3D (voir ft_render_camera_shake.h).
 *
 * Origine : aucune ; ajout de la recomp.
 *
 * Chaque image, la vitesse de chaque voiture est tirée de sa position affichée, puis son accélération.
 * Seule la part brusque de l'accélération compte (l'accélération moins sa moyenne lente) : un virage
 * tenu ou la chute d'un saut ne secouent pas, un choc, une réception ou une bosse si. Cette part nourrit
 * une « charge » de secousse, de 0 à 1, qui retombe en quelques pas ; l'amplitude suit le carré de la
 * charge (les petits chocs restent discrets, les gros se sentent). La vitesse et le turbo ajoutent un
 * léger tremblement de fond. La caméra tourne alors d'un bruit doux (tangage, lacet, roulis), à la
 * force du curseur ; sa position ne bouge pas. Le temps se compte en pas du jeu (36 par seconde) :
 * le rendu ne dépend pas du nombre d'images par seconde.
 */
#include "render/ft_render_camera_shake.h"

#include "render/ft_render.h"
#include "render/ft_render_options.h"

#include <SDL3/SDL.h>

/** Constante de temps de la moyenne lente de l'accélération, en pas du jeu. */
#define SLOW_ACCELERATION_STEPS 4.0
/** Part brusque du changement de vitesse en dessous de laquelle rien ne secoue (unités du monde par pas,
 *  sur un pas). Mesure sur Moosejaw Falls (pilote automatique) : la moitié des pas sous 1,3 (le roulis
 *  du jeu), 90 % sous 2,5 ; les chocs et les réceptions de 5 à 25. */
#define JOLT_THRESHOLD 3.0
/** Charge ajoutée par unité de part brusque au-delà du seuil (un choc de 15 : presque toute la charge). */
#define JOLT_GAIN 0.08
/** Constante de temps de la retombée de la charge, en pas du jeu. */
#define CHARGE_DECAY_STEPS 7.0
/** Vitesse (unités du monde par pas) donnant tout le tremblement de fond (même mesure : 32 pour 95 % des
 *  pas, 62 au plus vite). */
#define FULL_SPEED 60.0
/** Tremblement de fond à pleine vitesse, et en plus pendant le turbo (part de l'amplitude d'un choc). */
#define SPEED_RUMBLE 0.1
#define TURBO_RUMBLE 0.1
/** Plus grandes rotations à la force 5 (curseur au milieu), en degrés : tangage, lacet, roulis. */
#define MAX_PITCH_DEGREES 1.6
#define MAX_YAW_DEGREES 0.8
#define MAX_ROLL_DEGREES 1.2
/** Fréquence du bruit, en cycles par pas du jeu (environ 9 par seconde). */
#define NOISE_FREQUENCY 0.25
/** Déplacement d'une image au-delà duquel la voiture a sauté (remise en piste, autre vue) : on repart. */
#define TELEPORT_DISTANCE 3000.0

/** Secousse liée à une voiture. */
typedef struct CarShake {
    int is_tracked;           /**< Non nul : position précédente connue. */
    int has_velocity;         /**< Non nul : vitesse précédente connue. */
    double position[3];       /**< Position de l'image précédente. */
    double velocity[3];       /**< Vitesse de l'image précédente, par pas. */
    double slow[3];           /**< Moyenne lente de l'accélération. */
    double charge;            /**< Charge de secousse, de 0 à 1. */
    double speed;             /**< Vitesse au sol, par pas. */
    int is_turbo;             /**< Non nul pendant le turbo. */
} CarShake;

static CarShake s_cars[FT_RENDER_SCENE_MAX_CARS];
/** Temps du bruit, en pas du jeu. */
static double s_time;

/**
 * @brief Bruit doux d'une dimension, de -1 à 1, continu et sans motif visible.
 * @param t Temps, en périodes du bruit.
 * @param seed Graine (une par axe et par vue).
 * @return La valeur du bruit.
 */
static double smooth_noise(double t, uint32_t seed)
{
    double cell = SDL_floor(t);
    double f = t - cell;
    double ends[2];
    int end;

    for (end = 0; end < 2; ++end) {
        uint32_t hash = (uint32_t)(int32_t)(cell + end) * 2654435761u ^ seed * 2246822519u;

        hash ^= hash >> 15;
        hash *= 2246822519u;
        hash ^= hash >> 13;
        ends[end] = (double)(hash & 0xffffu) / 32767.5 - 1.0;
    }
    f = f * f * (3.0 - 2.0 * f);
    return ends[0] + (ends[1] - ends[0]) * f;
}

/** @brief Fait avancer les secousses (voir ft_render_camera_shake.h). */
void ft_render_camera_shake_update(void)
{
    double steps = ft_render_frame_steps();
    int is_enabled = ft_render_option_get(FT_RENDER_OPTION_CAMERA_SHAKE) != 0;
    int car;

    s_time += steps;
    for (car = 0; car < FT_RENDER_SCENE_MAX_CARS; ++car) {
        CarShake *state = &s_cars[car];
        int is_turbo = 0;
        const FtRenderObject *body = is_enabled ? ft_render_scene_car(car, NULL, &is_turbo) : NULL;
        double position[3];
        double velocity[3];
        double distance;
        int axis;

        if (body == NULL) {
            SDL_zerop(state);
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            position[axis] = (double)body->position[axis];
        }
        distance = SDL_sqrt((position[0] - state->position[0]) * (position[0] - state->position[0]) +
                            (position[2] - state->position[2]) * (position[2] - state->position[2]));
        if (!state->is_tracked || distance > TELEPORT_DISTANCE * (steps > 0.0 ? steps : 1.0)) {
            SDL_zerop(state);
            SDL_memcpy(state->position, position, sizeof(position));
            state->is_tracked = 1;
            continue;
        }
        if (steps <= 0.0) {
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = (position[axis] - state->position[axis]) / steps;
        }
        state->charge *= SDL_exp(-steps / CHARGE_DECAY_STEPS);
        if (state->has_velocity) {
            double blend = 1.0 - SDL_exp(-steps / SLOW_ACCELERATION_STEPS);
            double jolt = 0.0;

            /* Entre deux pas du jeu (images fluides), la position avance d'un mouvement uniforme : le
             * changement de vitesse d'un pas arrive en une image. Le changement lui-même, moins la part
             * lente, se compte donc de la même façon à toutes les cadences. */
            for (axis = 0; axis < 3; ++axis) {
                double change = velocity[axis] - state->velocity[axis];
                double sudden = change - state->slow[axis] * steps;

                jolt += sudden * sudden;
                state->slow[axis] += (change / steps - state->slow[axis]) * blend;
            }
            jolt = SDL_sqrt(jolt);
            if (jolt > JOLT_THRESHOLD) {
                state->charge += (jolt - JOLT_THRESHOLD) * JOLT_GAIN;
            }
            if (state->charge > 1.0) {
                state->charge = 1.0;
            }
        }
        state->speed = SDL_sqrt(velocity[0] * velocity[0] + velocity[2] * velocity[2]);
        state->is_turbo = is_turbo;
        SDL_memcpy(state->position, position, sizeof(position));
        SDL_memcpy(state->velocity, velocity, sizeof(velocity));
        state->has_velocity = 1;
    }
}

/** @brief Secoue la caméra des vues de course (voir ft_render_camera_shake.h). */
void ft_render_camera_shake_apply(FtRenderSceneView *views, int view_count)
{
    static const double s_max_tenths[3] = { MAX_PITCH_DEGREES * 10.0, MAX_YAW_DEGREES * 10.0,
                                            MAX_ROLL_DEGREES * 10.0 };
    double strength = ft_render_option_get(FT_RENDER_OPTION_CAMERA_SHAKE) / 5.0;
    int view;

    if (strength <= 0.0) {
        return;
    }
    for (view = 0; view < view_count; ++view) {
        FtRenderCamera *camera = &views[view].camera;
        const CarShake *nearest = NULL;
        double best = TELEPORT_DISTANCE * TELEPORT_DISTANCE;
        double amplitude;
        double speed;
        int car;
        int axis;

        if (!views[view].is_race_view) {
            continue;
        }
        /* La voiture suivie : la plus proche de la caméra, au sol. */
        for (car = 0; car < FT_RENDER_SCENE_MAX_CARS; ++car) {
            const CarShake *state = &s_cars[car];
            double dx = state->position[0] - camera->position[0];
            double dz = state->position[2] - camera->position[2];

            if (state->has_velocity && dx * dx + dz * dz < best) {
                best = dx * dx + dz * dz;
                nearest = state;
            }
        }
        if (nearest == NULL) {
            continue;
        }
        speed = nearest->speed < FULL_SPEED ? nearest->speed / FULL_SPEED : 1.0;
        amplitude = nearest->charge * nearest->charge + SPEED_RUMBLE * speed +
                    (nearest->is_turbo ? TURBO_RUMBLE : 0.0);
        for (axis = 0; axis < 3; ++axis) {
            /* Une graine par axe et par vue : les axes et les vues ne tremblent pas ensemble. */
            camera->angles_tenth_degree[axis] += s_max_tenths[axis] * strength * amplitude *
                                                  smooth_noise(s_time * NOISE_FREQUENCY, (uint32_t)(view * 3 + axis + 1));
        }
    }
}
