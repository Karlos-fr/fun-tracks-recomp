/*
 * Input counter and rate A reset on code 6 (0x00404590-0x004045BA).
 *
 * Original file proven by its constant pool, 0x00479178 (0.01): the next file
 * keeps its own copy of 0.01 at 0x00479180.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "game/application/record_bank_storage.h"
#include "game/data/absolute_symbols.h"
#include "game/input/set_input_counter_and_rate_a_on_code6.h"
#include "game/application/game_lifecycle_graphics.h"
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

/* Double view of input rate A (low dword symbol at 0x004BE8C0). */

/* Origine : 0x00404590 SetInputCounterAndRateAOnCode6. */
void ft_sys_set_input_counter_and_rate_a_on_code6(int32_t unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        ft_app_set_menu_input_lock_time(0x320);
        g_menu_quit_fade_time = 0.01;
    }
}
