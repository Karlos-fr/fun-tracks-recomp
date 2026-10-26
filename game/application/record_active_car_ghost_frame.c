#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_record_active_car_ghost_frame (0x00445D30). Separate original file between
 * car_simulation_runtime (0x004414B0-0x00445D2F) and race_render_runtime
 * (0x00445F40); pool 0x0047AD38-0x0047AD4F.
 */
#include "game/application/record_active_car_ghost_frame.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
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

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"

/* Lectures distinctes observees dans les branches et le calcul d etat ASM. */
#define FT_GHOST_CAR_RELOAD \
    ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_GHOST_FRAME_TIME g_ghost_frame_time
#define FT_RACE_PARTICIPANT_COUNT g_sim_track_segment_count
#define FT_GHOST_FRAME_CURSOR g_ghost_frame_cursor
#define FT_GHOST_BUFFER_FULL g_ghost_recording_buffer_full
#define FT_GHOST_FRAMES ((FtGhostCarFrame *)(uintptr_t)g_ghost_frame_buffer)
#define FT_GHOST_CAR ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_SIMULATION_THRESHOLD_REACHED g_app_simulation_threshold_reached

/* Origine : 0x00445D30 RecordActiveCarGhostFrame. */
void ft_app_record_active_car_ghost_frame(void)
{
    int32_t absolute_state;
    int32_t participant_quarter;
    int32_t simulation_threshold;
    int32_t state_product;
    int32_t state_value;

    simulation_threshold = FT_SIMULATION_THRESHOLD_REACHED;
    if (simulation_threshold == 1) {
        return;
    }
    if (FT_GHOST_FRAME_TIME < 0.0) {
        return;
    }

    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_x =
        (int16_t)(FT_GHOST_CAR[0].position_x - 25600.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_y =
        (int16_t)(FT_GHOST_CAR[0].is_recovering_fall == 0 ?
            FT_GHOST_CAR[0].position_y :
            FT_GHOST_CAR[0].position_y + 5000.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].position_z =
        (int16_t)(FT_GHOST_CAR[0].position_z - 25600.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_x =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].roll_rad) *
            1024.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_y =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].heading_rad) *
            1024.0);
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].angle_z =
        (int16_t)(ft_math_wrap_radians(FT_GHOST_CAR[0].pitch_rad) *
            1024.0);

    state_product = FT_GHOST_CAR[0].laps_completed;
    state_product *= FT_RACE_PARTICIPANT_COUNT + 10;
    absolute_state = abs(FT_GHOST_CAR_RELOAD[0].track_segment);
    state_value = absolute_state + state_product;
    participant_quarter = FT_RACE_PARTICIPANT_COUNT / 4;
    if (participant_quarter <= absolute_state) {
        if (FT_GHOST_CAR_RELOAD[0].lap_quarter == 0) {
            state_value = state_product;
        }
    }
    FT_GHOST_FRAMES[FT_GHOST_FRAME_CURSOR].state =
        (int16_t)state_value;

    ++FT_GHOST_FRAME_CURSOR;
    if (FT_GHOST_FRAME_CURSOR >= FT_GHOST_FRAME_COUNT) {
        FT_GHOST_FRAME_CURSOR = 0;
        FT_GHOST_BUFFER_FULL = 1;
    }
}
#undef FT_GHOST_CAR_RELOAD
