/* ft_sim_process_active_car_effect_set0 (0x0042BC80-0x0042E857). Original file: pool
 * 0x0047A058-0x0047A0EF; ft_sim_update_plot_object repeats 1/1024 (0x0047A0E8 here,
 * 0x0047A0F0 there). Its constant pool is emitted by this source alone; the
 * routines without constants after it stay with it (no evidence either way).
 */
#include "simulation/process_active_car_effect_set0.h"

/* Defined by game_lifecycle_graphics.c (0x004973A0). */
extern int32_t g_car_effect_state_configuration[68];


/* Origine : 0x0042BC80 ProcessActiveCarEffectSet0. */
/* Parameters: none. Returns: nothing.
 * Repeated blocks and separate truncations follow the original ASM.
 * Les deux groupes sont traduits. Allocation/codegen et CU restent a prouver.
 */
void ft_sim_process_active_car_effect_set0(void)
{
    FtCarEffectStatePartial *car;
    unsigned char *surface;
    unsigned char *geometry;
    unsigned char *slot;
    unsigned char *voice;
    long current_state;
    long previous_state;
    long mapped_state;
    long offset_x;
    long offset_z;
    long negative_x;
    long negative_z;
    long vertical_delta;
    long sound_type;
    long coordinate;
    double lateral_x;
    double lateral_z;
    double random_scale;
    double angle;
    double cosine_value;
    double sine_value;
    double negative_z_copy;
    current_state = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80->field_158;
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    if (current_state >= 0 && current_state < 40)
    mapped_state = g_car_effect_state_configuration[current_state];
    else
    mapped_state = -1;
    if (!(((car->field_090 > 0.392699081698725 &&
    !(car->field_090 >= 2.748893571891075)) ||
    (car->field_090 > 3.5342917352885252 &&
    !(car->field_090 >= 5.890486225480876))) &&
    car->field_118 > 8.0) &&
    car->field_2f8 == 0)
    goto first_cleanup;
    if (car->field_270 != 0 || mapped_state == -1)
    goto first_cleanup;
    if (car->field_298 == 1) {
        if (current_state == 5) goto first_trace;
        previous_state = car->field_15c;
        if (previous_state == 5 || current_state == 15 || previous_state == 15 ||
        current_state == 25 || previous_state == 25 ||
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC != 1)
        goto first_trace;
        /* Particle block; reload car and surface after the preceding call. */
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_FtDynamicEffectCommand[0] = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_FtDynamicEffectCommand[1] = (long)((car->field_048 + lateral_x) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->field_008 * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)((car->field_050 + lateral_z) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[7] = 512;
        g_FtDynamicEffectCommand[9] = 4;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = (long)(random_scale * 1024.0);
        g_FtDynamicEffectCommand[12] = (long)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_FtDynamicEffectCommand[13] = (long)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[19] = 0;
        g_FtDynamicEffectCommand[20] = 0;
        g_FtDynamicEffectCommand[21] = 0;
        g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
        g_FtDynamicEffectCommand[22] = (long)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        /* Particle block; reload car and surface after the preceding call. */
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        angle = car->field_0f8 - 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_FtDynamicEffectCommand[0] = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_FtDynamicEffectCommand[1] = (long)((car->field_048 + lateral_x) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->field_008 * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)((car->field_050 + lateral_z) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[7] = 512;
        g_FtDynamicEffectCommand[9] = 4;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = (long)(random_scale * 1024.0);
        g_FtDynamicEffectCommand[12] = (long)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_FtDynamicEffectCommand[13] = (long)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[19] = 0;
        g_FtDynamicEffectCommand[20] = 0;
        g_FtDynamicEffectCommand[21] = 0;
        g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
        g_FtDynamicEffectCommand[22] = (long)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
first_trace:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        /* Inline distance retains x87 precision; stored deltas serve atan2. */
        if (!(sqrt((car->field_048 - (double)car->field_2c4) * (car->field_048 - (double)car->field_2c4) + (car->field_050 - (double)car->field_2c8) * (car->field_050 - (double)car->field_2c8)) > 30.0))
        goto first_audio;
        lateral_x = car->field_048 - (double)car->field_2c4;
        lateral_z = car->field_050 - (double)car->field_2c8;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC != 1) goto first_audio;
        random_scale = lateral_x;
        negative_z_copy = lateral_z;
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (long)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (long)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (long)-lateral_x;
        negative_z = (long)-lateral_z;
        angle = atan2(negative_z_copy, random_scale) + 1.5707963267949;
        vertical_delta = (long)(sin(car->field_110) * 20.0 + car->field_008) - car->field_2b0;
        surface = (unsigned char *)g_race_participant_base + g_app_active_race_participant_index * 76;
        /* Keep the byte offset separate until the spatial-object call:
         * the original descriptor stores address the named bounds block. */
        coordinate = g_FtWorldObjectSlotCountByOffset5532F0 * 196;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 0) = 8;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 4) = 4;
        /* Both trig values are stored as double; the sine is taken only after the first cosine store, as in the ASM. */
        cosine_value = cos(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 8) = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 12) = 0;
        sine_value = sin(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 16) = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 20) = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 24) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 28) = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 32) = car->field_2a0 - (long)car->field_048;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 36) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 40) = car->field_2b4 - (long)car->field_050;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 44) = car->field_2a4 - (long)car->field_048;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 48) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 52) = car->field_2b8 - (long)car->field_050;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 56) = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 60) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 64) = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 68) = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 72) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 76) = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 80) = car->field_2a8 - (long)car->field_048;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 84) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 88) = car->field_2bc - (long)car->field_050;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 92) = car->field_2ac - (long)car->field_048;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 96) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 100) = car->field_2c0 - (long)car->field_050;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 104) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 108) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 112) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 116) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 120) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 124) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 128) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 132) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 136) = 3;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 140) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 144) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 148) = 4;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 152) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 156) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 160) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 164) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 168) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 172) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 176) = 7;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 180) = mapped_state;
        geometry = g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate;
        ft_scene_initialize_spatial_object(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, geometry, 0, 200, 0, 20, 0);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 4) = (long)car->field_048;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 8) = (long)(sin(car->field_110) * 20.0 + (double)(long)car->field_008);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 12) = (long)car->field_050;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 16) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 20) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 24) = 0;
        slot = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(slot, 28) != 0) {
            if (ft_scene_move_world_object(slot) != 0)
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT SLADD OBJ 1\n");
        } else {
            ft_scene_insert_world_spatial_object(slot);
        }
        ++g_FtWorldObjectSlotCountByOffset5532F0;
        if (g_FtWorldObjectSlotCountByOffset5532F0 >= 700)
        g_FtWorldObjectSlotCountByOffset5532F0 = 0;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2b0 = (long)(sin(car->field_110) * 20.0 + car->field_008);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2b4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2b8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2bc = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2ac = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2c0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2c4 = (long)car->field_048;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2c8 = (long)car->field_050;
first_audio:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        sound_type = (long)fmod((double)car->field_158, 9.0);
        /* AH40 equality includes unordered, unlike C ==. */
        if ((double)sound_type == fmod((double)car->field_168, 9.0)) {
            voice = ft_audio_resolve_sound_voice_handle(car->field_99c);
            if (voice == 0) goto second_group;
            car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(voice, 16) = (long)((double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type) + car->field_118 * 25.0);
        } else {
            voice = ft_audio_resolve_sound_voice_handle(car->field_99c);
            if (voice != 0) FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(voice, 16) = 0;
            car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
            car->field_99c = ft_sound_start_positional_sound(0, 1, sound_type, -1,
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(sound_type),
            (long)(car->field_118 * 100.0 + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type)),
            0, (float)(long)car->field_048, (float)(long)car->field_050);
        }
        goto second_group;
    } else {
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (long)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (long)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (long)-lateral_x;
        negative_z = (long)-lateral_z;
        angle = atan2(car->field_050 - (double)car->field_2c8, car->field_048 - (double)car->field_2c4);
        car->field_298 = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2b0 = (long)(sin(car->field_110) * 20.0 + car->field_008);
        angle += 1.5707963267949;
        cosine_value = cos(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a0 = coordinate;
        sine_value = sin(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2b4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2b8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2a8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2bc = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_048;
        car->field_2ac = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_050;
        car->field_2c0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2c4 = (long)car->field_048;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2c8 = (long)car->field_050;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        sound_type = (long)fmod((double)car->field_158, 10.0);
        if (sound_type == 9) sound_type = 4;
        car->field_99c = ft_sound_start_positional_sound(0, 1, sound_type, -1,
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_LEVEL42BC(sound_type),
        (long)(car->field_118 * 100.0 + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SOUND_RATE42BC(sound_type)),
        0, (float)(long)car->field_048, (float)(long)car->field_050);
        goto second_group;
    }
first_cleanup:
    if (car->field_298 == 1) {
        voice = ft_audio_resolve_sound_voice_handle(car->field_99c);
        if (voice != 0) FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(voice, 16) = 0;
    }
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    car->field_298 = 0;
second_group:
    current_state = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80->field_150;
    car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
    if (current_state >= 0 && current_state < 40)
    mapped_state = g_car_effect_state_configuration[current_state];
    else
    mapped_state = -1;
    if (!(((car->field_0a0 > 0.392699081698725 &&
    !(car->field_0a0 >= 2.748893571891075)) ||
    (car->field_0a0 > 3.5342917352885252 &&
    !(car->field_0a0 >= 5.890486225480876))) &&
    car->field_118 > 10.0))
    goto second_cleanup;
    if (car->field_270 != 0 || mapped_state == -1)
    goto second_cleanup;
    if (car->field_29c == 1) {
        if (current_state == 5) goto second_trace;
        previous_state = car->field_154;
        if (previous_state == 5 || current_state == 15 || previous_state == 15 ||
        current_state == 25 || previous_state == 25 ||
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_EMITTER_GATE42BC != 1)
        goto second_trace;
        /* Particle block; reload car and surface after the preceding call. */
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_FtDynamicEffectCommand[0] = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_FtDynamicEffectCommand[1] = (long)((car->field_068 + lateral_x) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->field_008 * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)((car->field_070 + lateral_z) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[7] = 512;
        g_FtDynamicEffectCommand[9] = 4;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = (long)(random_scale * 1024.0);
        g_FtDynamicEffectCommand[12] = (long)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_FtDynamicEffectCommand[13] = (long)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[19] = 0;
        g_FtDynamicEffectCommand[20] = 0;
        g_FtDynamicEffectCommand[21] = 0;
        g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
        g_FtDynamicEffectCommand[22] = (long)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
        /* Particle block; reload car and surface after the preceding call. */
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        angle = car->field_0f8 - 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        random_scale = ft_math_draw_random_unit() * 0.4 + 0.2;
        g_FtDynamicEffectCommand[0] = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        g_FtDynamicEffectCommand[1] = (long)((car->field_068 + lateral_x) * 1024.0);
        g_FtDynamicEffectCommand[2] = (long)(car->field_008 * 1024.0);
        g_FtDynamicEffectCommand[3] = (long)((car->field_070 + lateral_z) * 1024.0);
        g_FtDynamicEffectCommand[4] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[5] = 1024;
        g_FtDynamicEffectCommand[6] = (long)(ft_math_draw_random_unit() * 2048.0);
        g_FtDynamicEffectCommand[8] = 0;
        g_FtDynamicEffectCommand[7] = 512;
        g_FtDynamicEffectCommand[9] = 4;
        g_FtDynamicEffectCommand[10] = 0;
        g_FtDynamicEffectCommand[11] = (long)(random_scale * 1024.0);
        g_FtDynamicEffectCommand[12] = (long)((ft_math_draw_random_unit() * 100.0 + 50.0) * 1024.0);
        g_FtDynamicEffectCommand[13] = (long)((ft_math_draw_random_unit() * 4.0 + 4.0) * 1024.0);
        g_FtDynamicEffectCommand[15] = 0;
        g_FtDynamicEffectCommand[16] = 0;
        g_FtDynamicEffectCommand[17] = 0;
        g_FtDynamicEffectCommand[18] = 0;
        g_FtDynamicEffectCommand[19] = 0;
        g_FtDynamicEffectCommand[20] = 0;
        g_FtDynamicEffectCommand[21] = 0;
        g_FtDynamicEffectCommand[14] = (long)&g_FtActiveCarSurfaceEffectResourceAnchor;
        g_FtDynamicEffectCommand[22] = (long)(8.0 / random_scale);
        ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);
second_trace:
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        /* Inline distance retains x87 precision; stored deltas serve atan2. */
        if (!(sqrt((car->field_070 - (double)car->field_2f4) * (car->field_070 - (double)car->field_2f4) + (car->field_068 - (double)car->field_2f0) * (car->field_068 - (double)car->field_2f0)) > 30.0))
        return;
        lateral_z = car->field_070 - (double)car->field_2f4;
        lateral_x = car->field_068 - (double)car->field_2f0;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_TRACE_GATE42BC != 1) return;
        random_scale = lateral_x;
        negative_z_copy = lateral_z;
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (long)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (long)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (long)-lateral_x;
        negative_z = (long)-lateral_z;
        angle = atan2(negative_z_copy, random_scale) + 1.5707963267949;
        vertical_delta = (long)(sin(car->field_110) * 20.0 + car->field_008) - car->field_2dc;
        surface = (unsigned char *)g_race_participant_base + g_app_active_race_participant_index * 76;
        coordinate = g_FtWorldObjectSlotCountByOffset5532F0 * 196;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 0) = 8;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 4) = 4;
        /* Both trig values are stored as double; the sine is taken only after the first cosine store, as in the ASM. */
        cosine_value = cos(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 8) = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 12) = 0;
        sine_value = sin(angle);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 16) = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 20) = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 24) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 28) = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 32) = car->field_2cc - (long)car->field_068;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 36) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 40) = car->field_2e0 - (long)car->field_070;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 44) = car->field_2d0 - (long)car->field_068;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 48) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 52) = car->field_2e4 - (long)car->field_070;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 56) = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 60) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 64) = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 68) = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * cosine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 72) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 76) = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC((unsigned char *)*(FtAddress32 *)g_FtObservedAbsoluteData_00563DAC + FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 0) * 48, 4) * sine_value);
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 80) = car->field_2d4 - (long)car->field_068;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 84) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 88) = car->field_2e8 - (long)car->field_070;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 92) = car->field_2d8 - (long)car->field_068;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 96) = vertical_delta;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 100) = car->field_2ec - (long)car->field_070;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 104) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 108) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 112) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 116) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 120) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 124) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 128) = 2;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 132) = 1;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 136) = 3;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 140) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 144) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 148) = 4;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 152) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 156) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 160) = mapped_state;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 164) = 20;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 168) = 6;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 172) = 5;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 176) = 7;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate, 180) = mapped_state;
        geometry = g_FtWorldObjectSharedBoundsByOffset568C40 + coordinate;
        ft_scene_initialize_spatial_object(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, geometry, 0, 200, 0, 20, 0);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 4) = (long)car->field_068;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 8) = (long)(sin(car->field_110) * 20.0 + (double)(long)car->field_008);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 12) = (long)car->field_070;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 16) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 20) = 0;
        FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC, 24) = 0;
        slot = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SLOT42BC;
        if (FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(slot, 28) != 0) {
            if (ft_scene_move_world_object(slot) != 0)
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT SLADD OBJ 2\n");
        } else {
            ft_scene_insert_world_spatial_object(slot);
        }
        ++g_FtWorldObjectSlotCountByOffset5532F0;
        if (g_FtWorldObjectSlotCountByOffset5532F0 >= 700)
        g_FtWorldObjectSlotCountByOffset5532F0 = 0;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2dc = (long)(sin(car->field_110) * 20.0 + car->field_008);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2cc = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2ec = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2f0 = (long)car->field_068;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2f4 = (long)car->field_070;
        return;
    } else {
        angle = car->field_0f8 + 1.5707963267949;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        lateral_x = cos(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_x = (long)lateral_x;
        lateral_z = sin(angle) * (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 8);
        offset_z = (long)lateral_z;
        /* Original negates the extended product before conversion. */
        negative_x = (long)-lateral_x;
        negative_z = (long)-lateral_z;
        angle = atan2(car->field_070 - (double)car->field_2f4, car->field_068 - (double)car->field_2f0);
        car->field_29c = 1;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2dc = (long)(sin(car->field_110) * 20.0 + car->field_008);
        angle += 1.5707963267949;
        cosine_value = cos(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2cc = coordinate;
        sine_value = sin(angle);
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d0 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)offset_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d4 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z + (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2e8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_x - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * cosine_value);
        coordinate += (long)car->field_068;
        car->field_2d8 = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        surface = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_SURFACE42BC;
        coordinate = (long)((double)negative_z - (double)FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_L42BC(surface, 4) * sine_value);
        coordinate += (long)car->field_070;
        car->field_2ec = coordinate;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2f0 = (long)car->field_068;
        car = FT_PROCESS_ACTIVE_CAR_EFFECT_SET0_CAR42BC80;
        car->field_2f4 = (long)car->field_070;
        return;
    }
second_cleanup:
    car->field_29c = 0;
}

/* Origine : 0x0042E2E0 UpdateTransparentSpriteObject. */
/* Update the type-1 sprite record and its spatial owner. Fixed-point damping
 * uses a 32-bit integer product before signed division by 1024.
 * Parameters: object_record is a 100-byte record; object_index selects its
 * 800-byte bounds and 32-byte owner slot. Returns: nothing. */
void ft_sim_update_transparent_sprite_object(void *object_record, long object_index)
{
    long next_x;
    long velocity_z;
    FtTransparentSpriteMoveState *state;
    long velocity_y;
    int velocity_x;
    /* Keep these useful locals in this order for MSVC 4.2 scheduling. */
    int work_value;
    long next_y;
    state = (FtTransparentSpriteMoveState *)object_record;

    if (state->age_54 == 0) {
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].vertex_count_00 = 1;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_count_04 = 1;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].field_08 = state->bounds_field_3c;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].field_0c = state->bounds_field_40;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].field_10 = state->bounds_field_44;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_type_14 = 7;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].field_18 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].field_2c = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 = 0;
        FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 = 0;
        ft_scene_initialize_spatial_object(
            (void *)&((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index],
            &FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index], state->mesh_field_24, 200, 0, 20, 0);
    }

    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_00 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_04 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_08 << 8;
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 =
        ((FtTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_0c << 8;
    /* Existing aliases name the same original DWORDs. The native owner pointer
     * and width alias preserve the quotient order and slot address encoding. */
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 =
        (state->width_scale_30 / 32) * (g_FtWorldRenderWidthScaleByOffset552D80 / 32);
    FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 =
        (state->width_scale_30 / 32) *
        (FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_WORLD_RENDER_HEIGHT_SCALE / 32);

    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_x_04 =
        state->position_x_04 / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_y_08 =
        state->position_y_08 / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].position_z_0c =
        state->position_z_0c / 1024;
    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_x_10 = state->orientation_x_48;
    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_y_14 = state->orientation_y_4c;
    ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].orientation_z_18 = state->orientation_z_50;

    {
        work_value = ((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index].linked_1c;
        if (work_value != 0) {
            if (ft_scene_move_world_object(&((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index]) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
            }
        } else {
            ft_scene_insert_world_spatial_object(&((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index]);
        }
    }

    velocity_x = state->velocity_x_10;
    /* This one DWORD read keeps X captured before the Y/Z sums. Without it,
     * MSVC 4.2 folds the later X store into an in-place memory ADD. */
    next_x = (*(long *)&state->position_x_04) + velocity_x;
    velocity_y = state->velocity_y_14;
    next_y = state->position_y_08 + velocity_y;
    work_value = state->position_z_0c;
    state->position_x_04 = next_x;
    state->position_y_08 = next_y;
    velocity_z = state->velocity_z_18;
    state->position_z_0c = work_value + velocity_z;
    /* The coordinate snapshot is consumed; reuse it for the single damping
     * coefficient load and then for the lifetime, as in the original. */
    work_value = state->horizontal_damping_1c;
    state->velocity_x_10 = (work_value * velocity_x) / 1024;
    state->velocity_y_14 = state->vertical_acceleration_20 + velocity_y;
    /* Keep the next Z velocity separate from its store while the independent
     * animation and width steps are captured, as in the original. */
    velocity_z = (velocity_z * work_value) / 1024;
    velocity_x = state->animation_step_2c;
    velocity_y = state->width_step_34;
    state->velocity_z_18 = velocity_z;
    state->animation_position_28 += velocity_x;
    velocity_y = state->width_scale_30 + velocity_y;
    work_value = state->lifetime_58;
    state->width_scale_30 = velocity_y;
    ++state->age_54;
    if (state->age_54 >= work_value) {
        ft_scene_remove_world_spatial_object(&((FtDynamicWorldOwnerSlotPartial *)(*(uint8_t * *)&g_FtDynamicWorldOwnerSlotsByOffset54F994))[object_index]);
        state->type_00 = 0;
    }
}

/* Origine : 0x0042E5A0 UpdateTransparentSpriteObjectAlt. */
void ft_sim_update_transparent_sprite_object_alt(
    FtTransparentSpriteMoveStateAlt *state,
    int32_t object_index)
{
    FtTransparentSpriteObjectTransparentSpriteBoundsPartial *bounds;
    FtTransparentSpriteObjectDynamicWorldOwnerSlotPartial *owner_base;
    int32_t owner_linked;
    long velocity_z;

    // W12 PHASE: initialize_sprite BEGIN
    if (state->age_3c == 0) {
        bounds = &FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index];
        bounds->vertex_count_00 = 1;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_count_04 = 1;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].field_08 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].field_0c = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].field_10 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].polygon_type_14 = 7;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].field_18 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].field_2c = 0;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].width_30 = 0;
        owner_base = FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE;
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 = 0;
        ft_scene_initialize_spatial_object(
            (void *)&owner_base[object_index],
            bounds, state->mesh_field_24, 200, 0, 20, 0);
    }
    // W12 PHASE: initialize_sprite END

    // W12 PHASE: apply_animation_frame BEGIN
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_0_1c =
        ((FtTransparentSpriteObjectTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_00 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_1_20 =
        ((FtTransparentSpriteObjectTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_04 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_2_24 =
        ((FtTransparentSpriteObjectTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_08 << 8;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].frame_value_3_28 =
        ((FtTransparentSpriteObjectTransparentSpriteAnimationFrame *)(uintptr_t)
            state->animation_frames_38)[state->animation_position_28 / 1024]
            .value_0c << 8;
    ((FtTransparentSpriteObjectTransparentSpriteBoundsPartial *)
        FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS)[object_index].width_30 =
        (((FtTransparentSpriteMoveStateAlt *)state)
            ->width_scale_30 / 32) *
        (*(int32_t *)&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_WIDTH_SCALE / 32);
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_TRANSPARENT_SPRITE_BOUNDS[object_index].height_34 =
        (((FtTransparentSpriteMoveStateAlt *)state)
            ->width_scale_30 / 32) *
        (*(int32_t *)&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_WORLD_RENDER_HEIGHT_SCALE / 32);
    // W12 PHASE: apply_animation_frame END

    // W12 PHASE: synchronize_spatial_slot BEGIN
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_x_04 =
        state->position_x_04 / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_y_08 =
        state->position_y_08 / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].position_z_0c =
        state->position_z_0c / 1024;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].orientation_x_10 = 0;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].orientation_y_14 = 0;
    FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index].orientation_z_18 = 0;

    {
        owner_base = FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE;
        owner_linked = owner_base[object_index].linked_1c;
        if (owner_linked != 0) {
            if (ft_scene_move_world_object(&owner_base[object_index]) != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
            }
        } else {
            ft_scene_insert_world_spatial_object(&owner_base[object_index]);
        }
    }
    // W12 PHASE: synchronize_spatial_slot END

    // W12 PHASE: integrate_motion BEGIN
    state->position_x_04 += state->velocity_x_10;
    state->position_y_08 += state->velocity_y_14;
    /* Keep the original Z velocity live across the first float-to-int call. */
    velocity_z = state->velocity_z_18;
    state->position_z_0c += velocity_z;
    /* Group the velocity/damping product before the fixed-point scale:
     * MSVC 4.2 otherwise reverses the two x87 multiplications. */
    state->velocity_x_10 = (int32_t)(
        ((double)state->velocity_x_10 * state->horizontal_damping_1c) *
        0.0009765625);
    state->velocity_y_14 += state->vertical_acceleration_20;
    state->velocity_z_18 = (int32_t)(
        ((double)velocity_z * state->horizontal_damping_1c) *
        0.0009765625);
    state->animation_position_28 += state->animation_step_2c;
    state->width_scale_30 += state->height_scale_34;
    // W12 PHASE: integrate_motion END

    // W12 PHASE: advance_lifetime BEGIN
    ++state->age_3c;
    if (state->lifetime_40 <= state->age_3c) {
        ft_scene_remove_world_spatial_object(&FT_TRANSPARENT_SPRITE_OBJECT_UPDATE_DYNAMIC_WORLD_OWNER_BASE[object_index]);
        state->type_00 = 0;
    }
    // W12 PHASE: advance_lifetime END
}
