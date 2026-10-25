/* ft_sim_update_dynamic_object_emitters (0x0042ACB0). Original file: pool
 * 0x00479F68-0x00479FD7; ft_sim_update_track_effect_emitters repeats 1.0 (0x00479FA0
 * here, 0x00479FD8 there).
 */
#include "simulation/update_dynamic_object_emitters.h"

/* Origine : 0x0042ACB0 UpdateDynamicObjectEmitters. */
/*
 * Updates timed dynamic object emitters and spawns dynamic world objects.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_object_emitters(void)
{
    /* Named-array stores preserve the original command scheduling;
     * the captured pointer is passed to the insertion calls. */
    /* Group the product to keep both original coefficient reads (no factoring). */
    long position_z;
    long initial_count;
    long object_index;
    FtEmitterTransform *animated_object;
    long emitter_type;
    long *command;
    long position_y;
    /* Assigned by the observed post-random type tests before emission. */
    long variant;
    long entry_index;
    long position_x;
    long table_offset;
    initial_count = g_FtWorldRecordCountByOffset563D78;

    command = g_FtDynamicEffectCommand;
    entry_index = 0;

    if (initial_count <= 0) {
        return;
    }

    table_offset = 0;
    do {
        /* Reload table owners around calls, as in the original. */
        object_index = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->object_index;
        emitter_type = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type;

        if (emitter_type == 0 || emitter_type == 1) {
            if (g_FtEmitterGlobalGate563BE0 == 1) {
                if (emitter_type == 0x165) {
                    if (g_FtEmitterGate553084 == 0) {
                        goto next_record;
                    }
                }
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        3.0 + 2.0) {
                    /* Keep the byte offset across random calls. The unsigned
                     * address additions retain the original SIB base/index order. */
                    object_index <<= 5;
                    animated_object = (FtEmitterTransform *)(void *)(
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (unsigned long)object_index);
                    /* Independent captures keep the measured MSVC 4.2 allocation. */
                    position_x = animated_object->x;
                    position_y = animated_object->y;
                    position_z = animated_object->z;
                    emitter_type = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type;
                    if (emitter_type == 0) {
                        variant = 0;
                    }
                    if (emitter_type == -46) {
                        variant = 0;
                        position_x = (long)((double)ft_math_draw_random_unit() *
                            100.0 + (double)position_x +
                            250.0);
                        position_y = (long)((double)ft_math_draw_random_unit() *
                            100.0 + (double)((FtEmitterTransform *)(void *)(
                                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (unsigned long)object_index))->y -
                            150.0);
                        position_z = (long)((double)ft_math_draw_random_unit() *
                            100.0 + (double)((FtEmitterTransform *)(void *)(
                                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (unsigned long)object_index))->z +
                            250.0);
                    }
                    if (FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type == 1) {
                        variant = 1;
                    }
                    /* Recomp (étape 3) : multiplications, les positions pouvant être négatives. */
                    g_FtDynamicEffectCommand[1] = position_x * 1024;
                    g_FtDynamicEffectCommand[2] = position_y * 1024;
                    g_FtDynamicEffectCommand[0] = 1;
                    g_FtDynamicEffectCommand[3] = position_z << 10;
                    g_FtDynamicEffectCommand[4] = (long)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_FtDynamicEffectCommand[5] = (long)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[6] = (long)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_FtDynamicEffectCommand[8] = 0;
                    g_FtDynamicEffectCommand[10] = 0;
                    g_FtDynamicEffectCommand[7] = 0x400;
                    g_FtDynamicEffectCommand[11] = 0xa3;
                    g_FtDynamicEffectCommand[9] = variant + 4;
                    g_FtDynamicEffectCommand[12] = (long)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[13] = (long)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[15] = 0;
                    g_FtDynamicEffectCommand[16] = 0;
                    g_FtDynamicEffectCommand[17] = 0;
                    g_FtDynamicEffectCommand[18] = 0;
                    g_FtDynamicEffectCommand[19] = 0;
                    g_FtDynamicEffectCommand[20] = 0;
                    g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
                    g_FtDynamicEffectCommand[22] = 50;
                    g_FtDynamicEffectCommand[21] = 0;
                    ft_sim_insert_dynamic_world_object(command);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
                goto next_record;
            }
        }
        if (emitter_type == 6 || emitter_type == -46) {
            if (g_FtEmitterGlobalGate563BE0 == 1 && g_FtEmitterGate553084 == 1) {
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        3.0 + 2.0) {
                    /* Keep the ordinary index here: MSVC then consumes EBX
                     * for the transform address, preserving the original body. */
                    animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                    /* Convert the captured coordinates before command stores. */
                    position_x = animated_object->x << 10;
                    position_y = animated_object->y << 10;
                    position_z = animated_object->z << 10;
                    g_FtDynamicEffectCommand[0] = 1;
                    g_FtDynamicEffectCommand[1] = position_x;
                    g_FtDynamicEffectCommand[2] = position_y;
                    g_FtDynamicEffectCommand[3] = position_z;
                    g_FtDynamicEffectCommand[4] = (long)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_FtDynamicEffectCommand[5] = (long)((double)(ft_math_draw_random_unit() *
                        2.0 +
                        1.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[6] = (long)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_FtDynamicEffectCommand[8] = 0;
                    g_FtDynamicEffectCommand[7] = 0x400;
                    g_FtDynamicEffectCommand[9] = 4;
                    g_FtDynamicEffectCommand[11] = 0xa3;
                    g_FtDynamicEffectCommand[10] = 0;
                    g_FtDynamicEffectCommand[12] = (long)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[13] = (long)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[15] = 0;
                    g_FtDynamicEffectCommand[16] = 0;
                    g_FtDynamicEffectCommand[17] = 0;
                    g_FtDynamicEffectCommand[18] = 0;
                    g_FtDynamicEffectCommand[19] = 0;
                    g_FtDynamicEffectCommand[20] = 0;
                    g_FtDynamicEffectCommand[14] = (long)g_app_active_car_particle_resource_grid;
                    g_FtDynamicEffectCommand[22] = 50;
                    g_FtDynamicEffectCommand[21] = 0;
                    ft_sim_insert_dynamic_world_object(command);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
                goto next_record;
            }
        }
        if (emitter_type != 2) {
            if (emitter_type == 3) {
                if (g_FtCdTrackSelectionByOffset527F6C == 2) {
                    if (((long *)(uintptr_t)g_sim_animation_sequence_table)[object_index] != -1) {
                        goto type_8_or_9;
                    }
                }
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        4.0 + 3.0) {
                    animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                    /* Convert the captured coordinates before command stores. */
                    position_x = animated_object->x << 10;
                    position_y = animated_object->y << 10;
                    position_z = animated_object->z << 10;
                    g_FtDynamicEffectCommand[0] = 1;
                    g_FtDynamicEffectCommand[1] = position_x;
                    g_FtDynamicEffectCommand[2] = position_y;
                    g_FtDynamicEffectCommand[3] = position_z;
                    g_FtDynamicEffectCommand[4] = (long)((double)(ft_math_draw_random_unit() *
                        2.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[5] = (long)((double)(ft_math_draw_random_unit() +
                        3.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[6] = (long)((double)(ft_math_draw_random_unit() *
                        2.0 -
                        9.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[7] = 0x3f5;
                    g_FtDynamicEffectCommand[8] = -102;
                    g_FtDynamicEffectCommand[9] = 4;
                    g_FtDynamicEffectCommand[10] = 0xc00;
                    g_FtDynamicEffectCommand[11] = 0x33;
                    g_FtDynamicEffectCommand[12] = (long)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[13] = (long)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_FtDynamicEffectCommand[15] = 0;
                    g_FtDynamicEffectCommand[16] = 0;
                    g_FtDynamicEffectCommand[17] = 0;
                    g_FtDynamicEffectCommand[18] = 0;
                    g_FtDynamicEffectCommand[19] = 0;
                    g_FtDynamicEffectCommand[20] = 0;
                    g_FtDynamicEffectCommand[14] = (long)g_app_active_car_particle_resource_grid;
                    g_FtDynamicEffectCommand[22] = 100;
                    g_FtDynamicEffectCommand[21] = 0;
                    ft_sim_insert_dynamic_world_object(command);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
            } else {
type_8_or_9:
                if (emitter_type == 8) {
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                    if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                            (double)(ft_math_draw_random_unit() *
                            10.0) + 10.0) {
                        animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                        position_x = animated_object->x;
                        position_y = animated_object->y;
                        position_z = animated_object->z;
                        g_FtDynamicEffectCommand[0] = 1;
                        g_FtDynamicEffectCommand[1] = (long)(((double)ft_math_draw_random_unit() *
                            40.0 + (double)position_x) *
                            1024.0);
                        g_FtDynamicEffectCommand[2] = (long)(((double)ft_math_draw_random_unit() *
                            10.0 + (double)position_y) *
                            1024.0);
                        g_FtDynamicEffectCommand[3] = (long)(((double)ft_math_draw_random_unit() *
                            40.0 + (double)position_z) *
                            1024.0);
                        g_FtDynamicEffectCommand[4] = 0;
                        g_FtDynamicEffectCommand[5] = (long)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[6] = 0;
                        g_FtDynamicEffectCommand[8] = 0;
                        g_FtDynamicEffectCommand[10] = 0;
                        g_FtDynamicEffectCommand[7] = 0x400;
                        g_FtDynamicEffectCommand[9] = 4;
                        g_FtDynamicEffectCommand[11] = 0x35;
                        g_FtDynamicEffectCommand[12] = (long)((double)((ft_math_draw_random_unit() *
                            150.0) + 150.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[13] = (long)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[14] = (long)g_app_active_car_particle_resource_grid;
                        g_FtDynamicEffectCommand[15] = 0;
                        g_FtDynamicEffectCommand[16] = 0;
                        g_FtDynamicEffectCommand[17] = 0;
                        g_FtDynamicEffectCommand[18] = 0;
                        g_FtDynamicEffectCommand[19] = 0;
                        g_FtDynamicEffectCommand[20] = 0;
                        g_FtDynamicEffectCommand[21] = 0;
                        g_FtDynamicEffectCommand[22] = 150;
                        ft_sim_insert_dynamic_world_object(command);
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    }
                } else if (emitter_type == 9) {
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                    if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                            (double)(ft_math_draw_random_unit() *
                            15.0) + 15.0) {
                        animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                        position_x = animated_object->x;
                        position_y = animated_object->y;
                        position_z = animated_object->z;
                        g_FtDynamicEffectCommand[0] = 1;
                        g_FtDynamicEffectCommand[1] = (long)(((double)ft_math_draw_random_unit() *
                            150.0 + (double)position_x -
                            75.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[2] = (long)(((double)ft_math_draw_random_unit() *
                            10.0 + (double)position_y) *
                            1024.0);
                        g_FtDynamicEffectCommand[3] = (long)((((double)ft_math_draw_random_unit() *
                            150.0 + (double)position_z) -
                            75.0) * 1024.0);
                        g_FtDynamicEffectCommand[4] = 0;
                        g_FtDynamicEffectCommand[5] = (long)((double)(ft_math_draw_random_unit() +
                            1.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[6] = 0;
                        g_FtDynamicEffectCommand[8] = 0;
                        g_FtDynamicEffectCommand[10] = 0;
                        g_FtDynamicEffectCommand[7] = 0x400;
                        g_FtDynamicEffectCommand[9] = 5;
                        g_FtDynamicEffectCommand[11] = 40;
                        g_FtDynamicEffectCommand[12] = (long)((double)((ft_math_draw_random_unit() *
                            150.0) + 150.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[13] = (long)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
                        g_FtDynamicEffectCommand[15] = 0;
                        g_FtDynamicEffectCommand[16] = 0;
                        g_FtDynamicEffectCommand[17] = 0;
                        g_FtDynamicEffectCommand[18] = 0;
                        g_FtDynamicEffectCommand[19] = 0;
                        g_FtDynamicEffectCommand[20] = 0;
                        g_FtDynamicEffectCommand[21] = 0;
                        g_FtDynamicEffectCommand[22] = 150;
                        ft_sim_insert_dynamic_world_object(command);
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    }
                }
            }
        }

next_record:
        table_offset += sizeof(FtDynamicEmitterRecord);
        entry_index++;
    } while (entry_index < g_FtWorldRecordCountByOffset563D78);
}
