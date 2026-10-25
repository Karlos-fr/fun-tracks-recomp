/* ft_sim_update_dynamic_world_object_type7 (0x004307B0-0x0043203E). Original file: pool
 * 0x0047A270-0x0047A2BF; ft_sim_update_dynamic_world_object_type10 repeats 359
 * (0x0047A280 here, 0x0047A2F0 there). Its constant pool is emitted by this
 * source alone; the routines without constants after it stay with it (no
 * evidence either way).
 */
#include "simulation/update_dynamic_world_object_type7.h"

/* Origine : 0x004307B0 UpdateDynamicWorldObjectType7. */
/*
 * Updates a type 7 dynamic world object and restores the car after emitting attached effects.
 *
 * Parameters:
 *   object_record: dynamic object update record.
 *   object_index: caller supplied object index, currently kept for ABI shape.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_world_object_type7(void *object_record, long object_index)
{
    double heading, selected_heading, alternate_heading, curve_input, curve;
    FtType7WorldObjectPartial *record;
    unsigned char *car;
    long x_value;
    long y_value;
    int z_value;
    long car_index;
    int mode;
    int lifetime;
    long sum_x, sum_y, sum_z, vertex_count;
    long direction, magnitude, geometry_id, steps;
    long origin_x, origin_y, origin_z, remaining;
    long a, b, c, blocked, i;
    long *geometry, *mesh, *face, *reverse_slot;
    unsigned char *track, *other;
    long loop_count;
    int zero_value;
    long scale_400;
    long *command;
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
    command = g_FtDynamicEffectCommand;

    ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_534.value = 100.0;
    ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_53c = 0;

    if (mode == 0) {
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(g_car_world_object_base +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (g_car_world_object_base + (car_index << 5)));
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
        if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                (car_index << 5)), 0x1c) != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
            ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
        }
        if (((long *)(uintptr_t)g_race_participant_base)[
                car_index + car_index * 18] == 7 &&
                0 == FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE) {
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA +
                    (car_index << 5)), 0x1c) != 0) {
                ft_scene_remove_world_spatial_object((void *)(uintptr_t)
                    (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_OWNER_EXTRA + (car_index << 5)));
            }
        }

        ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->saved_x.value = ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_x.value;
        ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->saved_y.value = ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_y.value;
        ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->saved_z.value = ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->position_z.value;
        ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->saved_heading.value = ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading.value;
        ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_270 = 1;

        if (((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->sound_flag_298 == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->sound_handle_99c);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(handle_record, 0x10) = 0;
            }
            ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(g_app_active_race_participant_index))->sound_flag_298 = 0;
        }
        if (((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->sound_flag_29c == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->sound_handle_9a0);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(handle_record, 0x10) = 0;
            }
            ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(g_app_active_race_participant_index))->sound_flag_29c = 0;
        }

        /* Car-attached type9 block 1. */
        command[1] = -60;
        command[2] = 0;
        command[4] = -60;
        command[6] = 0;
        command[0] = 9;
        command[9] = 0;
        command[7] = 60;
        command[10] = 60;
        command[3] = -40;
        command[5] = -300;
        command[8] = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[11] = 0;
        command[12] = -40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 2. */
        command[1] = 60;
        command[2] = 0;
        command[4] = 60;
        command[6] = 0;
        command[7] = -60;
        command[0] = 9;
        command[9] = 0;
        command[10] = -60;
        command[3] = -40;
        command[5] = -300;
        command[8] = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[11] = 0;
        command[12] = -40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 3. */
        command[2] = 0;
        command[3] = 60;
        command[4] = 0;
        command[6] = 60;
        command[7] = 0;
        command[0] = 9;
        command[1] = -40;
        command[9] = -60;
        command[11] = 0;
        command[5] = -300;
        command[8] = -300;
        command[12] = -60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[10] = -40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 4. */
        command[2] = 0;
        command[3] = -60;
        command[4] = 0;
        command[6] = -60;
        command[7] = 0;
        command[0] = 9;
        command[1] = -40;
        command[9] = 60;
        command[11] = 0;
        command[5] = -300;
        command[8] = -300;
        command[10] = -40;
        command[12] = 60;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 5. */
        command[1] = -60;
        command[2] = 0;
        command[4] = -60;
        command[6] = 0;
        command[7] = 60;
        command[0] = 9;
        command[9] = 0;
        command[10] = 60;
        command[3] = 40;
        command[5] = -300;
        command[8] = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[11] = 0;
        command[12] = 40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 6. */
        command[1] = 60;
        command[0] = 9;
        command[2] = 0;
        command[4] = 60;
        command[6] = 0;
        command[7] = -60;
        command[9] = 0;
        command[10] = -60;
        command[11] = 0;
        command[3] = 40;
        command[5] = -300;
        command[8] = -300;
        command[12] = 40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 7. */
        command[2] = 0;
        command[3] = 60;
        command[4] = 0;
        command[6] = 60;
        command[7] = 0;
        command[0] = 9;
        command[1] = 40;
        command[9] = -60;
        command[11] = 0;
        command[5] = -300;
        command[8] = -300;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[12] = -60;
        command[10] = 40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[19] = 358;
        command[21] = 31;
        command[20] = 0;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 8. */
        command[2] = 0;
        command[3] = -60;
        command[4] = 0;
        command[6] = -60;
        command[7] = 0;
        command[0] = 9;
        command[1] = 40;
        command[9] = 60;
        command[11] = 0;
        command[5] = -300;
        command[8] = -300;
        command[12] = 60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[10] = 40;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 9. */
        command[1] = -60;
        command[3] = 0;
        command[4] = -60;
        command[6] = 60;
        command[7] = 60;
        command[0] = 9;
        command[9] = 60;
        command[10] = 60;
        command[2] = 10;
        command[5] = 10;
        command[8] = 10;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[12] = 0;
        command[11] = 10;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 10. */
        command[1] = 60;
        command[3] = 0;
        command[4] = 60;
        command[6] = 60;
        command[7] = -60;
        command[0] = 9;
        command[9] = 60;
        command[10] = -60;
        command[2] = 10;
        command[5] = 10;
        command[8] = 10;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[12] = 0;
        command[11] = 10;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 11. */
        command[1] = -60;
        command[3] = -60;
        command[4] = -60;
        command[6] = 0;
        command[7] = 60;
        command[0] = 9;
        command[2] = 10;
        command[5] = 10;
        command[8] = 10;
        command[9] = 0;
        command[10] = 60;
        command[12] = -60;
        command[11] = 10;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        /* Car-attached type9 block 12. */
        command[1] = 60;
        command[3] = -60;
        command[4] = 60;
        command[6] = 0;
        command[7] = -60;
        command[0] = 9;
        command[9] = 0;
        command[10] = -60;
        command[2] = 10;
        command[5] = 10;
        command[8] = 10;
        command[11] = 10;
        command[13] = (long)(((unsigned char *)(g_FtObservedAbsoluteData_00497CE8 + 108)) + 468);
        command[14] = 3;
        command[12] = -60;
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        command[15] = (long)(((FtType7CarRecord *)(void *)car)->position_x.value * 1024.0);
        command[16] = (long)(((FtType7CarRecord *)(void *)car)->position_y.value * 1024.0);
        command[17] = (long)(((FtType7CarRecord *)(void *)car)->position_z.value * 1024.0);
        command[18] = 0;
        command[20] = 0;
        command[19] = 358;
        command[21] = 31;
        ft_sim_insert_dynamic_world_object(command);

        ft_sound_start_positional_sound(0, 2, 5, 0, 65536, 22000, 0,
            (float)(x_value / 1024), (float)(z_value / 1024));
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
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(long)((FtType7CarRecord *)(void *)car)->position_x.value, (float)(long)((FtType7CarRecord *)(void *)car)->position_z.value);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        direction = ((FtType7CarRecord *)(void *)car)->direction_index;
        magnitude = direction < 0 ? -direction : direction;
        /* The track base is reloaded in every arm in the original. */
        if (magnitude + 2 < g_FtRaceParticipantCountByOffset5287F8) {
            if (direction >= 0) {
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                if (0.0 > heading) heading += 6.2831853071796;
            } else {
                reverse_slot = (long *)(void *)(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24 + 0x3c);
                geometry_id = *reverse_slot;
                heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + magnitude * 24, 0x40) - 1.5707963267949;
                if (0.0 > heading) heading += 6.2831853071796;
                if (geometry_id == 10000) {
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + direction * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    steps = 0;
                    do {
                        reverse_slot += 6;
                        geometry_id = *reverse_slot;
                        steps++;
                    } while (geometry_id == -2);
                    heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x34) - 1.5707963267949;
                    geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))) + (magnitude + steps) * 24, 0x30);
                    if (heading < 0.0) heading += 6.2831853071796;
                }
            }
        } else {
            heading = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_D4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 4) - 1.5707963267949;
            geometry_id = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307(((unsigned char *)(uintptr_t)(*(FtAddress32 *)(g_track_region_name + 0x20))), 0);
            if (heading < 0.0) heading += 6.2831853071796;
        }
        /* Observed stride is 20, including the Z read at offset 20. */
        geometry = (long *)(uintptr_t)g_sim_animated_object_count_pointer + geometry_id * 5;
        origin_x = 25600 + geometry[3];
        origin_y = geometry[4];
        mesh = (long *)(uintptr_t)g_level_mesh_data + geometry[1];
        origin_z = 25600 + geometry[5];
        face = mesh + 2 + mesh[0] * 3;
        remaining = mesh[1];
        if (remaining > 0) {
            do {
                a = face[1] * 3;
                b = face[2] * 3;
                c = face[3] * 3;
                if (((unsigned long)face[0] & 0xffff0000UL) < 0x00280000UL) {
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
        ((FtType7CarRecord *)(void *)car)->position_x.value = ((double)sum_x - ((FtType7CarRecord *)(void *)car)->saved_x.value) * curve + ((FtType7CarRecord *)(void *)car)->saved_x.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        ((FtType7CarRecord *)(void *)other)->position_y.value = ((double)sum_y - ((FtType7CarRecord *)(void *)other)->saved_y.value) * heading *
            0.025 + ((FtType7CarRecord *)(void *)other)->saved_y.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtType7CarRecord *)(void *)other)->position_z.value = ((double)sum_z - ((FtType7CarRecord *)(void *)other)->saved_z.value) * curve + ((FtType7CarRecord *)(void *)other)->saved_z.value;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        if (fabs(alternate_heading - ((FtType7CarRecord *)(void *)other)->saved_heading.value) <
                fabs(selected_heading - ((FtType7CarRecord *)(void *)other)->saved_heading.value)) selected_heading = alternate_heading;
        ((FtType7CarRecord *)(void *)other)->heading.value = (selected_heading - ((FtType7CarRecord *)(void *)other)->saved_heading.value) * heading *
            0.025 + ((FtType7CarRecord *)(void *)other)->saved_heading.value;
        if (((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading.value > 3.1415926535898) ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading.value -= 6.2831853071796;
        if (((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading.value < (-3.1415926535898)) ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->heading.value += 6.2831853071796;
    }
    ++mode;
    if (mode >= lifetime) {
        i = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        blocked = 0;
        while (g_sim_active_car_count > i) {
            if (i != car_index) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
                if (fabs(((FtType7CarRecord *)(void *)other)->position_x.value - ((FtType7CarRecord *)(void *)car)->position_x.value) < 120.0 &&
                    fabs(((FtType7CarRecord *)(void *)other)->position_y.value - ((FtType7CarRecord *)(void *)car)->position_y.value) < 120.0 &&
                    fabs(((FtType7CarRecord *)(void *)other)->position_z.value - ((FtType7CarRecord *)(void *)car)->position_z.value) < 120.0 &&
                    ((FtType7CarRecord *)(void *)other)->field_354 == 0 && ((FtType7CarRecord *)(void *)other)->field_358 == 0 && ((FtType7CarRecord *)(void *)other)->field_35c == 0)
                    blocked = 1;
            }
            other += 18508;
            ++i;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index);
        if (blocked || (((FtType7CarRecord *)(void *)car)->field_528 != 0 && ((FtType7CarRecord *)(void *)car)->field_604 != 1)) {
            --mode;
        } else {
            record->type = 0;
            ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_350 = 1;
            ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_358 = 0;
            ((FtType7CarRecord *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CAR4307(car_index))->field_534.value = 100.0;
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(g_car_world_object_base +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_car_world_object_base + (car_index << 5)));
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
            if (FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_L4307((void *)(uintptr_t)(g_FtCarObjectTransformRecordBaseByOffset552F20 +
                    (car_index << 5)), 0x1c) == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE7_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object((void *)(uintptr_t)
                    (g_FtCarObjectTransformRecordBaseByOffset552F20 + (car_index << 5)));
            }
            if (((long *)(uintptr_t)g_race_participant_base)[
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
    long object_index)
{
    /* This local and independent calculation order improves the measured
     * MSVC 4.2 allocation; keep the arithmetic and captured reads intact. */
    long vertex_0_x;
    long position_x;
    long vertex_1_y;
    long vertex_2_x;
    int vertex_2_z;
    FtAnimatedMeshFrame *animation_frames;
    long vertex_2_y;
    long vertex_3_x;
    int vertex_0_y;
    int vertex_1_x;
    long age;
    long position_z;
    long position_y;
    int vertex_1_z;
    int vertex_0_z;
    long vertex_3_y;
    /* Original stores the cursor, then reloads it for signed /1024. */
    long animation_position;
    long animation_step;
    /* This declaration order keeps the captured mesh in ECX and the last
     * vertex Z in EDX through initialization under MSVC 4.2. */
    long mesh_field;
    int lifetime;

    int bounds_offset;
    int vertex_3_z;
    FtDynamicWorldOwnerSlotPartial *owner_slot;
    long owner_offset;
    FtAnimatedMeshFrame *frame;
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
    animation_frames = (FtAnimatedMeshFrame *)state->animation_frames_34;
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
            (*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) +
                object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE,
            g_dynamic_world_object_bounds_storage + bounds_offset, mesh_field, 200, 0, 20, 0);
    }

    owner_offset = object_index * FT_DEFERRED_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_STRIDE;
    /* The native pointer alias restores the original 831-byte body size.
     * Preserve the repeated base reads; spatial calls can replace this base. */
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_x_04 = position_x / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_y_08 = position_y / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->position_z_0c = position_z / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->orientation_x_10 = 0;
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->orientation_y_14 = 0;
    ((FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset))->orientation_z_18 = 0;

    owner_slot = (FtDynamicWorldOwnerSlotPartial *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset);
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
        ft_scene_remove_world_spatial_object((void *)((*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994) + owner_offset));
        state->type_00 = 0;
    }
    state->age_50 = age;
    state->animation_position_48 = animation_position;
}
