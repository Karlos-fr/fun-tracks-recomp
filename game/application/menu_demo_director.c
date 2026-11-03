/**
 * @file menu_demo_director.c
 * @brief Recomp (docs/MENU_DEMO_PLAN.md, étape 2) : réalisateur de la course de démo des menus
 * (voir menu_demo_director.h).
 *
 * Repères du jeu (mesurés sur la caméra de poursuite d'une course) : y monte ; une voiture de cap h
 * avance selon (cos h, sin h) en (x, z) ; une caméra regarde au cap 900 - h en dixièmes de degré et
 * son inclinaison, en dixièmes de degré, descend sous l'horizontale. La route passe à la hauteur
 * opposée du y de ses objets de piste (mesuré vers le bas). Comme dans la démo d'origine, les
 * caméras filment d'assez haut : le décor ne va pas jusqu'à l'horizon.
 */
#include <math.h>

#include "game/application/menu_demo_director.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/car.h"
#include "game/simulation/race_timing_reset.h"
#include "platform/ft_math.h"

/** Dixièmes de degré par radian. */
#define FT_DIRECTOR_TENTHS_PER_RADIAN 572.957795130822
/** Décalage entre les coordonnées de placement et celles du monde. */
#define FT_DIRECTOR_PLACEMENT_OFFSET 25600.0
/** Pas de la course par seconde (horloge du jeu, 1/36 s). */
#define FT_DIRECTOR_STEPS_PER_SECOND 36.0
/** Inclinaison minimale d'une caméra (dixièmes de degré) : le haut de l'image reste sous l'horizon. */
#define FT_DIRECTOR_MINIMUM_PITCH 320.0

/** Genres de plans. */
typedef enum FtDirectorShotKind {
    FT_SHOT_CRANE, /* Grue au-dessus de la route, devant la voiture, qui la regarde passer. */
    FT_SHOT_CHASE, /* Caméra de poursuite du jeu. */
    FT_SHOT_FRONT, /* Travelling devant la voiture, en surplomb, tourné vers elle. */
    FT_SHOT_HIGH,  /* Vue plongeante, très haut au-dessus de la voiture. */
    FT_SHOT_ORBIT  /* Tour lent autour de la voiture. */
} FtDirectorShotKind;

/** Suite des plans, reprise en boucle ; le départ est filmé par une grue. */
static const FtDirectorShotKind k_shot_sequence[] = {
    FT_SHOT_CRANE, FT_SHOT_FRONT, FT_SHOT_CRANE, FT_SHOT_HIGH, FT_SHOT_ORBIT, FT_SHOT_CHASE,
    FT_SHOT_CRANE, FT_SHOT_FRONT, FT_SHOT_ORBIT, FT_SHOT_CRANE, FT_SHOT_CHASE, FT_SHOT_HIGH
};
#define FT_DIRECTOR_SEQUENCE_LENGTH ((int)(sizeof(k_shot_sequence) / sizeof(k_shot_sequence[0])))

/** Plan du réalisateur. */
typedef struct FtDirectorShot {
    int number;             /* Rang du plan depuis le départ. */
    FtDirectorShotKind kind;
    int32_t car;            /* Voiture filmée. */
    double start_time;      /* Temps de la course au début du plan (pas de 1/36 s). */
    double duration;        /* Durée prévue, en pas. */
    double anchor[3];       /* Grue : position de la caméra. */
    int32_t anchor_segment; /* Grue : segment de piste sous la caméra (avancée dans la course). */
    double side;            /* -1 ou 1 : côté de la route, sens de l'orbite. */
    double height;          /* Hauteur de la caméra au-dessus de la voiture. */
} FtDirectorShot;

/** Plan en cours. */
static FtDirectorShot s_shot;

/** Pseudo-hasard du réalisateur : même suite à chaque lancement. */
static uint32_t s_random;

/**
 * @brief Nombre pseudo-aléatoire suivant (générateur congruentiel), sur 24 bits.
 * @return Le nombre, de 0 à 2^24 - 1.
 */
static uint32_t next_random(void)
{
    s_random = s_random * 1664525u + 1013904223u;
    return s_random >> 8;
}

/**
 * @brief Nombre au hasard entre minimum et maximum.
 * @param minimum Plus petite valeur.
 * @param maximum Plus grande valeur.
 * @return Le nombre tiré.
 */
static double random_between(double minimum, double maximum)
{
    return minimum + (maximum - minimum) * (double)(next_random() & 0xFFFF) / 65535.0;
}

/**
 * @brief Voiture de rang index.
 * @param index Rang de la voiture.
 * @return La voiture.
 */
static const FtSimCar *car_at(int32_t index)
{
    return &((const FtSimCar *)g_car_state_base)[index];
}

/**
 * @brief Avancée d'une voiture dans la course, en segments de piste.
 * @param car Voiture.
 * @return Tours faits fois le nombre de segments, plus le segment en cours.
 */
static int32_t car_progress(const FtSimCar *car)
{
    int32_t segment = car->track_segment < 0 ? -car->track_segment : car->track_segment;

    return car->laps_completed * g_sim_track_segment_count + segment;
}

/**
 * @brief Point de la route d'un segment de piste : position de son objet de piste, à la hauteur de la route.
 * @param segment Segment de piste (ramené au tour).
 * @param out Reçoit le point (x, y, z).
 */
static void segment_position(int32_t segment, double out[3])
{
    const FtSimPlacement *placement;

    segment %= g_sim_track_segment_count;
    if (segment < 0) {
        segment += g_sim_track_segment_count;
    }
    placement = &g_sim_level_placements->records[g_race_track_segments[segment].forward_placement];
    out[0] = placement->x + FT_DIRECTOR_PLACEMENT_OFFSET;
    out[1] = -(double)placement->y;
    out[2] = placement->z + FT_DIRECTOR_PLACEMENT_OFFSET;
}

/**
 * @brief Vise target depuis la position de la caméra, sans relever la caméra sous l'inclinaison minimale.
 * @param camera Caméra, dont les angles sont changés.
 * @param target Point visé (x, y, z).
 */
static void look_at(FtMenuDemoCamera *camera, const double target[3])
{
    double dx = target[0] - camera->position[0];
    double dy = camera->position[1] - target[1];
    double dz = target[2] - camera->position[2];
    double yaw = 900.0 - atan2(dz, dx) * FT_DIRECTOR_TENTHS_PER_RADIAN;
    double pitch = atan2(dy, sqrt(dx * dx + dz * dz)) * FT_DIRECTOR_TENTHS_PER_RADIAN;

    while (yaw < 0.0) {
        yaw += 3600.0;
    }
    while (yaw >= 3600.0) {
        yaw -= 3600.0;
    }
    camera->yaw_tenth_degree = yaw;
    camera->pitch_tenth_degree = pitch < FT_DIRECTOR_MINIMUM_PITCH ? FT_DIRECTOR_MINIMUM_PITCH : pitch;
}

/**
 * @brief Voiture en tête de la course.
 * @return Son rang.
 */
static int32_t leading_car(void)
{
    int32_t best = 0;
    int32_t index;

    for (index = 1; index < g_sim_active_car_count; ++index) {
        if (car_progress(car_at(index)) > car_progress(car_at(best))) {
            best = index;
        }
    }
    return best;
}

/**
 * @brief Voiture talonnée par une autre (bagarre).
 * @return Son rang, ou -1 sans bagarre.
 */
static int32_t car_in_a_fight(void)
{
    int32_t index;
    int32_t other;

    for (index = 0; index < g_sim_active_car_count; ++index) {
        for (other = 0; other < g_sim_active_car_count; ++other) {
            int32_t gap = car_progress(car_at(index)) - car_progress(car_at(other));

            if (other != index && gap >= 0 && gap <= 2) {
                return other;
            }
        }
    }
    return -1;
}

/**
 * @brief Choisit la voiture du plan : la tête, une bagarre, ou une voiture au hasard.
 * @return Le rang de la voiture choisie.
 */
static int32_t choose_car(void)
{
    uint32_t choice = next_random() % 4;

    if (choice == 0) {
        return leading_car();
    }
    if (choice == 1 && car_in_a_fight() >= 0) {
        return car_in_a_fight();
    }
    return (int32_t)(next_random() % (uint32_t)g_sim_active_car_count);
}

/** @brief Commence le plan suivant. */
static void start_shot(void)
{
    const FtSimCar *car;

    s_shot.kind = k_shot_sequence[s_shot.number % FT_DIRECTOR_SEQUENCE_LENGTH];
    s_shot.car = s_shot.number == 0 ? leading_car() : choose_car();
    s_shot.start_time = g_ghost_frame_time;
    s_shot.duration = random_between(4.0, 6.0) * FT_DIRECTOR_STEPS_PER_SECOND;
    s_shot.side = (next_random() & 1) != 0 ? 1.0 : -1.0;
    car = car_at(s_shot.car);
    switch (s_shot.kind) {
    case FT_SHOT_CRANE: {
        double here[3];
        double next[3];
        double length;
        int32_t ahead = s_shot.number == 0 ? 3 : (int32_t)random_between(4.0, 6.0);
        double offset = random_between(100.0, 250.0) * s_shot.side;

        /* La grue attend la voiture au-dessus de la route, un peu sur le côté ; le plan dure
         * jusqu'à ce qu'elle s'éloigne (au départ, le temps que le feu passe au vert). */
        s_shot.anchor_segment = car_progress(car) + ahead;
        segment_position(s_shot.anchor_segment, here);
        segment_position(s_shot.anchor_segment + 1, next);
        length = sqrt((next[0] - here[0]) * (next[0] - here[0]) + (next[2] - here[2]) * (next[2] - here[2]));
        if (length < 1.0) {
            length = 1.0;
        }
        s_shot.anchor[0] = here[0] - (next[2] - here[2]) / length * offset;
        s_shot.anchor[1] = here[1] + random_between(650.0, 900.0);
        s_shot.anchor[2] = here[2] + (next[0] - here[0]) / length * offset;
        s_shot.duration = (s_shot.number == 0 ? 12.0 : 9.0) * FT_DIRECTOR_STEPS_PER_SECOND;
        break;
    }
    case FT_SHOT_FRONT:
        s_shot.height = random_between(400.0, 520.0);
        break;
    case FT_SHOT_HIGH:
        s_shot.height = random_between(1000.0, 1300.0);
        break;
    case FT_SHOT_ORBIT:
        s_shot.height = random_between(550.0, 750.0);
        break;
    case FT_SHOT_CHASE:
    default:
        break;
    }
}

/** @brief Repart du premier plan. */
void ft_menu_demo_director_reset(void)
{
    s_random = 1997u;
    s_shot.number = 0;
    start_shot();
}

/**
 * @brief Le plan en cours est fini : durée passée, ou, pour la grue, voiture éloignée.
 * @return Non nul si le plan est fini.
 */
static int is_shot_over(void)
{
    double elapsed = g_ghost_frame_time - s_shot.start_time;

    if (s_shot.kind == FT_SHOT_CRANE) {
        int32_t passed = car_progress(car_at(s_shot.car)) - s_shot.anchor_segment;

        return elapsed >= s_shot.duration || (passed >= 3 && elapsed >= 2.0 * FT_DIRECTOR_STEPS_PER_SECOND);
    }
    return elapsed >= s_shot.duration;
}

/** @brief Avance le réalisateur et donne la caméra de l'image (voir menu_demo_director.h). */
void ft_menu_demo_director_update(FtMenuDemoCamera *camera)
{
    const FtSimCar *car;
    const FtSimCarCamera *car_camera;
    double target[3];
    double heading;
    double angle;

    if (is_shot_over()) {
        ++s_shot.number;
        start_shot();
    }
    car = car_at(s_shot.car);
    car_camera = FT_SIM_CAR_CAMERA(s_shot.car);
    camera->observed_car = s_shot.car;
    target[0] = car->position_x;
    target[1] = car->position_y;
    target[2] = car->position_z;
    /* Cap lissé de la voiture : celui de sa caméra de poursuite. */
    heading = car_camera->yaw_rad;

    switch (s_shot.kind) {
    case FT_SHOT_CHASE:
        camera->position[0] = car_camera->chase_x;
        camera->position[1] = car_camera->extra_height + car_camera->height;
        camera->position[2] = car_camera->chase_z;
        camera->pitch_tenth_degree =
            car_camera->pitch_tenth_deg + car_camera->base_pitch_tenth_deg + car_camera->recovery_tilt_tenth_deg;
        camera->yaw_tenth_degree = car_camera->yaw_tenth_deg;
        return;
    case FT_SHOT_FRONT:
        camera->position[0] = car->position_x + ft_cos(heading) * 520.0;
        camera->position[1] = car->position_y + s_shot.height;
        camera->position[2] = car->position_z + ft_sin(heading) * 520.0;
        break;
    case FT_SHOT_HIGH:
        camera->position[0] = car->position_x - ft_cos(heading) * 300.0;
        camera->position[1] = car->position_y + s_shot.height;
        camera->position[2] = car->position_z - ft_sin(heading) * 300.0;
        break;
    case FT_SHOT_ORBIT:
        angle = heading + s_shot.side * (g_ghost_frame_time - s_shot.start_time) / FT_DIRECTOR_STEPS_PER_SECOND * 0.35;
        camera->position[0] = car->position_x + ft_cos(angle) * 650.0;
        camera->position[1] = car->position_y + s_shot.height;
        camera->position[2] = car->position_z + ft_sin(angle) * 650.0;
        break;
    case FT_SHOT_CRANE:
    default:
        camera->position[0] = s_shot.anchor[0];
        camera->position[1] = s_shot.anchor[1];
        camera->position[2] = s_shot.anchor[2];
        break;
    }
    look_at(camera, target);
}
