#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_update_frame_and_race_timers (0x00420D00-0x00420E90). Original file: pool
 * 0x004799F8-0x00479A1F; ft_app_process_race_frame_input_and_state repeats -1 (0x004799F8
 * here, 0x00479A20 there). The routines without constants after it stay with
 * it (no evidence either way).
 */
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/race_participant.h"
#include "game/simulation/update_active_car_input_and_audio.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/application_main_window.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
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
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"
#define FT_RACE_CONTROL_TIME g_race_start_countdown_time
#define FT_RACE_TRIGGER_FLAG g_race_is_single_view
#define FT_RACE_MODE g_race_is_two_players
#define FT_RACE_FRAME_COUNTER g_race_frame_counter
#define FT_RACE_TIMING_STATE g_race_timing_state
#define FT_DISTANCE_GATE_VALUE g_dynamic_world_object_distance_gate_value
#define FT_SIMULATION_THRESHOLD_REACHED g_app_simulation_threshold_reached
#define FT_SIMULATION_FRAME_DELTA g_app_simulation_frame_delta
#define FT_RACE_STATE_COUNTER g_race_is_results_retry_taken
#define FT_RACE_TIMING_CARS \
    ((FtSimCar *)(uintptr_t)g_car_state_base)

/* Origine : 0x00420D00 UpdateFrameAndRaceTimers. */
void ft_app_update_frame_and_race_timers(void)
{
    if (FT_RACE_CONTROL_TIME > (-1.0)) {
        FT_RACE_CONTROL_TIME =
            (double)(g_application_clock_milliseconds -
                g_race_clock_baseline_milliseconds) *
            0.036;

        if (FT_RACE_CONTROL_TIME >= 200.0 ||
            FT_RACE_TIMING_STATE == 1) {
            if (FT_RACE_CONTROL_TIME < 200.0) {
                g_race_clock_baseline_milliseconds = (int32_t)(
                    -(5555.555555555556 -
                        (double)g_application_clock_milliseconds));
            } else {
                ft_app_compute_frame_delta();
                ft_app_reset_race_timing_state();
            }

            FT_RACE_CONTROL_TIME = -1.0;
            FT_RACE_TIMING_STATE = 2;
            FT_RACE_TIMING_CARS[0].network_event = 10;
        }
    }

    ++FT_RACE_FRAME_COUNTER;
    ft_app_update_eligible_car_race_times();

    if (FT_RACE_MODE == 1 &&
        FT_RACE_TIMING_CARS[0].has_finished == 1 &&
        FT_RACE_TIMING_CARS[1].has_finished == 1 &&
        FT_RACE_TRIGGER_FLAG == 0 &&
        /* A literal preserves the original FLD value / FCOMP threshold order. */
        FT_DISTANCE_GATE_VALUE >= 120.0) {
        FT_RACE_TRIGGER_FLAG = 1;
        ft_gfx_configure_race_graphics_mode();
    }

    if (FT_RACE_STATE_COUNTER > 0) {
        FT_RACE_STATE_COUNTER = (int32_t)(
            (double)FT_RACE_STATE_COUNTER + FT_SIMULATION_FRAME_DELTA);
        if (FT_RACE_STATE_COUNTER > 20) {
            FT_SIMULATION_THRESHOLD_REACHED = 1;
        }
    }
}
#undef FT_RACE_CONTROL_TIME
#undef FT_RACE_TRIGGER_FLAG
#undef FT_RACE_MODE
#undef FT_RACE_FRAME_COUNTER
#undef FT_RACE_TIMING_STATE
#undef FT_DISTANCE_GATE_VALUE
#undef FT_SIMULATION_THRESHOLD_REACHED
#undef FT_SIMULATION_FRAME_DELTA
#undef FT_RACE_STATE_COUNTER
#undef FT_RACE_TIMING_CARS
#define FT_GAME_PAUSED g_game_paused
#define FT_ACTIVE_RACE_PARTICIPANT_INDEX g_app_active_race_participant_index
#define FT_RACE_PARTICIPANT_BASE g_race_participant_base

/* Origine : 0x00420E50 UpdateActiveParticipantControls. */
void ft_app_update_active_participant_controls(void)
{
    FtRaceParticipant *participants;
    int32_t control_mode;

    if (FT_GAME_PAUSED == 0) {
        participants = (FtRaceParticipant *)(uintptr_t)
            FT_RACE_PARTICIPANT_BASE;
        control_mode =
            participants[FT_ACTIVE_RACE_PARTICIPANT_INDEX].input_device;
        if (control_mode > 0) {
            ft_sim_update_active_car_input_and_audio();
        }
        ft_app_process_active_car_keyboard_controls();
    } else {
        ft_sim_update_active_car_simulation(0, 0, 0, 0);
    }
}
#undef FT_GAME_PAUSED
#undef FT_ACTIVE_RACE_PARTICIPANT_INDEX
#undef FT_RACE_PARTICIPANT_BASE

/* Origine : 0x00563D80 g_FtSimulationFrameDelta. */
double g_app_simulation_frame_delta;

/* Origine : 0x005285C0 g_FtActiveRaceParticipantIndex. */
int32_t g_app_active_race_participant_index;

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"
