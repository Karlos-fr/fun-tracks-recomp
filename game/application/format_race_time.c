/* ft_app_format_race_time and ft_app_update_race_hud_and_car_viewport_effects
 * (0x004408E0-0x00440DAD). Original file: pool 0x0047A950-0x0047A9B7, no value
 * repeated between the two; the file ends before race_session (0x00440DB0).
 */
#include "game/application/format_race_time.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/race_time_format.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/empty_render_submission.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* race time format. */
#define FT_TIME_RACE_TIME_TEXT_BUFFER g_race_time_text_buffer



static __inline double scale_race_time_to_minutes(double elapsed_seconds)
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



#define FT_VIEW_CAR_AUXILIARY_STRIDE 200
#define FT_VIEW_CAR_STATE_STRIDE 0x484c
#define FT_VIEW_CAR_MOTION_STRIDE 464

#define FT_VIEW_CAR_MOTION(index_) \
    ((FtRaceCarSpeedView *)(void *)(((uint8_t *)g_car_motion_base) + \
        (int32_t)(index_) * FT_VIEW_CAR_MOTION_STRIDE))
#define FT_VIEW_RENDER_WORLD_STATE (&g_software_render_parameters)
#define FT_VIEW_RENDER_COMMAND_PAYLOAD \
    ((FtRaceNeedleCommand *)(void *)g_render_command_write_cursor)
#define FT_VIEW_FONT_HANDLE(index_) \
    (g_race_font_handles.speed[(index_)])


/* Origine : 0x004408E0 FormatRaceTime. */
char *ft_app_format_race_time(double elapsed_seconds)
{
    int32_t minutes;
    int32_t whole_seconds;
    int32_t seconds_in_minute;
    int32_t centiseconds;

    minutes = (int32_t)scale_race_time_to_minutes(elapsed_seconds);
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
void ft_app_update_race_hud_and_car_viewport_effects(int32_t car_index, void *unused_context)
{
    int32_t auxiliary_offset;
    /* Byte offset into participant storage, recaptured after callbacks. */
    int32_t participant_offset;
    FtRaceCarShakeView *auxiliary;
    FtRaceSpeedTextLayout *text_view_state;
    const FtRaceSpeedGaugeLayout *view_state;
    FtRaceParticipant *participant;
    FtRaceCarGaugeView *car_state;
    FtRaceCarSpeedView *car_motion;
    FtSoftwareRenderParameters *render_state;
    int32_t participant_x;
    int32_t participant_y;
    /* Three-word renderer position; this caller only writes X and Y. */
    int32_t point[3];
    /* A/B/D have dedicated homes; C reuses the finished integer scratch. */
    int32_t projected_a;
    int32_t projected_b;
    int32_t projected_c;
    int32_t projected_d;
    int32_t projected_e;
    int32_t text_x;
    int32_t motion_value;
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
    auxiliary = (FtRaceCarShakeView *)(((uint8_t *)g_sim_car_camera_base) + auxiliary_offset);
    if (auxiliary->shake_amount != 0.0 && g_game_paused != 1) {
        if ((double)ft_math_draw_random_unit() >= 0.5) {
            auxiliary = (FtRaceCarShakeView *)(void *)
                (((uint8_t *)g_sim_car_camera_base) + auxiliary_offset);
            jitter = auxiliary->shake_amount * 0.04;
            participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
            participant = (FtRaceParticipant *)(void *)
                (((uint8_t *)g_race_participant_base) + participant_offset);
            participant_x = (int32_t)((double)participant->view_right +
                jitter);
            participant_y = (int32_t)((double)participant->view_bottom +
                jitter);
        } else {
            auxiliary = (FtRaceCarShakeView *)(void *)
                (((uint8_t *)g_sim_car_camera_base) + auxiliary_offset);
            jitter = auxiliary->shake_amount * (-0.04);
            participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
            participant = (FtRaceParticipant *)(void *)
                (((uint8_t *)g_race_participant_base) + participant_offset);
            participant_x = (int32_t)((double)participant->view_right +
                jitter);
            participant_y = (int32_t)((double)participant->view_bottom +
                jitter);
        }
    } else {
        participant_offset = ((car_index + car_index * 8) * 2 + car_index) * 4;
        participant = (FtRaceParticipant *)(void *)
            (((uint8_t *)g_race_participant_base) + participant_offset);
        participant_x = participant->view_right;
        participant_y = participant->view_bottom;
    }

    view_state = ((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration);
    point[0] = (view_state->dial_x + participant_x) << 8;
    point[1] = (((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration)->dial_y + participant_y) << 8;
    ft_render_draw_software_resource(
        g_race_resource_handles[3],
        point,
        0);

    /* Reuse the finished auxiliary offset; materialize the car byte stride. */
    auxiliary_offset = car_index * FT_VIEW_CAR_STATE_STRIDE;
    car_state = (FtRaceCarGaugeView *)(void *)(((uint8_t *)g_car_state_base) + auxiliary_offset);
    car_state->needle_angle_deg = car_state->needle_angle_deg +
        (car_state->gauge_target * 2.7 - car_state->needle_angle_deg) *
            0.25;
    car_state = (FtRaceCarGaugeView *)(void *)(((uint8_t *)g_car_state_base) + auxiliary_offset);
    angle_value = &car_state->needle_angle_deg;
    if (*angle_value > 270.0) {
        /* L'original écrit 270.0 en deux mots immédiats. */
        *angle_value = 270.0;
    }
    car_state = (FtRaceCarGaugeView *)(void *)(((uint8_t *)g_car_state_base) + auxiliary_offset);
    angle_value = &car_state->needle_angle_deg;

    view_state = ((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration);
    scaled_angle = (*angle_value + 180.0) *
        0.017453292519943334;
    radius_a = (double)view_state->needle_length;
    /* Keep the centers unrounded for all three coordinate pairs. */
    center_x = (double)(view_state->needle_center_x + participant_x);
    projected_a = (int32_t)(cos(scaled_angle) * radius_a + center_x);
    center_y = (double)(((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration)->needle_center_y + participant_y);
    projected_b = (int32_t)(sin(scaled_angle) * radius_a + center_y);

    angle_a = (*angle_value + 90.0) *
        0.017453292519943334;
    radius_b = (double)(((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration))->needle_half_width;
    projected_c = (int32_t)(cos(angle_a) * radius_b + center_x);
    projected_d = (int32_t)(sin(angle_a) * radius_b + center_y);

    /* The final pair uses radius A again, not the second pair's radius B. */
    angle_b = *angle_value * 0.017453292519943334;
    projected_e = (int32_t)(cos(angle_b) * radius_a + center_x);
    text_x = (int32_t)(sin(angle_b) * radius_a + center_y);

    render_state = FT_VIEW_RENDER_WORLD_STATE;
    g_software_render_parameters.command_list = g_world_record_pool_base;
    render_state->level_shadow_data = g_race_color_blend_table;
    /* One framebuffer snapshot feeds both adjacent fields in the original. */
    render_state->workspace_b = render_state->workspace_a = g_frame_buffer;
    participant = (FtRaceParticipant *)(void *)(((uint8_t *)g_race_participant_base) + participant_offset);
    render_state->viewport_left = participant->view_left;
    render_state->viewport_top = participant->view_top;
    render_state->viewport_right = participant->view_right - 1;
    render_state->viewport_bottom = participant->view_bottom - 1;

    /* Une seule commande : l'aiguille. */
    g_world_record_pool_base[0] = g_render_command_write_cursor;
    g_world_record_pool_base[1] = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->opcode = 15;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->tip_x = projected_a << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->tip_y = projected_b << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->tip_z = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->side_x = projected_c << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->side_y = projected_d << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->side_z = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->base_x = projected_e << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->base_y = text_x << 8;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->base_z = 0;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->colour = 196;
    FT_VIEW_RENDER_COMMAND_PAYLOAD->parameter = 0;
    ft_app_process_software_render_command_stream(render_state);

    view_state = ((const FtRaceSpeedGaugeLayout *)g_race_hud_configuration);
    point[0] = (view_state->cap_x + participant_x) << 8;
    point[1] = (view_state->cap_y + participant_y) << 8;
    ft_render_draw_software_resource(
        g_race_resource_handles[4],
        point,
        0);

    car_motion = FT_VIEW_CAR_MOTION(car_index);
    motion_value = (int32_t)(car_motion->speed * 3.6);
    motion_value = abs(motion_value);
    sprintf(text_buffer, "%.3d", motion_value);

    participant = (FtRaceParticipant *)(void *)(((uint8_t *)g_race_participant_base) + participant_offset);
    text_view_state = (FtRaceSpeedTextLayout *)(void *)g_sim_active_race_render_configuration;
    participant_y = participant->view_bottom;
    ft_render_lft_text(
        text_buffer,
        FT_VIEW_FONT_HANDLE(g_race_render_configuration_index),
        text_view_state->speed_text_x + participant->view_right,
        text_view_state->speed_text_y + participant_y);
}
