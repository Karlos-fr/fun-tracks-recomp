/**
 * @file ft_render_suspension.c
 * @brief Suspension des voitures en 3D (voir ft_render_suspension.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/FEEDBACK_KERNELS_PLAN.md, étape D).
 *
 * Chaque image, la vitesse de la caisse est tirée de sa position affichée (images fluides comprises),
 * puis son accélération, rapportée aux axes de la voiture : de côté (virage) et vers l'avant (freinage,
 * accélération). Entre deux pas du jeu, la position avance d'un mouvement uniforme : l'accélération
 * arrive d'un coup à chaque pas ; elle est lissée (constante de temps d'un pas et demi), ce qui la rend
 * indépendante du nombre d'images par seconde. L'inclinaison visée en découle, bornée ; la caisse la
 * suit par un ressort amorti (une oscillation courte, comme des amortisseurs). Le temps se compte en pas
 * du jeu (36 par seconde). Mesure sur Snake Island (pilote automatique) : 95 % des accélérations sous
 * 1,3 unité du monde par pas² ; l'inclinaison la plus forte est atteinte vers 1,5 (caméra haute du jeu :
 * un balancement plus faible ne se voit pas).
 */
#include "render/ft_render_suspension.h"

#include "platform/ft_math.h"
#include "render/ft_render.h"
#include "render/ft_render_options.h"
#include "render/ft_render_scene.h"

#include <SDL3/SDL.h>

/** Inclinaison par unité d'accélération (unités du monde par pas, par pas), en radians. */
#define ROLL_PER_ACCELERATION 0.08
#define PITCH_PER_ACCELERATION 0.06
/** Constante de temps du lissage de l'accélération, en pas du jeu. */
#define ACCELERATION_SMOOTHING 1.5
/** Plus grandes inclinaisons, en radians (7 et 5 degrés). */
#define MAX_ROLL 0.122
#define MAX_PITCH 0.0873
/** Ressort : pulsation par pas et amortissement (moins de 1 : un léger rebond). */
#define SPRING_PULSATION 0.55
#define SPRING_DAMPING 0.45
/** Plus long pas d'intégration du ressort, en pas du jeu. */
#define MAX_SUBSTEP 0.25
/** Déplacement d'une image au-delà duquel la voiture a sauté (remise en piste, autre vue) : on repart. */
#define TELEPORT_DISTANCE 3000.0

/** Suspension d'une voiture. */
typedef struct CarSuspension {
    int is_tracked;           /**< Non nul : position précédente connue. */
    int has_velocity;         /**< Non nul : vitesse précédente connue. */
    double position[3];       /**< Position de l'image précédente. */
    double velocity[3];       /**< Vitesse de l'image précédente, par pas. */
    double side;              /**< Accélération de côté, lissée. */
    double ahead;             /**< Accélération vers l'avant, lissée. */
    double roll;              /**< Roulis, en radians. */
    double roll_speed;        /**< Sa vitesse, par pas. */
    double pitch;             /**< Tangage, en radians. */
    double pitch_speed;       /**< Sa vitesse, par pas. */
} CarSuspension;

static CarSuspension s_cars[FT_RENDER_SCENE_MAX_CARS];

/**
 * @brief Borne une valeur.
 * @param value Valeur.
 * @param limit Borne (positive).
 * @return La valeur dans [-limit, limit].
 */
static double clamp_abs(double value, double limit)
{
    return value < -limit ? -limit : value > limit ? limit : value;
}

/**
 * @brief Fait avancer un ressort amorti vers sa cible.
 * @param angle Angle (avancé).
 * @param speed Sa vitesse (avancée).
 * @param target Angle visé.
 * @param steps Durée, en pas du jeu.
 */
static void spring_step(double *angle, double *speed, double target, double steps)
{
    while (steps > 0.0) {
        double dt = steps < MAX_SUBSTEP ? steps : MAX_SUBSTEP;
        double acceleration = SPRING_PULSATION * SPRING_PULSATION * (target - *angle) -
                              2.0 * SPRING_DAMPING * SPRING_PULSATION * *speed;

        *speed += acceleration * dt;
        *angle += *speed * dt;
        steps -= dt;
    }
}

/** @brief Fait avancer la suspension des voitures (voir ft_render_suspension.h). */
void ft_render_suspension_update(void)
{
    double steps = ft_render_frame_steps();
    int is_enabled = ft_render_option_get(FT_RENDER_OPTION_SUSPENSION) != 0;
    int car;

    for (car = 0; car < FT_RENDER_SCENE_MAX_CARS; ++car) {
        CarSuspension *state = &s_cars[car];
        const FtRenderObject *body = is_enabled ? ft_render_scene_car(car, NULL, NULL) : NULL;
        double position[3];
        double velocity[3];
        double distance;
        double yaw;
        double forward[2];
        double acceleration[2];
        int axis;

        if (body == NULL) {
            SDL_zerop(state);
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            position[axis] = (double)body->position[axis];
        }
        if (!state->is_tracked) {
            SDL_zerop(state);
            SDL_memcpy(state->position, position, sizeof(position));
            state->is_tracked = 1;
            continue;
        }
        if (steps <= 0.0) {
            continue;
        }
        distance = SDL_sqrt((position[0] - state->position[0]) * (position[0] - state->position[0]) +
                            (position[2] - state->position[2]) * (position[2] - state->position[2]));
        if (distance > TELEPORT_DISTANCE * steps) {
            SDL_zerop(state);
            SDL_memcpy(state->position, position, sizeof(position));
            state->is_tracked = 1;
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = (position[axis] - state->position[axis]) / steps;
        }
        /* Axe avant de la voiture au sol (x du maillage : la voiture roule dans ce sens), d'après son
         * cap ; l'axe de côté (z du maillage) en est le quart de tour. */
        yaw = body->angles[1] * 0.0017453292519943333;
        forward[0] = ft_cos(yaw);
        forward[1] = ft_sin(yaw);
        if (state->has_velocity) {
            double blend = 1.0 - SDL_exp(-steps / ACCELERATION_SMOOTHING);

            acceleration[0] = (velocity[0] - state->velocity[0]) / steps;
            acceleration[1] = (velocity[2] - state->velocity[2]) / steps;
            state->ahead += (acceleration[0] * forward[0] + acceleration[1] * forward[1] - state->ahead) * blend;
            state->side += (acceleration[1] * forward[0] - acceleration[0] * forward[1] - state->side) * blend;
            spring_step(&state->roll, &state->roll_speed,
                        clamp_abs(state->side * ROLL_PER_ACCELERATION, MAX_ROLL), steps);
            spring_step(&state->pitch, &state->pitch_speed,
                        clamp_abs(-state->ahead * PITCH_PER_ACCELERATION, MAX_PITCH), steps);
        }
        SDL_memcpy(state->position, position, sizeof(position));
        SDL_memcpy(state->velocity, velocity, sizeof(velocity));
        state->has_velocity = 1;
    }
}

/** @brief Inclinaison de la caisse d'une voiture (voir ft_render_suspension.h). */
int ft_render_suspension_tilt(int car, double *roll, double *pitch)
{
    *roll = 0.0;
    *pitch = 0.0;
    if (car < 0 || car >= FT_RENDER_SCENE_MAX_CARS || !s_cars[car].has_velocity) {
        return 0;
    }
    *roll = s_cars[car].roll;
    *pitch = s_cars[car].pitch;
    return 1;
}
