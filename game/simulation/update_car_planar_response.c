/*
 * ft_sim_update_car_vertical_transition, ft_sim_integrate_car_planar_position, ft_sim_update_car_planar_response: one
 * original source file (0x00423EA0, 0x00423F00, 0x00423F70).
 * Boundary with the next file (emit_car_impact_sound_and_particles): 0.5 at 0x00479BB8
 * and 0x00479C00; 3.0 at 0x00479BD8 and 0x00479C28.
 * No duplicated constant between ft_sim_update_car_vertical_transition (5.0),
 * ft_sim_integrate_car_planar_position (1/72) and ft_sim_update_car_planar_response: no proven
 * boundary, kept together; the three pools follow each other (0x00479BA8-0x00479C00).
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_car_planar_response.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* car state motion */
/*
 * Car motion, race/contact state, impact effects and mesh rebuilding.
 */

/* Origine : 0x00423EA0 UpdateCarVerticalTransition. */
/*
 * Release state_270 when the car crosses its vertical transition margin.
 * Parameters: car_index selects a 18508-byte car record.
 * Returns: nothing.
 */
void ft_sim_update_car_vertical_transition(int32_t car_index)
{
    int32_t car_offset;
    unsigned char *car;

    car_offset = car_index * 18508;
    car = FT_CAR_STATE_MOTION_CAR_STATE_BYTES + car_offset;
    if (*(double *)(car + 0x120) + 5.0 >
            *(double *)(car + 0x08) &&
        *(int32_t *)(car + 0x270) == 1) {
        *(int32_t *)(car + 0x270) = 0;
        ((FtSimCar *)g_car_state_base)[car_index].landing_frames = 1;
    }
}

/* Origine : 0x00423F00 IntegrateCarPlanarPosition. */
/*
 * Integrate the two planar coordinates while state_4848 is zero.
 * Parameters: car_index selects the 18508-byte state and 464-byte motion records.
 * Returns: nothing.
 */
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
/*
 * Bound the difference from a car's reference point, rotate it into two
 * response components, and update projected values for type 7 participants.
 *
 * Parameters:
 *   car_index: zero-based index in the car and participant arrays.
 * Returns: nothing.
 */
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
    sine_term = sin(heading) * difference_18;
    response_delta = sine_term + cos(heading) * difference_28;
    car->body_roll_tilt_deg = response_delta * -3.0 + car->body_roll_tilt_deg;
    /* This exact period literal keeps MSVC's second angle on the x87 stack. */
    next_heading = 6.2831853071796;

    heading = next_heading - FT_CAR_STATE_MOTION_CAR->heading_rad;
    FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg =
        (sin(heading) * difference_28 - cos(heading) * difference_18) *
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
        /* A distinct projection pointer keeps the index in EDX and the car
         * offset in ECX, as in the original. */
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
