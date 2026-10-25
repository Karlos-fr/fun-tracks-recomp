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
    long object_index)
{
    /* This declaration order preserves the original index/offset registers. */
    long orientation_velocity_y;
    long position_y;
    long angular_velocity;
    long orientation_velocity_x;
    long orientation_velocity_z;
    double scaled_x;
    long owner_offset;
    FtSuperPlotObjectDynamicWorldOwnerSlotPartial *owner_slot;
    long position_x;
    long angle;
    double scaled_z;
    long scaled_angle;
    long velocity_z;
    long bounds_offset;
    long position_z;
    long shape_variant;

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
            (*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE,
            &FT_SUPER_PLOT_OBJECT_UPDATE_SUPER_PLOT_BOUNDS[object_index], 0, 200, 0, 0, 0);
    }

    /* The native owner alias preserves the six original SIB encodings.
     * Each field reloads the same owner-base global. */
    owner_offset = object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_x_04 =
        state->position_x_04 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_y_08 =
        state->position_y_08 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_z_0c =
        state->position_z_0c / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_x_10 =
        state->orientation_x_30 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_y_14 =
        state->orientation_y_34 / 1024;
    ((FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_z_18 =
        state->orientation_z_38 / 1024;

    /* Form the mesh displacement before dividing the angle: MSVC 4.2
     * otherwise schedules the quotient ahead of the two index products. */
    bounds_offset = object_index * FT_SUPER_PLOT_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE;
    scaled_angle = angle / 1024;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_angle_40 = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_angle_4c = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_2_angle_58 = scaled_angle;
    ((FtSuperPlotBoundsRecordPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_3_angle_64 = scaled_angle;

    owner_slot = (FtSuperPlotObjectDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset);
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
    state->velocity_x_10 = (long)scaled_x;
    state->velocity_y_14 += state->vertical_acceleration_20;
    scaled_z = (double)velocity_z * state->horizontal_damping_1c;
    scaled_z *= 0.0009765625;
    state->velocity_z_18 = (long)scaled_z;

    state->orientation_x_30 += orientation_velocity_x;
    state->orientation_y_34 += orientation_velocity_y;
    state->orientation_z_38 += orientation_velocity_z;
    angle += angular_velocity;
    ++state->age_48;
    if (state->lifetime_4c <= state->age_48) {
        /* Reload the owner base after movement calls and consume the offset
         * in the original ADD/PUSH, rather than a separate pointer temporary. */
        owner_offset += (long)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994);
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
void ft_sim_update_dynamic_world_object_type3(void *object_record, long object_index)
{
    /* Named-array stores preserve the original command scheduling;
     * the captured pointer is passed to the insertion calls. */
    /* Keep the measured local and independent capture order under MSVC 4.2. */
    long z_value;
    FtType3WorldObjectPartial *record;
    long lifetime;
    unsigned char *car;
    long car_index;
    long y_value;
    long mode;
    long x_value;
    long flags;
    long sum_x, sum_y, sum_z, vertex_count;
    long direction, magnitude, geometry_id, steps;
    long origin_x, origin_y, origin_z, remaining;
    long a, b, c, blocked, i;
    long *geometry, *mesh, *face, *reverse_slot;
    unsigned char *other;
    double heading, selected_heading, alternate_heading, curve_input, curve;
    long car_offset_index;
    long zero_value;
    long loop_count;
    long scale_400;
    long *command;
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
    command = g_FtDynamicEffectCommand;
    zero_value = 0;

    ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_534.value = 100.0;
    ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_53c = 0;

    if (mode == 0) {
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(g_car_world_object_base +
                (car_index << 5)), 0x1c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (g_car_world_object_base + (car_index << 5)));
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
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
        }
        if (((long *)(uintptr_t)g_race_participant_base)[
                car_index + car_index * 18] == 7 &&
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA +
                    (car_index << 5)), 0x1c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_OWNER_EXTRA + (car_index << 5)));
            }
        }

        ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->saved_x.value = ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_x.value;
        ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->saved_y.value = ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_y.value;
        ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->saved_z.value = ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->position_z.value;
        ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->saved_heading.value = ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading.value;
        ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_270 = 1;

        if (((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->sound_flag_298 == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->sound_handle_99c);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(handle_record, 0x10) = 0;
            }
            ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(g_app_active_race_participant_index))->sound_flag_298 = 0;
        }
        if (((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->sound_flag_29c == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->sound_handle_9a0);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(handle_record, 0x10) = 0;
            }
            ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(g_app_active_race_participant_index))->sound_flag_29c = 0;
        }

        g_FtDynamicEffectCommand[1] = x_value;
        g_FtDynamicEffectCommand[2] = y_value;
        g_FtDynamicEffectCommand[3] = z_value;
        g_FtDynamicEffectCommand[4] = zero_value;
        g_FtDynamicEffectCommand[5] = zero_value;
        g_FtDynamicEffectCommand[6] = zero_value;
        g_FtDynamicEffectCommand[7] = scale_400;
        g_FtDynamicEffectCommand[8] = zero_value;
        g_FtDynamicEffectCommand[10] = zero_value;
        g_FtDynamicEffectCommand[0] = 4;
        g_FtDynamicEffectCommand[9] = 6;
        g_FtDynamicEffectCommand[13] = zero_value;
        g_FtDynamicEffectCommand[15] = zero_value;
        g_FtDynamicEffectCommand[11] = 0x266;
        g_FtDynamicEffectCommand[12] = 0x89800;
        g_FtDynamicEffectCommand[14] = (long)(g_app_flying_parts_smoke_frames + 144);
        g_FtDynamicEffectCommand[16] = 0x1a;
        ft_sim_insert_dynamic_world_object(command);

        loop_count = 15;
        do {
            g_FtDynamicEffectCommand[1] = x_value;
            g_FtDynamicEffectCommand[2] = y_value;
            g_FtDynamicEffectCommand[3] = z_value;
            g_FtDynamicEffectCommand[0] = 5;
            g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() *
                12.0 - 6.0) *
                1024.0);
            g_FtDynamicEffectCommand[5] = (long)(((double)(ft_math_draw_random_unit() *
                5.0) + 5.0) *
                1024.0);
            g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() *
                12.0 - 6.0) *
                1024.0);
            g_FtDynamicEffectCommand[7] = scale_400;
            g_FtDynamicEffectCommand[9] = zero_value;
            g_FtDynamicEffectCommand[10] = zero_value;
            g_FtDynamicEffectCommand[8] = -358;
            g_FtDynamicEffectCommand[11] = zero_value;
            g_FtDynamicEffectCommand[12] = (long)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_FtDynamicEffectCommand[13] = (long)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_FtDynamicEffectCommand[14] = (long)(((double)ft_math_draw_random_unit() *
                100.0 - 50.0) *
                1024.0);
            g_FtDynamicEffectCommand[15] = zero_value;
            g_FtDynamicEffectCommand[18] = zero_value;
            g_FtDynamicEffectCommand[16] = 1;
            g_FtDynamicEffectCommand[17] = 1;
            g_FtDynamicEffectCommand[19] = 60;
            ft_sim_insert_dynamic_world_object(command);
            loop_count--;
        } while (loop_count != 0);

        ft_sound_start_positional_sound(0, 2, 4, 0, 0xe000, 0x55f0, 0,
            (float)(x_value / 1024), (float)(z_value / 1024));
    }

    if ((mode & 1) != 0 && mode <= 20) {
        g_FtDynamicEffectCommand[0] = 4;
        g_FtDynamicEffectCommand[1] = (long)((double)x_value +
            ((double)ft_math_draw_random_unit() * 100.0 -
             50.0) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)((double)y_value +
            ((double)ft_math_draw_random_unit() * 20.0) *
             1024.0);
        g_FtDynamicEffectCommand[3] = (long)((double)z_value +
            ((double)ft_math_draw_random_unit() * 100.0 -
             50.0) * 1024.0);
        g_FtDynamicEffectCommand[4] = 0;
        g_FtDynamicEffectCommand[5] = 0;
        g_FtDynamicEffectCommand[6] = 0;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[7] = 0x400;
        g_FtDynamicEffectCommand[9] = 6;
        g_FtDynamicEffectCommand[11] = 0x266;
        g_FtDynamicEffectCommand[12] = (long)(((double)ft_math_draw_random_unit() *
            300.0 + 250.0) *
            1024.0);
        g_FtDynamicEffectCommand[13] = 0;
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[14] = (long)(g_app_flying_parts_smoke_frames + 144);
        g_FtDynamicEffectCommand[16] = 26;
        ft_sim_insert_dynamic_world_object(command);
    }

    if ((double)mode * 0.0025 +
            0.8 < ft_math_draw_random_unit()) {
        g_FtDynamicEffectCommand[0] = 1;
        g_FtDynamicEffectCommand[1] = (long)((double)ft_math_draw_random_unit() *
            40.0 + x_value - 20.0);
        g_FtDynamicEffectCommand[2] = y_value;
        g_FtDynamicEffectCommand[3] = (long)((double)ft_math_draw_random_unit() *
            40.0 + z_value - 20.0);
        g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() *
            2.0 - 1.0) * 1024.0);
        g_FtDynamicEffectCommand[5] = (long)(((double)ft_math_draw_random_unit() *
            4.0 + 2.0) * 1024.0);
        g_FtDynamicEffectCommand[6] = (long)(((double)ft_math_draw_random_unit() *
            2.0 - 1.0) * 1024.0);
        g_FtDynamicEffectCommand[7] = 1024;
        g_FtDynamicEffectCommand[9] = 5;
        g_FtDynamicEffectCommand[11] = 102;
        g_FtDynamicEffectCommand[12] = 307200;
        g_FtDynamicEffectCommand[13] = 2048;
        g_FtDynamicEffectCommand[14] = (long)g_app_flying_parts_smoke_frames;
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[19] = 0;
        g_FtDynamicEffectCommand[20] = 0;
        g_FtDynamicEffectCommand[21] = 0;
        g_FtDynamicEffectCommand[22] = 79;
        ft_sim_insert_dynamic_world_object(command);
    }
    if (mode <= 20) {
        /* The base is fetched after the random call in the original.
         * Explicit grouping keeps MSVC 4.2 from multiplying the constant first. */
        curve = ft_math_draw_random_unit();
        FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED((unsigned char *)(uintptr_t)g_car_auxiliary_state_base + car_index * 200,
            0x38) = (curve * (20 - mode)) * 25.0;
    }
    if (lifetime - mode == 20 && flags == 1) {
        loop_count = 10;
        do {
            g_FtDynamicEffectCommand[0] = 11;
            g_FtDynamicEffectCommand[1] = car_index;
            g_FtDynamicEffectCommand[2] = 0;
            g_FtDynamicEffectCommand[3] = (long)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_FtDynamicEffectCommand[4] = (long)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_FtDynamicEffectCommand[5] = 0;
            g_FtDynamicEffectCommand[6] = 0;
            g_FtDynamicEffectCommand[7] = 10240;
            g_FtDynamicEffectCommand[9] = 60;
            g_FtDynamicEffectCommand[8] = 0;
            ft_sim_insert_dynamic_world_object(command);
        } while (--loop_count != 0);
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(long)((FtType3CarRecord *)(void *)car)->position_x.value, (float)(long)((FtType3CarRecord *)(void *)car)->position_z.value);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        direction = ((FtType3CarRecord *)(void *)car)->direction_index;
        magnitude = direction < 0 ? -direction : direction;
        /* The track base is reloaded in every arm in the original. */
        if (magnitude + 2 < g_FtRaceParticipantCountByOffset5287F8) {
            if (direction >= 0) {
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                if (heading < 0.0) heading += 6.2831853071796;
            } else {
                reverse_slot = (long *)(void *)(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24 + 0x3c);
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24, 0x40) - 1.5707963267949;
                geometry_id = *reverse_slot;
                if (heading < 0.0) heading += 6.2831853071796;
                if (geometry_id == 10000) {
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    steps = 0;
                    do {
                        reverse_slot += 6;
                        ++steps;
                        geometry_id = *reverse_slot;
                    } while (geometry_id == -2);
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
            }
        } else {
            heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_D42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 4) - 1.5707963267949;
            geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 0);
            if (heading < 0.0) heading += 6.2831853071796;
        }
        /* Observed stride is 20, including the Z read at offset 20. */
        geometry = (long *)(uintptr_t)g_sim_animated_object_count_pointer + geometry_id * 5;
        origin_x = geometry[3] + 25600;
        origin_y = geometry[4];
        origin_z = geometry[5] + 25600;
        mesh = (long *)(uintptr_t)g_level_mesh_data + geometry[1];
        face = mesh + 2 + mesh[0] * 3;
        remaining = mesh[1];
        if (remaining > 0) {
            do {
                a = face[1] * 3;
                b = face[2] * 3;
                c = face[3] * 3;
                if (((unsigned long)face[0] & 0xffff0000UL) < 0x00280000UL) {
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
        ((FtType3CarRecord *)(void *)car)->position_x.value = ((double)sum_x - ((FtType3CarRecord *)(void *)car)->saved_x.value) * curve + ((FtType3CarRecord *)(void *)car)->saved_x.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        ((FtType3CarRecord *)(void *)other)->position_y.value = ((double)sum_y - ((FtType3CarRecord *)(void *)other)->saved_y.value) * heading *
            0.025 + ((FtType3CarRecord *)(void *)other)->saved_y.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtType3CarRecord *)(void *)other)->position_z.value = ((double)sum_z - ((FtType3CarRecord *)(void *)other)->saved_z.value) * curve + ((FtType3CarRecord *)(void *)other)->saved_z.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        if (fabs(alternate_heading - ((FtType3CarRecord *)(void *)other)->saved_heading.value) <
                fabs(selected_heading - ((FtType3CarRecord *)(void *)other)->saved_heading.value)) selected_heading = alternate_heading;
        ((FtType3CarRecord *)(void *)other)->heading.value = (selected_heading - ((FtType3CarRecord *)(void *)other)->saved_heading.value) * heading *
            0.025 + ((FtType3CarRecord *)(void *)other)->saved_heading.value;
        if (((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading.value > 3.1415926535898) ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading.value -= 6.2831853071796;
        if (((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading.value < (-3.1415926535898)) ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->heading.value += 6.2831853071796;
    }
    mode++;
    if (mode >= lifetime) {
        blocked = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        i = 0;
        while (i < g_sim_active_car_count) {
            if (i != car_index) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
                if (fabs(((FtType3CarRecord *)(void *)other)->position_x.value - ((FtType3CarRecord *)(void *)car)->position_x.value) < 120.0 &&
                    fabs(((FtType3CarRecord *)(void *)other)->position_y.value - ((FtType3CarRecord *)(void *)car)->position_y.value) < 120.0 &&
                    fabs(((FtType3CarRecord *)(void *)other)->position_z.value - ((FtType3CarRecord *)(void *)car)->position_z.value) < 120.0 &&
                    ((FtType3CarRecord *)(void *)other)->field_354 == 0 && ((FtType3CarRecord *)(void *)other)->field_358 == 0 && ((FtType3CarRecord *)(void *)other)->field_35c == 0)
                    blocked = 1;
            }
            other += 18508;
            i++;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index);
        if (blocked || (((FtType3CarRecord *)(void *)car)->field_528 != 0 && ((FtType3CarRecord *)(void *)car)->field_604 != 1)) {
            mode--;
        } else {
            record->type = 0;
            ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_350 = 1;
            ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_354 = 0;
            ((FtType3CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CAR42ED(car_index))->field_534.value = 100.0;
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(g_car_world_object_base +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_car_world_object_base + (car_index << 5)));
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
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_L42ED((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE3_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
            }
            if (((long *)(uintptr_t)g_race_participant_base)[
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
