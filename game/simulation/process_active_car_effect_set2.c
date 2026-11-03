/**
 * @file process_active_car_effect_set2.c
 * @brief Effets de la voiture active, jeu 2 (0x004338D0).
 *
 * Fichier d'origine : réserve 0x0047A3C0-0x0047A3E7 ; ft_sim_process_active_car_effect_set3 répète 1024.
 */
#include "game/simulation/process_active_car_effect_set2.h"
#include "platform/ft_math.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_surface_effect.h"

/**
 * @brief Décalage latéral d'un effet de surface : perpendiculaire au cap de la voiture, à la distance de la
 *        table de son modèle.
 * @param projection_car Voiture.
 * @param offset_x Reçoit le décalage en x.
 * @param offset_z Reçoit le décalage en z.
 */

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
    projection_distance *= ft_sin(projection_angle);
    *offset_z = projection_distance;
}

/* Origine : 0x004338D0 ProcessActiveCarEffectSet2. */
/** Effets de la voiture active, jeu 2 : quatre effets du genre 1 autour de la
 *  voiture quand sa surface le permet. */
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
    if (((unsigned char *)((unsigned char *)g_car_effect_state_configuration + 120))[state] != (unsigned char)one_value) {
        return;
    }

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
