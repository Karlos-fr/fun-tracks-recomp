/*
 * ft_sim_update_car_physics_state (0x0043CA20): an original source file of its own.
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
void ft_sim_update_car_physics_state(void)
{
    /* MSVC reuses one stack slot for angle, vertical contribution and limit. */
    double value;
    double damping;
    double smoothing;
    double local_drive;
    FtSimCar *car;
    FtPhysicsAuxiliaryStatePartial *body;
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
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_78 =
            (car)->position_x +
            cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
            -0.5;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_80 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_88 =
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
            sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
            -0.5;
        /* Original copies the raw direction words high first, then low. */
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a8)->dword.high = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.high;
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a8)->dword.low = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.low;
        if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->rollover_frames == 0) {
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_b0 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->roll_rad;
        }
    } else if ((car)->is_qualified == 1) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_78 =
            (car)->position_x +
            cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
            -0.5;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_80 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_88 =
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
            sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
            -0.5;
        /* Original copies the raw direction words high first, then low. */
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a8)->dword.high = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.high;
        ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a8)->dword.low = ((FtDoubleLongPair *)&(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad)->dword.low;
        if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->rollover_frames == 0) {
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_b0 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->roll_rad;
        }
    } else {
        goto projection_done;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_90 =
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_x +
        cos((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
        0.5;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_98 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_y;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a0 =
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->position_z +
        sin((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) * (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 *
        0.5;
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_b8 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->heading_rad + 3.1415926535898;

projection_done:
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_fall == 0 && (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_crash == 0 &&
            (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->is_recovering_drowned == 0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_30 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_30 * 0.98;
    } else {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_30 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_30 +
            (150.0 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_30) * 0.03333333333333333;
    }

    value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_a8;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 += value * -0.125;
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 >= 6.2831853071796) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 -= 6.2831853071796;
    }
    if (0.0 >= (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 += 6.2831853071796;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_68 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 * -572.957795130822 +
        900.0;
    if (0.0 > (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_68) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_68 += 3600.0;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_68 > 3599.0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_68 -= 3600.0;
    }

    value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_b8;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 += value * -0.125;
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 >= 6.2831853071796) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 -= 6.2831853071796;
    }
    if (0.0 >= (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 += 6.2831853071796;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_70 = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_28 * -572.957795130822 +
        900.0;
    if (0.0 > (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_70) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_70 += 3600.0;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_70 > 3599.0) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_70 -= 3600.0;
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
        local_drive = cos(((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_08 - value - 1.5707963267949) *
                          2.0 + 3.1415926535898) +
                      1.0;
        local_drive *= 50.0;
    } else {
        local_drive = 0.0;
    }

    if ((car)->is_recovering_drowned == 0) {
        value = (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_b0 * 114.59155902616439;
    } else {
        value = 0.0;
    }

    body = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY;
    if ((body)->field_48 > 3600.0 ||
            (body)->field_48 < -3600.0) {
        g_FtGameStateByOffset4949C0 = 0;
    }
    (body)->field_48 =
        (((body)->field_00 - (double)(body)->field_50 -
          (body)->field_80) * 0.5 +
         local_drive * 3.0 + value -
         (body)->field_48) / smoothing + (body)->field_48;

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

    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_c0 < value) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_c0 += (car)->speed_kmh * 0.3333333333333333;
    }
    if ((FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_c0 > value) {
        (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_c0 += (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_CAR)->speed_kmh * -0.3333333333333333;
    }

    /* Smooth field_00 toward field_50: the ASM (+0xA68, FSUBP after FXCH)
     * subtracts the drive/offset sum from field_50, not the reverse. */
    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_00 +=
        ((double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_50 -
         (local_drive * -2.0 - (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_80 +
          (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_c0 + (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_00)) / damping;
    body = FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY;
    value = (body)->field_80 + 200.0;
    if (value > (body)->field_00) {
        (body)->field_00 = value;
    }

    (FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54 = (long)(
        ((local_drive * -2.0 + 400.0 -
          (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54) * 0.1) +
        (double)(FT_UPDATE_CAR_PHYSICS_STATE_ACTIVE_PHYSICS_AUXILIARY)->field_54);
}
