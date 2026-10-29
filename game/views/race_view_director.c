/**
 * @file race_view_director.c
 * @brief Recomp (docs/MULTIPLAYER_PLAN.md, étape 4) : réalisateur des vues d'une course à plusieurs
 *        joueurs du poste (voir race_view_director.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/views/race_view_director.h"

#include <math.h>
#include <string.h>

#include "game/application/world_asset_loading.h"
#include "game/players/race_humans.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/car.h"
#include "game/simulation/race_timing_reset.h"

/** Images (1/36 s) pendant lesquelles deux joueurs doivent rester proches pour se rejoindre (0,8 s). */
#define JOIN_FRAMES 29
/** Images pendant lesquelles ils doivent rester éloignés pour se séparer (0,5 s). */
#define SPLIT_FRAMES 18
/** Écart de progression (segments de piste) et distance (unités du monde) pour se rejoindre. */
#define JOIN_SEGMENTS 20
#define JOIN_DISTANCE 700.0
/** Écart et distance au-delà desquels deux joueurs réunis se séparent (seuils plus larges). */
#define SPLIT_SEGMENTS 40
#define SPLIT_DISTANCE 1300.0
/** Voitures d'une vue en temps normal, et distance sous laquelle toutes doivent être pour aller au-delà. */
#define NORMAL_GROUP_SIZE 3
#define TIGHT_DISTANCE 450.0
/** Recul de la caméra d'un groupe : de 1 (caméra de poursuite) à MAX_PULL_BACK fois, par pas. */
#define MAX_PULL_BACK 2.0
#define PULL_BACK_STEP 0.1
/** Part de la demi-fenêtre où une voiture doit tenir (marge sur les bords). */
#define FRAME_MARGIN 0.8
/** Amortissement de la caméra d'un groupe, par image. */
#define CAMERA_SMOOTHING 0.2
/** Glissement des fenêtres vers leur place, par image (environ un tiers de seconde). */
#define RECT_SMOOTHING 0.35
/** Dixièmes de degré par radian. */
#define TENTH_PER_RADIAN 572.957795130822

static FtRaceView s_views[FT_RACE_VIEW_MAX];
static int32_t s_view_count;
/** Numéro de la course en cours (ft_race_view_director_reset). */
static uint32_t s_generation;
/** Joueurs réunis deux à deux, et compteurs d'images vers la réunion ou la séparation. */
static uint8_t s_linked[FT_RACE_VIEW_MAX][FT_RACE_VIEW_MAX];
static int32_t s_link_frames[FT_RACE_VIEW_MAX][FT_RACE_VIEW_MAX];
/** Caméra amortie de la vue de groupe de chaque joueur de référence, et si elle est connue. */
static FtRaceViewCamera s_smoothed[FT_RACE_VIEW_MAX];
static uint8_t s_has_smoothed[FT_RACE_VIEW_MAX];
/** Fenêtre affichée à l'image précédente de la vue de chaque joueur, et si elle est connue : les
 *  fenêtres glissent vers leur place quand les vues se partagent ou se rejoignent. */
static double s_shown_rects[FT_RACE_VIEW_MAX][4];
static uint8_t s_has_shown_rect[FT_RACE_VIEW_MAX];

/** Fenêtres de chaque disposition (gauche, haut, largeur, hauteur), pour 1 à 6 vues. */
static const double k_layouts[FT_RACE_VIEW_MAX][FT_RACE_VIEW_MAX][4] = {
    { { 0.0, 0.0, 1.0, 1.0 } },
    { { 0.0, 0.0, 0.5, 1.0 }, { 0.5, 0.0, 0.5, 1.0 } },
    { { 0.0, 0.0, 0.5, 0.5 }, { 0.5, 0.0, 0.5, 0.5 }, { 0.0, 0.5, 1.0, 0.5 } },
    { { 0.0, 0.0, 0.5, 0.5 }, { 0.5, 0.0, 0.5, 0.5 }, { 0.0, 0.5, 0.5, 0.5 }, { 0.5, 0.5, 0.5, 0.5 } },
    { { 0.0, 0.0, 1.0 / 3.0, 0.5 }, { 1.0 / 3.0, 0.0, 1.0 / 3.0, 0.5 }, { 2.0 / 3.0, 0.0, 1.0 / 3.0, 0.5 },
      { 0.0, 0.5, 0.5, 0.5 }, { 0.5, 0.5, 0.5, 0.5 } },
    { { 0.0, 0.0, 1.0 / 3.0, 0.5 }, { 1.0 / 3.0, 0.0, 1.0 / 3.0, 0.5 }, { 2.0 / 3.0, 0.0, 1.0 / 3.0, 0.5 },
      { 0.0, 0.5, 1.0 / 3.0, 0.5 }, { 1.0 / 3.0, 0.5, 1.0 / 3.0, 0.5 }, { 2.0 / 3.0, 0.5, 1.0 / 3.0, 0.5 } },
};

/** @brief Repart de zéro pour une nouvelle course (voir race_view_director.h). */
void ft_race_view_director_reset(void)
{
    memset(s_linked, 0, sizeof(s_linked));
    memset(s_link_frames, 0, sizeof(s_link_frames));
    memset(s_has_smoothed, 0, sizeof(s_has_smoothed));
    memset(s_has_shown_rect, 0, sizeof(s_has_shown_rect));
    s_view_count = 0;
    ++s_generation;
}

/** @brief Numéro de la course en cours (voir race_view_director.h). */
uint32_t ft_race_view_director_generation(void)
{
    return s_generation;
}

/**
 * @brief Dit si un joueur est encore en course (ni arrivé, ni éliminé).
 * @param car Participant.
 * @return 1 si oui, 0 sinon.
 */
static int is_racing(int32_t car)
{
    return g_car_state_base[car].has_finished == 0;
}

/**
 * @brief Segment de piste d'une voiture, dans le sens de la course.
 * @param car Participant.
 * @return Le segment (0 à g_sim_track_segment_count - 1).
 */
static int32_t segment_of(int32_t car)
{
    int32_t segment = g_car_state_base[car].track_segment;

    return segment < 0 ? -segment : segment;
}

/**
 * @brief Distance entre deux voitures, en unités du monde.
 * @param a Premier participant.
 * @param b Second participant.
 * @return La distance.
 */
static double distance_between(int32_t a, int32_t b)
{
    const FtSimCar *first = &g_car_state_base[a];
    const FtSimCar *second = &g_car_state_base[b];
    double dx = first->position_x - second->position_x;
    double dy = first->position_y - second->position_y;
    double dz = first->position_z - second->position_z;

    return sqrt(dx * dx + dy * dy + dz * dz);
}

/**
 * @brief Écart de deux voitures le long du circuit, en segments, sur le tour (la ligne de départ
 *        n'éloigne pas deux voitures qui l'encadrent ; un pont, si : ses segments sont loin de ceux de
 *        la route du dessous).
 * @param a Premier participant.
 * @param b Second participant.
 * @return L'écart, de 0 à la moitié du tour.
 */
static int32_t progress_gap(int32_t a, int32_t b)
{
    int32_t gap = segment_of(a) - segment_of(b);

    if (gap < 0) {
        gap = -gap;
    }
    if (g_sim_track_segment_count > 0 && gap > g_sim_track_segment_count / 2) {
        gap = g_sim_track_segment_count - gap;
    }
    return gap;
}

/**
 * @brief Met à jour la réunion de deux joueurs : seuils et délais de réunion et de séparation.
 * @param a Premier participant.
 * @param b Second participant.
 */
static void update_link(int32_t a, int32_t b)
{
    int is_near;
    int is_far;

    if (!is_racing(a) || !is_racing(b)) {
        s_linked[a][b] = s_linked[b][a] = 0;
        s_link_frames[a][b] = s_link_frames[b][a] = 0;
        return;
    }
    is_near = progress_gap(a, b) <= JOIN_SEGMENTS && distance_between(a, b) <= JOIN_DISTANCE;
    is_far = progress_gap(a, b) > SPLIT_SEGMENTS || distance_between(a, b) > SPLIT_DISTANCE;
    if (!s_linked[a][b]) {
        /* Un compteur négatif (séparation faute de cadrage) remonte d'abord jusqu'à zéro. */
        s_link_frames[a][b] = is_near || s_link_frames[a][b] < 0 ? s_link_frames[a][b] + 1 : 0;
        if (s_link_frames[a][b] >= JOIN_FRAMES) {
            s_linked[a][b] = 1;
            s_link_frames[a][b] = 0;
        }
    } else {
        s_link_frames[a][b] = is_far ? s_link_frames[a][b] + 1 : 0;
        if (s_link_frames[a][b] >= SPLIT_FRAMES) {
            s_linked[a][b] = 0;
            s_link_frames[a][b] = 0;
        }
    }
    s_linked[b][a] = s_linked[a][b];
    s_link_frames[b][a] = s_link_frames[a][b];
}

/**
 * @brief Groupes des joueurs en course : composantes des joueurs réunis.
 * @param count Nombre de joueurs.
 * @param group_of Reçoit le groupe de chaque joueur (-1 : arrêté).
 * @return Nombre de groupes.
 */
static int32_t build_groups(int32_t count, int32_t group_of[FT_RACE_VIEW_MAX])
{
    int32_t groups = 0;
    int32_t car;

    for (car = 0; car < count; ++car) {
        group_of[car] = -1;
    }
    for (car = 0; car < count; ++car) {
        int32_t stack[FT_RACE_VIEW_MAX];
        int32_t depth = 0;

        if (group_of[car] >= 0 || !is_racing(car)) {
            continue;
        }
        group_of[car] = groups;
        stack[depth++] = car;
        while (depth > 0) {
            int32_t current = stack[--depth];
            int32_t other;

            for (other = 0; other < count; ++other) {
                if (group_of[other] < 0 && s_linked[current][other] && is_racing(other)) {
                    group_of[other] = groups;
                    stack[depth++] = other;
                }
            }
        }
        ++groups;
    }
    return groups;
}

/**
 * @brief Caméra de poursuite du jeu d'une voiture, dans les conventions d'une vue.
 * @param car Participant.
 * @param camera Reçoit la caméra.
 */
static void own_camera(int32_t car, FtRaceViewCamera *camera)
{
    const FtSimCarCamera *source = FT_SIM_CAR_CAMERA(car);

    camera->position[0] = source->chase_x;
    camera->position[1] = source->extra_height + source->height;
    camera->position[2] = source->chase_z;
    camera->pitch_tenth = source->pitch_tenth_deg + source->base_pitch_tenth_deg + source->recovery_tilt_tenth_deg;
    camera->yaw_tenth = source->yaw_tenth_deg;
}

/**
 * @brief Dit si une caméra cadre une voiture dans une fenêtre (avec la marge des bords).
 * @param camera Caméra.
 * @param car Participant.
 * @param half_extent Demi-largeur et demi-hauteur de la fenêtre, divisées par la focale.
 * @param depth_bias Profondeur ajoutée par le rendu.
 * @return 1 si la voiture est cadrée, 0 sinon.
 */
static int frames_car(const FtRaceViewCamera *camera, int32_t car, const double half_extent[2], double depth_bias)
{
    /* Mêmes lignes de rotation que le tracé (angles comptés négativement). */
    double pitch = -camera->pitch_tenth / TENTH_PER_RADIAN;
    double yaw = -camera->yaw_tenth / TENTH_PER_RADIAN;
    double cp = cos(pitch), sp = sin(pitch), cy = cos(yaw), sy = sin(yaw);
    const FtSimCar *state = &g_car_state_base[car];
    double rel[3];
    double x;
    double y;
    double z;

    rel[0] = state->position_x - camera->position[0];
    rel[1] = state->position_y - camera->position[1];
    rel[2] = state->position_z - camera->position[2];
    x = cy * rel[0] + sy * rel[2];
    y = sp * sy * rel[0] + cp * rel[1] - sp * cy * rel[2];
    z = -sy * cp * rel[0] + sp * rel[1] + cy * cp * rel[2] + depth_bias;
    if (z <= 1.0) {
        return 0;
    }
    return fabs(x / z) <= half_extent[0] * FRAME_MARGIN && fabs(y / z) <= half_extent[1] * FRAME_MARGIN;
}

/**
 * @brief Tourne une caméra vers un point : son tangage et son cap, dans les conventions du tracé (axe
 *        de visée (-sin cap cos tangage, sin tangage, cos cap cos tangage), angles comptés
 *        négativement).
 * @param camera Caméra, dont la position est donnée ; reçoit ses angles.
 * @param target Point visé.
 */
static void aim_camera(FtRaceViewCamera *camera, const double target[3])
{
    double look[3];
    double length;
    int32_t index;

    for (index = 0; index < 3; ++index) {
        look[index] = target[index] - camera->position[index];
    }
    length = sqrt(look[0] * look[0] + look[1] * look[1] + look[2] * look[2]);
    if (length <= 0.0) {
        return;
    }
    camera->pitch_tenth = -asin(look[1] / length) * TENTH_PER_RADIAN;
    camera->yaw_tenth = -atan2(-look[0], look[2]) * TENTH_PER_RADIAN;
    camera->yaw_tenth = fmod(camera->yaw_tenth + 3600.0, 3600.0);
}

/**
 * @brief Point que vise la caméra de poursuite d'une voiture, au niveau de la voiture (un peu devant
 *        elle) : la caméra d'un groupe vise le même point, reporté au centre du groupe.
 * @param camera Caméra de poursuite.
 * @param height Hauteur de la voiture.
 * @param point Reçoit le point visé.
 */
static void aimed_point(const FtRaceViewCamera *camera, double height, double point[3])
{
    double pitch = -camera->pitch_tenth / TENTH_PER_RADIAN;
    double yaw = -camera->yaw_tenth / TENTH_PER_RADIAN;
    double forward[3];
    double distance;
    int32_t index;

    forward[0] = -sin(yaw) * cos(pitch);
    forward[1] = sin(pitch);
    forward[2] = cos(yaw) * cos(pitch);
    /* Axe qui descend vers la route ; sinon, un point à la distance de la caméra. */
    distance = forward[1] < -0.05 ? (height - camera->position[1]) / forward[1] : 400.0;
    for (index = 0; index < 3; ++index) {
        point[index] = camera->position[index] + forward[index] * distance;
    }
}

/**
 * @brief Caméra d'un groupe : la caméra de poursuite de sa voiture de référence, portée sur le centre des
 *        voitures, reculée juste assez pour les cadrer toutes et tournée vers le point qu'elle vise
 *        devant la voiture, reporté au centre.
 * @param view Vue du groupe (voitures, fenêtre).
 * @param frame_width Largeur de l'image du jeu.
 * @param frame_height Hauteur de l'image du jeu.
 * @param camera Reçoit la caméra.
 * @return 1 si toutes les voitures tiennent dans le recul permis, 0 sinon.
 */
static int group_camera(const FtRaceView *view, int32_t frame_width, int32_t frame_height, FtRaceViewCamera *camera)
{
    const FtSimCar *primary = &g_car_state_base[view->primary_car];
    const FtSimCarCamera *source = FT_SIM_CAR_CAMERA(view->primary_car);
    FtRaceViewCamera base;
    double center[3] = { 0.0, 0.0, 0.0 };
    double offset[3];
    double lead[3];
    double target[3];
    double half_extent[2];
    double focal_y = view->rect[3] * frame_height * 0.005 * 207.45999999999998;
    double focal_x = focal_y * (frame_width * 0.003125 * 253.0) / (frame_height * 0.005 * 207.45999999999998);
    double pull;
    int32_t index;

    own_camera(view->primary_car, &base);
    for (index = 0; index < view->car_count; ++index) {
        const FtSimCar *state = &g_car_state_base[view->cars[index]];

        center[0] += state->position_x / view->car_count;
        center[1] += state->position_y / view->car_count;
        center[2] += state->position_z / view->car_count;
    }
    offset[0] = base.position[0] - primary->position_x;
    offset[1] = base.position[1] - primary->position_y;
    offset[2] = base.position[2] - primary->position_z;
    aimed_point(&base, primary->position_y, lead);
    lead[0] -= primary->position_x;
    lead[1] -= primary->position_y;
    lead[2] -= primary->position_z;
    for (index = 0; index < 3; ++index) {
        target[index] = center[index] + lead[index];
    }
    half_extent[0] = view->rect[2] * frame_width * 0.5 / focal_x;
    half_extent[1] = view->rect[3] * frame_height * 0.5 / focal_y;
    *camera = base;
    for (pull = 1.0; pull <= MAX_PULL_BACK + 1e-9; pull += PULL_BACK_STEP) {
        int is_framed = 1;

        for (index = 0; index < 3; ++index) {
            camera->position[index] = center[index] + offset[index] * pull;
        }
        aim_camera(camera, target);
        for (index = 0; index < view->car_count && is_framed; ++index) {
            is_framed = frames_car(camera, view->cars[index], half_extent, source->depth_bias);
        }
        if (is_framed) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Partage un groupe qui ne tient pas dans une vue : ses voitures en course, rangées dans l'ordre
 *        de la course (segment de piste, la ligne de départ comptée), en deux moitiés, les premiers
 *        d'un côté, les suivants de l'autre ; leurs réunions croisées sont coupées.
 * @param count Nombre de joueurs.
 * @param group_of Groupe de chaque joueur.
 * @param group Groupe à partager.
 */
static void split_group(int32_t count, const int32_t group_of[FT_RACE_VIEW_MAX], int32_t group)
{
    int32_t members[FT_RACE_VIEW_MAX];
    int32_t keys[FT_RACE_VIEW_MAX];
    int32_t member_count = 0;
    int32_t reference = -1;
    int32_t a;
    int32_t b;

    for (a = 0; a < count; ++a) {
        if (group_of[a] == group && is_racing(a)) {
            int32_t segments = g_sim_track_segment_count > 0 ? g_sim_track_segment_count : 1;
            int32_t key;
            int32_t position;

            if (reference < 0) {
                reference = segment_of(a);
            }
            /* Position autour du premier membre, de - la moitié à + la moitié du tour. */
            key = (segment_of(a) - reference + segments + segments / 2) % segments;
            for (position = member_count; position > 0 && keys[position - 1] < key; --position) {
                keys[position] = keys[position - 1];
                members[position] = members[position - 1];
            }
            keys[position] = key;
            members[position] = a;
            ++member_count;
        }
    }
    /* Séparés faute de place : ils ne se rejoignent qu'après un délai plus long (pas de clignotement
     * entre réunion et séparation). */
    for (a = 0; a < (member_count + 1) / 2; ++a) {
        for (b = (member_count + 1) / 2; b < member_count; ++b) {
            int32_t first = members[a];
            int32_t second = members[b];

            s_linked[first][second] = s_linked[second][first] = 0;
            s_link_frames[first][second] = s_link_frames[second][first] = -2 * JOIN_FRAMES;
        }
    }
}

/**
 * @brief Dit si un groupe de plus de NORMAL_GROUP_SIZE voitures est assez serré pour une seule vue.
 * @param view Vue du groupe.
 * @return 1 si toutes ses voitures sont à moins de TIGHT_DISTANCE les unes des autres.
 */
static int is_tight(const FtRaceView *view)
{
    int32_t a;
    int32_t b;

    for (a = 0; a < view->car_count; ++a) {
        for (b = a + 1; b < view->car_count; ++b) {
            if (distance_between(view->cars[a], view->cars[b]) > TIGHT_DISTANCE) {
                return 0;
            }
        }
    }
    return 1;
}

/**
 * @brief Amortit la caméra d'un groupe : elle part de la caméra de poursuite de sa voiture de
 *        référence et rejoint sa cible peu à peu.
 * @param view Vue du groupe ; sa caméra est amortie.
 */
static void smooth_camera(FtRaceView *view)
{
    FtRaceViewCamera *previous = &s_smoothed[view->primary_car];
    double yaw_step;
    int32_t index;

    if (!s_has_smoothed[view->primary_car]) {
        own_camera(view->primary_car, previous);
        s_has_smoothed[view->primary_car] = 1;
    }
    for (index = 0; index < 3; ++index) {
        previous->position[index] += (view->camera.position[index] - previous->position[index]) * CAMERA_SMOOTHING;
    }
    previous->pitch_tenth += (view->camera.pitch_tenth - previous->pitch_tenth) * CAMERA_SMOOTHING;
    yaw_step = fmod(view->camera.yaw_tenth - previous->yaw_tenth + 5400.0, 3600.0) - 1800.0;
    previous->yaw_tenth = fmod(previous->yaw_tenth + yaw_step * CAMERA_SMOOTHING + 3600.0, 3600.0);
    view->camera = *previous;
}

/**
 * @brief Joueur encore en course le plus proche d'un joueur arrêté, que sa vue suit.
 * @param count Nombre de joueurs.
 * @param car Joueur arrêté.
 * @return Le joueur suivi, ou -1 si plus aucun ne court.
 */
static int32_t nearest_racer(int32_t count, int32_t car)
{
    int32_t best = -1;
    double best_distance = 0.0;
    int32_t other;

    for (other = 0; other < count; ++other) {
        if (other != car && is_racing(other) && (best < 0 || distance_between(car, other) < best_distance)) {
            best = other;
            best_distance = distance_between(car, other);
        }
    }
    return best;
}

/**
 * @brief Transitions : chaque vue part de la fenêtre où sa voiture de référence était affichée et
 *        glisse vers sa place (une vue qui se partage s'ouvre depuis sa fenêtre, des vues qui se
 *        rejoignent se referment l'une sur l'autre) ; les fenêtres affichées sont notées pour chaque
 *        joueur.
 */
static void slide_rects(void)
{
    int32_t view_index;
    int32_t index;

    for (view_index = 0; view_index < s_view_count; ++view_index) {
        FtRaceView *view = &s_views[view_index];
        int32_t car = view->primary_car;

        if (s_has_shown_rect[car]) {
            for (index = 0; index < 4; ++index) {
                double shown = s_shown_rects[car][index] + (view->rect[index] - s_shown_rects[car][index]) * RECT_SMOOTHING;

                /* Arrivée exacte quand l'écart devient invisible. */
                view->rect[index] = fabs(shown - view->rect[index]) < 0.002 ? view->rect[index] : shown;
            }
        }
    }
    for (view_index = 0; view_index < s_view_count; ++view_index) {
        const FtRaceView *view = &s_views[view_index];

        for (index = 0; index < view->car_count; ++index) {
            memcpy(s_shown_rects[view->cars[index]], view->rect, sizeof(view->rect));
            s_has_shown_rect[view->cars[index]] = 1;
        }
    }
}

/** @brief Avance le réalisateur d'une image (voir race_view_director.h). */
void ft_race_view_director_update(int32_t frame_width, int32_t frame_height)
{
    int32_t count = ft_race_human_count();
    int32_t group_of[FT_RACE_VIEW_MAX];
    int32_t groups;
    int32_t attempt;
    int32_t a;
    int32_t b;
    int32_t view_index;

    if (count > FT_RACE_VIEW_MAX) {
        count = FT_RACE_VIEW_MAX;
    }
    for (a = 0; a < count; ++a) {
        for (b = a + 1; b < count; ++b) {
            update_link(a, b);
        }
    }
    /* Groupes, puis coupures tant qu'un groupe est trop grand ou ne tient pas dans sa vue. */
    for (attempt = 0; attempt < FT_RACE_VIEW_MAX * FT_RACE_VIEW_MAX; ++attempt) {
        int is_valid = 1;

        groups = build_groups(count, group_of);
        /* Joueurs arrêtés : chacun suit le groupe du joueur en course le plus proche. */
        for (a = 0; a < count; ++a) {
            if (group_of[a] < 0) {
                int32_t followed = nearest_racer(count, a);

                group_of[a] = followed >= 0 ? group_of[followed] : -1;
            }
        }
        if (groups == 0) {
            /* Tous arrêtés : une vue, celle du premier joueur (fin de course du jeu). */
            s_view_count = 1;
            memset(&s_views[0], 0, sizeof(s_views[0]));
            memcpy(s_views[0].rect, k_layouts[0][0], sizeof(s_views[0].rect));
            s_views[0].car_count = 1;
            s_views[0].cars[0] = 0;
            s_views[0].primary_car = 0;
            s_views[0].is_own_camera = 1;
            return;
        }
        s_view_count = groups;
        for (view_index = 0; view_index < groups; ++view_index) {
            FtRaceView *view = &s_views[view_index];

            memset(view, 0, sizeof(*view));
            memcpy(view->rect, k_layouts[groups - 1][view_index], sizeof(view->rect));
            view->primary_car = -1;
            for (a = 0; a < count; ++a) {
                if (group_of[a] == view_index) {
                    view->cars[view->car_count++] = a;
                    /* Voiture de référence : le premier joueur encore en course du groupe. */
                    if (view->primary_car < 0 && is_racing(a)) {
                        view->primary_car = a;
                    }
                }
            }
        }
        for (view_index = 0; view_index < groups && is_valid; ++view_index) {
            FtRaceView *view = &s_views[view_index];
            int32_t racers = 0;

            for (a = 0; a < view->car_count; ++a) {
                racers += is_racing(view->cars[a]);
            }
            if (racers <= 1) {
                view->is_own_camera = 1;
                continue;
            }
            if ((racers > NORMAL_GROUP_SIZE && !is_tight(view)) ||
                !group_camera(view, frame_width, frame_height, &view->camera)) {
                split_group(count, group_of, view_index);
                is_valid = 0;
            }
        }
        if (is_valid) {
            break;
        }
    }
    for (view_index = 0; view_index < s_view_count; ++view_index) {
        if (!s_views[view_index].is_own_camera) {
            smooth_camera(&s_views[view_index]);
        } else {
            s_has_smoothed[s_views[view_index].primary_car] = 0;
        }
    }
    slide_rects();
}

/** @brief Vues de l'image en cours (voir race_view_director.h). */
const FtRaceView *ft_race_view_director_views(int32_t *count)
{
    *count = s_view_count;
    return s_views;
}
