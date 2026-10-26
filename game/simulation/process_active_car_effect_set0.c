/* ft_sim_process_active_car_effect_set0 (0x0042BC80-0x0042E857). Original file: pool
 * 0x0047A058-0x0047A0EF; ft_sim_update_plot_object repeats 1/1024 (0x0047A0E8 here,
 * 0x0047A0F0 there). Its constant pool is emitted by this source alone; the
 * routines without constants after it stay with it (no evidence either way).
 */
#include "game/simulation/process_active_car_effect_set0.h"
#include "game/data/global_data_links.h"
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

/* Defined by game_lifecycle_graphics.c (0x004973A0). */


/* Origine : 0x0042BC80 ProcessActiveCarEffectSet0. */
/* Parameters: none. Returns: nothing.
 * Repeated blocks and separate truncations follow the original ASM.
 * Les deux groupes sont traduits. Allocation/codegen et CU restent a prouver.
 */
void ft_sim_process_active_car_effect_set0(void)
{
    FtSimCar *car;
    unsigned char *surface;
    unsigned char *geometry;
    FtAnimatedObjectTransform *slot;
    FtAudioVoice *voice;
    int32_t current_state;
    int32_t previous_state;
    int32_t mapped_state;
    int32_t offset_x;
    int32_t offset_z;
    int32_t negative_x;
    int32_t negative_z;
    int32_t vertical_delta;
    int32_t sound_type;
    int32_t coordinate;
    double lateral_x;
    double lateral_z;
    double random_scale;
    double angle;
    double cosine_value;
    double sine_value;
    double negative_z_copy;
    current_state = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80->wheel_surface_codes[2];
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    if (current_state >= 0 && current_state < 40)
    mapped_state = g_car_effect_state_configuration[current_state];
    else
    mapped_state = -1;
    if (!(((car->rear_slip_angle_rad > 0.392699081698725 &&
    !(car->rear_slip_angle_rad >= 2.748893571891075)) ||
    (car->rear_slip_angle_rad > 3.5342917352885252 &&
    !(car->rear_slip_angle_rad >= 5.890486225480876))) &&
    car->speed_kmh > 8.0) &&
    car->forced_skid_frames == 0)
    goto first_cleanup;
    if (car->is_airborne != 0 || mapped_state == -1)
    goto first_cleanup;
    if (car->is_rear_skidding == 1) {
        if (current_state == 5) goto first_trace;
        previous_state = car->wheel_surface_codes[3];
        if (previous_state == 5 || current_state == 15 || previous_state == 15 ||
        current_state == 25 || previous_state == 25 ||
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC != 1)
        goto first_trace;
        /* Particle block; reload car and surface after the preceding call. */
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_sim_dynamic_effect_request.sprite.type = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->rear_axle_x + lateral_x) * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->rear_axle_z + lateral_z) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.velocity_y = 1024;
        g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
        g_sim_dynamic_effect_request.sprite.horizontal_damping = 512;
        g_sim_dynamic_effect_request.sprite.resource_index = 4;
        g_sim_dynamic_effect_request.sprite.animation_position = 0;
        g_sim_dynamic_effect_request.sprite.animation_step = (int32_t)(random_scale * 1024.0);
        g_sim_dynamic_effect_request.sprite.size = (int32_t)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
        g_sim_dynamic_effect_request.sprite.angle_x = 0;
        g_sim_dynamic_effect_request.sprite.angle_y = 0;
        g_sim_dynamic_effect_request.sprite.angle_z = 0;
        g_sim_dynamic_effect_request.sprite.age = 0;
        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
        g_sim_dynamic_effect_request.sprite.lifetime = (int32_t)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        /* Particle block; reload car and surface after the preceding call. */
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        angle = car->heading_rad - 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_sim_dynamic_effect_request.sprite.type = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->rear_axle_x + lateral_x) * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->rear_axle_z + lateral_z) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.velocity_y = 1024;
        g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
        g_sim_dynamic_effect_request.sprite.horizontal_damping = 512;
        g_sim_dynamic_effect_request.sprite.resource_index = 4;
        g_sim_dynamic_effect_request.sprite.animation_position = 0;
        g_sim_dynamic_effect_request.sprite.animation_step = (int32_t)(random_scale * 1024.0);
        g_sim_dynamic_effect_request.sprite.size = (int32_t)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
        g_sim_dynamic_effect_request.sprite.angle_x = 0;
        g_sim_dynamic_effect_request.sprite.angle_y = 0;
        g_sim_dynamic_effect_request.sprite.angle_z = 0;
        g_sim_dynamic_effect_request.sprite.age = 0;
        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
        g_sim_dynamic_effect_request.sprite.lifetime = (int32_t)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
first_trace:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        /* Inline distance retains x87 precision; stored deltas serve atan2. */
        if (!(sqrt((car->rear_axle_x - (double)car->rear_skid_last_x) * (car->rear_axle_x - (double)car->rear_skid_last_x) + (car->rear_axle_z - (double)car->rear_skid_last_z) * (car->rear_axle_z - (double)car->rear_skid_last_z)) > 30.0))
        goto first_audio;
        lateral_x = car->rear_axle_x - (double)car->rear_skid_last_x;
        lateral_z = car->rear_axle_z - (double)car->rear_skid_last_z;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC != 1) goto first_audio;
        random_scale = lateral_x;
        negative_z_copy = lateral_z;
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (int32_t)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (int32_t)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (int32_t)-lateral_x;
        negative_z = (int32_t)-lateral_z;
        angle = atan2(negative_z_copy, random_scale) + 1.5707963267949;
        vertical_delta = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y) - car->rear_skid_end_y;
        surface = (unsigned char *)g_race_participant_base + g_app_active_race_participant_index * 76;
        /* Keep the byte offset separate until the spatial-object call:
         * the original descriptor stores address the named bounds block. */
        coordinate = g_sim_skid_mark_next_index * 196;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 0) = 8;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 4) = 4;
        /* Both trig values are stored as double; the sine is taken only after the first cosine store, as in the ASM. */
        cosine_value = cos(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 8) = (int32_t)((double)offset_x + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 12) = 0;
        sine_value = sin(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 16) = (int32_t)((double)offset_z + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 20) = (int32_t)((double)offset_x - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 24) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 28) = (int32_t)((double)offset_z - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 32) = car->rear_skid_end_x[0] - (int32_t)car->rear_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 36) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 40) = car->rear_skid_end_z[0] - (int32_t)car->rear_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 44) = car->rear_skid_end_x[1] - (int32_t)car->rear_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 48) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 52) = car->rear_skid_end_z[1] - (int32_t)car->rear_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 56) = (int32_t)((double)negative_x + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 60) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 64) = (int32_t)((double)negative_z + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 68) = (int32_t)((double)negative_x - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 72) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 76) = (int32_t)((double)negative_z - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 80) = car->rear_skid_end_x[2] - (int32_t)car->rear_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 84) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 88) = car->rear_skid_end_z[2] - (int32_t)car->rear_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 92) = car->rear_skid_end_x[3] - (int32_t)car->rear_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 96) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 100) = car->rear_skid_end_z[3] - (int32_t)car->rear_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 104) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 108) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 112) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 116) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 120) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 124) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 128) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 132) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 136) = 3;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 140) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 144) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 148) = 4;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 152) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 156) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 160) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 164) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 168) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 172) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 176) = 7;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 180) = mapped_state;
        geometry = g_sim_skid_mark_geometry + coordinate;
        ft_scene_initialize_spatial_object(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, (const FtWorldMesh *)geometry, 0, 200, 0, 20, 0);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_x = (int32_t)car->rear_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_y = (int32_t)(sin(car->pitch_rad) * 20.0 + (double)(int32_t)car->position_y);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_z = (int32_t)car->rear_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_x = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_y = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_z = 0;
        slot = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC;
        if (slot->movement_mode != 0) {
            if (ft_scene_move_world_object(slot) != 0)
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT SLADD OBJ 1\n");
        } else {
            ft_scene_insert_world_spatial_object(slot);
        }
        ++g_sim_skid_mark_next_index;
        if (g_sim_skid_mark_next_index >= 700)
        g_sim_skid_mark_next_index = 0;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_end_y = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_last_x = (int32_t)car->rear_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_last_z = (int32_t)car->rear_axle_z;
first_audio:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        sound_type = (int32_t)fmod((double)car->wheel_surface_codes[2], 9.0);
        /* AH40 equality includes unordered, unlike C ==. */
        if ((double)sound_type == fmod((double)car->previous_wheel_surface_codes[2], 9.0)) {
            voice = ft_audio_resolve_sound_voice_handle(car->rear_skid_sound_handle);
            if (voice == 0) goto second_group;
            car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
            voice->playback_rate_hz = (int32_t)((double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type) + car->speed_kmh * 25.0);
        } else {
            voice = ft_audio_resolve_sound_voice_handle(car->rear_skid_sound_handle);
            if (voice != 0) voice->playback_rate_hz = 0;
            car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
            car->rear_skid_sound_handle = ft_sound_start_positional_sound(0, 1, sound_type, -1,
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(sound_type),
            (int32_t)(car->speed_kmh * 100.0 + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type)),
            0, (float)(int32_t)car->rear_axle_x, (float)(int32_t)car->rear_axle_z);
        }
        goto second_group;
    } else {
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (int32_t)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (int32_t)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (int32_t)-lateral_x;
        negative_z = (int32_t)-lateral_z;
        angle = atan2(car->rear_axle_z - (double)car->rear_skid_last_z, car->rear_axle_x - (double)car->rear_skid_last_x);
        car->is_rear_skidding = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_end_y = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y);
        angle += 1.5707963267949;
        cosine_value = cos(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[0] = coordinate;
        sine_value = sin(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->rear_axle_x;
        car->rear_skid_end_x[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->rear_axle_z;
        car->rear_skid_end_z[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_last_x = (int32_t)car->rear_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->rear_skid_last_z = (int32_t)car->rear_axle_z;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        sound_type = (int32_t)fmod((double)car->wheel_surface_codes[2], 10.0);
        if (sound_type == 9) sound_type = 4;
        car->rear_skid_sound_handle = ft_sound_start_positional_sound(0, 1, sound_type, -1,
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(sound_type),
        (int32_t)(car->speed_kmh * 100.0 + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type)),
        0, (float)(int32_t)car->rear_axle_x, (float)(int32_t)car->rear_axle_z);
        goto second_group;
    }
first_cleanup:
    if (car->is_rear_skidding == 1) {
        voice = ft_audio_resolve_sound_voice_handle(car->rear_skid_sound_handle);
        if (voice != 0) voice->playback_rate_hz = 0;
    }
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    car->is_rear_skidding = 0;
second_group:
    current_state = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80->wheel_surface_codes[0];
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    if (current_state >= 0 && current_state < 40)
    mapped_state = g_car_effect_state_configuration[current_state];
    else
    mapped_state = -1;
    if (!(((car->front_slip_angle_rad > 0.392699081698725 &&
    !(car->front_slip_angle_rad >= 2.748893571891075)) ||
    (car->front_slip_angle_rad > 3.5342917352885252 &&
    !(car->front_slip_angle_rad >= 5.890486225480876))) &&
    car->speed_kmh > 10.0))
    goto second_cleanup;
    if (car->is_airborne != 0 || mapped_state == -1)
    goto second_cleanup;
    if (car->is_front_skidding == 1) {
        if (current_state == 5) goto second_trace;
        previous_state = car->wheel_surface_codes[1];
        if (previous_state == 5 || current_state == 15 || previous_state == 15 ||
        current_state == 25 || previous_state == 25 ||
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC != 1)
        goto second_trace;
        /* Particle block; reload car and surface after the preceding call. */
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_sim_dynamic_effect_request.sprite.type = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->front_axle_x + lateral_x) * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->front_axle_z + lateral_z) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.velocity_y = 1024;
        g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
        g_sim_dynamic_effect_request.sprite.horizontal_damping = 512;
        g_sim_dynamic_effect_request.sprite.resource_index = 4;
        g_sim_dynamic_effect_request.sprite.animation_position = 0;
        g_sim_dynamic_effect_request.sprite.animation_step = (int32_t)(random_scale * 1024.0);
        g_sim_dynamic_effect_request.sprite.size = (int32_t)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
        g_sim_dynamic_effect_request.sprite.angle_x = 0;
        g_sim_dynamic_effect_request.sprite.angle_y = 0;
        g_sim_dynamic_effect_request.sprite.angle_z = 0;
        g_sim_dynamic_effect_request.sprite.age = 0;
        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
        g_sim_dynamic_effect_request.sprite.lifetime = (int32_t)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        /* Particle block; reload car and surface after the preceding call. */
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        angle = car->heading_rad - 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_sim_dynamic_effect_request.sprite.type = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->front_axle_x + lateral_x) * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->front_axle_z + lateral_z) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.velocity_y = 1024;
        g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(ft_math_draw_random_unit() * 2048.0);
        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
        g_sim_dynamic_effect_request.sprite.horizontal_damping = 512;
        g_sim_dynamic_effect_request.sprite.resource_index = 4;
        g_sim_dynamic_effect_request.sprite.animation_position = 0;
        g_sim_dynamic_effect_request.sprite.animation_step = (int32_t)(random_scale * 1024.0);
        g_sim_dynamic_effect_request.sprite.size = (int32_t)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
        g_sim_dynamic_effect_request.sprite.angle_x = 0;
        g_sim_dynamic_effect_request.sprite.angle_y = 0;
        g_sim_dynamic_effect_request.sprite.angle_z = 0;
        g_sim_dynamic_effect_request.sprite.age = 0;
        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
        g_sim_dynamic_effect_request.sprite.lifetime = (int32_t)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
second_trace:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        /* Inline distance retains x87 precision; stored deltas serve atan2. */
        if (!(sqrt((car->front_axle_z - (double)car->front_skid_last_z) * (car->front_axle_z - (double)car->front_skid_last_z) + (car->front_axle_x - (double)car->front_skid_last_x) * (car->front_axle_x - (double)car->front_skid_last_x)) > 30.0))
        return;
        lateral_z = car->front_axle_z - (double)car->front_skid_last_z;
        lateral_x = car->front_axle_x - (double)car->front_skid_last_x;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC != 1) return;
        random_scale = lateral_x;
        negative_z_copy = lateral_z;
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (int32_t)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (int32_t)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (int32_t)-lateral_x;
        negative_z = (int32_t)-lateral_z;
        angle = atan2(negative_z_copy, random_scale) + 1.5707963267949;
        vertical_delta = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y) - car->front_skid_end_y;
        surface = (unsigned char *)g_race_participant_base + g_app_active_race_participant_index * 76;
        coordinate = g_sim_skid_mark_next_index * 196;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 0) = 8;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 4) = 4;
        /* Both trig values are stored as double; the sine is taken only after the first cosine store, as in the ASM. */
        cosine_value = cos(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 8) = (int32_t)((double)offset_x + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 12) = 0;
        sine_value = sin(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 16) = (int32_t)((double)offset_z + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 20) = (int32_t)((double)offset_x - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 24) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 28) = (int32_t)((double)offset_z - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 32) = car->front_skid_end_x[0] - (int32_t)car->front_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 36) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 40) = car->front_skid_end_z[0] - (int32_t)car->front_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 44) = car->front_skid_end_x[1] - (int32_t)car->front_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 48) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 52) = car->front_skid_end_z[1] - (int32_t)car->front_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 56) = (int32_t)((double)negative_x + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 60) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 64) = (int32_t)((double)negative_z + (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 68) = (int32_t)((double)negative_x - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 72) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 76) = (int32_t)((double)negative_z - (double)(*(int32_t *)((unsigned char *)(((unsigned char *)g_sim_car_mesh_point_table + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48)) + 4)) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 80) = car->front_skid_end_x[2] - (int32_t)car->front_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 84) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 88) = car->front_skid_end_z[2] - (int32_t)car->front_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 92) = car->front_skid_end_x[3] - (int32_t)car->front_axle_x;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 96) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 100) = car->front_skid_end_z[3] - (int32_t)car->front_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 104) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 108) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 112) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 116) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 120) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 124) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 128) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 132) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 136) = 3;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 140) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 144) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 148) = 4;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 152) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 156) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 160) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 164) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 168) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 172) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 176) = 7;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_sim_skid_mark_geometry + coordinate, 180) = mapped_state;
        geometry = g_sim_skid_mark_geometry + coordinate;
        ft_scene_initialize_spatial_object(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, (const FtWorldMesh *)geometry, 0, 200, 0, 20, 0);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_x = (int32_t)car->front_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_y = (int32_t)(sin(car->pitch_rad) * 20.0 + (double)(int32_t)car->position_y);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->position_z = (int32_t)car->front_axle_z;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_x = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_y = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC->angle_z = 0;
        slot = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC;
        if (slot->movement_mode != 0) {
            if (ft_scene_move_world_object(slot) != 0)
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT SLADD OBJ 2\n");
        } else {
            ft_scene_insert_world_spatial_object(slot);
        }
        ++g_sim_skid_mark_next_index;
        if (g_sim_skid_mark_next_index >= 700)
        g_sim_skid_mark_next_index = 0;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_end_y = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_last_x = (int32_t)car->front_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_last_z = (int32_t)car->front_axle_z;
        return;
    } else {
        angle = car->heading_rad + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (int32_t)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (int32_t)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (int32_t)-lateral_x;
        negative_z = (int32_t)-lateral_z;
        angle = atan2(car->front_axle_z - (double)car->front_skid_last_z, car->front_axle_x - (double)car->front_skid_last_x);
        car->is_front_skidding = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_end_y = (int32_t)(sin(car->pitch_rad) * 20.0 + car->position_y);
        angle += 1.5707963267949;
        cosine_value = cos(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[0] = coordinate;
        sine_value = sin(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[0] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[1] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[2] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (int32_t)car->front_axle_x;
        car->front_skid_end_x[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (int32_t)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (int32_t)car->front_axle_z;
        car->front_skid_end_z[3] = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_last_x = (int32_t)car->front_axle_x;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->front_skid_last_z = (int32_t)car->front_axle_z;
        return;
    }
second_cleanup:
    car->is_front_skidding = 0;
}

/* Origine : 0x0042E2E0 UpdateTransparentSpriteObject. */
/* Update the type-1 sprite record and its spatial owner. Fixed-point damping
 * uses a 32-bit integer product before signed division by 1024.
 * Parameters: object_record is a 100-byte record; object_index selects its
 * 800-byte bounds and 32-byte owner slot. Returns: nothing. */
void ft_sim_update_transparent_sprite_object(FtSimSpriteParticle *object_record, int32_t object_index)
{
    int32_t next_x;
    int32_t velocity_z;
    FtSimSpriteParticle *state;
    int32_t velocity_y;
    int velocity_x;
    /* Keep these useful locals in this order for MSVC 4.2 scheduling. */
    int work_value;
    int32_t next_y;
    state = (FtSimSpriteParticle *)object_record;

    if (state->age == 0) {
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_count_00 = 1;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_count_04 = 1;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_x = state->vertex_x;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_y = state->vertex_y;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_z = state->vertex_z;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_type_14 = 7;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_vertex_index = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_reserved = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 = 0;
        ft_scene_initialize_spatial_object(
            &g_sim_dynamic_world_owner_slots[object_index],
            (const FtWorldMesh *)&FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index], state->resource_index, 200, 0, 20, 0);
    }

    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames)[state->animation_position / 1024]
            .value_00 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames)[state->animation_position / 1024]
            .value_04 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames)[state->animation_position / 1024]
            .value_08 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames)[state->animation_position / 1024]
            .value_0c << 8;
    /* Existing aliases name the same original DWORDs. The native owner pointer
     * and width alias preserve the quotient order and slot address encoding. */
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 =
        (state->size / 32) * (g_race_view_width_scale / 32);
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 =
        (state->size / 32) *
        (FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_WORLD_RENDER_HEIGHT_SCALE / 32);

    g_sim_dynamic_world_owner_slots[object_index].position_x =
        state->position_x / 1024;
    g_sim_dynamic_world_owner_slots[object_index].position_y =
        state->position_y / 1024;
    g_sim_dynamic_world_owner_slots[object_index].position_z =
        state->position_z / 1024;
    g_sim_dynamic_world_owner_slots[object_index].angle_x = state->angle_x;
    g_sim_dynamic_world_owner_slots[object_index].angle_y = state->angle_y;
    g_sim_dynamic_world_owner_slots[object_index].angle_z = state->angle_z;

    {
        work_value = g_sim_dynamic_world_owner_slots[object_index].movement_mode;
        if (work_value != 0) {
            if (ft_scene_move_world_object(&g_sim_dynamic_world_owner_slots[object_index]) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
            }
        } else {
            ft_scene_insert_world_spatial_object(&g_sim_dynamic_world_owner_slots[object_index]);
        }
    }

    velocity_x = state->velocity_x;
    /* This one DWORD read keeps X captured before the Y/Z sums. Without it,
     * MSVC 4.2 folds the later X store into an in-place memory ADD. */
    next_x = (*(int32_t *)&state->position_x) + velocity_x;
    velocity_y = state->velocity_y;
    next_y = state->position_y + velocity_y;
    work_value = state->position_z;
    state->position_x = next_x;
    state->position_y = next_y;
    velocity_z = state->velocity_z;
    state->position_z = work_value + velocity_z;
    /* The coordinate snapshot is consumed; reuse it for the single damping
     * coefficient load and then for the lifetime, as in the original. */
    work_value = state->horizontal_damping;
    state->velocity_x = (work_value * velocity_x) / 1024;
    state->velocity_y = state->vertical_acceleration + velocity_y;
    /* Keep the next Z velocity separate from its store while the independent
     * animation and width steps are captured, as in the original. */
    velocity_z = (velocity_z * work_value) / 1024;
    velocity_x = state->animation_step;
    velocity_y = state->size_step;
    state->velocity_z = velocity_z;
    state->animation_position += velocity_x;
    velocity_y = state->size + velocity_y;
    work_value = state->lifetime;
    state->size = velocity_y;
    ++state->age;
    if (state->age >= work_value) {
        ft_scene_remove_world_spatial_object(&g_sim_dynamic_world_owner_slots[object_index]);
        state->type = 0;
    }
}

/* Origine : 0x0042E5A0 UpdateTransparentSpriteObjectAlt. */
void ft_sim_update_transparent_sprite_object_alt(
    FtTransparentSpriteMoveStateAlt *state,
    int32_t object_index)
{
    FtSimSpriteMesh *bounds;
    FtAnimatedObjectTransform *owner_base;
    int32_t owner_linked;
    int32_t velocity_z;

    // W12 PHASE: initialize_sprite BEGIN
    if (state->age_3c == 0) {
        bounds = &FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index];
        bounds->vertex_count_00 = 1;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_count_04 = 1;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_x = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_y = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_z = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_type_14 = 7;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_vertex_index = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_reserved = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 = 0;
        owner_base = FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 = 0;
        ft_scene_initialize_spatial_object(
            &owner_base[object_index],
            (const FtWorldMesh *)bounds, state->mesh_field_24, 200, 0, 20, 0);
    }
    // W12 PHASE: initialize_sprite END

    // W12 PHASE: apply_animation_frame BEGIN
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_00 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_04 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_08 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_0c << 8;
    ((FtSimSpriteMesh *)
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS)[object_index].width_30 =
        (((FtTransparentSpriteMoveStateAlt *)state)
            ->width_scale_30 / 32) *
        (*(int32_t *)&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_WIDTH_SCALE / 32);
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 =
        (((FtTransparentSpriteMoveStateAlt *)state)
            ->width_scale_30 / 32) *
        (*(int32_t *)&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_HEIGHT_SCALE / 32);
    // W12 PHASE: apply_animation_frame END

    // W12 PHASE: synchronize_spatial_slot BEGIN
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_x =
        state->position_x_04 / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_y =
        state->position_y_08 / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_z =
        state->position_z_0c / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].angle_x = 0;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].angle_y = 0;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].angle_z = 0;

    {
        owner_base = FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE;
        owner_linked = owner_base[object_index].movement_mode;
        if (owner_linked != 0) {
            if (ft_scene_move_world_object(&owner_base[object_index]) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
            }
        } else {
            ft_scene_insert_world_spatial_object(&owner_base[object_index]);
        }
    }
    // W12 PHASE: synchronize_spatial_slot END

    // W12 PHASE: integrate_motion BEGIN
    state->position_x_04 += state->velocity_x_10;
    state->position_y_08 += state->velocity_y_14;
    /* Keep the original Z velocity live across the first float-to-int call. */
    velocity_z = state->velocity_z_18;
    state->position_z_0c += velocity_z;
    /* Group the velocity/damping product before the fixed-point scale:
     * MSVC 4.2 otherwise reverses the two x87 multiplications. */
    state->velocity_x_10 = (int32_t)(
        ((double)state->velocity_x_10 * state->horizontal_damping_1c) *
        0.0009765625);
    state->velocity_y_14 += state->vertical_acceleration_20;
    state->velocity_z_18 = (int32_t)(
        ((double)velocity_z * state->horizontal_damping_1c) *
        0.0009765625);
    state->animation_position_28 += state->animation_step_2c;
    state->width_scale_30 += state->height_scale_34;
    // W12 PHASE: integrate_motion END

    // W12 PHASE: advance_lifetime BEGIN
    ++state->age_3c;
    if (state->lifetime_40 <= state->age_3c) {
        ft_scene_remove_world_spatial_object(&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index]);
        state->type_00 = 0;
    }
    // W12 PHASE: advance_lifetime END
}
