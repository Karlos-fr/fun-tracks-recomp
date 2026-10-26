/*
 * ft_sim_update_car_camera (0x0043CA20): an original source file of its own.
 * Boundary with the previous file (update_car_mesh_state): 6.2831853071796 at 0x0047A710
 * and 0x0047A550; 1.5707963267949 at 0x0047A748 and 0x0047A540.
 * Boundary with the next file (update_car_and_wheel_objects): -0.5 at 0x0047A6E0 and
 * 0x0047A7C0.
 * Routines of other units come before it.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_car_physics_state.h"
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

/* update car physics state */
/*
 * Active car physics/camera state update.
 */


/* Origine : 0x0043CA20 UpdateCarPhysicsState. */
/*
 * Updates the active car camera state from the active car state.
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
    FtSimCarCamera *camera;
    int32_t state;
    int32_t table_record;
    int32_t table_value;

    if (0.0 > g_race_start_countdown_time) {
        smoothing = 10.0;
    } else {
        smoothing = 25.0;
    }
    car = FT_SIM_ACTIVE_CAR;

    if (car->has_finished == 0) {
        FT_SIM_ACTIVE_CAR_CAMERA->chase_x =
            car->position_x +
            cos(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
            -0.5;
        FT_SIM_ACTIVE_CAR_CAMERA->chase_y = FT_SIM_ACTIVE_CAR->position_y;
        FT_SIM_ACTIVE_CAR_CAMERA->chase_z =
            FT_SIM_ACTIVE_CAR->position_z +
            sin(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
            -0.5;
        /* L'original copie les deux mots du cap, le haut puis le bas. */
        FT_SIM_ACTIVE_CAR_CAMERA->target_yaw_rad = FT_SIM_ACTIVE_CAR->heading_rad;
        if (FT_SIM_ACTIVE_CAR->flip_frames == 0) {
            FT_SIM_ACTIVE_CAR_CAMERA->target_pitch_rad = FT_SIM_ACTIVE_CAR->pitch_rad;
        }
    } else if (car->is_qualified == 1) {
        FT_SIM_ACTIVE_CAR_CAMERA->chase_x =
            car->position_x +
            cos(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
            -0.5;
        FT_SIM_ACTIVE_CAR_CAMERA->chase_y = FT_SIM_ACTIVE_CAR->position_y;
        FT_SIM_ACTIVE_CAR_CAMERA->chase_z =
            FT_SIM_ACTIVE_CAR->position_z +
            sin(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
            -0.5;
        /* L'original copie les deux mots du cap, le haut puis le bas. */
        FT_SIM_ACTIVE_CAR_CAMERA->target_yaw_rad = FT_SIM_ACTIVE_CAR->heading_rad;
        if (FT_SIM_ACTIVE_CAR->flip_frames == 0) {
            FT_SIM_ACTIVE_CAR_CAMERA->target_pitch_rad = FT_SIM_ACTIVE_CAR->pitch_rad;
        }
    } else {
        goto projection_done;
    }

    FT_SIM_ACTIVE_CAR_CAMERA->rear_view_x =
        FT_SIM_ACTIVE_CAR->position_x +
        cos(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
        0.5;
    FT_SIM_ACTIVE_CAR_CAMERA->rear_view_y = FT_SIM_ACTIVE_CAR->position_y;
    FT_SIM_ACTIVE_CAR_CAMERA->rear_view_z =
        FT_SIM_ACTIVE_CAR->position_z +
        sin(FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) * (double)FT_SIM_ACTIVE_CAR_CAMERA->distance *
        0.5;
    FT_SIM_ACTIVE_CAR_CAMERA->target_rear_yaw_rad = FT_SIM_ACTIVE_CAR->heading_rad + 3.1415926535898;

projection_done:
    if (FT_SIM_ACTIVE_CAR->is_recovering_fall == 0 && FT_SIM_ACTIVE_CAR->is_recovering_crash == 0 &&
            FT_SIM_ACTIVE_CAR->is_recovering_drowned == 0) {
        FT_SIM_ACTIVE_CAR_CAMERA->recovery_tilt_tenth_deg = FT_SIM_ACTIVE_CAR_CAMERA->recovery_tilt_tenth_deg * 0.98;
    } else {
        FT_SIM_ACTIVE_CAR_CAMERA->recovery_tilt_tenth_deg = FT_SIM_ACTIVE_CAR_CAMERA->recovery_tilt_tenth_deg +
            (150.0 - FT_SIM_ACTIVE_CAR_CAMERA->recovery_tilt_tenth_deg) * 0.03333333333333333;
    }

    value = FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad - FT_SIM_ACTIVE_CAR_CAMERA->target_yaw_rad;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad += value * -0.125;
    if (FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad >= 6.2831853071796) {
        FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad -= 6.2831853071796;
    }
    if (0.0 >= FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad) {
        FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad += 6.2831853071796;
    }

    FT_SIM_ACTIVE_CAR_CAMERA->yaw_tenth_deg = FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad * -572.957795130822 +
        900.0;
    if (0.0 > FT_SIM_ACTIVE_CAR_CAMERA->yaw_tenth_deg) {
        FT_SIM_ACTIVE_CAR_CAMERA->yaw_tenth_deg += 3600.0;
    }
    if (FT_SIM_ACTIVE_CAR_CAMERA->yaw_tenth_deg > 3599.0) {
        FT_SIM_ACTIVE_CAR_CAMERA->yaw_tenth_deg -= 3600.0;
    }

    value = FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad - FT_SIM_ACTIVE_CAR_CAMERA->target_rear_yaw_rad;
    if (value > 3.1415926535898) {
        value -= 6.2831853071796;
    }
    if (value < -3.1415926535898) {
        value += 6.2831853071796;
    }
    FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad += value * -0.125;
    if (FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad >= 6.2831853071796) {
        FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad -= 6.2831853071796;
    }
    if (0.0 >= FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad) {
        FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad += 6.2831853071796;
    }

    FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_tenth_deg = FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_rad * -572.957795130822 +
        900.0;
    if (0.0 > FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_tenth_deg) {
        FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_tenth_deg += 3600.0;
    }
    if (FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_tenth_deg > 3599.0) {
        FT_SIM_ACTIVE_CAR_CAMERA->rear_yaw_tenth_deg -= 3600.0;
    }

    car = FT_SIM_ACTIVE_CAR;
    state = car->track_segment;
    /* The ASM tests == 3 and jumps away: the two direction cases come first. */
    if (car->track_segment_kind != 3) {
        if (state >= 0) {
            table_record = state;
            value = FT_SIM_TRACK_SEGMENTS[table_record].forward_heading_rad;
        } else {
            table_record = abs(state);
            value = FT_SIM_TRACK_SEGMENTS[table_record].reverse_heading_rad;
        }
    } else {
        table_record = abs(state);
        value = (FT_SIM_TRACK_SEGMENTS[table_record].forward_heading_rad +
                    FT_SIM_TRACK_SEGMENTS[table_record].reverse_heading_rad) * 0.5;
    }

    if (car->has_finished == 0) {
        local_drive = cos((FT_SIM_ACTIVE_CAR_CAMERA->yaw_rad - value - 1.5707963267949) *
                          2.0 + 3.1415926535898) +
                      1.0;
        local_drive *= 50.0;
    } else {
        local_drive = 0.0;
    }

    if (car->is_recovering_drowned == 0) {
        value = FT_SIM_ACTIVE_CAR_CAMERA->target_pitch_rad * 114.59155902616439;
    } else {
        value = 0.0;
    }

    camera = FT_SIM_ACTIVE_CAR_CAMERA;
    if ((camera)->pitch_tenth_deg > 3600.0 ||
            (camera)->pitch_tenth_deg < -3600.0) {
        g_game_unread_cd_audio_word = 0;
    }
    (camera)->pitch_tenth_deg =
        (((camera)->height - (double)(camera)->height_above_car -
          (camera)->chase_y) * 0.5 +
         local_drive * 3.0 + value -
         (camera)->pitch_tenth_deg) / smoothing + (camera)->pitch_tenth_deg;

    car = FT_SIM_ACTIVE_CAR;
    damping = 10.0;
    if (!(0.0 > g_race_start_countdown_time)) {
        damping = smoothing;
    }
    state = car->track_segment;
    if (state >= 0) {
        table_record = FT_SIM_TRACK_SEGMENTS[state].forward_placement;
    } else {
        table_record = FT_SIM_TRACK_SEGMENTS[abs(state)].reverse_placement;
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

    if (FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset < value) {
        FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset += car->speed_kmh * 0.3333333333333333;
    }
    if (FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset > value) {
        FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset += FT_SIM_ACTIVE_CAR->speed_kmh * -0.3333333333333333;
    }

    /* Lisse la hauteur de la caméra vers height_above_car : l'original (FSUBP après FXCH)
     * soustrait la somme accélération/décalage de height_above_car, et non l'inverse. */
    FT_SIM_ACTIVE_CAR_CAMERA->height +=
        ((double)FT_SIM_ACTIVE_CAR_CAMERA->height_above_car -
         (local_drive * -2.0 - FT_SIM_ACTIVE_CAR_CAMERA->chase_y +
          FT_SIM_ACTIVE_CAR_CAMERA->terrain_height_offset + FT_SIM_ACTIVE_CAR_CAMERA->height)) / damping;
    camera = FT_SIM_ACTIVE_CAR_CAMERA;
    value = (camera)->chase_y + 200.0;
    if (value > (camera)->height) {
        (camera)->height = value;
    }

    FT_SIM_ACTIVE_CAR_CAMERA->distance = (int32_t)(
        ((local_drive * -2.0 + 400.0 -
          (double)FT_SIM_ACTIVE_CAR_CAMERA->distance) * 0.1) +
        (double)FT_SIM_ACTIVE_CAR_CAMERA->distance);
}
