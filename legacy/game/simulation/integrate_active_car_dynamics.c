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
    unsigned char *car;
    unsigned char *participant;
    short *scratch_words;
    double work_value;
    long converted_index;
    double *response;
    long adjusted_command;
    long car_offset;
    long scratch_index;
    long abs_motion;
    long *counter;
    long active_index;

    car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
    participant = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_PARTICIPANT;
    scratch_index = (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x27c) + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(participant, 0) * 3) * 25;
    scratch_words = (short *)(void *)(g_FtOpaqueZeroFillRegion_0054F9F0 + scratch_index * 16);
    abs_motion = abs((long)(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION, 0x98) * 3.6));
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(participant, 8) == 2) {
        if (mode_flag == 1) {
            if (command_value < 50) adjusted_command = 0;
            else adjusted_command = command_value * 2 - 50;
        } else {
            adjusted_command = command_value;
        }
    } else {
        adjusted_command = command_value;
    }
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x528) == 1 && FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x604) == 0) {
        if (!(((double)(g_sim_active_car_count - FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x3a0)) * 0.4 +
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x3a4)) >= g_race_elapsed_seconds)) {
            adjusted_command = 0;
        }
    }
    converted_index = (long)((double)abs_motion / FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CONFIG_DIVISOR);
    if (converted_index > 199) converted_index = 199;
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x90) > 1.5707963267949 &&
            !(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x90) >= 4.7123889803847) &&
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x118) > 2.0 && adjusted_command > 0) {
        FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x2f8) = 10;
        converted_index = 0;
    }
    if (scratch_words[converted_index] <= 3) {
        active_index = g_app_active_race_participant_index;
        ++FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + active_index * 18508, 0x520);
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x520) >= FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x51c) * 8 + 15) {
            ++FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x51c);
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR, 0x520) = 0;
        }
    } else {
        active_index = g_app_active_race_participant_index;
        counter = &FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + active_index * 18508, 0x51c);
        if (*counter > 0) *counter /= 2;
    }
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_DYNAMICS_FLAG == 1) {
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_PARTICIPANT, 4) == 0 && g_FtCdTrackSelectionByOffset527F6C != 2) {
            car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
            if (!(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x59c) + 182.0 >= g_ghost_frame_time)) {
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x594) = (double)(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x39c) - 1) * 1.5;
                car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
                /* A double copy keeps the captured base through both words. */
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x59c) = g_ghost_frame_time;
            }
        } else {
            car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x594) = 0.0;
        }
    }
    if (!(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION, 0x98) <= 0.0) && FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR, 0x27c) == 0) {
        work_value = -25000.0;
        car_offset = g_app_active_race_participant_index * 18508;
    } else {
        car_offset = g_app_active_race_participant_index * 18508;
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + car_offset;
        work_value = ((double)FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x524) +
            (double)(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x51c) + scratch_words[converted_index]) + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x594)) *
            1000.0;
        /* Keep the sum scaling before the final command product on x87. */
        work_value = work_value * ((double)adjusted_command * 0.01);
    }
    if (adjusted_command > 50) FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + car_offset, 0x5a8) = 1;
    else FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_CAR_BASE + car_offset, 0x5a8) = 0;
    if (0.0 > g_FtRaceControlTimeValueByOffset552E48) {
        response = &FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION, 0xd8);
        *response = (work_value - *response) * 0.2 + *response;
    }
    if (adjusted_command == 0) {
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION;
        FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0xd8) = -(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x98) * 500.0);
    }
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_MOTION, 0xa8) == 1) {
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x270) == 0) FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x2f8) = 30;
    }
    participant = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_PARTICIPANT;
    if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(participant, 4) != 1) {
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        work_value = (double)converted_index /
            (double)FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_FIRST_RATIO_DIVISOR(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x27c) + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(participant, 0) * 3);
        /* Original AH41 test also accepts unordered comparisons here. */
        if (!(work_value > 1.5)) {
            if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x270) != 1 && g_FtRaceControlTimeValueByOffset552E48 == -1.0) {
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = work_value * 66.0;
            } else {
                response = &FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288);
                *response = ((double)abs(adjusted_command) - *response) * 0.16666666666666666 + *response;
            }
        }
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x298) == 1 && !(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x118) >= 60.0)) {
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = (100.0 - FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288)) * 0.16666666666666666 + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288);
        }
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x528) == 1) {
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = (-FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288)) * 0.16666666666666666 + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288);
            return;
        }
    } else {
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        work_value = (double)converted_index / (double)FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_SECOND_RATIO_DIVISOR(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x27c));
        if (!(work_value > 1.5)) {
            if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x270) == 1 && adjusted_command > 80) {
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = ((double)adjusted_command - FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288)) * 0.16666666666666666 + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288);
            } else {
                FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = work_value * 66.0;
            }
        }
        car = FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_ACTIVE_CAR;
        if (FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_L(car, 0x298) == 1 && !(FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x118) >= 60.0)) {
            FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288) = (100.0 - FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288)) * 0.16666666666666666 + FT_INTEGRATE_ACTIVE_CAR_DYNAMICS_D(car, 0x288);
        }
    }
}

/* Defined by game_lifecycle_graphics.c (0x004949A0). */
extern long g_FtObservedAbsoluteData_004949A0;
