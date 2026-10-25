/*
 * ft_sim_update_car_camera (0x0043CA20): an original source file of its own.
 * Boundary with the previous file (update_car_mesh_state): 6.2831853071796 at 0x0047A710
 * and 0x0047A550; 1.5707963267949 at 0x0047A748 and 0x0047A540.
 * Boundary with the next file (update_car_and_wheel_objects): -0.5 at 0x0047A6E0 and
 * 0x0047A7C0.
 * Routines of other units come before it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_car_physics_state.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* update car physics state */
/*
 * Active car physics/body state update.
 */


/* Origine : 0x0043CA20 UpdateCarPhysicsState. */
/*
 * Updates the active car body state from the active car state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_car_camera(void)
{
    /* MSVC reuses one stack slot for angle, vertical contribution and limit. */
    double value;
    double damping;
    double smoothing;
    double local_drive;
    FtSimCar *car;
    FtSimCarCamera *body;
    long state;
    long table_record;
    long table_value;

    if (0.0 > g_FtRaceControlTimeValueByOffset552E48) {
        smoothing = 10.0;
    } else {
        smoothing = 25.0;
    }
    car = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR;

    if ((car)->has_finished == 0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_x =
            (car)->position_x +
            cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
            -0.5;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_y = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_z =
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
            sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
            -0.5;
        /* Original copies the raw direction words high first, then low. */
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_yaw_rad)->dword.high = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.high;
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_yaw_rad)->dword.low = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.low;
        if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->flip_frames == 0) {
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_pitch_rad = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->pitch_rad;
        }
    } else if ((car)->is_qualified == 1) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_x =
            (car)->position_x +
            cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
            -0.5;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_y = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_z =
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
            sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
            -0.5;
        /* Original copies the raw direction words high first, then low. */
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_yaw_rad)->dword.high = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.high;
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_yaw_rad)->dword.low = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.low;
        if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->flip_frames == 0) {
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_pitch_rad = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->pitch_rad;
        }
    } else {
        goto projection_done;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_view_x =
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_x +
        cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
        0.5;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_view_y = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_view_z =
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
        sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance *
        0.5;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_rear_yaw_rad = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad + 3.1415926535898;

projection_done:
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_fall == 0 && (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_crash == 0 &&
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_drowned == 0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->recovery_tilt_tenth_deg = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->recovery_tilt_tenth_deg * 0.98;
    } else {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->recovery_tilt_tenth_deg = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->recovery_tilt_tenth_deg +
            (150.0 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->recovery_tilt_tenth_deg) * 0.03333333333333333;
    }

    value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_yaw_rad;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad += value * -0.125;
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad >= 6.2831853071796) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad -= 6.2831853071796;
    }
    if (0.0 >= (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad += 6.2831853071796;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_tenth_deg = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad * -572.957795130822 +
        900.0;
    if (0.0 > (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_tenth_deg) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_tenth_deg += 3600.0;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_tenth_deg > 3599.0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_tenth_deg -= 3600.0;
    }

    value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_rear_yaw_rad;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad += value * -0.125;
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad >= 6.2831853071796) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad -= 6.2831853071796;
    }
    if (0.0 >= (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad += 6.2831853071796;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_tenth_deg = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_rad * -572.957795130822 +
        900.0;
    if (0.0 > (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_tenth_deg) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_tenth_deg += 3600.0;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_tenth_deg > 3599.0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->rear_yaw_tenth_deg -= 3600.0;
    }

    car = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR;
    state = (car)->track_segment;
    /* The ASM tests == 3 and jumps away: the two direction cases come first. */
    if ((car)->track_segment_kind != 3) {
        if (state >= 0) {
            table_record = state;
            value = FT_UPDATE_CAR_PHYSICS_STATE_RECORD_DOUBLE(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, table_record * 24 + 4);
        } else {
            table_record = abs(state);
            value = FT_UPDATE_CAR_PHYSICS_STATE_RECORD_DOUBLE(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, table_record * 24 + 16);
        }
    } else {
        table_record = abs(state);
        value = (FT_UPDATE_CAR_PHYSICS_STATE_RECORD_DOUBLE(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, table_record * 24 + 4) +
                    FT_UPDATE_CAR_PHYSICS_STATE_RECORD_DOUBLE(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, table_record * 24 + 16)) * 0.5;
    }

    if ((car)->has_finished == 0) {
        local_drive = cos(((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->yaw_rad - value - 1.5707963267949) *
                          2.0 + 3.1415926535898) +
                      1.0;
        local_drive *= 50.0;
    } else {
        local_drive = 0.0;
    }

    if ((car)->is_recovering_drowned == 0) {
        value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->target_pitch_rad * 114.59155902616439;
    } else {
        value = 0.0;
    }

    body = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY;
    if ((body)->pitch_tenth_deg > 3600.0 ||
            (body)->pitch_tenth_deg < -3600.0) {
        g_FtGameStateByOffset4949C0 = 0;
    }
    (body)->pitch_tenth_deg =
        (((body)->height - (double)(body)->height_above_car -
          (body)->chase_y) * 0.5 +
         local_drive * 3.0 + value -
         (body)->pitch_tenth_deg) / smoothing + (body)->pitch_tenth_deg;

    car = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR;
    /* The original keeps this unused flag comparison before the second divisor. */
    if ((car)->is_airborne != 0) {
        (car)->has_finished == 1;
    }
    damping = 10.0;
    if (!(0.0 > g_FtRaceControlTimeValueByOffset552E48)) {
        damping = smoothing;
    }
    state = (car)->track_segment;
    if (state >= 0) {
        table_record = FT_UPDATE_CAR_PHYSICS_STATE_RECORD_LONG(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, state * 24);
    } else {
        table_record = FT_UPDATE_CAR_PHYSICS_STATE_RECORD_LONG(FT_UPDATE_CAR_PHYSICS_STATE_DIRECTION_RECORD_BYTES, abs(state) * 24 + 12);
    }
    table_value = FT_UPDATE_CAR_PHYSICS_STATE_RECORD_LONG(FT_UPDATE_CAR_PHYSICS_STATE_COMPONENT_RECORD_BYTES, table_record * 12 + 4);
    if (table_value > 0) {
        if (table_value < 11) {
            value = (double)(-(table_value * 50));
        } else if (table_value > 10 && table_value <= 20) {
            value = (double)((table_value * 5 - 50) * 10);
        }
        /* Values above 20 retain the preceding vertical contribution. */
    } else {
        value = 0.0;
    }

    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->terrain_height_offset < value) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->terrain_height_offset += (car)->speed_kmh * 0.3333333333333333;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->terrain_height_offset > value) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->terrain_height_offset += (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->speed_kmh * -0.3333333333333333;
    }

    /* Smooth field_00 toward field_50: the ASM (+0xA68, FSUBP after FXCH)
     * subtracts the drive/offset sum from field_50, not the reverse. */
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->height +=
        ((double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->height_above_car -
         (local_drive * -2.0 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->chase_y +
          (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->terrain_height_offset + (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->height)) / damping;
    body = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY;
    value = (body)->chase_y + 200.0;
    if (value > (body)->height) {
        (body)->height = value;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance = (long)(
        ((local_drive * -2.0 + 400.0 -
          (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance) * 0.1) +
        (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->distance);
}
