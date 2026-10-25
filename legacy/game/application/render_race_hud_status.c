/* ft_app_render_race_hud_status (0x0043F050). Original file: pool 0x0047A8B0-0x0047A947;
 * ft_app_format_race_time repeats 100 (0x0047A8F8 here, 0x0047A958 there), the code
 * before it belongs to car_simulation_runtime (0x0043EF10).
 */
#include "application/render_race_hud_status.h"
#include "settings/game_settings.h"
#include "renderer/software_render_parameters.h"
extern long g_graphics_mode_selection;

/* render race hud status. */
/*
 * Race HUD/status renderer.
 *
 * Probable original compilation unit: race renderer / HUD.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */


/* Local views of the original owner blocks; no data is defined here. */
#define FT_HUD_FT_WORDS(block) ((long *)(void *)(block))
#define FT_HUD_g_FtObservedGlobal_00494970 g_game_paused
#define FT_HUD_g_FtRaceMode g_FtRaceModeByOffset552F10
#define FT_HUD_g_FtRaceViewSelection g_FtCdTrackSelectionByOffset527F6C
#define FT_HUD_g_FtRaceParticipantCount g_sim_active_car_count
#define FT_HUD_g_FtGameStateByOffset553068 (*FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_00553068))
#define FT_HUD_g_FtGameStateByOffset55306C g_FtRaceModeByOffset55306C
#define FT_HUD_g_FtHudSequenceState FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_00563C30)[2]
#define FT_HUD_g_FtHudSpriteAlpha (*(float *)(void *)g_FtObservedAbsoluteData_00563D70)
/* The sprite rotation is the float after the scale (0x563D74). */
#define FT_HUD_g_FtHudSpriteRotation (((float *)(void *)g_FtObservedAbsoluteData_00563D70)[1])
#define FT_HUD_g_FtObservedDouble_00552E48 g_FtRaceControlTimeValueByOffset552E48
#define FT_HUD_g_FtObservedDouble_0054F980 g_dynamic_world_object_distance_gate_value
#define FT_HUD_g_FtObservedDouble_005285D8 g_ghost_frame_time
#define FT_HUD_g_FtObservedDouble_00563D80 g_app_simulation_frame_delta
#define FT_HUD_g_FtCurrentLapOrPosition g_FtRemainingRaceParticipantCountByOffset527F24
#define FT_HUD_g_FtRaceEliminationSlots FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_00527F40)
#define FT_HUD_g_FtHudSlotTimers FT_HUD_FT_WORDS(g_FtOpaqueZeroFillRegion_005A2070)
#define FT_HUD_g_FtHudSlotTriggered FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_005531C0)
#define FT_HUD_g_FtHudSlotX FT_HUD_FT_WORDS(g_FtOpaqueZeroFillRegion_00552D90)
#define FT_HUD_g_FtHudSlotY FT_HUD_FT_WORDS(g_FtOpaqueZeroFillRegion_00552D90+96)
#define FT_HUD_g_FtHudPositionTableA ((long *)(uintptr_t)g_sim_active_race_render_configuration)
#define FT_HUD_g_FtHudPositionTableB ((long *)(uintptr_t)(*FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_00553780)))
#define FT_HUD_g_FtHudResourceTable FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_005285E0)
#define FT_HUD_g_FtHudIconTable (&(*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x44)))
#define FT_HUD_g_FtHudGaugeIconTable FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 116))
#define FT_HUD_g_FtHudDriverIconTable FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_005285E0 + 348)
#define FT_HUD_g_FtHudParticipantIconTable FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 388))
#define FT_HUD_g_FtHudObjectiveIconTable FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 436))
#define FT_HUD_g_FtHudScreenIconA FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 524))[0]
#define FT_HUD_g_FtHudScreenIconB FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 524))[1]
#define FT_HUD_g_FtHudMarkerIcon FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 524))[2]
#define FT_HUD_g_FtHudScaleDivisor g_FtRaceParticipantCountByOffset5287F8
#define FT_HUD_g_FtHudPrimitiveStorage ((unsigned char *)(uintptr_t)g_render_command_write_cursor)

#define FT_HUD_FT_CAR_STATUS_STRIDE 0x484c
#define FT_HUD_FT_HUD_RECT_STRIDE 0x4c
#define FT_HUD_FT_RACE_BODY_STRIDE 200
#define FT_HUD_FT_CAR_BASE ((unsigned char *)(void *)g_car_state_base)
#define FT_HUD_FT_RECT_BASE ((unsigned char *)(void *)g_race_participant_base)
#define FT_HUD_FT_BODY_BASE ((unsigned char *)(void *)g_car_auxiliary_state_base)
#define FT_HUD_FT_TABLE_552E40 ((unsigned char *)(void *)g_world_object_component_table)
#define FT_HUD_FT_TABLE_552F60 ((unsigned char *)(void *)(*(FtAddress32 *)(g_track_region_name + 0x20)))
#define FT_HUD_FT_POINTER_563D94 ((unsigned char *)(void *)(*FT_HUD_FT_WORDS(g_FtObservedAbsoluteData_00563D94)))
#define FT_HUD_FT_L(base, offset) (*(long *)(void *)((unsigned char *)(void *)(base) + (offset)))
#define FT_HUD_FT_UL(base, offset) (*(unsigned long *)(void *)((unsigned char *)(void *)(base) + (offset)))
#define FT_HUD_FT_D(base, offset) (*(double *)(void *)((unsigned char *)(void *)(base) + (offset)))


// GLOBAL: FUNWIN 0x00552D90
uint8_t g_FtOpaqueZeroFillRegion_00552D90[176];

// GLOBAL: FUNWIN 0x00553068
uint8_t g_FtObservedAbsoluteData_00553068[4];

// GLOBAL: FUNWIN 0x00563D70
uint8_t g_FtObservedAbsoluteData_00563D70[8];

/* Origine : 0x0043F050 RenderRaceHUDStatus. */
/*
 * Renders the race HUD/status for one car/player slot.
 *
 * Parameters:
 *   car_index: viewed player/car index.
 * Returns: nothing.
 */
void ft_app_render_race_hud_status(long car_index, void *effect_context)
{
    int body_offset;
    long left;
    long top;
    long right;
    long bottom;
    long participant_offset;
    long position[2];
    long local_value;
    long local_value_b;
    long resource;
    long loop_index;
    long slot_offset;
    long table_index;
    unsigned char *rect;
    unsigned char *body;
    unsigned char *car;
    int car_offset;
    double scale;
    double values[8];
    char text[32];

    participant_offset = car_index * FT_HUD_FT_HUD_RECT_STRIDE;
    rect = FT_HUD_FT_RECT_BASE + participant_offset;
    {
        struct FtHudViewportBoundsPartial {
            long prefix_00[11];
            long left_2c;
            long top_30;
            long right_34;
            long bottom_38;
        } *bounds;
        bounds = (void *)rect;
        ft_render_software_renderer_dispatch14(left = bounds->left_2c, top = bounds->top_30,
            right = bounds->right_34, bottom = bounds->bottom_38);
    }

    body_offset = car_index * FT_HUD_FT_RACE_BODY_STRIDE;
    body = FT_HUD_FT_BODY_BASE + body_offset;
    /* MSVC 4.2 emits the original integer test on the double bits. */
    if ((FT_HUD_FT_D(body, 0x38) != 0.0) &&
            FT_HUD_g_FtObservedGlobal_00494970 != 1) {
        if (ft_math_draw_random_unit() >= 0.5) {
            body = FT_HUD_FT_BODY_BASE + body_offset;
            scale = FT_HUD_FT_D(body, 0x38) * 0.04;
            rect = FT_HUD_FT_RECT_BASE + participant_offset;
            left = (long)((double)FT_HUD_FT_L(rect, 0x2c) + scale);
            top = (long)((double)FT_HUD_FT_L(rect, 0x30) + scale);
            right = (long)((double)FT_HUD_FT_L(rect, 0x34) + scale);
            bottom = (long)((double)FT_HUD_FT_L(rect, 0x38) + scale);
        } else {
            body = FT_HUD_FT_BODY_BASE + body_offset;
            scale = FT_HUD_FT_D(body, 0x38) * (-0.04);
            rect = FT_HUD_FT_RECT_BASE + participant_offset;
            left = (long)((double)FT_HUD_FT_L(rect, 0x2c) + scale);
            top = (long)((double)FT_HUD_FT_L(rect, 0x30) + scale);
            right = (long)((double)FT_HUD_FT_L(rect, 0x34) + scale);
            bottom = (long)((double)FT_HUD_FT_L(rect, 0x38) + scale);
        }
    }

    else {
        rect = FT_HUD_FT_RECT_BASE + participant_offset;
        left = FT_HUD_FT_L(rect,0x2c);
        top = FT_HUD_FT_L(rect,0x30);
        right = FT_HUD_FT_L(rect,0x34);
        bottom = FT_HUD_FT_L(rect,0x38);
    }

    if (FT_HUD_g_FtRaceViewSelection != 3) {
        position[0]=(left+7)<<8;
        position[1]=(top+7)<<8;
        ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudResourceTable[0],position,0);
        g_FtActiveColorLookupTableByOffset5C80A8=g_FtRendererStateByOffset568C34;

        if (FT_HUD_g_FtObservedDouble_00552E48==(-1.0)) {
            car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3a4)),
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[0]+top);
        } else {
            ft_render_lft_text("--:--:--",
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[0]+top);
        }
        position[0]=(left+7)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[0]+top)<<8;
        ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudResourceTable[1],position,0);
        if ((-1.0) == FT_HUD_g_FtObservedDouble_00552E48) {
            car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (FT_HUD_FT_L(car,0x374)==0) {
                ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3ac)),
                    FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                    FT_HUD_g_FtHudPositionTableA[1]+top);
            } else {
                ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3bc)),
                    FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                    FT_HUD_g_FtHudPositionTableA[1]+top);
            }
        } else {
            ft_render_lft_text("--:--:--",
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[1]+top);
        }
        car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
        if (FT_HUD_FT_L(car,0x374)==1) {
            ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3ac)),
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[2]+top);
        }
        else if (FT_HUD_FT_L(car,0x374)>1) {
            ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3c4)),
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[2]+top);
        }
        car=FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
        if (FT_HUD_FT_L(car,0x374)==2) {
            ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3ac)),
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[3]+top);
        }
        else if (FT_HUD_FT_L(car,0x374)>2) {
            ft_render_lft_text(ft_app_format_race_time(FT_HUD_FT_D(car,0x3cc)),
                FT_HUD_g_FtHudIconTable[g_race_render_configuration_index],left+7,
                FT_HUD_g_FtHudPositionTableA[3]+top);
        }
    }

    if (FT_HUD_g_FtRaceParticipantCount > 1 || FT_HUD_g_FtGameStateByOffset553068 == 1) {

        if (FT_HUD_g_FtRaceViewSelection != 3) {
            position[0] = (FT_HUD_g_FtHudPositionTableB[1] + left) << 8;
            position[1] = (FT_HUD_g_FtHudPositionTableB[2] + bottom) << 8;
            ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudResourceTable[2], position, 0);
            car = FT_HUD_FT_CAR_BASE+car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            sprintf(text, "%d",
                FT_HUD_FT_L(car, 0x528) == 0 ? FT_HUD_FT_L(car, 0x39c) : FT_HUD_FT_L(car, 0x3a0));
        } else {
            car = FT_HUD_FT_CAR_BASE + car_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (FT_HUD_FT_L(car, 0x528) == 0) {
                sprintf(text, "%d/%d", FT_HUD_FT_L(car, 0x39c), FT_HUD_g_FtCurrentLapOrPosition);
            } else {
                sprintf(text, "%d", FT_HUD_FT_L(car, 0x39c));
            }
        }
        ft_render_lft_text(text, FT_HUD_g_FtHudIconTable[g_race_render_configuration_index + 6],
                     FT_HUD_g_FtHudPositionTableA[4] + left,
                     FT_HUD_g_FtHudPositionTableA[5] + bottom);
    }

    ft_app_update_race_hud_and_car_viewport_effects(car_index,effect_context);

    car_offset = car_index * FT_HUD_FT_CAR_STATUS_STRIDE;
    car = FT_HUD_FT_CAR_BASE + car_offset;
    local_value = FT_HUD_FT_L(car, 0x27c) << 2;
    if (FT_HUD_FT_D(car, 0x280) < (double)local_value) {
        FT_HUD_FT_D(car, 0x280) = FT_HUD_FT_D(car, 0x280) + FT_HUD_g_FtObservedDouble_00563D80 * 0.5;
        car = car_offset + FT_HUD_FT_CAR_BASE;
        local_value = FT_HUD_FT_L(car,0x27c)<<2;
        if ((double)local_value < FT_HUD_FT_D(car, 0x280)) {
            FT_HUD_FT_D(car, 0x280) = (double)local_value;
        }
    }
    car = FT_HUD_FT_CAR_BASE+car_offset;
    local_value = FT_HUD_FT_L(car, 0x27c) << 2;
    if ((double)local_value < FT_HUD_FT_D(car, 0x280)) {
        FT_HUD_FT_D(car, 0x280) = FT_HUD_FT_D(car, 0x280) + FT_HUD_g_FtObservedDouble_00563D80 * (-0.5);
        car = FT_HUD_FT_CAR_BASE+car_offset;
        local_value = FT_HUD_FT_L(car,0x27c)<<2;
        if (FT_HUD_FT_D(car, 0x280) < (double)local_value) {
            FT_HUD_FT_D(car, 0x280) = (double)local_value;
        }
    }

    position[0] = (FT_HUD_g_FtHudPositionTableB[3] + right) << 8;
    position[1] = (FT_HUD_g_FtHudPositionTableB[4] + bottom) << 8;
    ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudResourceTable[5 + (long)(FT_HUD_FT_D(FT_HUD_FT_CAR_BASE+car_offset, 0x280))], position, 0);

    if (g_race_render_configuration_index == 0) {
        values[0] = 4.2;
    }
    if (g_race_render_configuration_index == 1) {
        values[0] = 2.1;
    }
    if (g_race_render_configuration_index == 2) {
        values[0] = 1.0;
    }

    ((FtAddress32 *)(uintptr_t)g_world_record_pool_base)[0] = g_render_command_write_cursor;
    ((FtAddress32 *)(uintptr_t)g_world_record_pool_base)[1] = g_render_command_write_cursor+48;
    ((FtAddress32 *)(uintptr_t)g_world_record_pool_base)[2] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[0] = 15;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[1] = (FT_HUD_g_FtHudPositionTableB[17] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[2] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[3] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[4] = (right + FT_HUD_g_FtHudPositionTableB[17]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[5] = (long)((double)(bottom + FT_HUD_g_FtHudPositionTableB[18]) - FT_HUD_FT_D(FT_HUD_FT_CAR_BASE+car_offset,0x534)/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[6] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[7] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[8] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[9] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[10] = 215;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[11] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[12] = 15;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[13] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[14] = (FT_HUD_g_FtHudPositionTableB[18] + bottom) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[15] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[16] = (right + FT_HUD_g_FtHudPositionTableB[17]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[17] = (long)((double)(FT_HUD_g_FtHudPositionTableB[18] + bottom) - FT_HUD_FT_D(FT_HUD_FT_CAR_BASE+car_offset,0x534)/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[18] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[19] = (FT_HUD_g_FtHudPositionTableB[19] + right) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[20] = (long)((double)(FT_HUD_g_FtHudPositionTableB[18] + bottom) - FT_HUD_FT_D(FT_HUD_FT_CAR_BASE+car_offset,0x534)/values[0]) << 8;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[21] = 0;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[22] = 215;
    FT_HUD_FT_WORDS(FT_HUD_g_FtHudPrimitiveStorage)[23] = 0;
    ft_app_process_software_render_command_stream(&g_software_render_parameters.world_record_pool_base);

    position[0] = (FT_HUD_g_FtHudPositionTableB[13] + right) << 8;
    position[1] = (FT_HUD_g_FtHudPositionTableB[14] + bottom) << 8;
    ft_render_software_renderer_dispatch1c(FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 56))[0], position, 0);

    car = FT_HUD_FT_CAR_BASE+car_offset;
    if (FT_HUD_FT_L(car,0x53c)==0 && FT_HUD_FT_D(car,0x534)>=20.0 &&
        FT_HUD_FT_D(car,0x534)<100.0) {
        position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
        ft_render_software_renderer_dispatch1c(FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 56))[1],position,0);
    } else if (FT_HUD_FT_L(car,0x53c)==0 && FT_HUD_FT_D(car,0x534)>=100.0) {
        if (g_game_paused==0 || g_FtRaceModeByOffset552F10!=2) {
            /* Blink counter addressed from the car base each time (no car temp). */
            ++FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540);
            if (FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540)>14) FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540)=0;
        }
        car=FT_HUD_FT_CAR_BASE+car_offset;
        if (FT_HUD_FT_L(car,0x540)<7) {
            position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
            position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
            ft_render_software_renderer_dispatch1c(FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 56))[2],position,0);
        } else {
            position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
            position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
            ft_render_software_renderer_dispatch1c(FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 56))[1],position,0);
        }
    } else if (FT_HUD_FT_L(car,0x53c)>0 || !(FT_HUD_FT_D(car,0x534)>=20.0)) {
        if (g_game_paused==0 || g_FtRaceModeByOffset552F10!=2) {
            ++FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540);
            if (FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540)>1) FT_HUD_FT_L((FT_HUD_FT_CAR_BASE+car_offset),0x540)=0;
        }
        position[0]=(FT_HUD_g_FtHudPositionTableB[15]+right)<<8;
        car=FT_HUD_FT_CAR_BASE+car_offset;
        position[1]=(FT_HUD_g_FtHudPositionTableB[16]+bottom)<<8;
        ft_render_software_renderer_dispatch1c(FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 56))[1+FT_HUD_FT_L(car,0x540)],position,0);
    }
    car=FT_HUD_FT_CAR_BASE+car_offset;
    if (FT_HUD_FT_L(car, 0x528) == 0 && FT_HUD_g_FtObservedDouble_00552E48 == (-1.0)) {
        local_value = FT_HUD_FT_L(car, 0x364);
        if (local_value >= 0) {
            table_index = FT_HUD_FT_L(FT_HUD_FT_TABLE_552F60, local_value * 0x18);
        } else {
            table_index = FT_HUD_FT_L(FT_HUD_FT_TABLE_552F60, 0x0c + abs(local_value) * 0x18);
        }
        if (FT_HUD_FT_L(car, 0x580) > 25 && FT_HUD_FT_L(car, 0x368) > local_value) {
            rect = FT_HUD_FT_RECT_BASE+participant_offset;
            local_value_b = FT_HUD_FT_L(rect, 0x2c);
            position[0] = (((FT_HUD_FT_L(rect, 0x34) - local_value_b) / 2 -
                      FT_HUD_FT_L(FT_HUD_FT_POINTER_563D94, 0x228) / 2) + local_value_b) << 8;
            position[1] = (FT_HUD_g_FtHudPositionTableB[27] + top) << 8;
            ft_render_software_renderer_dispatch1c(*FT_HUD_FT_WORDS((g_FtObservedAbsoluteData_005285E0 + 192)), position, 0);
        } else {
            if (FT_HUD_FT_L(FT_HUD_FT_TABLE_552E40, 8 + table_index * 12) > 0) {
                FT_HUD_FT_L(car, 0x5f8) = FT_HUD_FT_L(car, 0x5f8) + 1;
                car = FT_HUD_FT_CAR_BASE+car_offset;
                if ((FT_HUD_FT_L(car, 0x5f8) / 4) % 2 == 0 || FT_HUD_FT_L(car, 0x5f8) >= 24) {
                    rect = FT_HUD_FT_RECT_BASE+participant_offset;
                    local_value_b = FT_HUD_FT_L(rect, 0x2c);
                    position[0] = (((FT_HUD_FT_L(rect, 0x34) - local_value_b) / 2 -
                              FT_HUD_FT_L(FT_HUD_FT_POINTER_563D94, 0x228) / 2) + local_value_b) << 8;
                    position[1] = (FT_HUD_g_FtHudPositionTableB[27] + top) << 8;
                    local_value = FT_HUD_FT_L(FT_HUD_FT_TABLE_552E40, 8 + table_index * 12);
                    if (16 < local_value) {
                        local_value = 16;
                    }
                    ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudGaugeIconTable[4+((long *)(g_FtObservedAbsoluteData_00497CE8 + 108))[g_sim_opponent_configuration_index * 20 + local_value]],
                        position, 0);
                }
            } else {
                FT_HUD_FT_L(car, 0x5f8) = 0;
            }

        }
    }

    if (FT_HUD_g_FtRaceViewSelection == 3) {
        car = FT_HUD_FT_CAR_BASE+car_offset;
        if (FT_HUD_FT_L(car, 0x39c) == FT_HUD_g_FtCurrentLapOrPosition && FT_HUD_FT_L(car, 0x528) == 0 &&
                (FT_HUD_g_FtObservedGlobal_00494970 == 0 || FT_HUD_g_FtRaceMode != 2)) {
            if (g_settings_race.language == 0) {
                sprintf(text, "WARNING, YOU'RE LAST!");
            } else if (g_settings_race.language == 1) {
                sprintf(text, "SIE SIND LETZTER!");
            } else if (g_settings_race.language == 2) {
                sprintf(text, "ATTENZIONE, SEI ULTIMO");
            } else if (g_settings_race.language == 3) {
                sprintf(text, "AVISO, ERES EL ULTIMO");
            } else if (g_settings_race.language == 4) {
                sprintf(text, "VARNING, DU LIGGER SIST!");
            } else if (g_settings_race.language == 5) {
                sprintf(text, "ATTENTION, VOUS ETES DERNIER!");
            }
            if (car_index == 0 && FT_HUD_g_FtGameStateByOffset55306C == 0) {
                ft_app_add_timed_message(text,0,1,-1);
            } else if (car_index == 0 && FT_HUD_g_FtGameStateByOffset55306C == 1) {
                ft_app_add_timed_message(text,0,1,0);
            } else if (car_index == 1 && FT_HUD_g_FtGameStateByOffset55306C == 1) {
                ft_app_add_timed_message(text,0,1,1);
            }
        }

        if (g_graphics_mode_selection == 0) {
            rect = FT_HUD_FT_RECT_BASE+participant_offset;
            position[0] = (FT_HUD_FT_L(rect, 0x2c) + 8) << 8;
            position[1] = (FT_HUD_FT_L(rect, 0x30) + 8) << 8;
            ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudScreenIconA, position, 0);
        } else {
            rect = FT_HUD_FT_RECT_BASE+participant_offset;
            position[0] = (FT_HUD_FT_L(rect, 0x2c) + 8) << 8;
            position[1] = (FT_HUD_FT_L(rect, 0x30) + 8) << 8;
            ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudScreenIconB, position, 0);
        }

        local_value_b = g_graphics_mode_selection != 0 ? 300 : 120;
        loop_index = FT_HUD_g_FtRaceParticipantCount - 1;
        while (loop_index >= 0) {
            if (FT_HUD_g_FtObservedDouble_005285D8 >= 250.0) {
                values[loop_index] = fabs((double)FT_HUD_FT_L(FT_HUD_FT_CAR_BASE + loop_index*FT_HUD_FT_CAR_STATUS_STRIDE, 0x364)) / (double)FT_HUD_g_FtHudScaleDivisor;
            } else {
                values[loop_index] = 0.0;
            }
            car = FT_HUD_FT_CAR_BASE + loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (FT_HUD_FT_L(car, 0x528) == 0) {
                rect = participant_offset + FT_HUD_FT_RECT_BASE;
                position[0] = (FT_HUD_FT_L(rect, 0x2c) + 5) << 8;
                local_value = (long)((double)local_value_b*values[loop_index]);
                position[1] = (FT_HUD_FT_L(rect, 0x30) - local_value + local_value_b + 5) << 8;
                ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudParticipantIconTable[FT_HUD_FT_L(FT_HUD_FT_RECT_BASE + loop_index * FT_HUD_FT_HUD_RECT_STRIDE, 0)], position, 0);
                car=FT_HUD_FT_CAR_BASE+loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
                if (FT_HUD_FT_L(car, 0x39c) == 1) {
                    rect = FT_HUD_FT_RECT_BASE+participant_offset;
                    position[0] = (FT_HUD_FT_L(rect, 0x2c) + 19) << 8;
                    position[1] = (FT_HUD_FT_L(rect, 0x30) - local_value + local_value_b + 8) << 8;
                    ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudMarkerIcon, position, 0);
                }
            }
            --loop_index;
        }
        loop_index = FT_HUD_g_FtRaceParticipantCount-1;
        while (loop_index >= 0) {
            car = FT_HUD_FT_CAR_BASE+loop_index*FT_HUD_FT_CAR_STATUS_STRIDE;
            if (FT_HUD_FT_L(car,0x528)==1 && FT_HUD_FT_D(car,0x60c)<10.0 &&
                FT_HUD_FT_L(car,0x3a0)!=1) {
                rect = FT_HUD_FT_RECT_BASE + participant_offset;
                position[0] = FT_HUD_FT_L(rect,0x2c)<<8;
                position[1] = (FT_HUD_FT_L(rect,0x30)-
                    (long)((double)local_value_b*values[loop_index])+local_value_b)<<8;
                ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudDriverIconTable[(long)FT_HUD_FT_D(car,0x60c)],position,0);
            }
            loop_index--;
        }
        if (car_index==1 && FT_HUD_FT_L(FT_HUD_FT_CAR_BASE+FT_HUD_FT_CAR_STATUS_STRIDE,0x528)==0) {
            if (FT_HUD_g_FtObservedDouble_005285D8>=250.0) {
                values[1]=fabs((double)FT_HUD_FT_L(FT_HUD_FT_CAR_BASE+FT_HUD_FT_CAR_STATUS_STRIDE,0x364))/
                    (double)FT_HUD_g_FtHudScaleDivisor;
            } else {
                values[1]=0.0;
            }
            rect = participant_offset + FT_HUD_FT_RECT_BASE;
            position[0]=(FT_HUD_FT_L(rect,0x2c)+5)<<8;
            position[1]=(FT_HUD_FT_L(rect,0x30)-(long)((double)local_value_b*values[1])+local_value_b+5)<<8;
            ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudParticipantIconTable[FT_HUD_FT_L(FT_HUD_FT_RECT_BASE+FT_HUD_FT_HUD_RECT_STRIDE,0)],position,0);
        }
    }

    if ((FT_HUD_g_FtObservedDouble_00552E48 < 50.0) ||
            (100.0 <= FT_HUD_g_FtObservedDouble_00552E48)) {
        if (100.0 <= FT_HUD_g_FtObservedDouble_00552E48 &&
                FT_HUD_g_FtObservedDouble_00552E48 < 150.0) {
            if (FT_HUD_g_FtHudSequenceState == 0) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 0, 0, 0x10000, 0x55f0, 0,
                    (float)(long)FT_HUD_FT_D(car,0x48),
                    (float)(long)FT_HUD_FT_D(car,0x50));
                FT_HUD_g_FtHudSequenceState = 1;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[1];
        rect = FT_HUD_FT_RECT_BASE+participant_offset;
        local_value = FT_HUD_FT_L(rect,0x2c);
        position[0]=(((FT_HUD_FT_L(rect,0x34)-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_software_renderer_dispatch1c(resource,position,0);

        } else if (150.0 <= FT_HUD_g_FtObservedDouble_00552E48 &&
                   FT_HUD_g_FtObservedDouble_00552E48 < 200.0) {
            if (FT_HUD_g_FtHudSequenceState == 1) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 0, 0, 0x10000, 0x55f0, 0,
                    (float)(long)FT_HUD_FT_D(car,0x48),
                    (float)(long)FT_HUD_FT_D(car,0x50));
                FT_HUD_g_FtHudSequenceState = 2;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[2];
        rect = FT_HUD_FT_RECT_BASE+participant_offset;
        local_value = FT_HUD_FT_L(rect,0x2c);
        position[0]=(((FT_HUD_FT_L(rect,0x34)-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_software_renderer_dispatch1c(resource,position,0);

        } else if (FT_HUD_g_FtObservedDouble_00552E48 == (-1.0) &&
                   FT_HUD_g_FtObservedDouble_005285D8 < 250.0) {
            if (FT_HUD_g_FtHudSequenceState == 2) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 1, 0, 0x10000, 0x55f0, 0,
                    (float)(long)FT_HUD_FT_D(car,0x48),
                    (float)(long)FT_HUD_FT_D(car,0x50));
                FT_HUD_g_FtHudSequenceState = 3;
            }
            resource = FT_HUD_g_FtHudGaugeIconTable[3];
        rect = FT_HUD_FT_RECT_BASE+participant_offset;
        local_value = FT_HUD_FT_L(rect,0x2c);
        position[0]=(((FT_HUD_FT_L(rect,0x34)-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_software_renderer_dispatch1c(resource,position,0);

        } else {
            resource = 0;
        }
    } else {
        resource = FT_HUD_g_FtHudGaugeIconTable[0];
        rect = FT_HUD_FT_RECT_BASE+participant_offset;
        local_value = FT_HUD_FT_L(rect,0x2c);
        position[0]=(((FT_HUD_FT_L(rect,0x34)-local_value)/2-FT_HUD_g_FtHudPositionTableB[24]/2)+local_value)<<8;
        position[1]=(FT_HUD_g_FtHudPositionTableB[25]+top)<<8;
        ft_render_software_renderer_dispatch1c(resource,position,0);

    }
    if (!(0.0 > FT_HUD_g_FtObservedDouble_0054F980) && 120 > FT_HUD_g_FtRaceEliminationSlots[car_index] &&
            (FT_HUD_g_FtRaceViewSelection != 2 || 1 < FT_HUD_g_FtRaceParticipantCount)) {
        if (!((FT_HUD_g_FtRaceViewSelection != 3 && FT_HUD_FT_L(FT_HUD_FT_CAR_BASE+car_offset, 0x3a0) < 4) ||
              (FT_HUD_g_FtRaceViewSelection == 3 && FT_HUD_FT_L(FT_HUD_FT_CAR_BASE+car_offset, 0x3a0) < 2))) {
            goto hud_messages;
        }
        car = FT_HUD_FT_CAR_BASE+car_offset;
        if (FT_HUD_FT_L(car, 0x528) == 1) {
        if (FT_HUD_FT_L(car, 0x5d4) > 0 && FT_HUD_FT_L(car, 0x3a0) < 4 &&
                (FT_HUD_g_FtRaceViewSelection != 2 || 1 < FT_HUD_g_FtRaceParticipantCount)) {
            rect = FT_HUD_FT_RECT_BASE+participant_offset;
            position[0] = ((FT_HUD_FT_L(rect, 0x34) - FT_HUD_FT_L(rect, 0x2c)) / 2 + FT_HUD_FT_L(rect, 0x2c)) << 8;
            position[1] = ((bottom - top) / 2) << 8;
            FT_HUD_g_FtHudSpriteRotation = 0.0f;
            FT_HUD_g_FtHudSpriteAlpha = (float)((double)FT_HUD_FT_L(car,0x5d4)*0.04);
            /* Two separate calls, not a conditional argument: MSVC 4.2 merges
             * their common tail and only keeps the two pushes apart, which is
             * the branch shape of the original. */
            if (FT_HUD_FT_L(car, 0x5d4) < 25) {
                ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudObjectiveIconTable[FT_HUD_FT_L(car, 0x3a0)], position,
                    &FT_HUD_g_FtHudSpriteAlpha);
            } else {
                ft_render_software_renderer_dispatch1c(FT_HUD_g_FtHudObjectiveIconTable[FT_HUD_FT_L(car, 0x3a0)], position, 0);
            }
            if (FT_HUD_g_FtHudSlotTimers[car_index * 10] >= 100 && FT_HUD_g_FtHudSlotTriggered[car_index] == 0) {
                car = FT_HUD_FT_CAR_BASE+car_offset;
                ft_sound_start_positional_sound(0, 4, 5, 0, 0x10000, 0x55f0, 0,
                    (float)(long)FT_HUD_FT_D(car,0x48),
                    (float)(long)FT_HUD_FT_D(car,0x50));
                FT_HUD_g_FtHudSlotTriggered[car_index] = 1;
            }
        }

        loop_index = 6;
        slot_offset = car_index * 10;
        while (loop_index != 0) {
            if (FT_HUD_g_FtHudSlotTimers[slot_offset] > 12 && FT_HUD_g_FtRaceEliminationSlots[car_index] < 40) {
                rect = FT_HUD_FT_RECT_BASE+participant_offset;
                local_value = FT_HUD_FT_L(rect, 0x2c);
                FT_HUD_g_FtHudSlotX[slot_offset] = (long)((double)((FT_HUD_FT_L(rect, 0x34) - local_value) / 2 + local_value) +
                                                    (ft_math_draw_random_unit()*90.0-45.0)*(double)FT_HUD_g_FtHudSpriteAlpha);
                FT_HUD_g_FtHudSlotY[slot_offset] = (long)((double)((bottom - top) / 2) +
                                                    (ft_math_draw_random_unit()*90.0-45.0)*(double)FT_HUD_g_FtHudSpriteAlpha);
                if (FT_HUD_g_FtHudSlotTimers[slot_offset] >= 100) {
                    FT_HUD_g_FtHudSlotTimers[slot_offset] = (long)(ft_math_draw_random_unit() * 12.0);
                } else {
                    FT_HUD_g_FtHudSlotTimers[slot_offset] = 0;
                }
            }
            if (FT_HUD_g_FtHudSlotTimers[slot_offset] < 13) {
                FT_HUD_g_FtHudSpriteAlpha = 0.5f;
                FT_HUD_g_FtHudSpriteRotation = 0.0f;
                position[0] = FT_HUD_g_FtHudSlotX[slot_offset] << 8;
                position[1] = FT_HUD_g_FtHudSlotY[slot_offset] << 8;
            }
            ++slot_offset;
            loop_index--;
        }
    }

    }
hud_messages:
    ft_app_render_timed_messages();
}
