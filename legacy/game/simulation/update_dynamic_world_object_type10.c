/* ft_sim_update_dynamic_world_object_type10 (0x00432040-0x00432F1F). Original file: pool
 * 0x0047A2C0-0x0047A337; ft_sim_spawn_weather_dynamic_objects repeats 1024 (0x0047A2F8
 * here, 0x0047A350 there). Its constant pool is emitted by this source alone;
 * the routines without constants after it stay with it (no evidence either
 * way).
 */
#include "simulation/update_dynamic_world_object_type10.h"

/* Origine : 0x00432040 UpdateDynamicWorldObjectType10. */
/*
 * Updates a type 10 dynamic world object and restores the car after its initial motion.
 *
 * Parameters:
 *   object_record: dynamic object update record.
 *   object_index: caller supplied object index, currently kept for ABI shape.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_world_object_type10(void *object_record, long object_index)
{
    FtType10WorldObjectPartial *record;
    long lifetime;
    long z_value;
    long x_value;
    long mode;
    long y_value;
    long car_index;
    unsigned char *car;
    long sum_x, sum_y, sum_z, vertex_count;
    long direction, magnitude, geometry_id, steps;
    long origin_x, origin_y, origin_z, remaining;
    long a, b, c, blocked, i;
    long *geometry, *mesh, *face, *reverse_slot;
    unsigned char *track, *other;
    int loop_count;
    double motion_step, heading, selected_heading, alternate_heading, curve_input, curve;
    long *command;
    void *handle_record;


    (void)object_index;
    record = (FtType10WorldObjectPartial *)object_record;
    sum_x = 0;
    sum_z = 0;
    sum_y = 0;
    vertex_count = 0;
    x_value = record->x;
    y_value = record->y;
    z_value = record->z;
    car_index = record->car_index;
    mode = record->phase;
    lifetime = record->lifetime;
    command = g_FtDynamicEffectCommand;

    ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_534.value = 100.0;
    ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_53c = 0;

    if (mode == 0) {
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_x.value = ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_x.value;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_y.value = ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y.value;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_z.value = ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_z.value;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_heading.value = ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading.value;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_270 = 1;

        if (((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->sound_flag_298 == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->sound_handle_99c);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(handle_record, 0x10) = 0;
            }
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(g_app_active_race_participant_index))->sound_flag_298 = 0;
        }
        if (((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->sound_flag_29c == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->sound_handle_9a0);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(handle_record, 0x10) = 0;
            }
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(g_app_active_race_participant_index))->sound_flag_29c = 0;
        }

    }

    if (mode <= 30) {
        steps = 30 - mode;
        if (steps > 10) steps = 10;
        /* The scratch double is reused for heading/elapsed later in the ASM. */
        motion_step = (double)steps;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_x.value =
            motion_step + ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_x.value;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->saved_z.value += motion_step;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_x.value += motion_step;
        if (mode < 10)
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y.value += 4.0;
        else
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y.value -= 10.0;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_z.value += motion_step;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_108.value += 0.2;
        ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_110.value += 0.25;
        if ((double)ft_math_draw_random_unit() == 1.0) {
            car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
            ft_sound_start_positional_sound(0, 2, 1, 0, 65536, 22000, 0,
                (float)(long)((FtType10CarRecord *)(void *)car)->position_x.value,
                (float)(long)((FtType10CarRecord *)(void *)car)->position_z.value);
        }
        if (30 == mode) {
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(g_car_world_object_base +
                    (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (g_car_world_object_base + (car_index << 5)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x1c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x3c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x20));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x5c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x40));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x7c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x60));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                    (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
            }
            if (((long *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_EXTRA +
                        (car_index << 5)), 0x1c) != 0) {
                    ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                        (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_EXTRA + (car_index << 5)));
                }
            }

        }
    }

    if (lifetime - mode == 20) {
        loop_count = 10;
        do {
            command[0] = 11;
            command[1] = car_index;
            command[2] = 0;
            command[3] = (long)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            command[4] = (long)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            command[5] = 0;
            command[6] = 0;
            command[7] = 10240;
            command[9] = 60;
            command[8] = 0;
            ft_sim_insert_dynamic_world_object(command);
        } while (--loop_count != 0);
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(long)((FtType10CarRecord *)(void *)car)->position_x.value, (float)(long)((FtType10CarRecord *)(void *)car)->position_z.value);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        direction = ((FtType10CarRecord *)(void *)car)->direction_index;
        magnitude = direction < 0 ? -direction : direction;
        /* The track base is reloaded in every arm in the original. */
        if (magnitude + 2 < g_FtRaceParticipantCountByOffset5287F8) {
            if (direction >= 0) {
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                if (heading < 0.0) heading += 6.2831853071796;
            } else {
                reverse_slot = (long *)(void *)(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24 + 0x3c);
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24, 0x40) - 1.5707963267949;
                geometry_id = *reverse_slot;
                if (heading < 0.0) heading += 6.2831853071796;
                if (10000 == geometry_id) {
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                    if (0.0 > heading) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    steps = 0;
                    do {
                        reverse_slot += 6;
                        geometry_id = *reverse_slot;
                        steps++;
                    } while (geometry_id == -2);
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x30);
                    if (0.0 > heading) heading += 6.2831853071796;
                }
            }
        } else {
            heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_D432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 4) - 1.5707963267949;
            geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 0);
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
                b = face[2] * 3;
                a = face[1] * 3;
                c = face[3] * 3;
                if (((unsigned long)face[0] & 0xffff0000UL) < 0x00280000UL) {
                    sum_x += (origin_x + mesh[a + 2]);
                    sum_x += origin_x + mesh[b + 2];
                    sum_x += (origin_x + mesh[c + 2]);
                    sum_y = sum_y - mesh[a + 3] + origin_y;
                    sum_y = sum_y - mesh[b + 3] + origin_y;
                    sum_y = sum_y - mesh[c + 3] + origin_y;
                    sum_z += mesh[a + 4] + origin_z;
                    sum_z += (mesh[b + 4] + origin_z);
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
        ((FtType10CarRecord *)(void *)car)->position_x.value = ((double)sum_x - ((FtType10CarRecord *)(void *)car)->saved_x.value) * curve + ((FtType10CarRecord *)(void *)car)->saved_x.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        ((FtType10CarRecord *)(void *)other)->position_y.value = ((double)sum_y - ((FtType10CarRecord *)(void *)other)->saved_y.value) * heading *
            0.025 + ((FtType10CarRecord *)(void *)other)->saved_y.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtType10CarRecord *)(void *)other)->position_z.value = ((double)sum_z - ((FtType10CarRecord *)(void *)other)->saved_z.value) * curve + ((FtType10CarRecord *)(void *)other)->saved_z.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        if (fabs(alternate_heading - ((FtType10CarRecord *)(void *)other)->saved_heading.value) <
                fabs(selected_heading - ((FtType10CarRecord *)(void *)other)->saved_heading.value)) selected_heading = alternate_heading;
        ((FtType10CarRecord *)(void *)other)->heading.value = (selected_heading - ((FtType10CarRecord *)(void *)other)->saved_heading.value) * heading *
            0.025 + ((FtType10CarRecord *)(void *)other)->saved_heading.value;
        if (((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading.value > 3.1415926535898) ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading.value -= 6.2831853071796;
        if (((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading.value < (-3.1415926535898)) ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading.value += 6.2831853071796;
    }
    ++mode;
    if (mode >= lifetime) {
        i = 0;
        blocked = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        while (i < g_sim_active_car_count) {
            if (car_index != i) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
                if (fabs(((FtType10CarRecord *)(void *)other)->position_x.value - ((FtType10CarRecord *)(void *)car)->position_x.value) < 120.0 &&
                    fabs(((FtType10CarRecord *)(void *)other)->position_y.value - ((FtType10CarRecord *)(void *)car)->position_y.value) < 120.0 &&
                    fabs(((FtType10CarRecord *)(void *)other)->position_z.value - ((FtType10CarRecord *)(void *)car)->position_z.value) < 120.0 &&
                    ((FtType10CarRecord *)(void *)other)->field_354 == 0 && ((FtType10CarRecord *)(void *)other)->field_358 == 0 && ((FtType10CarRecord *)(void *)other)->field_35c == 0)
                    blocked = 1;
            }
            other += 18508;
            i++;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        if (blocked || (((FtType10CarRecord *)(void *)car)->field_528 != 0 && ((FtType10CarRecord *)(void *)car)->field_604 != 1)) {
            --mode;
        } else {
            record->type = 0;
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_350 = 1;
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_35c = 0;
            ((FtType10CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->field_534.value = 100.0;
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(g_car_world_object_base +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_car_world_object_base + (car_index << 5)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x1c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7)));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x3c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x20));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x5c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x40));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP +
                    (car_index << 7)), 0x7c) == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_GROUP + (car_index << 7) + 0x60));
            }
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
            }
            if (((long *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_EXTRA +
                        (car_index << 5)), 0x1c) == 0) {
                    ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                        (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_OWNER_EXTRA + (car_index << 5)));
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

/* Origine : 0x00432BB0 UpdateTransientCarSpatialObject. */
void __cdecl ft_sim_update_transient_car_spatial_object(uint8_t *state, int32_t slot)
{
    int32_t car_index;
    int32_t component2;
    int32_t component1;
    int32_t component0;
    int32_t delta0, delta1, delta2;
    int32_t limit, counter;
    uint32_t q;

    car_index = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x04);
    component0 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x08);
    component1 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x0c);
    component2 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x10);
    delta0 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x14);
    delta1 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x18);
    delta2 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x1c);
    counter = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x20);
    limit = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x24);

    if (counter == 0) {
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x00) = 1;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x04) = 1;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x08) = 0;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x0c) = 0;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x10) = 0;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x14) = 7;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x18) = 0;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x1c) = 0x2100;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x20) = 0x5400;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x24) = 0x4200;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x28) = 0x7500;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x2c) = 0;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x30) = g_FtWorldRenderWidthScaleByOffset552D80 * 150;
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x34) = (*(long *)(g_track_region_name + 0x1c)) * 150;
        ft_scene_initialize_spatial_object((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot * 32, g_dynamic_world_object_bounds_storage + slot * 0x320, 2, 200, 0, 20, 0);
    }

    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x08) = 250 - counter * 8;
    if (FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x08) < 50)
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(g_dynamic_world_object_bounds_storage + slot * 0x320, 0x08) = 50;

    if (component0 > 0x59c00) {
        q = (uint32_t)(component0 + 0x3ff) / 0x5a000u;
        component0 -= (int32_t)(q * 0x5a000u);
    }
    if (component1 > 0x59c00) {
        q = (uint32_t)(component1 + 0x3ff) / 0x5a000u;
        component1 -= (int32_t)(q * 0x5a000u);
    }
    if (component2 > 0x59c00) {
        q = (uint32_t)(component2 + 0x3ff) / 0x5a000u;
        component2 -= (int32_t)(q * 0x5a000u);
    }
    if (component0 < 0) {
        q = (uint32_t)(0x59fff - component0) / 0x5a000u;
        component0 += (int32_t)(q * 0x5a000u);
    }
    if (component1 < 0) {
        q = (uint32_t)(0x59fff - component1) / 0x5a000u;
        component1 += (int32_t)(q * 0x5a000u);
    }
    if (component2 < 0) {
        q = (uint32_t)(0x59fff - component2) / 0x5a000u;
        component2 += (int32_t)(q * 0x5a000u);
    }

    slot <<= 5;
    car_index *= 0x484c;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x04) = (int32_t)((FtPos3d *)((*(uint8_t * *)&g_car_state_base) + car_index))->x;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x08) = (int32_t)((FtPos3d *)((*(uint8_t * *)&g_car_state_base) + car_index))->y;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x0c) = (int32_t)((FtPos3d *)((*(uint8_t * *)&g_car_state_base) + car_index))->z;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x10) = (component0 * 10) / 1024;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x14) = (component1 * 10) / 1024;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x18) = (component2 * 10) / 1024;

    if (FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot, 0x1c) != 0) {
        if (ft_scene_move_world_object((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot))
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
    } else {
        ft_scene_insert_world_spatial_object((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot);
    }

    component0 += delta0;
    component1 += delta1;
    component2 += delta2;
    ++counter;
    if (counter >= limit) {
        ft_scene_remove_world_spatial_object((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + slot);
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0) = 0;
    }
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x08) = component0;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x0c) = component1;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x10) = component2;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x20) = counter;
}
