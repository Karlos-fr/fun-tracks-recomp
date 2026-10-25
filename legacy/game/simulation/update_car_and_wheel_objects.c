/*
 * ft_sim_update_active_car_auxiliary_position, ft_sim_update_car_and_wheel_objects: one original source file
 * (0x0043D520, 0x0043D650).
 * Boundary with the previous file (update_car_physics_state): -0.5 at 0x0047A7C0 and
 * 0x0047A6E0.
 * No duplicated constant between ft_sim_update_active_car_auxiliary_position and
 * ft_sim_update_car_and_wheel_objects: kept together. Routines of other units follow.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_car_and_wheel_objects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* active car auxiliary position */

/* Origine : 0x0043D520 UpdateActiveCarAuxiliaryPosition. */
void ft_sim_update_active_car_auxiliary_position(void)
{
    int32_t source_index;
    int32_t auxiliary_index;
    FtSimCar *source;
    FtCarAuxiliaryStatePartial *auxiliary;

    if (FT_ACTIVE_CAR_AUXILIARY_POSITION_DISTANCE_GATE_VALUE <= 30.0) {
        return;
    }
    if (FT_ACTIVE_CAR_AUXILIARY_POSITION_DISTANCE_GATE_VALUE >= 120.0) {
        return;
    }

    FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_78 =
        (FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_78 -
         ((double)FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX]
             .projection_distance_54 *
          cos(FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].heading_08) *
          -0.5 +
          FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_POSITION_SOURCES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].position_x)) *
        -0.03333333333333333 +
        FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_78;

    FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_88 =
        (FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_88 -
         ((double)FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX]
             .projection_distance_54 *
          cos(FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].heading_08) *
          -0.5 +
          FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_POSITION_SOURCES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].position_z)) *
        -0.03333333333333333 +
        FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX].projected_position_88;

    source_index = FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX;
    auxiliary_index = FT_ACTIVE_CAR_AUXILIARY_POSITION_ACTIVE_CAR_INDEX;
    source = &FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_POSITION_SOURCES[source_index];
    auxiliary = &FT_ACTIVE_CAR_AUXILIARY_POSITION_CAR_AUXILIARY_STATES[auxiliary_index];
    auxiliary->copied_heading_a8 = source->heading_rad;
}

/* update car and wheel objects */
/*
 * Car body, wheel mesh, shadow and optional name object updates.
 */


/* Origine : 0x0043D650 UpdateCarAndWheelObjects. */
/* Update the car, four wheels, shadow and name records.
 * Parameters: car_index, car and participant slot. Returns: nothing.
 */
void ft_sim_update_car_and_wheel_objects(long car_index)
{

    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen. */
    FtSimCar *car;
    int point_index;
    int wheel_offset;
    unsigned char *source;
    double local_x;
    double angle_sin;
    double angle_cos;
    int wheels_remaining;
    double height;
    int object_offset;
    unsigned char *participant;
    int source_offset;
    unsigned char *destination;
    long list_index;
    double local_z;
    double rotated_z;
    int car_offset;
    long participant_offset;

    car_offset = 18508 * car_index;
    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    object_offset = car_index * 32;
    height = (car)->position_y - (car)->ground_height;
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,4) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_x);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,8) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_y);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,12) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_z);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,16) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->body_pitch_tenth_deg);
    /* Degrees first, then tenths: MSVC 4.2 reorders a flat x*c0*c8 chain
     * over one constant block (it multiplies by +8 first). */
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,20) = (long)(10.0*((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->heading_rad*57.295779513082195));
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY,24) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->body_roll_tenth_deg);
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        if (ft_scene_move_world_object((FtAnimatedObjectTransform *)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR\n");
        }
    }

    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    angle_cos = cos((car)->steering_angle_deg*0.017453292519943334);
    angle_sin = sin((car)->steering_angle_deg*0.017453292519943334);
    if (car->flattened_frames == 0) {
        participant_offset = car_index * 76;
        participant = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_PARTICIPANT;
        point_index = 0;
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*12+0] > 0) {
            destination = (g_FtObservedAbsoluteData_005537D0 + 8) + car_index*8320 + 0;
            /* Mesh vertices follow an eight-byte header; source_offset advances first. */
            source_offset = 0;
            do {
                destination = destination + (12);
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+0];
                source_offset = source_offset + ((12));
                point_index++;
                /* Source words are read inside each expression, not cached.
                 * X is spelled -(z*sin - x*cos): the same value as x*cos - z*sin,
                 * but MSVC 4.2 then keeps the original subtraction order. */
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_cos +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_sin;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-12) = (long)(
                    -((double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_sin -
                      (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_cos) +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+0]);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-4) = (long)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+0]);
            } while (point_index < FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*12+0]);
        }
        point_index = 0;
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*12+3] > 0) {
            destination = (g_FtObservedAbsoluteData_005537D0 + 8) + car_index*8320 + 2080;
            source_offset = 0;
            do {
                source_offset += 12;
                destination += 12;
                point_index++;
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+1];
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_cos +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_sin;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-12) = (long)(
                    -((double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_sin -
                      (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_cos) +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+1]);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-4) = (long)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4+1]);
            } while (point_index < FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*12+3]);
        }
    } else {
        list_index = 0;
        destination = (g_FtObservedAbsoluteData_005537D0 + 8) + car_index*8320;
        participant_offset = car_index * 76;
        participant = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_PARTICIPANT;
        do {
            point_index = 0;
            source_offset = 0;
            while (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[(list_index+FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4)*3] > point_index) {
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[list_index+FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4];
                source_offset = source_offset + (12);
                local_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4);
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset);
                local_x = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12) = (long)(local_x+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[list_index+FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4]);
                /* The ASM (+0x397 FXCH) stores the +4 source word in the middle
                 * slot and offsets the middle source word for the last slot. */
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12+4) = (long)local_z;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12+8) = (long)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[list_index+FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(participant,0)*4]*1.5);
                point_index++;
            }
            destination += 2080;
            list_index++;
        } while (list_index < 4);
    }

    wheel_offset = car_index*128;
    wheels_remaining = 4;
    do {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,4) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,8) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,12) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,16) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->pitch_rad*572.957795130822);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,20) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->heading_rad*572.957795130822);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL,24) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->roll_rad*572.957795130822);
        if (ft_scene_move_world_object((FtAnimatedObjectTransform *)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE WHEEL\n");
        }
        wheel_offset += 32;
        wheels_remaining--;
    } while (wheels_remaining != 0);
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_PARTICIPANT,0) == 7 && FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,4) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,8) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,12) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,16) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->body_pitch_tenth_deg);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,20) = (long)(10.0*((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->heading_rad*57.295779513082195));
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY,24) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->body_roll_tenth_deg);
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
            if (ft_scene_move_world_object((FtAnimatedObjectTransform *)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR\n");
            }
        }
    }
    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    /* The original reuses the trigonometric locals for shadow X and ground. */
    angle_sin = (car)->position_x + height;
    height = (car)->position_z + height;
    angle_cos = (car)->ground_height;
    if (0.0 > angle_sin || angle_sin > 50000.0) {
        angle_sin = 28000.0;
    }
    if (angle_cos < -2500.0 || angle_cos > 2500.0) {
        angle_sin = 0.0;
    }
    if (0.0 > height || height > 50000.0) {
        height = 28000.0;
    }
    /* These anchors retain their separately proven data owners. */
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 8),car_index*120+0) = (long)((car)->body_corner_x[2]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 16),car_index*120+0) = (long)((car)->body_corner_z[2]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 16),car_index*120+4) = (long)((car)->body_corner_x[3]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 28),car_index*120+0) = (long)((car)->body_corner_z[3]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 28),car_index*120+4) = (long)((car)->body_corner_x[1]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 40),car_index*120+0) = (long)((car)->body_corner_z[1]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 40),car_index*120+4) = (long)((car)->body_corner_x[0]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_FtObservedAbsoluteData_0058C4E0 + 52),car_index*120+0) = (long)((car)->body_corner_z[0]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,4) = (long)(angle_sin);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,8) = (long)(angle_cos);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,12) = (long)(height);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,16) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->pitch_rad*572.957795130822);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,20) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->heading_rad*572.957795130822);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW,24) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->roll_rad*572.957795130822);
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        if (ft_scene_move_world_object((FtAnimatedObjectTransform *)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE SHADOW\n");
        }
    }
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_PARTICIPANT,4) == 2 && car_index != 0) {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,4) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,8) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,12) = (long)((FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR)->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,16) = 0;
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,20) = 0;
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME,24) = 0;
        destination = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME;
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,28) == 1) {
            if (ft_scene_move_world_object((FtAnimatedObjectTransform *)destination) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR NAME\n");
                return;
            }
        } else {
            if (ft_scene_insert_world_spatial_object(destination) != 0) {
                ft_diag_debug_log("FEL VID LI_PLACEOBJECT HANDLE CAR NAME\n");
            }
        }
    }
}





