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
#include "simulation/update_car_planar_response.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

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
void ft_sim_update_car_vertical_transition(long car_index)
{
    long car_offset;
    unsigned char *car;

    car_offset = car_index * 18508;
    car = FT_CAR_STATE_MOTION_CAR_STATE_BYTES + car_offset;
    if (*(double *)(car + 0x120) + 5.0 >
            *(double *)(car + 0x08) &&
        *(long *)(car + 0x270) == 1) {
        *(long *)(car + 0x270) = 0;
        ((FtSimCar *)g_car_state_base)[car_index].landing_frames = 1;
    }
}

/* Origine : 0x00423F00 IntegrateCarPlanarPosition. */
/*
 * Integrate the two planar coordinates while state_4848 is zero.
 * Parameters: car_index selects the 18508-byte state and 464-byte motion records.
 * Returns: nothing.
 */
void __cdecl ft_sim_integrate_car_planar_position(long car_index)
{
    if (((FtSimCar *)g_car_state_base)[car_index].is_network_driven == 0) {
        ((FtCarMotionView *)g_car_motion_base)[car_index].planar_position_68 +=
            ((FtCarMotionView *)g_car_motion_base)[car_index].planar_velocity_78 *
            0.013888888888888888;
        ((FtCarMotionView *)g_car_motion_base)[car_index].planar_position_70 +=
            ((FtCarMotionView *)g_car_motion_base)[car_index].planar_velocity_80 *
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
    car->body_pitch_tilt_deg = response_delta * -3.0 + car->body_pitch_tilt_deg;
    /* This exact period literal keeps MSVC's second angle on the x87 stack. */
    next_heading = 6.2831853071796;

    heading = next_heading - FT_CAR_STATE_MOTION_CAR->heading_rad;
    FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg =
        (sin(heading) * difference_28 - cos(heading) * difference_18) *
        3.0 +
        FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg;

    FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg = FT_CAR_STATE_MOTION_CAR->body_roll_damping * FT_CAR_STATE_MOTION_CAR->body_roll_tilt_deg;
    FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg = FT_CAR_STATE_MOTION_CAR->body_pitch_damping * FT_CAR_STATE_MOTION_CAR->body_pitch_tilt_deg;

    car = FT_CAR_STATE_MOTION_CAR;
    if (car->body_roll_limit_deg < car->body_roll_tilt_deg) {
        car->body_roll_tilt_deg = car->body_roll_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (-car->body_roll_limit_deg > car->body_roll_tilt_deg) {
        car->body_roll_tilt_deg = -car->body_roll_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (car->body_pitch_limit_deg < car->body_pitch_tilt_deg) {
        car->body_pitch_tilt_deg = car->body_pitch_limit_deg;
    }
    car = FT_CAR_STATE_MOTION_CAR;
    if (-car->body_pitch_limit_deg > car->body_pitch_tilt_deg) {
        car->body_pitch_tilt_deg = -car->body_pitch_limit_deg;
    }

    if (7 == FT_CAR_STATE_MOTION_PARTICIPANTS[car_index].type_00) {
        /* A distinct projection pointer keeps the index in EDX and the car
         * offset in ECX, as in the original. */
        long output_offset = car_index * 200;
        FtSimCar *projection_car = FT_CAR_STATE_MOTION_CAR;

        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 20), 0) =
            (long)(projection_car->body_roll_tilt_deg * 0.15 + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 28), 0) =
            (long)(projection_car->body_pitch_tilt_deg * 0.15 + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 28), 4) =
            (long)(projection_car->body_roll_tilt_deg * 0.4 + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 40), 0) =
            (long)(projection_car->body_pitch_tilt_deg * 0.4 + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 40), 4) =
            (long)(projection_car->body_roll_tilt_deg + 15.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 52), 0) =
            (long)(projection_car->body_pitch_tilt_deg + 10.0);
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 132), 0) =
            g_FtWorldRenderWidthScaleByOffset552D80 * 50;
        FT_CAR_STATE_MOTION_OUTPUT((g_FtObservedAbsoluteData_00527F80 + 132), 4) =
            (*(long *)(g_track_region_name + 0x1c)) * 50;
    }
}
