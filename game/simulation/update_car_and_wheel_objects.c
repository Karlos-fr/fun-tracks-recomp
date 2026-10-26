/**
 * @file update_car_and_wheel_objects.c
 * @brief Position de la caméra de la voiture active et objets de la voiture et de ses roues
 * (0x0043D520, 0x0043D650), un seul fichier d'origine.
 *
 * Limite : -0,5 répété avec update_car_physics_state (avant).
 */
#include "game/simulation/update_car_and_wheel_objects.h"
#include "platform/ft_math.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/ghost_car_playback.h"


/*
 * Car body, wheel mesh, shadow and optional name object updates.
 */


/* Origine : 0x0043D650 UpdateCarAndWheelObjects. */
void ft_sim_update_car_and_wheel_objects(int32_t car_index)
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
    int source_offset;
    unsigned char *destination;
    FtAnimatedObjectTransform *name_object;
    int32_t list_index;
    double local_z;
    double rotated_z;
    int car_offset;

    car_offset = (int32_t)sizeof(FtSimCar) * car_index;
    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    object_offset = car_index * (int32_t)sizeof(FtAnimatedObjectTransform);
    height = car->position_y - car->ground_height;
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->position_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_x);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->position_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_y);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->position_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_z);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->angle_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->body_roll_tenth_deg);
    /* Degrees first, then tenths: MSVC 4.2 reorders a flat x*c0*c8 chain
     * over one constant block (it multiplies by +8 first). */
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->angle_y = (int32_t)(10.0*(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->heading_rad*57.295779513082195));
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY->angle_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->body_pitch_tenth_deg);
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        if (ft_scene_move_world_object(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_BODY) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR\n");
        }
    }

    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    angle_cos = ft_cos(car->steering_angle_deg*0.017453292519943334);
    angle_sin = ft_sin(car->steering_angle_deg*0.017453292519943334);
    if (car->flattened_frames == 0) {
        point_index = 0;
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_SIM_PARTICIPANT(car_index)->vehicle_model*12+0] > 0) {
            destination = (g_sim_car_wheel_meshes + 8) + car_index*8320 + 0;
            /* Mesh vertices follow an eight-byte header; source_offset advances first. */
            source_offset = 0;
            do {
                destination = destination + (12);
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+0];
                source_offset = source_offset + ((12));
                point_index++;
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_cos +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_sin;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-12) = (int32_t)(
                    -((double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_sin -
                      (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_cos) +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+0]);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-4) = (int32_t)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+0]);
            } while (point_index < FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_SIM_PARTICIPANT(car_index)->vehicle_model*12+0]);
        }
        point_index = 0;
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_SIM_PARTICIPANT(car_index)->vehicle_model*12+3] > 0) {
            destination = (g_sim_car_wheel_meshes + 8) + car_index*8320 + 2080;
            source_offset = 0;
            do {
                source_offset += 12;
                destination += 12;
                point_index++;
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+1];
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_cos +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_sin;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-12) = (int32_t)(
                    -((double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4)*angle_sin -
                      (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4)*angle_cos) +
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+1]);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,-4) = (int32_t)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[FT_SIM_PARTICIPANT(car_index)->vehicle_model*4+1]);
            } while (point_index < FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[FT_SIM_PARTICIPANT(car_index)->vehicle_model*12+3]);
        }
    } else {
        list_index = 0;
        destination = (g_sim_car_wheel_meshes + 8) + car_index*8320;
        do {
            point_index = 0;
            source_offset = 0;
            while (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_COUNTS[(list_index+FT_SIM_PARTICIPANT(car_index)->vehicle_model*4)*3] > point_index) {
                source = (unsigned char *)(uintptr_t)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_POINT_TABLE[list_index+FT_SIM_PARTICIPANT(car_index)->vehicle_model*4];
                source_offset = source_offset + (12);
                local_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset+4);
                rotated_z = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset);
                local_x = (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(source,source_offset-4);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12) = (int32_t)(local_x+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_X[list_index+FT_SIM_PARTICIPANT(car_index)->vehicle_model*4]);
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12+4) = (int32_t)local_z;
                FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG(destination,point_index*12+8) = (int32_t)(rotated_z+
                    (double)FT_UPDATE_CAR_AND_WHEEL_OBJECTS_TRANSLATION_Z[list_index+FT_SIM_PARTICIPANT(car_index)->vehicle_model*4]*1.5);
                point_index++;
            }
            destination += 2080;
            list_index++;
        } while (list_index < 4);
    }

    wheel_offset = car_index * 4 * (int32_t)sizeof(FtAnimatedObjectTransform);
    wheels_remaining = 4;
    do {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->position_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->position_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->position_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->angle_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->roll_rad*572.957795130822);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->angle_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->heading_rad*572.957795130822);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL->angle_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->pitch_rad*572.957795130822);
        if (ft_scene_move_world_object(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_WHEEL) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE WHEEL\n");
        }
        wheel_offset += (int32_t)sizeof(FtAnimatedObjectTransform);
        wheels_remaining--;
    } while (wheels_remaining != 0);
    if (FT_SIM_PARTICIPANT(car_index)->vehicle_model == 7 && FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->position_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->position_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->position_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->angle_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->body_roll_tenth_deg);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->angle_y = (int32_t)(10.0*(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->heading_rad*57.295779513082195));
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY->angle_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->body_pitch_tenth_deg);
        if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
            if (ft_scene_move_world_object(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SECONDARY) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR\n");
            }
        }
    }
    car = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR;
    /* L'original réemploie les variables trigonométriques pour l'ombre et le sol. */
    angle_sin = car->position_x + height;
    height = car->position_z + height;
    angle_cos = car->ground_height;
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
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 8),car_index*120+0) = (int32_t)(car->body_corner_x[2]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 16),car_index*120+0) = (int32_t)(car->body_corner_z[2]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 16),car_index*120+4) = (int32_t)(car->body_corner_x[3]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 28),car_index*120+0) = (int32_t)(car->body_corner_z[3]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 28),car_index*120+4) = (int32_t)(car->body_corner_x[1]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 40),car_index*120+0) = (int32_t)(car->body_corner_z[1]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 40),car_index*120+4) = (int32_t)(car->body_corner_x[0]);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_LONG((g_sim_car_shadow_bounds + 52),car_index*120+0) = (int32_t)(car->body_corner_z[0]*1.2);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->position_x = (int32_t)(angle_sin);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->position_y = (int32_t)(angle_cos);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->position_z = (int32_t)(height);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->angle_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->roll_rad*572.957795130822);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->angle_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->heading_rad*572.957795130822);
    FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW->angle_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->pitch_rad*572.957795130822);
    if (FT_UPDATE_CAR_AND_WHEEL_OBJECTS_MOVE_DISABLED == 0) {
        if (ft_scene_move_world_object(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_SHADOW) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE SHADOW\n");
        }
    }
    if (FT_SIM_PARTICIPANT(car_index)->driver_kind == 2 && car_index != 0) {
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->position_x = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_x);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->position_y = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_y);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->position_z = (int32_t)(FT_UPDATE_CAR_AND_WHEEL_OBJECTS_CAR->position_z);
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->angle_x = 0;
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->angle_y = 0;
        FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME->angle_z = 0;
        name_object = FT_UPDATE_CAR_AND_WHEEL_OBJECTS_NAME;
        if (name_object->movement_mode == 1) {
            if (ft_scene_move_world_object(name_object) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT HANDLE CAR NAME\n");
                return;
            }
        } else {
            if (ft_scene_insert_world_spatial_object(name_object) != 0) {
                ft_diag_debug_log("FEL VID LI_PLACEOBJECT HANDLE CAR NAME\n");
            }
        }
    }
}





