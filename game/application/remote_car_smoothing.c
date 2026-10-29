/**
 * @file remote_car_smoothing.c
 * @brief Recomp : lissage de l'affichage des voitures distantes (voir remote_car_smoothing.h).
 *
 * Origine : aucune ; ajout de la recomp (docs/NETWORK_PLAN.md, étape 4).
 */
#include "game/application/remote_car_smoothing.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/car.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/pause_menu_overlay.h"

/** Voitures suivies au plus. */
#define MAX_CARS 8
/** Part du décalage gardée à chaque image du jeu (1/36 s) : il s'efface en une dizaine d'images. */
#define OFFSET_KEPT_PER_FRAME 0.8
/** Correction : pas d'image qui s'écarte du pas habituel de plus de cette part, et au moins de
 *  MIN_CORRECTION unités du monde. */
#define CORRECTION_SHARE 0.5
#define MIN_CORRECTION 2.0
/** Au-delà (voiture replacée après une chute, départ), la voiture est montée telle quelle. */
#define MAX_CORRECTION 400.0
/** Part du pas d'une image qui entre dans le pas habituel. */
#define STEP_FOLLOW 0.3

/** Lissage d'une voiture distante. */
typedef struct SmoothedCar {
    int has_previous;     /**< Position de l'image d'avant connue. */
    double previous[3];   /**< Position simulée à l'image d'avant. */
    double usual_step[3]; /**< Pas habituel d'une image, sans les corrections. */
    double offset[3];     /**< Décalage de l'affichage. */
    double saved[3];      /**< Position simulée, mise de côté pendant le placement des objets. */
    int is_shifted;       /**< Position remplacée par la position affichée. */
} SmoothedCar;

static SmoothedCar s_cars[MAX_CARS];
/** Outil d'essai : avec FT_NET_MOTION_LOG=1, la position affichée de chaque voiture distante est
 *  écrite dans motion.txt du dossier de sortie du harnais (FT_HARNESS_OUTPUT), une ligne par voiture
 *  et par image (tools/net/remote_motion.py --log). */
static FILE *s_log;
static int s_is_log_checked;

/**
 * @brief Dit si une voiture est commandée par un autre poste (même règle que la mise à jour des
 *        voitures, update_race_cars.c).
 * @param car_index Voiture.
 * @return 1 si oui, 0 sinon.
 */
static int is_remote_car(int32_t car_index)
{
    int32_t kind = FT_SIM_PARTICIPANT(car_index)->driver_kind;

    return (kind == 2 && car_index != 0) || (kind == 1 && g_race_network_mode == 4);
}

/** @brief Oublie l'état du lissage (voir remote_car_smoothing.h). */
void ft_remote_smoothing_reset(void)
{
    int index;

    for (index = 0; index < MAX_CARS; ++index) {
        s_cars[index].has_previous = 0;
        s_cars[index].offset[0] = s_cars[index].offset[1] = s_cars[index].offset[2] = 0.0;
        s_cars[index].is_shifted = 0;
    }
}

/**
 * @brief Écrit la position affichée d'une voiture dans le journal d'essai, s'il est demandé.
 * @param car_index Voiture.
 * @param position Position affichée.
 */
static void log_position(int32_t car_index, const double position[3])
{
    if (!s_is_log_checked) {
        const char *wanted = getenv("FT_NET_MOTION_LOG");
        const char *directory = getenv("FT_HARNESS_OUTPUT");
        char path[1024];

        s_is_log_checked = 1;
        if (wanted != NULL && wanted[0] == '1') {
            snprintf(path, sizeof(path), "%s/motion.txt", directory != NULL ? directory : ".");
            s_log = fopen(path, "w");
        }
    }
    if (s_log != NULL) {
        fprintf(s_log, "%d %.3f %.3f %.3f\n", (int)car_index, position[0], position[1], position[2]);
    }
}

/** @brief Avance le lissage d'une voiture et la montre décalée (voir remote_car_smoothing.h). */
void ft_remote_smoothing_begin_car(int32_t car_index)
{
    SmoothedCar *smoothed;
    FtSimCar *car;
    double position[3];
    double kept;
    int axis;

    if (car_index < 0 || car_index >= MAX_CARS || g_race_network_mode == 2) {
        return;
    }
    smoothed = &s_cars[car_index];
    if (!is_remote_car(car_index)) {
        smoothed->has_previous = 0;
        return;
    }
    car = FT_SIM_CAR(car_index);
    position[0] = car->position_x;
    position[1] = car->position_y;
    position[2] = car->position_z;
    if (smoothed->has_previous) {
        double step[3];
        double deviation = 0.0;
        double usual = 0.0;

        for (axis = 0; axis < 3; ++axis) {
            step[axis] = position[axis] - smoothed->previous[axis];
            deviation += (step[axis] - smoothed->usual_step[axis]) * (step[axis] - smoothed->usual_step[axis]);
            usual += smoothed->usual_step[axis] * smoothed->usual_step[axis];
        }
        deviation = sqrt(deviation);
        usual = sqrt(usual);
        for (axis = 0; axis < 3; ++axis) {
            if (deviation > MAX_CORRECTION) {
                /* Voiture replacée : montrée telle quelle. */
                smoothed->offset[axis] = 0.0;
                smoothed->usual_step[axis] = 0.0;
            } else if (deviation > MIN_CORRECTION && deviation > CORRECTION_SHARE * usual) {
                /* Correction d'un paquet : l'affichage garde le pas habituel. */
                smoothed->offset[axis] -= step[axis] - smoothed->usual_step[axis];
            } else {
                smoothed->usual_step[axis] += (step[axis] - smoothed->usual_step[axis]) * STEP_FOLLOW;
            }
        }
    } else {
        for (axis = 0; axis < 3; ++axis) {
            smoothed->usual_step[axis] = 0.0;
            smoothed->offset[axis] = 0.0;
        }
    }
    kept = pow(OFFSET_KEPT_PER_FRAME, g_app_simulation_frame_delta);
    for (axis = 0; axis < 3; ++axis) {
        smoothed->previous[axis] = position[axis];
        smoothed->offset[axis] *= kept;
        smoothed->saved[axis] = position[axis];
        position[axis] += smoothed->offset[axis];
    }
    smoothed->has_previous = 1;
    smoothed->is_shifted = 1;
    car->position_x = position[0];
    car->position_y = position[1];
    car->position_z = position[2];
    log_position(car_index, position);
}

/** @brief Rétablit la position simulée (voir remote_car_smoothing.h). */
void ft_remote_smoothing_end_car(int32_t car_index)
{
    SmoothedCar *smoothed;
    FtSimCar *car;

    if (car_index < 0 || car_index >= MAX_CARS || !s_cars[car_index].is_shifted) {
        return;
    }
    smoothed = &s_cars[car_index];
    car = FT_SIM_CAR(car_index);
    car->position_x = smoothed->saved[0];
    car->position_y = smoothed->saved[1];
    car->position_z = smoothed->saved[2];
    smoothed->is_shifted = 0;
}
