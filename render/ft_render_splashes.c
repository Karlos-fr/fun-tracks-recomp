/**
 * @file ft_render_splashes.c
 * @brief Éclaboussures des voitures dans les flaques (voir ft_render_splashes.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/SKY_PLAN.md, étape 5).
 */
#include "render/ft_render_splashes.h"

#include "render/ft_render_scene.h"

#include <math.h>
#include <stdint.h>

/** Voitures suivies (rang déclaré par le jeu). */
#define MAX_CARS 16
/** Pesanteur, en unités par image au carré. */
#define GRAVITY 0.42
/** Vitesse d'une voiture, en unités par image, en dessous de laquelle elle n'éclabousse pas. */
#define MIN_SPEED 2.5
/** Saut d'une image au-delà duquel une voiture est replacée (pas de vitesse à en tirer). */
#define MAX_STEP 300.0
/** Demi-largeur et demi-empattement d'une voiture : place des roues, en unités du monde. */
#define HALF_TRACK 15.0
#define HALF_BASE 18.0

/** Une éclaboussure et ce que le tracé n'en voit pas. */
typedef struct Splash {
    FtRenderSplash shown; /**< Ce qui est tracé. */
    double ground;        /**< Hauteur du sol où elle est née : elle y retombe. */
    int age;              /**< Images vécues. */
    int life;             /**< Images à vivre. */
    int has_bounced;      /**< Non nul après son premier rebond. */
} Splash;

static Splash s_splashes[FT_RENDER_SPLASH_MAX];
static FtRenderSplash s_shown[FT_RENDER_SPLASH_MAX];
static int s_count;
static int s_shown_count;
/** Dernière position de chaque voiture, et si elle est connue. */
static double s_last_position[MAX_CARS][3];
static int s_has_last[MAX_CARS];
/** Tirages : le module a les siens (le jeu garde ses tirages). */
static uint32_t s_random = 0x9E3779B9u;

/**
 * @brief Hachage d'une case du contour, comme shape_hash du tracé 3D (entiers sur 32 bits).
 * @param x Abscisse de la case.
 * @param y Ordonnée de la case.
 * @return Nombre de [0, 1].
 */
static float shape_hash(float x, float y)
{
    uint32_t h = (uint32_t)(int32_t)x * 0x8da6b343u;

    h = (h ^ (h >> 16)) * 0x7feb352du;
    h = h ^ ((uint32_t)(int32_t)y * 0xd8163841u);
    h = (h ^ (h >> 15)) * 0x846ca68bu;
    return (float)((h ^ (h >> 16)) & 0xffffu) / 65535.0f;
}

/**
 * @brief Bruit lissé du contour, comme shape_noise du tracé 3D.
 * @param x Abscisse.
 * @param y Ordonnée.
 * @return Nombre de [0, 1].
 */
static float shape_noise(float x, float y)
{
    float cx = floorf(x);
    float cy = floorf(y);
    float tx = x - cx;
    float ty = y - cy;
    float sx = tx * tx * (3.0f - 2.0f * tx);
    float sy = ty * ty * (3.0f - 2.0f * ty);
    float a = shape_hash(cx, cy) + (shape_hash(cx + 1.0f, cy) - shape_hash(cx, cy)) * sx;
    float b = shape_hash(cx, cy + 1.0f) + (shape_hash(cx + 1.0f, cy + 1.0f) - shape_hash(cx, cy + 1.0f)) * sx;

    return a + (b - a) * sy;
}

/** @brief Part de flaque d'un point du sol (voir ft_render_splashes.h). */
float ft_render_splashes_puddle_shape(double x, double z)
{
    float gx = (float)x;
    float gz = (float)z;
    float qx = gx / 130.0f + shape_noise(gx / 260.0f, gz / 260.0f) * 1.3f;
    float qz = gz / 130.0f + shape_noise(gx / 260.0f + 9.0f, gz / 260.0f + 4.0f) * 1.3f;

    return shape_noise(qx, qz) * 0.72f + shape_noise(qx * 2.7f, qz * 2.7f) * 0.22f +
           shape_noise(qx * 9.0f, qz * 9.0f) * 0.06f;
}

/**
 * @brief Nombre pseudo-aléatoire de [0, 1).
 * @return Le nombre.
 */
static double random_unit(void)
{
    s_random = s_random * 1664525u + 1013904223u;
    return (double)(s_random >> 8) / 16777216.0;
}

/**
 * @brief Fait naître une éclaboussure.
 * @param position Position de départ dans le monde.
 * @param velocity Vitesse de départ, en unités par image.
 * @param ground Hauteur du sol.
 * @param kind Un FtRenderSplashKind.
 * @param size Épaisseur (goutte) ou rayon (bruine).
 * @param life Images à vivre.
 */
static void spawn(const double position[3], const double velocity[3], double ground, int kind, float size, int life)
{
    Splash *splash;
    int axis;

    if (s_count >= FT_RENDER_SPLASH_MAX) {
        return;
    }
    splash = &s_splashes[s_count++];
    for (axis = 0; axis < 3; ++axis) {
        splash->shown.position[axis] = position[axis];
        splash->shown.velocity[axis] = velocity[axis];
    }
    splash->shown.size = size;
    splash->shown.opacity = 1.0f;
    splash->shown.kind = kind;
    splash->ground = ground;
    splash->age = 0;
    splash->life = life;
    splash->has_bounced = 0;
}

/**
 * @brief Gerbe d'une roue dans l'eau : gouttes lancées de côté et vers le haut, d'autant plus
 *        nombreuses et hautes que la voiture va vite, et bouffées de bruine derrière.
 * @param wheel Point de contact de la roue.
 * @param forward Direction de la voiture (unitaire, à plat).
 * @param side Côté de la roue (unitaire, vers l'extérieur).
 * @param speed Vitesse de la voiture, en unités par image.
 * @param depth Part d'eau sous la roue, de 0 à 1.
 */
static void wheel_spray(const double wheel[3], const double forward[3], const double side[3], double speed,
                        double depth)
{
    int drops = (int)(depth * (speed - MIN_SPEED) * 1.6);
    int index;

    for (index = 0; index < drops; ++index) {
        /* Deux gerbes : une nappe de côté (en V depuis la roue) et une traînée relevée à l'arrière. */
        int is_rooster = random_unit() < 0.35;
        double lift = speed * (is_rooster ? 0.22 + 0.25 * random_unit() : 0.1 + 0.2 * random_unit());
        double out = speed * (is_rooster ? 0.05 + 0.1 * random_unit() : 0.18 + 0.3 * random_unit());
        double carry = speed * (is_rooster ? 0.2 + 0.25 * random_unit() : 0.55 + 0.3 * random_unit());
        double velocity[3];
        double start[3];
        int axis;

        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * carry + side[axis] * out;
            start[axis] = wheel[axis] + (random_unit() - 0.5) * 6.0 * (axis == 1 ? 0.0 : 1.0);
        }
        velocity[1] = lift;
        start[1] = wheel[1] + 1.0;
        spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_DROP, (float)(0.8 + 1.4 * random_unit()),
              40 + (int)(30.0 * random_unit()));
    }
    /* Bruine : deux bouffées par image et par roue, soulevées derrière la roue ; elles traînent derrière
     * la voiture en un voile qui grossit. */
    for (index = 0; index < 2 && depth > 0.3 && speed > MIN_SPEED * 2.0; ++index) {
        double velocity[3];
        double start[3];
        int axis;

        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * speed * (0.4 + 0.3 * random_unit()) + side[axis] * speed * 0.1 * random_unit();
            start[axis] = wheel[axis] - forward[axis] * 4.0 + (random_unit() - 0.5) * 6.0;
        }
        velocity[1] = speed * (0.04 + 0.06 * random_unit());
        start[1] = wheel[1] + 2.0 + 4.0 * random_unit();
        spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_MIST, (float)(8.0 + 8.0 * random_unit()), 34);
    }
}

/** @brief Avance les éclaboussures d'une image (voir ft_render_splashes.h). */
void ft_render_splashes_update(int is_wet)
{
    int car;
    int index;
    int kept = 0;

    /* Naissances : chaque voiture déclarée, d'après son déplacement depuis l'image précédente. */
    for (car = 0; car < MAX_CARS; ++car) {
        const FtRenderObject *body = car < ft_render_scene_car_count() ? ft_render_scene_car(car, NULL, NULL) : NULL;
        double position[3];
        double step[3];
        double speed;
        int axis;

        if (body == NULL) {
            s_has_last[car] = 0;
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            position[axis] = (double)body->position[axis];
            step[axis] = s_has_last[car] ? position[axis] - s_last_position[car][axis] : 0.0;
            s_last_position[car][axis] = position[axis];
        }
        s_has_last[car] = 1;
        speed = sqrt(step[0] * step[0] + step[2] * step[2]);
        if (!is_wet || speed < MIN_SPEED || speed > MAX_STEP) {
            continue;
        }
        {
            double forward[3] = { step[0] / speed, 0.0, step[2] / speed };
            double right[3] = { forward[2], 0.0, -forward[0] };
            int wheel;

            /* Quatre roues : les arrière projettent le plus (elles relancent l'eau des avant). */
            for (wheel = 0; wheel < 4; ++wheel) {
                double along = wheel < 2 ? HALF_BASE : -HALF_BASE;
                double across = (wheel & 1) ? HALF_TRACK : -HALF_TRACK;
                double side[3] = { right[0] * (across > 0.0 ? 1.0 : -1.0), 0.0, right[2] * (across > 0.0 ? 1.0 : -1.0) };
                double at[3];
                double shape;
                double depth;

                for (axis = 0; axis < 3; ++axis) {
                    at[axis] = position[axis] + forward[axis] * along + right[axis] * across;
                }
                at[1] = position[1];
                shape = ft_render_splashes_puddle_shape(at[0], at[2]);
                depth = (shape - 0.61) / 0.06;
                if (depth <= 0.0) {
                    continue;
                }
                depth = depth > 1.0 ? 1.0 : depth;
                wheel_spray(at, forward, side, speed, depth * (wheel < 2 ? 0.7 : 1.0));
            }
        }
    }
    /* Vol : pesanteur, freinage de l'air, rebond sur le sol, effacement. */
    s_shown_count = 0;
    for (index = 0; index < s_count; ++index) {
        Splash splash = s_splashes[index];
        FtRenderSplash *shown = &splash.shown;
        int axis;

        ++splash.age;
        if (splash.age >= splash.life) {
            continue;
        }
        if (shown->kind == FT_RENDER_SPLASH_MIST) {
            for (axis = 0; axis < 3; ++axis) {
                shown->velocity[axis] *= 0.86;
            }
            shown->velocity[1] += 0.02;
            shown->size *= 1.05f;
            shown->opacity = 0.45f * (1.0f - (float)splash.age / (float)splash.life);
        } else {
            shown->velocity[0] *= 0.97;
            shown->velocity[2] *= 0.97;
            shown->velocity[1] -= GRAVITY;
            shown->opacity = 1.0f - (float)splash.age / (float)splash.life * 0.6f;
        }
        for (axis = 0; axis < 3; ++axis) {
            shown->position[axis] += shown->velocity[axis];
        }
        if (shown->kind == FT_RENDER_SPLASH_DROP && shown->position[1] < splash.ground) {
            /* Une goutte rapide rebondit une fois, en petit ; les autres se perdent dans la flaque. */
            if (splash.has_bounced || shown->velocity[1] > -2.0) {
                continue;
            }
            splash.has_bounced = 1;
            shown->position[1] = splash.ground;
            shown->velocity[1] *= -0.25;
            shown->velocity[0] *= 0.5;
            shown->velocity[2] *= 0.5;
            shown->size *= 0.6f;
        }
        s_splashes[kept++] = splash;
        s_shown[s_shown_count++] = *shown;
    }
    s_count = kept;
}

/** @brief Éclaboussures en vol (voir ft_render_splashes.h). */
const FtRenderSplash *ft_render_splashes_get(int *count)
{
    *count = s_shown_count;
    return s_shown;
}
