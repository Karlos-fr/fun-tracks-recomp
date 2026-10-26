/* ft_sim_update_dynamic_world_object_type7 (0x004307B0-0x0043203E). Original file: pool
 * 0x0047A270-0x0047A2BF; ft_sim_update_dynamic_world_object_type10 repeats 359
 * (0x0047A280 here, 0x0047A2F0 there). Its constant pool is emitted by this
 * source alone; the routines without constants after it stay with it (no
 * evidence either way).
 */
#include "simulation/update_dynamic_world_object_type7.h"
#include "reconstruction/global_data_links.h"

/* Origine : 0x004307B0 UpdateDynamicWorldObjectType7. */
/*
 * Updates a type 7 dynamic world object and restores the car after emitting attached effects.
 *
 * Parameters:
 *   object_record: dynamic object update record.
 *   object_index: caller supplied object index, currently kept for ABI shape.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_world_object_type7(FtType7WorldObjectPartial *object_record, int32_t object_index)
{
    double heading, selected_heading, alternate_heading, curve_input, curve;
    FtType7WorldObjectPartial *record;
    unsigned char *car;
    int32_t x_value;
    int32_t y_value;
    int z_value;
    int32_t car_index;
    int mode;
    int lifetime;
    int32_t sum_x, sum_y, sum_z, vertex_count;
    int32_t direction, magnitude, geometry_id, steps;
    int32_t origin_x, origin_y, origin_z, remaining;
    int32_t a, b, c, blocked, i;
    int32_t *geometry, *mesh, *face, *reverse_slot;
    unsigned char *track, *other;
    int32_t loop_count;
    int zero_value;
    int32_t scale_400;
    void *handle_record;


    (void)object_index;
    record = (FtType7WorldObjectPartial *)object_record;
    sum_x = 0;
    sum_y = 0;
    sum_z = 0;
    vertex_count = 0;
    x_value = record->x;
    y_value = record->y;
    z_value = record->z;
    car_index = record->car_index;
    mode = record->phase;
    lifetime = record->lifetime;
    car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
    scale_400 = 0x400;
    zero_value = 0;

    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->turbo_charge = 100.0;
    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->turbo_mode = 0;

    if (mode == 0) {
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(((uint8_t *)g_car_world_object_base) +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (((uint8_t *)g_car_world_object_base) + (car_index << 5)));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                (car_index << 7)), 0x1c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7)));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                (car_index << 7)), 0x3c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x20));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                (car_index << 7)), 0x5c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x40));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                (car_index << 7)), 0x7c) != 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x60));
        }
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(((uint8_t *)g_race_car_object_transforms) +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (((uint8_t *)g_race_car_object_transforms) + (car_index << 5)));
        }
        if (((int32_t *)(uintptr_t)g_race_participant_base)[
                car_index + car_index * 18] == 7 &&
                0 == FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE) {
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA +
                    (car_index << 5)), 0x1c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA + (car_index << 5)));
            }
        }

        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->recovery_start_x = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_x;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->recovery_start_y = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_y;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->recovery_start_z = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_z;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->recovery_start_heading_rad = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading_rad;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->is_airborne = 1;

        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->is_rear_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->rear_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(g_app_active_race_participant_index))->is_rear_skidding = 0;
        }
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->is_front_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->front_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(g_app_active_race_participant_index))->is_front_skidding = 0;
        }

        /* Car-attached type9 block 1. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -40;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 2. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = -60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -40;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 3. */
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 0;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -40;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 4. */
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 0;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -40;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -40;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 60;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 5. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 40;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 6. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = -60;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 40;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 7. */
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 0;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 40;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 8. */
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 0;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 40;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = -300;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 40;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 9. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = 10;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 10;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 10. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = 0;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = -60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = 10;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 10;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 11. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = 60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 10;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        /* Car-attached type9 block 12. */
        g_sim_dynamic_effect_request.mesh.vertex_0_x_04 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_0_z_0c = -60;
        g_sim_dynamic_effect_request.mesh.vertex_1_x_10 = 60;
        g_sim_dynamic_effect_request.mesh.vertex_1_z_18 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_2_x_1c = -60;
        g_sim_dynamic_effect_request.mesh.type_00 = 9;
        g_sim_dynamic_effect_request.mesh.vertex_2_z_24 = 0;
        g_sim_dynamic_effect_request.mesh.vertex_3_x_28 = -60;
        g_sim_dynamic_effect_request.mesh.vertex_0_y_08 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_1_y_14 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_2_y_20 = 10;
        g_sim_dynamic_effect_request.mesh.vertex_3_y_2c = 10;
        g_sim_dynamic_effect_request.mesh.animation_frames_34 = (const FtTransparentSpriteAnimationFrame *)(const void *)((uint8_t *)&g_sim_type7_object_sprite_frames[0]);
        g_sim_dynamic_effect_request.mesh.mesh_field_38 = 3;
        g_sim_dynamic_effect_request.mesh.vertex_3_z_30 = -60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        g_sim_dynamic_effect_request.mesh.position_x_3c = (int32_t)(((FtSimCar *)(void *)car)->position_x * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_y_40 = (int32_t)(((FtSimCar *)(void *)car)->position_y * 1024.0);
        g_sim_dynamic_effect_request.mesh.position_z_44 = (int32_t)(((FtSimCar *)(void *)car)->position_z * 1024.0);
        g_sim_dynamic_effect_request.mesh.animation_position_48 = 0;
        g_sim_dynamic_effect_request.mesh.age_50 = 0;
        g_sim_dynamic_effect_request.mesh.animation_step_4c = 358;
        g_sim_dynamic_effect_request.mesh.lifetime_54 = 31;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

        ft_sound_start_positional_sound(0, 2, 5, 0, 65536, 22000, 0,
            (float)(x_value / 1024), (float)(z_value / 1024));
    }
    if (lifetime - mode == 20) {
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
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(int32_t)((FtSimCar *)(void *)car)->position_x, (float)(int32_t)((FtSimCar *)(void *)car)->position_z);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        direction = ((FtSimCar *)(void *)car)->track_segment;
        magnitude = direction < 0 ? -direction : direction;
        /* The track base is reloaded in every arm in the original. */
        if (magnitude + 2 < g_sim_track_segment_count) {
            if (direction >= 0) {
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x34) - 1.5707963267949;
                geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x30);
                if (0.0 > heading) heading += 6.2831853071796;
            } else {
                reverse_slot = (int32_t *)(void *)(((unsigned char *)(uintptr_t)g_race_track_segments) + magnitude * 24 + 0x3c);
                geometry_id = *reverse_slot;
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)g_race_track_segments) + magnitude * 24, 0x40) - 1.5707963267949;
                if (0.0 > heading) heading += 6.2831853071796;
                if (geometry_id == 10000) {
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)g_race_track_segments) + direction * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    steps = 0;
                    do {
                        reverse_slot += 6;
                        geometry_id = *reverse_slot;
                        steps++;
                    } while (geometry_id == -2);
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)g_race_track_segments) + (magnitude + steps) * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)g_race_track_segments) + (magnitude + steps) * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
            }
        } else {
            heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)g_race_track_segments), 4) - 1.5707963267949;
            geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)g_race_track_segments), 0);
            if (heading < 0.0) heading += 6.2831853071796;
        }
        /* Observed stride is 20, including the Z read at offset 20. */
        geometry = (int32_t *)(uintptr_t)g_sim_level_placements + geometry_id * 5;
        origin_x = 25600 + geometry[3];
        origin_y = geometry[4];
        mesh = (int32_t *)(uintptr_t)g_level_mesh_data + geometry[1];
        origin_z = 25600 + geometry[5];
        face = mesh + 2 + mesh[0] * 3;
        remaining = mesh[1];
        if (remaining > 0) {
            do {
                a = face[1] * 3;
                b = face[2] * 3;
                c = face[3] * 3;
                if (((uint32_t)face[0] & 0xffff0000UL) < 0x00280000UL) {
                    sum_x += mesh[a + 2] + origin_x;
                    sum_x += (mesh[b + 2] + origin_x);
                    sum_x += (origin_x + mesh[c + 2]);
                    sum_y = sum_y - mesh[a + 3] + origin_y;
                    sum_y = sum_y - mesh[b + 3] + origin_y;
                    sum_y = sum_y - mesh[c + 3] + origin_y;
                    sum_z += mesh[a + 4] + origin_z;
                    sum_z += (mesh[b + 4] + origin_z);
                    sum_z += (mesh[c + 4] + origin_z);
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
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        ((FtSimCar *)(void *)other)->position_y = ((double)sum_y - ((FtSimCar *)(void *)other)->recovery_start_y) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_y;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtSimCar *)(void *)other)->position_z = ((double)sum_z - ((FtSimCar *)(void *)other)->recovery_start_z) * curve + ((FtSimCar *)(void *)other)->recovery_start_z;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        if (fabs(alternate_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) <
                fabs(selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad)) selected_heading = alternate_heading;
        ((FtSimCar *)(void *)other)->heading_rad = (selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_heading_rad;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading_rad > 3.1415926535898) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading_rad -= 6.2831853071796;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading_rad < (-3.1415926535898)) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading_rad += 6.2831853071796;
    }
    ++mode;
    if (mode >= lifetime) {
        i = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        blocked = 0;
        while (g_sim_active_car_count > i) {
            if (i != car_index) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
                if (fabs(((FtSimCar *)(void *)other)->position_x - ((FtSimCar *)(void *)car)->position_x) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_y - ((FtSimCar *)(void *)car)->position_y) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_z - ((FtSimCar *)(void *)car)->position_z) < 120.0 &&
                    ((FtSimCar *)(void *)other)->is_recovering_fall == 0 && ((FtSimCar *)(void *)other)->is_recovering_crash == 0 && ((FtSimCar *)(void *)other)->is_recovering_drowned == 0)
                    blocked = 1;
            }
            other += 18508;
            ++i;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        if (blocked || (((FtSimCar *)(void *)car)->has_finished != 0 && ((FtSimCar *)(void *)car)->is_qualified != 1)) {
            --mode;
        } else {
            record->type = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->is_just_recovered = 1;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->is_recovering_crash = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->turbo_charge = 100.0;
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(((uint8_t *)g_car_world_object_base) +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (((uint8_t *)g_car_world_object_base) + (car_index << 5)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                    (car_index << 7)), 0x1c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                    (car_index << 7)), 0x3c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x20));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                    (car_index << 7)), 0x5c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x40));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP +
                    (car_index << 7)), 0x7c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_GROUP + (car_index << 7) + 0x60));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(((uint8_t *)g_race_car_object_transforms) +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (((uint8_t *)g_race_car_object_transforms) + (car_index << 5)));
            }
            if (((int32_t *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    0 == FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE) {
                if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA +
                        (car_index << 5)), 0x1c) == 0) {
                    ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                        (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA + (car_index << 5)));
                }
            }

            ft_sim_update_car_and_wheel_objects(car_index);
        }
    }
    record->y = y_value;
    record->x = x_value;
    record->z = z_value;
    record->phase = mode;
}

/* Origine : 0x00431D00 UpdateDynamicWorldObjectSpatialState. */
/* Water splash mesh: snapshot inputs, initialize on first update, move the
 * spatial owner, update both polygon frames and remove at captured lifetime.
 * Parameters: state is the 88-byte record; object_index selects owner and mesh.
 * Returns: nothing. Global owner base is reloaded across spatial calls. */
void ft_sim_update_dynamic_world_object_spatial_state(
    FtDynamicMeshMoveState *state,
    int32_t object_index)
{
    /* This local and independent calculation order improves the measured
     * MSVC 4.2 allocation; keep the arithmetic and captured reads intact. */
    int32_t vertex_0_x;
    int32_t position_x;
    int32_t vertex_1_y;
    int32_t vertex_2_x;
    int vertex_2_z;
    FtTransparentSpriteAnimationFrame *animation_frames;
    int32_t vertex_2_y;
    int32_t vertex_3_x;
    int vertex_0_y;
    int vertex_1_x;
    int32_t age;
    int32_t position_z;
    int32_t position_y;
    int vertex_1_z;
    int vertex_0_z;
    int32_t vertex_3_y;
    /* Original stores the cursor, then reloads it for signed /1024. */
    int32_t animation_position;
    int32_t animation_step;
    /* This declaration order keeps the captured mesh in ECX and the last
     * vertex Z in EDX through initialization under MSVC 4.2. */
    int32_t mesh_field;
    int lifetime;

    int bounds_offset;
    int vertex_3_z;
    FtDynamicWorldOwnerSlotPartial *owner_slot;
    int32_t owner_offset;
    FtTransparentSpriteAnimationFrame *frame;
    vertex_0_x = state->vertex_0_x_04;
    vertex_0_y = state->vertex_0_y_08;
    vertex_0_z = state->vertex_0_z_0c;
    vertex_1_x = state->vertex_1_x_10;
    vertex_1_y = state->vertex_1_y_14;
    vertex_1_z = state->vertex_1_z_18;
    vertex_2_x = state->vertex_2_x_1c;
    vertex_2_y = state->vertex_2_y_20;
    vertex_2_z = state->vertex_2_z_24;
    vertex_3_x = state->vertex_3_x_28;
    vertex_3_y = state->vertex_3_y_2c;
    vertex_3_z = state->vertex_3_z_30;
    mesh_field = state->mesh_field_38;
    animation_frames = (FtTransparentSpriteAnimationFrame *)state->animation_frames_34;
    position_x = state->position_x_3c;
    position_y = state->position_y_40;
    position_z = state->position_z_44;
    animation_position = state->animation_position_48;
    animation_step = state->animation_step_4c;
    age = state->age_50;
    lifetime = state->lifetime_54;

    if (age == 0) {
        bounds_offset = object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_count_00 = 4;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_count_04 = 2;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_0_x_08 = vertex_0_x;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_0_y_0c = vertex_0_y;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_0_z_10 = vertex_0_z;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_1_x_14 = vertex_1_x;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_1_y_18 = vertex_1_y;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_1_z_1c = vertex_1_z;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_2_x_20 = vertex_2_x;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_2_y_24 = vertex_2_y;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_2_z_28 = vertex_2_z;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_3_x_2c = vertex_3_x;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_3_y_30 = vertex_3_y;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->vertex_3_z_34 = vertex_3_z;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_type_38 = 19;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_index_0_3c = 0;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_index_1_40 = 1;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_index_2_44 = 2;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_field_60 = mesh_field;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_type_64 = 19;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_index_0_68 = 0;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_index_1_6c = 2;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_index_2_70 = 3;
        ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_field_8c = mesh_field;

        ft_scene_initialize_spatial_object(
            ((uint8_t *)g_sim_dynamic_world_owner_slots) +
                object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE,
            g_dynamic_world_object_bounds_storage + bounds_offset, mesh_field, 200, 0, 20, 0);
    }

    owner_offset = object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE;
    /* The native pointer alias restores the original 831-byte body size.
     * Preserve the repeated base reads; spatial calls can replace this base. */
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->position_x_04 = position_x / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->position_y_08 = position_y / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->position_z_0c = position_z / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->orientation_x_10 = 0;
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->orientation_y_14 = 0;
    ((FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset))->orientation_z_18 = 0;

    owner_slot = (FtDynamicWorldOwnerSlotPartial *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset);
    if (owner_slot->linked_1c == 0) {
        ft_scene_insert_world_spatial_object(owner_slot);
    } else if (ft_scene_move_world_object(owner_slot) != 0) {
        ft_diag_debug_log(FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_MOVE_OBJECT_WATER_SPLASH_DIAGNOSTIC);
    }

    animation_position += animation_step;
    bounds_offset = object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_BOUNDS_STRIDE;
    frame = animation_frames + animation_position / 1024;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_0_48 = frame->value_00 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_1_4c = frame->value_0c << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_2_50 = frame->value_00 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_3_54 = frame->value_04 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_4_58 = frame->value_08 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_0_value_5_5c = frame->value_04 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_0_74 = frame->value_00 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_1_78 = frame->value_0c << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_2_7c = frame->value_08 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_3_80 = frame->value_04 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_4_84 = frame->value_08 << 8;
    ((FtDynamicMeshBoundsPartial *)(g_dynamic_world_object_bounds_storage + bounds_offset))->polygon_1_value_5_88 = frame->value_0c << 8;

    ++age;
    if (age >= lifetime) {
        /* The spatial helpers can change the global owner base. */
        ft_scene_remove_world_spatial_object((void *)(((uint8_t *)g_sim_dynamic_world_owner_slots) + owner_offset));
        state->type_00 = 0;
    }
    state->age_50 = age;
    state->animation_position_48 = animation_position;
}
