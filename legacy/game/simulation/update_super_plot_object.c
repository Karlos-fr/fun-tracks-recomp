/* ft_sim_update_super_plot_object and ft_sim_update_dynamic_world_object_type3
 * (0x0042EA60-0x0042FC74). Original file: pool 0x0047A0F8-0x0047A1BF, no value
 * repeated between the two; ft_sim_update_flying_parts_object repeats 5 (0x0047A120
 * here, 0x0047A1C0 there).
 */
#include "simulation/update_super_plot_object.h"

/* Origine : 0x0042EA60 UpdateSuperPlotObject. */
/* Update the four-polygon plot mesh and fixed-point movement/orientation.
 * Parameters: state is the 80-byte movement record; object_index selects
 * a mesh record and a 32-byte owner slot. Returns: none.
 */
void ft_sim_update_super_plot_object(
    FtSuperPlotMoveState *state,
    int32_t object_index)
{
    /* This declaration order preserves the original index/offset registers. */
    int32_t orientation_velocity_y;
    int32_t position_y;
    int32_t angular_velocity;
    int32_t orientation_velocity_x;
    int32_t orientation_velocity_z;
    double scaled_x;
    int32_t owner_offset;
    FtSuperPlotObjectDynamicWorldOwnerSlotPartial *owner_slot;
    int32_t position_x;
    int32_t angle;
    double scaled_z;
    int32_t scaled_angle;
    int32_t velocity_z;
    int32_t bounds_offset;
    int32_t position_z;
    int32_t shape_variant;

    /* Keep these values across the spatial calls; XYZ order also fixes
     * the initial register allocation under MSVC 4.2. */
    angle = state->angle_24;
    angular_velocity = state->angular_velocity_28;
    shape_variant = state->shape_variant_2c;
    orientation_velocity_x = state->orientation_velocity_x_3c;
    orientation_velocity_y = state->orientation_velocity_y_40;
    orientation_velocity_z = state->orientation_velocity_z_44;
    if (shape_variant < 0 || shape_variant > 1) {
        shape_variant = 0;
    }

    if (state->age_48 == 0) {
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_count_00 = 4;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_count_04 = 4;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_0_x_08 = 10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_0_y_0c = 0;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_0_z_10 = 10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_1_x_14 = -10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_1_y_18 = 0;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_1_z_1c = 10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_2_x_20 = 10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_2_y_24 = 0;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_2_z_28 = -10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_3_x_2c = -10;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_3_y_30 = 0;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].vertex_3_z_34 = -10;
        ++shape_variant;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_0_variant_38 =
            shape_variant;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_0_index_3c = 0;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_0_angle_40 = angle / 1024;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_1_variant_44 =
            shape_variant;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_1_index_48 = 1;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_1_angle_4c = angle / 1024;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_2_variant_50 =
            shape_variant;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_2_index_54 = 2;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_2_angle_58 = angle / 1024;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_3_variant_5c =
            shape_variant;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_3_index_60 = 3;
        FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index].polygon_3_angle_64 = angle / 1024;

        ft_scene_initialize_spatial_object(
            ((uint8_t *)g_sim_dynamic_world_owner_slots) + object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE,
            &FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index], 0, 200, 0, 0, 0);
    }

    /* The native owner alias preserves the six original SIB encodings.
     * Each field reloads the same owner-base global. */
    owner_offset = object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].position_x_04 =
        state->position_x_04 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].position_y_08 =
        state->position_y_08 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].position_z_0c =
        state->position_z_0c / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].orientation_x_10 =
        state->orientation_x_30 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].orientation_y_14 =
        state->orientation_y_34 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((uint8_t *)g_sim_dynamic_world_owner_slots))[object_index].orientation_z_18 =
        state->orientation_z_38 / 1024;

    /* Form the mesh displacement before dividing the angle: MSVC 4.2
     * otherwise schedules the quotient ahead of the two index products. */
    bounds_offset = object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE;
    scaled_angle = angle / 1024;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_angle_40 = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_angle_4c = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_2_angle_58 = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_3_angle_64 = scaled_angle;

    owner_slot = (FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset);
    if (owner_slot->angle_1c != 0) {
        if (ft_scene_move_world_object(owner_slot) != 0) {
            ft_diag_debug_log(FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_MOVE_ERROR);
        }
    } else {
        ft_scene_insert_world_spatial_object(owner_slot);
    }

    position_x = state->position_x_04 + state->velocity_x_10;
    position_y = state->position_y_08 + state->velocity_y_14;
    state->position_x_04 = position_x;
    position_z = state->position_z_0c;
    state->position_y_08 = position_y;
    velocity_z = state->velocity_z_18;
    state->position_z_0c = position_z + velocity_z;

    scaled_x = (double)state->velocity_x_10 * state->horizontal_damping_1c;
    scaled_x *= 0.0009765625;
    state->velocity_x_10 = (int32_t)scaled_x;
    state->velocity_y_14 += state->vertical_acceleration_20;
    scaled_z = (double)velocity_z * state->horizontal_damping_1c;
    scaled_z *= 0.0009765625;
    state->velocity_z_18 = (int32_t)scaled_z;

    state->orientation_x_30 += orientation_velocity_x;
    state->orientation_y_34 += orientation_velocity_y;
    state->orientation_z_38 += orientation_velocity_z;
    angle += angular_velocity;
    ++state->age_48;
    if (state->lifetime_4c <= state->age_48) {
        /* Reload the owner base after movement calls and consume the offset
         * in the original ADD/PUSH, rather than a separate pointer temporary. */
        owner_offset += (int32_t)((uint8_t *)g_sim_dynamic_world_owner_slots);
        ft_scene_remove_world_spatial_object((void *)owner_offset);
        state->type_00 = 0;
    }
    state->angle_24 = angle;
}

/* Origine : 0x0042ED60 UpdateDynamicWorldObjectType3. */
/*
 * Updates a type 3 dynamic world object and emits its impact effects.
 *
 * Parameters:
 *   object_record: dynamic object update record.
 *   object_index: caller supplied object index, currently kept for ABI shape.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_world_object_type3(FtType3WorldObjectPartial *object_record, int32_t object_index)
{
    /* Named-array stores preserve the original command scheduling;
     * the captured pointer is passed to the insertion calls. */
    /* Keep the measured local and independent capture order under MSVC 4.2. */
    int32_t z_value;
    FtType3WorldObjectPartial *record;
    int32_t lifetime;
    unsigned char *car;
    int32_t car_index;
    int32_t y_value;
    int32_t mode;
    int32_t x_value;
    int32_t flags;
    int32_t sum_x, sum_y, sum_z, vertex_count;
    int32_t direction, magnitude, geometry_id, steps;
    int32_t origin_x, origin_y, origin_z, remaining;
    int32_t a, b, c, blocked, i;
    int32_t *geometry, *mesh, *face, *reverse_slot;
    unsigned char *other;
    double heading, selected_heading, alternate_heading, curve_input, curve;
    int32_t car_offset_index;
    int32_t zero_value;
    int32_t loop_count;
    int32_t scale_400;
    void *handle_record;


    (void)object_index;
    record = (FtType3WorldObjectPartial *)object_record;
    sum_x = 0;
    sum_y = 0;
    sum_z = 0;
    vertex_count = 0;
    x_value = record->x;
    y_value = record->y;
    car_index = record->car_index;
    z_value = record->z;
    mode = record->phase;
    lifetime = record->lifetime;
    flags = record->flag;
    car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
    car_offset_index = car_index;
    scale_400 = 0x400;
    zero_value = 0;

    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->turbo_charge = 100.0;
    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->turbo_mode = 0;

    if (mode == 0) {
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(((uint8_t *)g_car_world_object_base) +
                (car_index << 5)), 0x1c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (((uint8_t *)g_car_world_object_base) + (car_index << 5)));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                (car_index << 7)), 0x1c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7)));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                (car_index << 7)), 0x3c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x20));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                (car_index << 7)), 0x5c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x40));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                (car_index << 7)), 0x7c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x60));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(((uint8_t *)g_race_car_object_transforms) +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (((uint8_t *)g_race_car_object_transforms) + (car_index << 5)));
        }
        if (((int32_t *)(uintptr_t)g_race_participant_base)[
                car_index + car_index * 18] == 7 &&
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA +
                    (car_index << 5)), 0x1c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA + (car_index << 5)));
            }
        }

        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->recovery_start_x = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_x;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->recovery_start_y = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_y;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->recovery_start_z = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_z;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->recovery_start_heading_rad = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading_rad;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->is_airborne = 1;

        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->is_rear_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->rear_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(g_app_active_race_participant_index))->is_rear_skidding = 0;
        }
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->is_front_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->front_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(g_app_active_race_participant_index))->is_front_skidding = 0;
        }

        g_sim_dynamic_effect_request.sprite_alt.position_x_04 = x_value;
        g_sim_dynamic_effect_request.sprite_alt.position_y_08 = y_value;
        g_sim_dynamic_effect_request.sprite_alt.position_z_0c = z_value;
        g_sim_dynamic_effect_request.sprite_alt.velocity_x_10 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.velocity_y_14 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.velocity_z_18 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.horizontal_damping_1c = scale_400;
        g_sim_dynamic_effect_request.sprite_alt.vertical_acceleration_20 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.animation_position_28 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.type_00 = 4;
        g_sim_dynamic_effect_request.sprite_alt.mesh_field_24 = 6;
        g_sim_dynamic_effect_request.sprite_alt.height_scale_34 = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.age_3c = zero_value;
        g_sim_dynamic_effect_request.sprite_alt.animation_step_2c = 0x266;
        g_sim_dynamic_effect_request.sprite_alt.width_scale_30 = 0x89800;
        g_sim_dynamic_effect_request.sprite_alt.animation_frames_38 = (const FtTransparentSpriteAnimationFrame *)(const void *)(g_app_flying_parts_smoke_frames + 144);
        g_sim_dynamic_effect_request.sprite_alt.lifetime_40 = 0x1a;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        loop_count = 15;
        do {
            g_sim_dynamic_effect_request.words[1] = x_value;
            g_sim_dynamic_effect_request.words[2] = y_value;
            g_sim_dynamic_effect_request.words[3] = z_value;
            g_sim_dynamic_effect_request.words[0] = 5;
            g_sim_dynamic_effect_request.words[4] = (int32_t)(((double)ft_math_draw_random_unit() *
                12.0 - 6.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[5] = (int32_t)(((double)(ft_math_draw_random_unit() *
                5.0) + 5.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[6] = (int32_t)(((double)ft_math_draw_random_unit() *
                12.0 - 6.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[7] = scale_400;
            g_sim_dynamic_effect_request.words[9] = zero_value;
            g_sim_dynamic_effect_request.words[10] = zero_value;
            g_sim_dynamic_effect_request.words[8] = -358;
            g_sim_dynamic_effect_request.words[11] = zero_value;
            g_sim_dynamic_effect_request.words[12] = (int32_t)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[13] = (int32_t)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[14] = (int32_t)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_sim_dynamic_effect_request.words[15] = zero_value;
            g_sim_dynamic_effect_request.words[18] = zero_value;
            g_sim_dynamic_effect_request.words[16] = 1;
            g_sim_dynamic_effect_request.words[17] = 1;
            g_sim_dynamic_effect_request.words[19] = 60;
            ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
            loop_count--;
        } while (loop_count != 0);

        ft_sound_start_positional_sound(0, 2, 4, 0, 0xe000, 0x55f0, 0,
            (float)(x_value / 1024), (float)(z_value / 1024));
    }

    if ((mode & 1) != 0 && mode <= 20) {
        g_sim_dynamic_effect_request.sprite_alt.type_00 = 4;
        g_sim_dynamic_effect_request.sprite_alt.position_x_04 = (int32_t)((double)x_value +
            ((double)ft_math_draw_random_unit() * 100.0 -
             50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite_alt.position_y_08 = (int32_t)((double)y_value +
            ((double)ft_math_draw_random_unit() * 20.0) *
             1024.0);
        g_sim_dynamic_effect_request.sprite_alt.position_z_0c = (int32_t)((double)z_value +
            ((double)ft_math_draw_random_unit() * 100.0 -
             50.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite_alt.velocity_x_10 = 0;
        g_sim_dynamic_effect_request.sprite_alt.velocity_y_14 = 0;
        g_sim_dynamic_effect_request.sprite_alt.velocity_z_18 = 0;
        g_sim_dynamic_effect_request.sprite_alt.vertical_acceleration_20 = 0;
        g_sim_dynamic_effect_request.sprite_alt.animation_position_28 = 0;
        g_sim_dynamic_effect_request.sprite_alt.horizontal_damping_1c = 0x400;
        g_sim_dynamic_effect_request.sprite_alt.mesh_field_24 = 6;
        g_sim_dynamic_effect_request.sprite_alt.animation_step_2c = 0x266;
        g_sim_dynamic_effect_request.sprite_alt.width_scale_30 = (int32_t)(((double)ft_math_draw_random_unit() *
            300.0 + 250.0) *
            1024.0);
        g_sim_dynamic_effect_request.sprite_alt.height_scale_34 = 0;
        g_sim_dynamic_effect_request.sprite_alt.age_3c = 0;
        g_sim_dynamic_effect_request.sprite_alt.animation_frames_38 = (const FtTransparentSpriteAnimationFrame *)(const void *)(g_app_flying_parts_smoke_frames + 144);
        g_sim_dynamic_effect_request.sprite_alt.lifetime_40 = 26;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    }

    if ((double)mode * 0.0025 +
            0.8 < ft_math_draw_random_unit()) {
        g_sim_dynamic_effect_request.sprite.type = 1;
        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)((double)ft_math_draw_random_unit() *
            40.0 + x_value - 20.0);
        g_sim_dynamic_effect_request.sprite.position_y = y_value;
        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((double)ft_math_draw_random_unit() *
            40.0 + z_value - 20.0);
        g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)(((double)ft_math_draw_random_unit() *
            2.0 - 1.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)(((double)ft_math_draw_random_unit() *
            4.0 + 2.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)(((double)ft_math_draw_random_unit() *
            2.0 - 1.0) * 1024.0);
        g_sim_dynamic_effect_request.sprite.horizontal_damping = 1024;
        g_sim_dynamic_effect_request.sprite.resource_index = 5;
        g_sim_dynamic_effect_request.sprite.animation_step = 102;
        g_sim_dynamic_effect_request.sprite.size = 307200;
        g_sim_dynamic_effect_request.sprite.size_step = 2048;
        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_flying_parts_smoke_frames;
        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
        g_sim_dynamic_effect_request.sprite.animation_position = 0;
        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
        g_sim_dynamic_effect_request.sprite.angle_x = 0;
        g_sim_dynamic_effect_request.sprite.angle_y = 0;
        g_sim_dynamic_effect_request.sprite.angle_z = 0;
        g_sim_dynamic_effect_request.sprite.age = 0;
        g_sim_dynamic_effect_request.sprite.lifetime = 79;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
    }
    if (mode <= 20) {
        /* The base is fetched after the random call in the original.
         * Explicit grouping keeps MSVC 4.2 from multiplying the constant first. */
        curve = ft_math_draw_random_unit();
        FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED((unsigned char *)(uintptr_t)g_sim_car_camera_base + car_index * 200,
            0x38) = (curve * (20 - mode)) * 25.0;
    }
    if (lifetime - mode == 20 && flags == 1) {
        loop_count = 10;
        do {
            g_sim_dynamic_effect_request.words[0] = 11;
            g_sim_dynamic_effect_request.words[1] = car_index;
            g_sim_dynamic_effect_request.words[2] = 0;
            g_sim_dynamic_effect_request.words[3] = (int32_t)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_sim_dynamic_effect_request.words[4] = (int32_t)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_sim_dynamic_effect_request.words[5] = 0;
            g_sim_dynamic_effect_request.words[6] = 0;
            g_sim_dynamic_effect_request.words[7] = 10240;
            g_sim_dynamic_effect_request.words[9] = 60;
            g_sim_dynamic_effect_request.words[8] = 0;
            ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        } while (--loop_count != 0);
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(int32_t)((FtSimCar *)(void *)car)->position_x, (float)(int32_t)((FtSimCar *)(void *)car)->position_z);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        direction = ((FtSimCar *)(void *)car)->track_segment;
        magnitude = direction < 0 ? -direction : direction;
        /* The track base is reloaded in every arm in the original. */
        if (magnitude + 2 < g_sim_track_segment_count) {
            if (direction >= 0) {
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x34) - 1.5707963267949;
                geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x30);
                if (heading < 0.0) heading += 6.2831853071796;
            } else {
                reverse_slot = (int32_t *)(void *)(((unsigned char *)(uintptr_t)g_race_track_segments) + magnitude * 24 + 0x3c);
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + magnitude * 24, 0x40) - 1.5707963267949;
                geometry_id = *reverse_slot;
                if (heading < 0.0) heading += 6.2831853071796;
                if (geometry_id == 10000) {
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    steps = 0;
                    do {
                        reverse_slot += 6;
                        ++steps;
                        geometry_id = *reverse_slot;
                    } while (geometry_id == -2);
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + (magnitude + steps) * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)g_race_track_segments) + (magnitude + steps) * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
            }
        } else {
            heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)g_race_track_segments), 4) - 1.5707963267949;
            geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)g_race_track_segments), 0);
            if (heading < 0.0) heading += 6.2831853071796;
        }
        /* Observed stride is 20, including the Z read at offset 20. */
        geometry = (int32_t *)(uintptr_t)g_sim_level_placements + geometry_id * 5;
        origin_x = geometry[3] + 25600;
        origin_y = geometry[4];
        origin_z = geometry[5] + 25600;
        mesh = (int32_t *)(uintptr_t)g_level_mesh_data + geometry[1];
        face = mesh + 2 + mesh[0] * 3;
        remaining = mesh[1];
        if (remaining > 0) {
            do {
                a = face[1] * 3;
                b = face[2] * 3;
                c = face[3] * 3;
                if (((uint32_t)face[0] & 0xffff0000UL) < 0x00280000UL) {
                    sum_x += origin_x + mesh[a + 2];
                    sum_x += origin_x + mesh[b + 2];
                    sum_x += mesh[c + 2] + origin_x;
                    sum_y = sum_y - mesh[a + 3] + origin_y;
                    sum_y = sum_y - mesh[b + 3] + origin_y;
                    sum_y = sum_y - mesh[c + 3] + origin_y;
                    sum_z += mesh[a + 4] + origin_z;
                    sum_z += mesh[b + 4] + origin_z;
                    sum_z += mesh[c + 4] + origin_z;
                    vertex_count += 3;
                }
                face += 11;
            } while (--remaining != 0);
        }
        /* No accepted face causes the original signed division exception. */
        sum_x /= vertex_count;
        sum_y = sum_y / vertex_count + 250;
        sum_z /= vertex_count;
        selected_heading = heading;
        if (0.0 > heading) selected_heading += 6.2831853071796;
        /* Reuse the former heading temporary for elapsed time, as in the ASM.
         * A separate double changes MSVC 4.2 stack-slot allocation. */
        heading = (double)(mode - lifetime + 40);
        curve_input = heading * 0.025;
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        ((FtSimCar *)(void *)car)->position_x = ((double)sum_x - ((FtSimCar *)(void *)car)->recovery_start_x) * curve + ((FtSimCar *)(void *)car)->recovery_start_x;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        ((FtSimCar *)(void *)other)->position_y = ((double)sum_y - ((FtSimCar *)(void *)other)->recovery_start_y) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_y;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtSimCar *)(void *)other)->position_z = ((double)sum_z - ((FtSimCar *)(void *)other)->recovery_start_z) * curve + ((FtSimCar *)(void *)other)->recovery_start_z;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        if (fabs(alternate_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) <
                fabs(selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad)) selected_heading = alternate_heading;
        ((FtSimCar *)(void *)other)->heading_rad = (selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_heading_rad;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading_rad > 3.1415926535898) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading_rad -= 6.2831853071796;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading_rad < (-3.1415926535898)) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading_rad += 6.2831853071796;
    }
    mode++;
    if (mode >= lifetime) {
        blocked = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        i = 0;
        while (i < g_sim_active_car_count) {
            if (i != car_index) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
                if (fabs(((FtSimCar *)(void *)other)->position_x - ((FtSimCar *)(void *)car)->position_x) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_y - ((FtSimCar *)(void *)car)->position_y) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_z - ((FtSimCar *)(void *)car)->position_z) < 120.0 &&
                    ((FtSimCar *)(void *)other)->is_recovering_fall == 0 && ((FtSimCar *)(void *)other)->is_recovering_crash == 0 && ((FtSimCar *)(void *)other)->is_recovering_drowned == 0)
                    blocked = 1;
            }
            other += 18508;
            i++;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        if (blocked || (((FtSimCar *)(void *)car)->has_finished != 0 && ((FtSimCar *)(void *)car)->is_qualified != 1)) {
            mode--;
        } else {
            record->type = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->is_just_recovered = 1;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->is_recovering_fall = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->turbo_charge = 100.0;
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(((uint8_t *)g_car_world_object_base) +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (((uint8_t *)g_car_world_object_base) + (car_index << 5)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                    (car_index << 7)), 0x1c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                    (car_index << 7)), 0x3c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x20));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                    (car_index << 7)), 0x5c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x40));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP +
                    (car_index << 7)), 0x7c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_GROUP + (car_index << 7) + 0x60));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(((uint8_t *)g_race_car_object_transforms) +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (((uint8_t *)g_race_car_object_transforms) + (car_index << 5)));
            }
            if (((int32_t *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
                if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA +
                        (car_index << 5)), 0x1c) == 0) {
                    ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                        (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA + (car_index << 5)));
                }
            }

        }
    }
    record->y = y_value;
    record->x = x_value;
    record->z = z_value;
    record->phase = mode;
}
