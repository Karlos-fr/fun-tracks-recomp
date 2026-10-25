/* ft_app_format_race_time and ft_app_update_race_hud_and_car_viewport_effects
 * (0x004408E0-0x00440DAD). Original file: pool 0x0047A950-0x0047A9B7, no value
 * repeated between the two; the file ends before race_session (0x00440DB0).
 */
#include "application/format_race_time.h"
#include "renderer/software_render_parameters.h"

/* race time format. */
#define FT_TIME_RACE_TIME_TEXT_BUFFER g_race_time_text_buffer


#define FT_TIME_RACE_RESULT_TIME_TEXT_BUFFER g_race_result_time_text_buffer


static __inline double FtScaleRaceTimeToMinutes(double elapsed_seconds)
{
    return elapsed_seconds * 0.016666666666666666;
}

/* update race hud and car viewport effects. */
/*
 * Race HUD and car viewport effect update.
 *
 * Probable original compilation unit: Simulation - 0x004408E0-0x00440DB0
 * Compiler profile: MSVC 4.2 /O2 /G5
 */



#define FT_VIEW_PARTICIPANT_STRIDE 76
#define FT_VIEW_CAR_AUXILIARY_STRIDE 200
#define FT_VIEW_CAR_STATE_STRIDE 0x484c
#define FT_VIEW_CAR_MOTION_STRIDE 464

#define FT_VIEW_RACE_PARTICIPANT(index_) \
    ((FtRaceParticipant40960 *)(void *)(g_race_participant_base + \
        (long)(index_) * FT_VIEW_PARTICIPANT_STRIDE))
#define FT_VIEW_CAR_AUXILIARY(index_) \
    ((FtCarAuxiliaryState40960 *)(void *)(g_car_auxiliary_state_base + \
        (long)(index_) * FT_VIEW_CAR_AUXILIARY_STRIDE))
#define FT_VIEW_CAR_STATE(index_) \
    ((FtCarState40960 *)(void *)(g_car_state_base + \
        (long)(index_) * FT_VIEW_CAR_STATE_STRIDE))
#define FT_VIEW_CAR_MOTION(index_) \
    ((FtCarMotion40960 *)(void *)(g_car_motion_base + \
        (long)(index_) * FT_VIEW_CAR_MOTION_STRIDE))
#define FT_VIEW_ACTIVE_RACE_RENDER_CONFIGURATION \
    ((FtRaceRenderConfiguration40960 *)(void *)g_sim_active_race_render_configuration)
#define FT_VIEW_RENDER_WORLD_STATE \
    ((FtSoftwareRenderState40960 *)(void *)&g_software_render_parameters.world_record_pool_base)
#define FT_VIEW_RENDER_COMMAND_PAYLOAD \
    ((FtRenderCommandPayload40960 *)(void *)g_render_command_write_cursor)
#define FT_VIEW_FONT_HANDLE(index_) \
    (*((long *)&(*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x68)) + (index_)))


/* Origine : 0x004408E0 FormatRaceTime. */
char *ft_app_format_race_time(double elapsed_seconds)
{
    int32_t minutes;
    int32_t whole_seconds;
    int32_t seconds_in_minute;
    int32_t centiseconds;

    minutes = (int32_t)FtScaleRaceTimeToMinutes(elapsed_seconds);
    if (minutes > 99) {
        minutes = 99;
    }

    whole_seconds = (int32_t)elapsed_seconds;
    seconds_in_minute = whole_seconds - minutes * 60;
    centiseconds = (int32_t)(
        (elapsed_seconds - (double)whole_seconds) *
        100.0);

    sprintf(
        FT_TIME_RACE_TIME_TEXT_BUFFER,
        "%.2d:%.2d:%.2d",
        minutes,
        seconds_in_minute,
        centiseconds);
    return FT_TIME_RACE_TIME_TEXT_BUFFER;
}

/* Origine : 0x00440960 UpdateRaceHudAndCarViewportEffects. */
/*
 * Updates one car indexed HUD/viewport effect and submits the related renderer commands.
 *
 * Parameters:
 *   car_index: first argument, race participant and car slot index.
 *   unused_context: second slot is not read by the original routine.
 * Returns: nothing.
 */
void ft_app_update_race_hud_and_car_viewport_effects(long car_index, void *unused_context)
{
    long auxiliary_offset;
    /* Byte offset into participant storage, recaptured after callbacks. */
    long participant_offset;
    FtCarAuxiliaryState40960 *auxiliary;
    FtRaceRenderConfiguration40960 *text_view_state;
    FtRaceRenderConfiguration40960 *view_state;
    FtRaceParticipant40960 *participant;
    FtCarState40960 *car_state;
    FtCarMotion40960 *car_motion;
    FtSoftwareRenderState40960 *render_state;
    long participant_x;
    long participant_y;
    /* Three-word renderer position; this caller only writes X and Y. */
    long point[3];
    /* A/B/D have dedicated homes; C reuses the finished integer scratch. */
    long projected_a;
    long projected_b;
    long projected_c;
    long projected_d;
    long projected_e;
    long text_x;
    long motion_value;
    char text_buffer[12];
    double scaled_angle;
    double radius_a;
    double radius_b;
    double angle_a;
    double angle_b;
    double center_x;
    double center_y;
    double *angle_value;
    double jitter;

    (void)unused_context;

    auxiliary_offset = car_index * FT_VIEW_CAR_AUXILIARY_STRIDE;
    auxiliary = (FtCarAuxiliaryState40960 *)(g_car_auxiliary_state_base + auxiliary_offset);
    if (auxiliary->field_38 != 0.0 && g_game_paused != 1) {
        if ((double)ft_math_draw_random_unit() >= 0.5) {
            auxiliary = (FtCarAuxiliaryState40960 *)(void *)
                (g_car_auxiliary_state_base + auxiliary_offset);
            jitter = auxiliary->field_38 * 0.04;
            participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
            participant = (FtRaceParticipant40960 *)(void *)
                (g_race_participant_base + participant_offset);
            participant_x = (long)((double)participant->field_34 +
                jitter);
            participant_y = (long)((double)participant->field_38 +
                jitter);
        } else {
            auxiliary = (FtCarAuxiliaryState40960 *)(void *)
                (g_car_auxiliary_state_base + auxiliary_offset);
            jitter = auxiliary->field_38 * (-0.04);
            participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
            participant = (FtRaceParticipant40960 *)(void *)
                (g_race_participant_base + participant_offset);
            participant_x = (long)((double)participant->field_34 +
                jitter);
            participant_y = (long)((double)participant->field_38 +
                jitter);
        }
    } else {
        participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
        participant = (FtRaceParticipant40960 *)(void *)
            (g_race_participant_base + participant_offset);
        participant_x = participant->field_34;
        participant_y = participant->field_38;
    }

    view_state = (*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780);
    point[0] = (view_state->field_14 + participant_x) << 8;
    point[1] = ((*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780)->field_18 + participant_y) << 8;
    ft_render_software_renderer_dispatch1c(
        *(long *)(void *)&g_FtObservedAbsoluteData_005285E0[12],
        point,
        0);

    /* Reuse the finished auxiliary offset; materialize the car byte stride. */
    auxiliary_offset = car_index * FT_VIEW_CAR_STATE_STRIDE;
    car_state = (FtCarState40960 *)(void *)(g_car_state_base + auxiliary_offset);
    car_state->field_290 = car_state->field_290 +
        (car_state->field_288 * 2.7 - car_state->field_290) *
            0.25;
    car_state = (FtCarState40960 *)(void *)(g_car_state_base + auxiliary_offset);
    angle_value = &car_state->field_290;
    if (*angle_value > 270.0) {
        /* Original stores the exact clamped double as two immediate words. */
        ((unsigned long *)angle_value)[0] = 0;
        ((unsigned long *)angle_value)[1] = 0x4070e000UL;
    }
    car_state = (FtCarState40960 *)(void *)(g_car_state_base + auxiliary_offset);
    angle_value = &car_state->field_290;

    view_state = (*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780);
    scaled_angle = (*angle_value + 180.0) *
        0.017453292519943334;
    radius_a = (double)view_state->field_2c;
    /* Keep the centers unrounded for all three coordinate pairs. */
    center_x = (double)(view_state->field_24 + participant_x);
    projected_a = (long)(cos(scaled_angle) * radius_a + center_x);
    center_y = (double)((*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780)->field_28 + participant_y);
    projected_b = (long)(sin(scaled_angle) * radius_a + center_y);

    angle_a = (*angle_value + 90.0) *
        0.017453292519943334;
    radius_b = (double)(*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780)->field_30;
    projected_c = (long)(cos(angle_a) * radius_b + center_x);
    projected_d = (long)(sin(angle_a) * radius_b + center_y);

    /* The final pair uses radius A again, not the second pair's radius B. */
    angle_b = *angle_value * 0.017453292519943334;
    projected_e = (long)(cos(angle_b) * radius_a + center_x);
    text_x = (long)(sin(angle_b) * radius_a + center_y);

    render_state = FT_VIEW_RENDER_WORLD_STATE;
    /* The offset and motion scratch are free here: keep both state inputs. */
    auxiliary_offset = g_world_record_pool_base;
    motion_value = g_FtRendererStateByOffset568C34;
    g_software_render_parameters.world_record_pool_base = auxiliary_offset;
    render_state->field_0c = motion_value;
    /* One framebuffer snapshot feeds both adjacent fields in the original. */
    render_state->field_08 = render_state->field_04 = g_frame_buffer;
    participant = (FtRaceParticipant40960 *)(void *)(g_race_participant_base + participant_offset);
    render_state->field_10 = participant->field_2c;
    render_state->field_14 = participant->field_30;
    render_state->field_18 = participant->field_34 - 1;
    /* Capture the record before the bottom-edge load; reload for word 1. */
    motion_value = g_world_record_pool_base;
    render_state->field_1c = participant->field_38 - 1;

    *(FtAddress32 *)(void *)motion_value = g_render_command_write_cursor;
    *(long *)(void *)(g_world_record_pool_base + 4) = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_00 = 15;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_04 = projected_a << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_08 = projected_b << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_0c = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_10 = projected_c << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_14 = projected_d << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_18 = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_1c = projected_e << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_20 = text_x << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_24 = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_28 = 196;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->field_2c = 0;
    ft_app_process_software_render_command_stream(render_state);

    view_state = (*(FtRaceRenderConfiguration40960 **)(void *)g_FtObservedAbsoluteData_00553780);
    point[0] = (view_state->field_1c + participant_x) << 8;
    point[1] = (view_state->field_20 + participant_y) << 8;
    ft_render_software_renderer_dispatch1c(
        *(long *)(void *)&g_FtObservedAbsoluteData_005285E0[16],
        point,
        0);

    car_motion = FT_VIEW_CAR_MOTION(car_index);
    motion_value = (long)(car_motion->field_098 * 3.6);
    motion_value = abs(motion_value);
    sprintf(text_buffer, "%.3d", motion_value);

    participant = (FtRaceParticipant40960 *)(void *)(g_race_participant_base + participant_offset);
    view_state = (FtRaceRenderConfiguration40960 *)(void *)g_sim_active_race_render_configuration;
    text_view_state = view_state;
    participant_y = participant->field_38;
    ft_render_lft_text(
        text_buffer,
        FT_VIEW_FONT_HANDLE(g_race_render_configuration_index),
        text_view_state->field_18 + participant->field_34,
        view_state->field_1c + participant_y);
}
