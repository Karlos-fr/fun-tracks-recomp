/* ft_sim_update_lightning_object (0x00430300). Original file: pool
 * 0x0047A210-0x0047A277; ft_sim_update_dynamic_world_object_type7 repeats 1024
 * (0x0047A218 here, 0x0047A278 there).
 */
#include "game/simulation/update_lightning_object.h"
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

/* Defined by game_lifecycle_graphics.c (0x00493CD0). */

/* Origine : 0x00430300 UpdateLightningObject. */
/*
 * Updates one lightning dynamic world object.
 *
 * Parameters:
 *   object_arg: lightning object record with position and current step fields.
 *   index: runtime object slot, stride 0x20 in the owner table.
 * Returns: nothing.
 */
void ft_sim_update_lightning_object(FtLightningObjectPartial *object_arg, int32_t index)
{
    FtLightningObjectPartial *object;
    FtAnimatedObjectTransform *owner;
    uint8_t *blend_result;
    int32_t coordinate_z;
    int32_t coordinate_y;
    int32_t coordinate_x;
    int32_t current_step;
    int32_t step_limit;
    int32_t burst_count;
    int32_t fixed_count;
    int32_t zero_value;

    object = (FtLightningObjectPartial *)object_arg;
    coordinate_y = object->position_y_08;
    coordinate_z = object->position_z_0c;
    coordinate_x = object->position_x_04;
    current_step = object->current_step_14;
    step_limit = object->step_limit_18;

    if (current_step == 0) {
        ft_scene_initialize_spatial_object(&g_sim_dynamic_world_owner_slots[index],
            (const FtWorldMesh *)g_sim_lightning_mesh, 0, 0x12D, 0, 100, 0);

        burst_count = 8;
        do {
            g_sim_dynamic_effect_request.words[1] = coordinate_x;
            g_sim_dynamic_effect_request.words[2] = coordinate_y;
            g_sim_dynamic_effect_request.words[0] = 2;
            g_sim_dynamic_effect_request.words[3] = coordinate_z;
            g_sim_dynamic_effect_request.words[4] = (int32_t)
                ((ft_math_draw_random_unit() * 4.0 -
                  4.0) * 1024.0);
            g_sim_dynamic_effect_request.words[5] = (int32_t)
                ((ft_math_draw_random_unit() * 3.0 +
                  3.0) * 1024.0);
            g_sim_dynamic_effect_request.words[6] = (int32_t)
                ((ft_math_draw_random_unit() * 4.0 -
                  4.0) * 1024.0);
            g_sim_dynamic_effect_request.words[7] = 0x3E1;
            g_sim_dynamic_effect_request.words[8] = -153;
            g_sim_dynamic_effect_request.words[9] = (int32_t)
                ((ft_math_draw_random_unit() * (-5.0) +
                  15.0) * 1024.0);
            g_sim_dynamic_effect_request.words[10] = -614;
            g_sim_dynamic_effect_request.words[11] = 1;
            g_sim_dynamic_effect_request.words[12] = 0;
            g_sim_dynamic_effect_request.words[13] = 15;
            ft_sim_insert_dynamic_world_object(FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COMMAND);
            --burst_count;
        } while (burst_count != 0);

        fixed_count = 4;
        zero_value = 0;
        do {
            g_sim_dynamic_effect_request.sprite.position_x = coordinate_x;
            g_sim_dynamic_effect_request.sprite.position_y = coordinate_y;
            g_sim_dynamic_effect_request.sprite.position_z = coordinate_z;
            g_sim_dynamic_effect_request.sprite.velocity_x = zero_value;
            g_sim_dynamic_effect_request.sprite.type = 1;
            g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)
                ((ft_math_draw_random_unit() * 3.0 +
                  1.0) * 1024.0);
            g_sim_dynamic_effect_request.sprite.velocity_z = zero_value;
            g_sim_dynamic_effect_request.sprite.vertical_acceleration = zero_value;
            g_sim_dynamic_effect_request.sprite.animation_position = zero_value;
            g_sim_dynamic_effect_request.sprite.vertex_x = zero_value;
            g_sim_dynamic_effect_request.sprite.vertex_y = zero_value;
            g_sim_dynamic_effect_request.sprite.vertex_z = zero_value;
            g_sim_dynamic_effect_request.sprite.angle_x = zero_value;
            g_sim_dynamic_effect_request.sprite.angle_y = zero_value;
            g_sim_dynamic_effect_request.sprite.angle_z = zero_value;
            g_sim_dynamic_effect_request.sprite.age = zero_value;
            g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
            g_sim_dynamic_effect_request.sprite.resource_index = 5;
            g_sim_dynamic_effect_request.sprite.animation_step = 153;
            g_sim_dynamic_effect_request.sprite.size = 0x19000;
            g_sim_dynamic_effect_request.sprite.size_step = 0x1000;
            g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_flying_parts_smoke_frames;
            g_sim_dynamic_effect_request.sprite.lifetime = 50;
            ft_sim_insert_dynamic_world_object(FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COMMAND);
            --fixed_count;
        } while (fixed_count != 0);
        /* The original initial-step branch skips this flag write on later steps. */
        g_race_is_lightning_flash = 1;
    }

    owner = &g_sim_dynamic_world_owner_slots[index];
    owner->position_x = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_x);
    owner->position_y = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_y);
    owner->position_z = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_z);
    owner->angle_x = (int32_t)(ft_math_draw_random_unit() * 50.0);
    owner->angle_y = (int32_t)(ft_math_draw_random_unit() * 3599.0);
    owner->angle_z = 0;

    if (owner->movement_mode != 0) {
        if (ft_scene_move_world_object(owner) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT LIGHTENING\n");
        }
    } else {
        ft_scene_insert_world_spatial_object(owner);
    }

    if (g_race_player_view_count == 1) {
        if (current_step == 0) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.4, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
        if (current_step == 1) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.8, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
        if (current_step == 2) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.4, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
        if (current_step == 3) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.0, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
        if (current_step == 4) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 34,
                34, 49, 0.5, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
        if (current_step == 5) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 34,
                34, 49, 0.5, 0);
            ft_render_upload_graphics_palette(blend_result);
        }
    }

    ++current_step;
    /* Reuse the finished slot argument for the captured limit: this keeps
     * the original CMP operand order under MSVC 4.2. */
    index = *(int32_t *)&step_limit;
    if (current_step >= index) {
        ft_scene_remove_world_spatial_object(owner);
        *(int32_t *)object_arg = 0;
        g_race_is_lightning_flash = 0;
    }

    object->current_step_14 = current_step;
}
