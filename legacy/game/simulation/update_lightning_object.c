/* ft_sim_update_lightning_object (0x00430300). Original file: pool
 * 0x0047A210-0x0047A277; ft_sim_update_dynamic_world_object_type7 repeats 1024
 * (0x0047A218 here, 0x0047A278 there).
 */
#include "simulation/update_lightning_object.h"
#include "reconstruction/global_data_links.h"

/* Defined by game_lifecycle_graphics.c (0x00493CD0). */
extern char g_sim_lightning_mesh[2032];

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
    FtLightningRuntimeRecordPartial *runtime_record;
    uint8_t *blend_result;
    int32_t coordinate_z;
    int32_t coordinate_y;
    int32_t coordinate_x;
    int32_t current_step;
    int32_t step_limit;
    int32_t burst_count;
    int32_t fixed_count;
    int32_t zero_value;
    uint32_t runtime_offset;
    FtAddress32 runtime_record_address;

    object = (FtLightningObjectPartial *)object_arg;
    coordinate_y = object->position_y_08;
    coordinate_z = object->position_z_0c;
    coordinate_x = object->position_x_04;
    current_step = object->current_step_14;
    step_limit = object->step_limit_18;

    if (current_step == 0) {
        ft_scene_initialize_spatial_object(FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_RUNTIME_RECORD(index),
            g_sim_lightning_mesh, 0, 0x12D, 0, 100, 0);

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

    runtime_offset = index << 5;
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 4) = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_x);
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 8) = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_y);
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 12) = FT_DYNAMIC_WORLD_OBJECT_UPDATE_LIGHTNING_COARSE_COORDINATE(coordinate_z);
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 16) =
        (int32_t)(ft_math_draw_random_unit() * 50.0);
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 20) =
        (int32_t)(ft_math_draw_random_unit() * 3599.0);
    *(int32_t *)(uintptr_t)(runtime_offset +
        ((uint8_t *)g_sim_dynamic_world_owner_slots) + 24) = 0;

    runtime_record_address = ((uint8_t *)g_sim_dynamic_world_owner_slots) +
        runtime_offset;
    runtime_record = (FtLightningRuntimeRecordPartial *)(uintptr_t)
        runtime_record_address;
    if (runtime_record->spatial_owner_1c != 0) {
        if (ft_scene_move_world_object((void *)(uintptr_t)runtime_record_address) != 0) {
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT LIGHTENING\n");
        }
    } else {
        ft_scene_insert_world_spatial_object((void *)(uintptr_t)runtime_record_address);
    }

    if (g_race_player_view_count == 1) {
        if (current_step == 0) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.4, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
        if (current_step == 1) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.8, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
        if (current_step == 2) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.4, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
        if (current_step == 3) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 255,
                255, 255, 0.0, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
        if (current_step == 4) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 34,
                34, 49, 0.5, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
        if (current_step == 5) {
            blend_result = ft_gfx_blend_rgb_palette_toward_color(
                (uint8_t *)(uintptr_t)(g_level_color_file_buffer + 8), 34,
                34, 49, 0.5, 0);
            ft_render_upload_graphics_palette((uint32_t)(uintptr_t)blend_result);
        }
    }

    ++current_step;
    /* Reuse the finished slot argument for the captured limit: this keeps
     * the original CMP operand order under MSVC 4.2. */
    index = *(int32_t *)&step_limit;
    if (current_step >= index) {
        ft_scene_remove_world_spatial_object((void *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + runtime_offset));
        *(int32_t *)object_arg = 0;
        g_race_is_lightning_flash = 0;
    }

    object->current_step_14 = current_step;
}
