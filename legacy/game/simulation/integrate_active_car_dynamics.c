/*
 * ft_sim_integrate_active_car_dynamics (0x00442790): an original source file of its own.
 * Boundary with the previous file (update_active_car_simulation): 1.5707963267949 at
 * 0x0047AA38 and 0x0047A9F8; 4.7123889803847 at 0x0047AA40 and 0x0047AA00; 2.0 at
 * 0x0047AA48 and 0x0047AA08.
 * Boundary with the next file (update_active_car_sound_and_particle_effects): 0.4 at
 * 0x0047AA30 and 0x0047AAB8; 2.0 at 0x0047AA48 and 0x0047AAC8; 0.01 at 0x0047AA78 and
 * 0x0047AB00.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/integrate_active_car_dynamics.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* integrate active car dynamics */
/*
 * Active car dynamics and response interpolation.
 */

/* Origine : 0x00442790 IntegrateActiveCarDynamics. */
/* Integrates the command into active-car motion and response fields.
 * Parameters: command_value: signed control; mode_flag: caller's control mode.
 * Returns: nothing.
 */
void ft_sim_integrate_active_car_dynamics(long command_value, long mode_flag)
{
    /* Local declaration order preserves measured MSVC 4.2 codegen. */
    FtSimCar *car;
    FtSimRaceParticipant *participant;
    short *scratch_words;
    double work_value;
    long converted_index;
    double *response;
    long adjusted_command;
    long scratch_index;
    long abs_motion;
    long *counter;
    long active_index;

    car = FT_SIM_ACTIVE_CAR;
    participant = FT_SIM_ACTIVE_PARTICIPANT;
    scratch_index = (car->gear + participant->vehicle_model * 3) * 25;
    scratch_words = (short *)(void *)(g_FtOpaqueZeroFillRegion_0054F9F0 + scratch_index * 16);
    abs_motion = abs((long)(FT_SIM_ACTIVE_CAR_BODY->forward_speed_mps * 3.6));
    if (participant->control_device == 2) {
        if (mode_flag == 1) {
            if (command_value < 50) adjusted_command = 0;
            else adjusted_command = command_value * 2 - 50;
        } else {
            adjusted_command = command_value;
        }
    } else {
        adjusted_command = command_value;
    }
    if (car->has_finished == 1 && car->is_qualified == 0) {
        if (!(((double)(g_sim_active_car_count - car->finish_position) * 0.4 +
                car->race_time_s) >= g_race_elapsed_seconds)) {
            adjusted_command = 0;
        }
    }
    converted_index = (long)((double)abs_motion / FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CONFIG_DIVISOR);
    if (converted_index > 199) converted_index = 199;
    if (car->rear_slip_angle_rad > 1.5707963267949 &&
            !(car->rear_slip_angle_rad >= 4.7123889803847) &&
            car->speed_kmh > 2.0 && adjusted_command > 0) {
        car->forced_skid_frames = 10;
        converted_index = 0;
    }
    if (scratch_words[converted_index] <= 3) {
        active_index = g_app_active_race_participant_index;
        ++FT_SIM_CAR(active_index)->engine_overrev_frames;
        car = FT_SIM_ACTIVE_CAR;
        if (car->engine_overrev_frames >= car->engine_overrev_bonus * 8 + 15) {
            ++car->engine_overrev_bonus;
            car->engine_overrev_frames = 0;
        }
    } else {
        active_index = g_app_active_race_participant_index;
        counter = &FT_SIM_CAR(active_index)->engine_overrev_bonus;
        if (*counter > 0) *counter /= 2;
    }
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_DYNAMICS_FLAG == 1) {
        if (participant->driver_kind == 0 && g_FtCdTrackSelectionByOffset527F6C != 2) {
            car = FT_SIM_ACTIVE_CAR;
            if (!(car->catch_up_update_time + 182.0 >= g_ghost_frame_time)) {
                car->catch_up_bonus = (double)(car->race_position - 1) * 1.5;
                car = FT_SIM_ACTIVE_CAR;
                /* A double copy keeps the captured base through both words. */
                car->catch_up_update_time = g_ghost_frame_time;
            }
        } else {
            car = FT_SIM_ACTIVE_CAR;
            car->catch_up_bonus = 0.0;
        }
    }
    if (!(FT_SIM_ACTIVE_CAR_BODY->forward_speed_mps <= 0.0) && car->gear == 0) {
        work_value = -25000.0;
    } else {
        car = FT_SIM_ACTIVE_CAR;
        work_value = ((double)car->engine_torque_bonus +
            (double)(car->engine_overrev_bonus + scratch_words[converted_index]) + car->catch_up_bonus) *
            1000.0;
        /* Keep the sum scaling before the final command product on x87. */
        work_value = work_value * ((double)adjusted_command * 0.01);
    }
    if (adjusted_command > 50) FT_SIM_ACTIVE_CAR->is_full_throttle = 1;
    else FT_SIM_ACTIVE_CAR->is_full_throttle = 0;
    if (0.0 > g_FtRaceControlTimeValueByOffset552E48) {
        response = &FT_SIM_ACTIVE_CAR_BODY->drive_force;
        *response = (work_value - *response) * 0.2 + *response;
    }
    if (adjusted_command == 0) {
        FT_SIM_ACTIVE_CAR_BODY->drive_force =
            -(FT_SIM_ACTIVE_CAR_BODY->forward_speed_mps * 500.0);
    }
    if (FT_SIM_ACTIVE_CAR_BODY->is_drive_limited == 1) {
        car = FT_SIM_ACTIVE_CAR;
        if (car->is_airborne == 0) car->forced_skid_frames = 30;
    }
    participant = FT_SIM_ACTIVE_PARTICIPANT;
    if (participant->driver_kind != 1) {
        car = FT_SIM_ACTIVE_CAR;
        work_value = (double)converted_index /
            (double)FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_FIRST_RATIO_DIVISOR(car->gear + participant->vehicle_model * 3);
        /* Original AH41 test also accepts unordered comparisons here. */
        if (!(work_value > 1.5)) {
            if (car->is_airborne != 1 && g_FtRaceControlTimeValueByOffset552E48 == -1.0) {
                car->engine_rpm_percent = work_value * 66.0;
            } else {
                response = &car->engine_rpm_percent;
                *response = ((double)abs(adjusted_command) - *response) * 0.16666666666666666 + *response;
            }
        }
        car = FT_SIM_ACTIVE_CAR;
        if (car->is_rear_skidding == 1 && !(car->speed_kmh >= 60.0)) {
            car->engine_rpm_percent = (100.0 - car->engine_rpm_percent) * 0.16666666666666666 + car->engine_rpm_percent;
        }
        car = FT_SIM_ACTIVE_CAR;
        if (car->has_finished == 1) {
            car->engine_rpm_percent = (-car->engine_rpm_percent) * 0.16666666666666666 + car->engine_rpm_percent;
            return;
        }
    } else {
        car = FT_SIM_ACTIVE_CAR;
        work_value = (double)converted_index / (double)FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_SECOND_RATIO_DIVISOR(car->gear);
        if (!(work_value > 1.5)) {
            if (car->is_airborne == 1 && adjusted_command > 80) {
                car->engine_rpm_percent = ((double)adjusted_command - car->engine_rpm_percent) * 0.16666666666666666 + car->engine_rpm_percent;
            } else {
                car->engine_rpm_percent = work_value * 66.0;
            }
        }
        car = FT_SIM_ACTIVE_CAR;
        if (car->is_rear_skidding == 1 && !(car->speed_kmh >= 60.0)) {
            car->engine_rpm_percent = (100.0 - car->engine_rpm_percent) * 0.16666666666666666 + car->engine_rpm_percent;
        }
    }
}

/* Defined by game_lifecycle_graphics.c (0x004949A0). */
extern long g_FtObservedAbsoluteData_004949A0;
