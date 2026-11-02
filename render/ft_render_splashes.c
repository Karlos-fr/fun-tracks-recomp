/**
 * @file ft_render_splashes.c
 * @brief Éclaboussures des voitures dans les flaques (voir ft_render_splashes.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/SKY_PLAN.md, étape 5).
 */
#include "render/ft_render_splashes.h"

#include "render/ft_render_lights.h"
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
/** Images par seconde de la simulation (une par pas du jeu). */
#define FRAMES_PER_SECOND 36.0
/** Images entre deux rides d'une roue arrière qui reste dans l'eau (les avant n'en laissent qu'à
 *  l'entrée : les arrière repassent dans leurs traces). */
#define WAKE_INTERVAL 5
/** Durée de vie d'une ride, en images. */
#define WAKE_LIFE 100

/** Une éclaboussure et ce que le tracé n'en voit pas. */
typedef struct Splash {
    FtRenderSplash shown; /**< Ce qui est tracé. */
    double ground;        /**< Hauteur du sol où elle est née : elle y retombe. */
    int age;              /**< Images vécues. */
    int life;             /**< Images à vivre. */
    int has_bounced;      /**< Non nul après son premier rebond. */
} Splash;

/** Une ride et son âge en images. */
typedef struct Wake {
    double position[2]; /**< Point de passage (x, z). */
    float strength;     /**< Force de départ. */
    int age;            /**< Images vécues. */
} Wake;

/** Ce que la simulation garde d'une voiture d'une image à l'autre. */
typedef struct CarState {
    double last_position[3]; /**< Dernière position. */
    double last_forward[2];  /**< Dernière direction (x, z), pour le virage. */
    int has_last;            /**< Non nul si la dernière position est connue. */
    int in_water[4];         /**< Non nul pour chaque roue déjà dans l'eau à l'image précédente. */
    int wake_timer[4];       /**< Images depuis la dernière ride de chaque roue. */
    double vigor;            /**< Force de la traversée en cours (tirée à l'entrée dans l'eau). */
    double drift;            /**< Souffle de côté de la traversée en cours, en part de la vitesse. */
} CarState;

static Splash s_splashes[FT_RENDER_SPLASH_MAX];
static FtRenderSplash s_shown[FT_RENDER_SPLASH_MAX];
static int s_count;
static int s_shown_count;
static CarState s_cars[MAX_CARS];
static Wake s_wakes[FT_RENDER_WAKE_MAX];
static FtRenderWake s_shown_wakes[FT_RENDER_WAKE_MAX];
static int s_wake_count;
/** Vent : dérive de la bruine et des petites gouttes (x, z), en unités par image ; il tourne lentement. */
static double s_wind[2];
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
 * @brief Nombre pseudo-aléatoire de [-1, 1], plus souvent près de 0 (somme de deux tirages).
 * @return Le nombre.
 */
static double random_spread(void)
{
    return random_unit() + random_unit() - 1.0;
}

/**
 * @brief Épaisseur d'une goutte : beaucoup de fines, quelques grosses.
 * @param scale Épaisseur moyenne.
 * @return L'épaisseur, en pixels.
 */
static float drop_size(double scale)
{
    double r = random_unit();

    return (float)(scale * (0.5 + 2.2 * r * r * r));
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
 * @brief Laisse une ride à la surface ; quand elles sont toutes prises, la plus vieille cède sa place.
 * @param at Point de passage.
 * @param strength Force de départ, de 0 à 1.
 */
static void add_wake(const double at[3], double strength)
{
    Wake *wake = &s_wakes[0];
    int index;

    if (s_wake_count < FT_RENDER_WAKE_MAX) {
        wake = &s_wakes[s_wake_count++];
    } else {
        for (index = 1; index < FT_RENDER_WAKE_MAX; ++index) {
            if (s_wakes[index].age > wake->age) {
                wake = &s_wakes[index];
            }
        }
    }
    wake->position[0] = at[0];
    wake->position[1] = at[2];
    wake->strength = (float)(strength > 1.0 ? 1.0 : strength);
    wake->age = 0;
}

/**
 * @brief Couronne d'une roue qui entre dans l'eau : l'eau chassée devant et de côté, relevée en
 *        nappe, et une bouffée de bruine.
 * @param wheel Point de contact de la roue.
 * @param forward Direction de la voiture (unitaire, à plat).
 * @param side Côté de la roue (unitaire, vers l'extérieur).
 * @param speed Vitesse de la voiture, en unités par image.
 * @param depth Part d'eau sous la roue, de 0 à 1.
 * @param vigor Force de la traversée.
 */
static void entry_burst(const double wheel[3], const double forward[3], const double side[3], double speed,
                        double depth, double vigor)
{
    int drops = (int)(depth * vigor * (speed - MIN_SPEED) * (2.0 + 2.0 * random_unit()));
    int index;

    drops = drops > 70 ? 70 : drops;
    for (index = 0; index < drops; ++index) {
        /* Angle autour de la roue : surtout devant et du côté extérieur, un peu vers l'intérieur. */
        double angle = (random_unit() * 2.0 - 0.6) * 1.6;
        double push = speed * (0.25 + 0.45 * random_unit()) * vigor;
        double velocity[3];
        double start[3];
        int axis;

        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * (speed * 0.35 + push * cos(angle)) + side[axis] * push * sin(angle);
            start[axis] = wheel[axis] + forward[axis] * 4.0 + (axis == 1 ? 0.0 : random_spread() * 4.0);
        }
        velocity[1] = speed * (0.12 + 0.38 * random_unit() * random_unit()) * vigor;
        start[1] = wheel[1] + 0.5;
        if (random_unit() < 0.7) {
            spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_SHEET, (float)(2.5 + 3.5 * random_unit()),
                  30 + (int)(30.0 * random_unit()));
        } else {
            spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_DROP, drop_size(1.1), 30 + (int)(40.0 * random_unit()));
        }
    }
    for (index = 0; index < 2 + (int)(2.0 * random_unit()); ++index) {
        double velocity[3];
        double start[3];
        int axis;

        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * speed * (0.3 + 0.3 * random_unit()) + side[axis] * speed * 0.15 * random_unit();
            start[axis] = wheel[axis] + (random_spread() * 5.0);
        }
        velocity[1] = speed * (0.05 + 0.08 * random_unit());
        start[1] = wheel[1] + 2.0 + 3.0 * random_unit();
        spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_MIST, (float)(6.0 + 10.0 * random_unit() * vigor),
              26 + (int)(20.0 * random_unit()));
    }
}

/**
 * @brief Gerbe d'une roue dans l'eau : gouttes lancées de côté et vers le haut, d'autant plus
 *        nombreuses et hautes que la voiture va vite, et bouffées de bruine derrière. Le débit
 *        varie d'une image à l'autre (l'eau n'est pas partout aussi profonde), la gerbe s'ouvre
 *        en éventail et le côté extérieur d'un virage projette davantage.
 * @param wheel Point de contact de la roue.
 * @param forward Direction de la voiture (unitaire, à plat).
 * @param side Côté de la roue (unitaire, vers l'extérieur).
 * @param speed Vitesse de la voiture, en unités par image.
 * @param depth Part d'eau sous la roue, de 0 à 1.
 * @param car Voiture : force et souffle de la traversée.
 * @param outer Poids du côté de la roue dans le virage (plus de 1 : extérieur).
 */
static void wheel_spray(const double wheel[3], const double forward[3], const double side[3], double speed,
                        double depth, const CarState *car, double outer)
{
    double flow = depth * (speed - MIN_SPEED) * 1.6 * car->vigor * outer * (0.4 + 1.2 * random_unit());
    int drops = (int)(flow + random_unit());
    int index;

    for (index = 0; index < drops; ++index) {
        /* Deux gerbes : une nappe de côté (en V depuis la roue) et une traînée relevée à l'arrière. */
        int is_rooster = random_unit() < 0.35;
        double lift = speed * (is_rooster ? 0.2 + 0.3 * random_unit() : 0.06 + 0.24 * random_unit() * random_unit());
        double out = speed * ((is_rooster ? 0.03 + 0.1 * random_unit() : 0.15 + 0.35 * random_unit()) + car->drift);
        double carry = speed * (is_rooster ? 0.2 + 0.25 * random_unit() : 0.5 + 0.35 * random_unit());
        double velocity[3];
        double start[3];
        int axis;

        lift *= car->vigor;
        out *= outer;
        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * carry + side[axis] * out;
            start[axis] = wheel[axis] + (axis == 1 ? 0.0 : random_spread() * 5.0);
        }
        velocity[1] = lift;
        start[1] = wheel[1] + 0.5 + random_unit();
        /* L'eau part surtout en nappe (voile translucide) ; les gouttes isolées en sortent. */
        if (random_unit() < 0.7) {
            spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_SHEET, (float)(2.0 + 3.0 * random_unit()),
                  30 + (int)(25.0 * random_unit()));
        } else {
            spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_DROP, drop_size(1.0), 40 + (int)(30.0 * random_unit()));
        }
    }
    /* Bruine : des bouffées soulevées derrière la roue ; elles traînent derrière la voiture en un voile
     * qui grossit, poussé par le vent. */
    for (index = 0; index < 3 && depth > 0.3 && speed > MIN_SPEED * 2.0; ++index) {
        double velocity[3];
        double start[3];
        int axis;

        if (random_unit() > 0.75 * car->vigor) {
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            velocity[axis] = forward[axis] * speed * (0.35 + 0.35 * random_unit()) + side[axis] * speed * 0.12 * random_unit() * outer;
            start[axis] = wheel[axis] - forward[axis] * 4.0 + random_spread() * 5.0;
        }
        velocity[1] = speed * (0.03 + 0.07 * random_unit());
        start[1] = wheel[1] + 1.5 + 4.5 * random_unit();
        spawn(start, velocity, wheel[1], FT_RENDER_SPLASH_MIST, (float)(6.0 + 12.0 * random_unit()),
              26 + (int)(18.0 * random_unit()));
    }
}

/**
 * @brief Gerbes, couronnes et rides d'une voiture qui roule.
 * @param car État de la voiture.
 * @param position Position de la voiture.
 * @param step Déplacement depuis l'image précédente.
 * @param speed Vitesse à plat, en unités par image.
 */
static void car_splashes(CarState *car, const double position[3], const double step[3], double speed)
{
    double forward[3] = { step[0] / speed, 0.0, step[2] / speed };
    double right[3] = { forward[2], 0.0, -forward[0] };
    /* Virage : la direction tourne vers l'intérieur ; l'eau part vers l'extérieur. */
    double turn[2] = { forward[0] - car->last_forward[0], forward[2] - car->last_forward[1] };
    int was_dry = !car->in_water[0] && !car->in_water[1] && !car->in_water[2] && !car->in_water[3];
    int wheel;
    int axis;

    car->last_forward[0] = forward[0];
    car->last_forward[1] = forward[2];
    for (wheel = 0; wheel < 4; ++wheel) {
        double along = wheel < 2 ? HALF_BASE : -HALF_BASE;
        double across = (wheel & 1) ? HALF_TRACK : -HALF_TRACK;
        double sign = across > 0.0 ? 1.0 : -1.0;
        double side[3] = { right[0] * sign, 0.0, right[2] * sign };
        double inward = side[0] * turn[0] + side[2] * turn[1];
        double outer = 1.0 - (inward * 12.0 > 0.6 ? 0.6 : (inward * 12.0 < -0.6 ? -0.6 : inward * 12.0));
        double at[3];
        double depth;

        for (axis = 0; axis < 3; ++axis) {
            at[axis] = position[axis] + forward[axis] * along + right[axis] * across;
        }
        at[1] = position[1];
        depth = (ft_render_splashes_puddle_shape(at[0], at[2]) - 0.61) / 0.06;
        if (depth <= 0.0) {
            car->in_water[wheel] = 0;
            continue;
        }
        depth = depth > 1.0 ? 1.0 : depth;
        if (!car->in_water[wheel]) {
            /* Une nouvelle traversée tire son caractère : force et souffle de côté. */
            if (was_dry) {
                car->vigor = 0.65 + 0.7 * random_unit();
                car->drift = random_spread() * 0.12;
                was_dry = 0;
            }
            car->in_water[wheel] = 1;
            car->wake_timer[wheel] = 0;
            entry_burst(at, forward, side, speed, depth * (wheel < 2 ? 1.0 : 0.5), car->vigor);
            add_wake(at, depth * (speed / 6.0 < 0.6 ? 0.6 : speed / 6.0));
        } else if (wheel >= 2 && ++car->wake_timer[wheel] >= WAKE_INTERVAL) {
            car->wake_timer[wheel] = 0;
            add_wake(at, depth * (speed / 8.0 < 0.5 ? 0.5 : speed / 8.0));
        }
        /* Les roues arrière projettent le plus : elles relancent l'eau des avant. */
        wheel_spray(at, forward, side, speed, depth * (wheel < 2 ? 0.7 : 1.0), car, outer);
    }
}

/** @brief Avance les éclaboussures d'une image (voir ft_render_splashes.h). */
void ft_render_splashes_update(int is_wet)
{
    double base_wind[2];
    int car;
    int index;
    int kept = 0;

    /* Vent : il tourne et forcit lentement, autour du vent choisi (docs/ATMOSPHERE_PLAN.md, étape 5),
     * ramené en unités par image ; l'eau n'en prend que la moitié. */
    ft_render_lights_wind(base_wind);
    s_wind[0] = s_wind[0] * 0.995 + random_spread() * 0.004 + base_wind[0] / 60.0 * 0.5 * 0.005;
    s_wind[1] = s_wind[1] * 0.995 + random_spread() * 0.004 + base_wind[1] / 60.0 * 0.5 * 0.005;
    /* Naissances : chaque voiture déclarée, d'après son déplacement depuis l'image précédente. */
    for (car = 0; car < MAX_CARS; ++car) {
        const FtRenderObject *body = car < ft_render_scene_car_count() ? ft_render_scene_car(car, NULL, NULL) : NULL;
        CarState *state = &s_cars[car];
        double position[3];
        double step[3];
        double speed;
        int axis;

        if (body == NULL) {
            state->has_last = 0;
            continue;
        }
        for (axis = 0; axis < 3; ++axis) {
            position[axis] = (double)body->position[axis];
            step[axis] = state->has_last ? position[axis] - state->last_position[axis] : 0.0;
            state->last_position[axis] = position[axis];
        }
        speed = sqrt(step[0] * step[0] + step[2] * step[2]);
        state->has_last = 1;
        if (!is_wet || speed < MIN_SPEED || speed > MAX_STEP) {
            state->in_water[0] = state->in_water[1] = state->in_water[2] = state->in_water[3] = 0;
            continue;
        }
        car_splashes(state, position, step, speed);
    }
    /* Vol : pesanteur, freinage de l'air, vent, rebond sur le sol, effacement. */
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
            shown->velocity[0] += s_wind[0] * 0.14;
            shown->velocity[2] += s_wind[1] * 0.14;
            shown->velocity[1] += 0.02;
            shown->size *= 1.05f;
            shown->opacity = 0.35f * (1.0f - (float)splash.age / (float)splash.life);
        } else if (shown->kind == FT_RENDER_SPLASH_SHEET) {
            /* La nappe s'étale et se défait en vol. */
            shown->velocity[0] = shown->velocity[0] * 0.96 + s_wind[0] * 0.04;
            shown->velocity[2] = shown->velocity[2] * 0.96 + s_wind[1] * 0.04;
            shown->velocity[1] -= GRAVITY;
            shown->size *= 1.025f;
            shown->opacity = 0.3f * (1.0f - (float)splash.age / (float)splash.life);
        } else {
            /* Les fines gouttes freinent plus et suivent davantage le vent que les grosses. */
            double drag = shown->size < 1.0f ? 0.95 : 0.975;

            shown->velocity[0] = shown->velocity[0] * drag + s_wind[0] * (1.0 - drag);
            shown->velocity[2] = shown->velocity[2] * drag + s_wind[1] * (1.0 - drag);
            shown->velocity[1] -= GRAVITY;
            shown->opacity = 1.0f - (float)splash.age / (float)splash.life * 0.6f;
        }
        for (axis = 0; axis < 3; ++axis) {
            shown->position[axis] += shown->velocity[axis];
        }
        if (shown->kind == FT_RENDER_SPLASH_SHEET && shown->position[1] < splash.ground) {
            continue;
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
    /* Rides : elles vieillissent et s'éteignent. */
    kept = 0;
    for (index = 0; index < s_wake_count; ++index) {
        if (++s_wakes[index].age < WAKE_LIFE) {
            s_wakes[kept++] = s_wakes[index];
        }
    }
    s_wake_count = kept;
}

/** @brief Éclaboussures en vol (voir ft_render_splashes.h). */
const FtRenderSplash *ft_render_splashes_get(int *count)
{
    *count = s_shown_count;
    return s_shown;
}

/** @brief Rides en cours sur les flaques (voir ft_render_splashes.h). */
const FtRenderWake *ft_render_splashes_wakes(int *count)
{
    int index;

    for (index = 0; index < s_wake_count; ++index) {
        s_shown_wakes[index].position[0] = s_wakes[index].position[0];
        s_shown_wakes[index].position[1] = s_wakes[index].position[1];
        s_shown_wakes[index].age = (float)((double)s_wakes[index].age / FRAMES_PER_SECOND);
        s_shown_wakes[index].strength = s_wakes[index].strength;
    }
    *count = s_wake_count;
    return s_shown_wakes;
}
