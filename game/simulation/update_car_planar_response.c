/**
 * @file update_car_planar_response.c
 * @brief Transition verticale, position dans le plan et réponse d'une voiture à son point
 * de référence (0x00423EA0, 0x00423F00, 0x00423F70), un seul fichier d'origine.
 *
 * Limite : 0,5 et 3,0 répétés avec emit_car_impact_sound_and_particles (après) ; les trois réserves
 * se suivent (0x00479BA8-0x00479C00).
 */
#include "game/simulation/update_car_planar_response.h"
#include "platform/ft_math.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/world/transparent_sprite_object_update.h"

/*
 * Car motion, race/contact state, impact effects and mesh rebuilding.
 */

/* Origine : 0x00423EA0 UpdateCarVerticalTransition. */
void ft_sim_update_car_vertical_transition(int32_t car_index)
{
    int32_t car_offset;
    unsigned char *car;

    car_offset = car_index * (int32_t)sizeof(FtSimCar);
    car = FT_CAR_STATE_MOTION_CAR_STATE_BYTES + car_offset;
    if (*(double *)(car + 0x120) + 5.0 >
            *(double *)(car + 0x08) &&
        *(int32_t *)(car + 0x270) == 1) {
        *(int32_t *)(car + 0x270) = 0;
        ((FtSimCar *)g_car_state_base)[car_index].landing_frames = 1;
    }
}

/* Origine : 0x00423F00 IntegrateCarPlanarPosition. */
/** Avance la position de la voiture dans le plan (hors voiture pilotée par
 *  le réseau). */
void __cdecl ft_sim_integrate_car_planar_position(int32_t car_index)
{
    if (((FtSimCar *)g_car_state_base)[car_index].is_network_driven == 0) {
        ((FtSimCarBody *)g_car_motion_base)[car_index].position_x_m +=
            ((FtSimCarBody *)g_car_motion_base)[car_index].velocity_x_mps *
            0.013888888888888888;
        ((FtSimCarBody *)g_car_motion_base)[car_index].position_z_m +=
            ((FtSimCarBody *)g_car_motion_base)[car_index].velocity_z_mps *
            0.013888888888888888;
    }
}

/* Origine : 0x00423F70 UpdateCarPlanarResponse. */
/** Borne l'écart de la voiture à son point de référence, le tourne en deux
 *  composantes de réponse et met à jour les valeurs projetées des
 *  participants de genre 7. */
void __cdecl ft_sim_update_car_planar_response(int car_index)
{
    /* Local order and store placement preserve the measured MSVC 4.2 allocation. */
    double difference_28;
    double heading;
    FtSimCar *car;
    double sine_term;
    double difference_18;
    double response_delta;
    double next_heading;

    car = FT_CAR_STATE_MOTION_CAR;
    difference_18 = car->velocity_x - car->previous_velocity_x;
    difference_28 = car->velocity_z - car->previous_velocity_z;

    if (difference_18 > 0.5) {
        difference_18 = 0.5;
    }
    if (difference_18 < -0.5) {
        difference_18 = -0.5;
    }
    if (difference_28 > 0.5) {
        difference_28 = 0.5;
    }
    if (difference_28 < -0.5) {
        difference_28 = -0.5;
    }

    heading = 6.2831853071796 - car->heading_rad;
    sine_term = ft_sin(heading) * difference_18;
    response_delta = sine_term + ft_cos(heading) * difference_28;
    car->body_roll_tilt_deg = response_delta * -3.0 + car->body_roll_tilt_deg;
    next_heading = 6.2831853071796;

    heading = next_heading - FT_CAR_STATE_MOTION_CAR->heading_rad;
    FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg =
        (ft_sin(heading) * difference_28 - ft_cos(heading) * difference_18) *
        3.0 +
        FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg;

    FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg = FT_CAR_STATE_MOTION_CAR->body_pitch_damping * FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg;
    FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg = FT_CAR_STATE_MOTION_CAR->body_roll_damping * FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg;

    car = FT_CAR_STATE_MOTION_CAR;
    if (car->body_pitch_limit_deg < car->body_pitch_tilt_deg) {
        car->body_pitch_tilt_deg = car->body_pitch_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (-car->body_pitch_limit_deg > car->body_pitch_tilt_deg) {
        car->body_pitch_tilt_deg = -car->body_pitch_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (car->body_roll_limit_deg < car->body_roll_tilt_deg) {
        car->body_roll_tilt_deg = car->body_roll_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (-car->body_roll_limit_deg > car->body_roll_tilt_deg) {
        car->body_roll_tilt_deg = -car->body_roll_limit_deg;
    }

    if (7 == FT_CAR_STATE_MOTION_PARTICIPANTS[car_index].vehicle_model) {
        int32_t output_offset = car_index * 200;
        FtSimCar *projection_car = FT_CAR_STATE_MOTION_CAR;

        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 20), 0) =
            (int32_t)(projection_car->body_pitch_tilt_deg * 0.15 + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 28), 0) =
            (int32_t)(projection_car->body_roll_tilt_deg * 0.15 + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 28), 4) =
            (int32_t)(projection_car->body_pitch_tilt_deg * 0.4 + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 40), 0) =
            (int32_t)(projection_car->body_roll_tilt_deg * 0.4 + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 40), 4) =
            (int32_t)(projection_car->body_pitch_tilt_deg + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 52), 0) =
            (int32_t)(projection_car->body_roll_tilt_deg + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 132), 0) =
            g_race_view_width_scale * 50;
        FT_CAR_STATE_MOTION_OUTPUT((g_sim_car_special_bounds + 132), 4) =
            g_race_view_height_scale * 50;
    }
}
