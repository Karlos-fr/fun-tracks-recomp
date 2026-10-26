/* Physically isolated original code (0x00441480, between other files), so a
 * separate original source file; it has no constant. */
#include "game/renderer/upload_level_palette_and_sync_render_state.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/empty_render_submission.h"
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

/* Origine : 0x00441480 UploadLevelPaletteAndSyncRenderState. */
/* Upload the level palette and synchronize renderer pointers.
 * Parameters: none. Returns: nothing. */
void ft_gfx_upload_level_palette_and_sync_render_state(void)
{
    (void)ft_render_upload_graphics_palette(g_level_color_file_buffer + 8u);
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.command_list = g_world_record_pool_base;
}
