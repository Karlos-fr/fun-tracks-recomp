/* ft_sim_update_track_effect_emitters (0x0042B5D0-0x0042BC70). Original file: pool
 * 0x00479FD8-0x0047A057; ft_sim_process_active_car_effect_set0 repeats 1024 (0x00479FF8
 * here, 0x0047A098 there). Its constant pool is emitted by this source alone;
 * the routines without constants after it stay with it (no evidence either
 * way).
 */
#include "simulation/update_track_effect_emitters.h"

/* Origine : 0x0042B5D0 UpdateTrackEffectEmitters. */
/*
 * Updates track effect emitters and spawns dynamic world objects.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_track_effect_emitters(void)
{
    long entry_offset;
    /* This local order preserves the original final CMP operand order. */
    long entry_index;
    long object_index;
    long object_offset;
    long position_x;
    long position_y;
    long position_z;
    long converted;
    FtSimTrackEffectEmitter *entry;
    FtEmitterTransform *animated_object;

    entry_index = 0;

    if ((*(long *)(g_track_region_name + 0x38)) <= 0) {
        return;
    }

    entry_offset = 0;
    do {
        entry = (FtSimTrackEffectEmitter *)(void *)((unsigned char *)g_race_track_effect_emitters + entry_offset);
        if (entry->object_type == 0x12e) {
            object_index = entry->object_index;
            entry->frame_counter++;
            /* Original AH41 rejects equality and unordered values. */
            if ((double)entry->frame_counter >
                    (double)ft_math_draw_random_unit() + 1.0) {
                object_offset = object_index << 5;
                position_x = (long)((double)ft_math_draw_random_unit() *
                    150.0 + (double)((FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset))->x -
                    75.0);
                animated_object = (FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset);
                position_y = animated_object->y;
                position_z = (long)((double)ft_math_draw_random_unit() *
                    150.0 + (double)animated_object->z -
                    75.0);

                g_FtDynamicEffectCommand[2] = position_y << 10;
                g_FtDynamicEffectCommand[1] = position_x << 10;
                g_FtDynamicEffectCommand[3] = position_z << 10;
                g_FtDynamicEffectCommand[0] = 1;
                g_FtDynamicEffectCommand[4] = 0;
                g_FtDynamicEffectCommand[5] = (long)((double)((double)ft_math_draw_random_unit() *
                    0.5 +
                    0.5) *
                    1024.0);
                g_FtDynamicEffectCommand[6] = 0;
                g_FtDynamicEffectCommand[7] = 0x400;
                g_FtDynamicEffectCommand[8] = 0;
                g_FtDynamicEffectCommand[9] = 4;
                g_FtDynamicEffectCommand[10] = 0;
                g_FtDynamicEffectCommand[11] = 0x10f;
                g_FtDynamicEffectCommand[12] = (long)((double)((double)ft_math_draw_random_unit() *
                    150.0 +
                    150.0) *
                    1024.0);
                g_FtDynamicEffectCommand[13] = (long)((double)((double)ft_math_draw_random_unit() *
                    3.0 +
                    3.0) *
                    1024.0);
                g_FtDynamicEffectCommand[14] = (long)&(*(const char *)&g_sim_car_surface_effect_frames);
                g_FtDynamicEffectCommand[15] = 0;
                g_FtDynamicEffectCommand[16] = 0;
                g_FtDynamicEffectCommand[17] = 0;
                g_FtDynamicEffectCommand[18] = 0;
                g_FtDynamicEffectCommand[19] = 0;
                g_FtDynamicEffectCommand[20] = 0;
                g_FtDynamicEffectCommand[21] = 0;
                g_FtDynamicEffectCommand[22] = 30;
                ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
                entry->frame_counter = 0;
            }

            converted = (long)((double)ft_math_draw_random_unit() *
                10.0);
            if (converted == 1) {
                object_offset = object_index << 5;
                position_x = (long)((double)ft_math_draw_random_unit() *
                    100.0 + (double)((FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset))->x -
                    50.0);
                position_y = (long)((double)ft_math_draw_random_unit() *
                    100.0 +
                    (double)(((FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset))->y + 200));
                position_z = (long)((double)ft_math_draw_random_unit() *
                    100.0 + (double)((FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset))->z -
                    50.0);

                g_FtDynamicEffectCommand[1] = position_x << 10;
                g_FtDynamicEffectCommand[2] = position_y << 10;
                g_FtDynamicEffectCommand[3] = position_z << 10;
                g_FtDynamicEffectCommand[0] = 5;
                g_FtDynamicEffectCommand[4] = (long)((double)((double)ft_math_draw_random_unit() *
                    20.0 -
                    10.0) *
                    1024.0);
                g_FtDynamicEffectCommand[5] = (long)((double)((double)ft_math_draw_random_unit() *
                    5.0 +
                    5.0) *
                    1024.0);
                g_FtDynamicEffectCommand[6] = (long)((double)((double)ft_math_draw_random_unit() *
                    20.0 -
                    10.0) *
                    1024.0);
                g_FtDynamicEffectCommand[7] = 0x400;
                g_FtDynamicEffectCommand[8] = -460;
                g_FtDynamicEffectCommand[9] = 0;
                g_FtDynamicEffectCommand[10] = 0;
                g_FtDynamicEffectCommand[11] = 0;
                g_FtDynamicEffectCommand[12] = (long)((double)((double)ft_math_draw_random_unit() *
                    100.0 -
                    50.0) *
                    1024.0);
                g_FtDynamicEffectCommand[13] = (long)((double)((double)ft_math_draw_random_unit() *
                    100.0 -
                    50.0) *
                    1024.0);
                g_FtDynamicEffectCommand[14] = (long)((double)((double)ft_math_draw_random_unit() *
                    100.0 -
                    50.0) *
                    1024.0);
                g_FtDynamicEffectCommand[15] = (long)((double)ft_math_draw_random_unit() *
                    7.0 + 4.0);
                g_FtDynamicEffectCommand[16] = 0;
                g_FtDynamicEffectCommand[17] = 0;
                g_FtDynamicEffectCommand[18] = 0;
                g_FtDynamicEffectCommand[19] = 60;
                ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
            }
        }

        entry = (FtSimTrackEffectEmitter *)(void *)((unsigned char *)g_race_track_effect_emitters + entry_offset);
        if (entry->object_type == 0x131) {
            object_index = entry->object_index;
            entry->frame_counter++;
            if (entry->frame_counter > 40 && entry->burst_step == 0) {
                entry->burst_step = 1;
            }
            if (entry->burst_step > 0) {
                object_offset = object_index << 5;
                position_x = (long)((double)ft_math_draw_random_unit() *
                    50.0 + (double)((FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset))->x -
                    25.0);
                animated_object = (FtEmitterTransform *)(void *)((unsigned char *)g_sim_level_object_transforms + object_offset);
                position_y = animated_object->y;
                position_z = (long)((double)ft_math_draw_random_unit() *
                    50.0 + (double)animated_object->z -
                    25.0);
                if ((entry->burst_step & 1) == 0) {
                    g_FtDynamicEffectCommand[0] = 1;
                    g_FtDynamicEffectCommand[1] = position_x << 10;
                    g_FtDynamicEffectCommand[2] = position_y << 10;
                    g_FtDynamicEffectCommand[3] = position_z << 10;
                    g_FtDynamicEffectCommand[4] = (long)((double)((double)ft_math_draw_random_unit() *
                        2.0 -
                        1.0) *
                        1024.0);
                    /* The random term has a zero scale: MSVC 4.2 keeps the
                     * call, drops its result and still adds 0.0 + 10.0. */
                    g_FtDynamicEffectCommand[5] = (long)((double)((double)ft_math_draw_random_unit() *
                        0.0 +
                        10.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[6] = (long)((double)((double)ft_math_draw_random_unit() *
                        2.0 -
                        1.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[7] = 0x400;
                    g_FtDynamicEffectCommand[8] = 0;
                    g_FtDynamicEffectCommand[9] = 4;
                    g_FtDynamicEffectCommand[10] = 0;
                    g_FtDynamicEffectCommand[11] = 0x18f;
                    g_FtDynamicEffectCommand[12] = (long)((double)((double)ft_math_draw_random_unit() *
                        150.0 +
                        100.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[13] = (long)((double)((double)ft_math_draw_random_unit() *
                        3.0 +
                        3.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[14] = (long)&(*(const char *)g_app_active_car_particle_resource_grid);
                    g_FtDynamicEffectCommand[15] = 0;
                    g_FtDynamicEffectCommand[16] = 0;
                    g_FtDynamicEffectCommand[17] = 0;
                    g_FtDynamicEffectCommand[18] = 0;
                    g_FtDynamicEffectCommand[19] = 0;
                    g_FtDynamicEffectCommand[20] = 0;
                    g_FtDynamicEffectCommand[21] = 0;
                    g_FtDynamicEffectCommand[22] = 20;
                    ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
                }
                entry->burst_step++;
                if (entry->burst_step > 15) {
                    entry->burst_step = 0;
                    entry->frame_counter = 0;
                }
            }
        }

        entry_offset += sizeof(FtSimTrackEffectEmitter);
        entry_index++;
    } while (entry_index < (*(long *)(g_track_region_name + 0x38)));
}

/* Origine : 0x0042BC20 ProcessActiveCarEffectsIfUnblocked. */
void ft_sim_process_active_car_effects_if_unblocked(void)
{
    FtSimCar *car;

    car = &FT_ACTIVE_CAR_EFFECTS_CAR_STATE[FT_ACTIVE_CAR_EFFECTS_ACTIVE_RACE_PARTICIPANT_INDEX];
    if (car->is_recovering_fall != 0 ||
            car->is_recovering_crash != 0 ||
            car->is_recovering_drowned != 0) {
        return;
    }

    ft_sim_process_active_car_effect_set0();
    ft_sim_process_active_car_effect_set1();
    ft_sim_process_active_car_effect_set2();
    ft_sim_process_active_car_effect_set3();
}
