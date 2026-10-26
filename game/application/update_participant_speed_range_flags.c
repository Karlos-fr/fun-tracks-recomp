#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_update_participant_speed_range_flags (0x00434580). Separate original file: it
 * lies between two dynamic world files (0x00434380 and 0x00434840, which
 * repeat 120); no constant.
 */
#include "game/application/update_participant_speed_range_flags.h"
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
#define FT_CAR_STATE ((FtSimCar *)(uintptr_t)FT_CAR_STATE_BASE)

/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"
#define FT_SPEED_RULE_MODE g_race_speed_range_rule_mode
#define FT_PARTICIPANT_0_RANGE_FLAG g_sim_participant0_speed_range_flag
#define FT_PARTICIPANT_1_RANGE_FLAG g_sim_participant1_speed_range_flag
#define FT_ACTIVE_PARTICIPANT g_app_active_race_participant_index
#define FT_SELECTED_TRACK g_app_selected_track_index
#define FT_RACE_MODE g_race_is_two_players
#define FT_CAR_STATE_BASE g_car_state_base

static __inline void set_active_participant_speed_range_flag(int32_t value)
{
    if (FT_ACTIVE_PARTICIPANT == 0) {
        FT_PARTICIPANT_0_RANGE_FLAG = value;
    } else if (FT_ACTIVE_PARTICIPANT == 1 && FT_RACE_MODE == 1) {
        FT_PARTICIPANT_1_RANGE_FLAG = value;
    }
}

/* Origine : 0x00434580 UpdateParticipantSpeedRangeFlags. */
void ft_app_update_participant_speed_range_flags(void)
{
    int32_t race_value;

    /* W12 PHASE: signed range rule for track zero. */
    if (FT_SPEED_RULE_MODE == 1 && FT_SELECTED_TRACK == 0) {
        race_value = FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment;
        if (race_value > 45 && race_value < 120) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 1 && FT_SELECTED_TRACK == 0) {
        race_value = FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment;
        if (race_value <= 45 || race_value >= 120) {
            set_active_participant_speed_range_flag(0);
        }
    }

    /* W12 PHASE: narrow absolute range rule for track one. */
    if (FT_SPEED_RULE_MODE == 3 && FT_SELECTED_TRACK == 1) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value > 0 && race_value < 30) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 3 && FT_SELECTED_TRACK == 1) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value <= 0 || race_value >= 30) {
            set_active_participant_speed_range_flag(0);
        }
    }

    /* W12 PHASE: broad absolute range rule for track four. */
    if (FT_SPEED_RULE_MODE == 2 && FT_SELECTED_TRACK == 4) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value > 28 && race_value < 100) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 2 && FT_SELECTED_TRACK == 4) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value <= 28 || race_value >= 100) {
            set_active_participant_speed_range_flag(0);
        }
    }
}
#undef FT_CAR_STATE
