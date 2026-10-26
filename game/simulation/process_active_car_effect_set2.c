/* ft_sim_process_active_car_effect_set2 (0x004338D0). Original file: pool
 * 0x0047A3C0-0x0047A3E7; ft_sim_process_active_car_effect_set3 repeats 1024 (0x0047A3C8
 * here, 0x0047A400 there).
 */
#include "game/simulation/process_active_car_effect_set2.h"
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

/* process active car effect set2 */

/* Compute both offsets before the coordinate conversions. This real inline
 * boundary and the consumed distance restore the original x87 lifetimes in
 * MSVC 4.2; it is not a separately identified original routine. */
static __inline void project_surface_effect_offset(
    FtSimCar *projection_car, double *offset_x, double *offset_z)
{
    double projection_angle;
    double projection_distance;

    projection_angle = projection_car->heading_rad + 1.5707963267949;
    projection_distance = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_DISTANCE_TABLE +
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_PARTICIPANT_TABLE[
            g_app_active_race_participant_index * 19] * 48 + 8);
    *offset_x = cos(projection_angle) * projection_distance;
    projection_distance *= sin(projection_angle);
    *offset_z = projection_distance;
}

/* Origine : 0x004338D0 ProcessActiveCarEffectSet2. */
/*
 * Emits four dynamic type-1 effects around the active car when its current
 * surface state is accepted by the classification table.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_process_active_car_effect_set2(void)
{
    FtSimCar *car;
    int32_t state;
    int32_t one_value;
    double lateral_x;
    double lateral_z;

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS[g_app_active_race_participant_index];
    if (car->landing_frames != 1) {
        return;
    }

    state = car->wheel_surface_codes[2];
    if (state < 0 || state > 39) {
        state = car->wheel_surface_codes[3];
        if (state < 0 || state > 39) {
            state = 0;
        }
    }

    one_value = 1;
    /* Original MOV CL / CMP CL,BL compares only one byte. */
    if (((unsigned char *)((unsigned char *)g_car_effect_state_configuration + 0x78))[state] != (unsigned char)one_value) {
        return;
    }

    /* Direct command-array writes keep the original absolute stores and
     * their scheduling under MSVC 4.2. Keep all four emission blocks. */
    /* Effect 1: retain this repeated block in original order. */
    project_surface_effect_offset(car, &lateral_x, &lateral_z);
    g_sim_dynamic_effect_request.sprite.type = one_value;
    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->front_axle_x + lateral_x) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->front_axle_z + lateral_z) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_y = -1024;
    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    /* Natural field order keeps the first zero after the random FMUL in
     * MSVC 4.2. The emitted stores retain the original 8/7/9/11/10 order. */
    g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
    g_sim_dynamic_effect_request.sprite.resource_index = 4;
    g_sim_dynamic_effect_request.sprite.animation_position = 0;
    g_sim_dynamic_effect_request.sprite.animation_step = 204;
    g_sim_dynamic_effect_request.sprite.size = (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
        50.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 +
        2.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
    g_sim_dynamic_effect_request.sprite.angle_x = 0;
    g_sim_dynamic_effect_request.sprite.angle_y = 0;
    g_sim_dynamic_effect_request.sprite.angle_z = 0;
    g_sim_dynamic_effect_request.sprite.age = 0;
    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
    g_sim_dynamic_effect_request.sprite.lifetime = 40;

    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS[g_app_active_race_participant_index];
    /* Effect 2: retain this repeated block in original order. */
    project_surface_effect_offset(car, &lateral_x, &lateral_z);
    g_sim_dynamic_effect_request.sprite.type = one_value;
    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->front_axle_x - lateral_x) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->front_axle_z - lateral_z) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_y = -1024;
    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
    g_sim_dynamic_effect_request.sprite.animation_position = 0;
    g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
    g_sim_dynamic_effect_request.sprite.resource_index = 4;
    g_sim_dynamic_effect_request.sprite.animation_step = 204;

    g_sim_dynamic_effect_request.sprite.size = (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
        50.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 +
        2.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
    g_sim_dynamic_effect_request.sprite.angle_x = 0;
    g_sim_dynamic_effect_request.sprite.angle_y = 0;
    g_sim_dynamic_effect_request.sprite.angle_z = 0;
    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
    g_sim_dynamic_effect_request.sprite.lifetime = 40;
    g_sim_dynamic_effect_request.sprite.age = 0;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS[g_app_active_race_participant_index];
    /* Effect 3: retain this repeated block in original order. */
    project_surface_effect_offset(car, &lateral_x, &lateral_z);
    g_sim_dynamic_effect_request.sprite.type = one_value;
    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->rear_axle_x + lateral_x) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->rear_axle_z + lateral_z) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_y = -1024;
    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
    g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
    g_sim_dynamic_effect_request.sprite.resource_index = 4;
    g_sim_dynamic_effect_request.sprite.animation_step = 204;
    g_sim_dynamic_effect_request.sprite.animation_position = 0;
    g_sim_dynamic_effect_request.sprite.size = (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
        50.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 +
        2.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
    g_sim_dynamic_effect_request.sprite.angle_x = 0;
    g_sim_dynamic_effect_request.sprite.angle_y = 0;
    g_sim_dynamic_effect_request.sprite.angle_z = 0;
    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
    g_sim_dynamic_effect_request.sprite.lifetime = 40;
    g_sim_dynamic_effect_request.sprite.age = 0;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET2_CARS[g_app_active_race_participant_index];
    /* Effect 4: retain this repeated block in original order. */
    project_surface_effect_offset(car, &lateral_x, &lateral_z);
    g_sim_dynamic_effect_request.sprite.type = one_value;
    g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((car->rear_axle_x - lateral_x) * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(car->position_y * 1024.0);
    g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((car->rear_axle_z - lateral_z) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.velocity_y = -1024;
    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 -
        1.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
    g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
    g_sim_dynamic_effect_request.sprite.resource_index = 4;
    g_sim_dynamic_effect_request.sprite.animation_step = 204;
    g_sim_dynamic_effect_request.sprite.animation_position = 0;
    g_sim_dynamic_effect_request.sprite.size = (int32_t)(((double)ft_math_draw_random_unit() * 50.0 +
        50.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)(((double)ft_math_draw_random_unit() * 2.0 +
        2.0) * 1024.0);
    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
    g_sim_dynamic_effect_request.sprite.angle_x = 0;
    g_sim_dynamic_effect_request.sprite.angle_y = 0;
    g_sim_dynamic_effect_request.sprite.angle_z = 0;
    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
    g_sim_dynamic_effect_request.sprite.lifetime = 40;
    g_sim_dynamic_effect_request.sprite.age = 0;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
}
