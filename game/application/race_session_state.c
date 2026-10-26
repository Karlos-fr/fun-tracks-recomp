/* Race session state reset, special level meshes and the 800x405 band lookup (0x0041FE50-0x0042022F). Original file proven by its constant pool 0x00479998-0x004799AF: -1.0, then 0.0 and 0.0f, second copies after those of ft_app_reset_race_timing_state and ft_app_initialize_game_audio_assets (0x00479988, 0x00479990). */
#include "game/application/race_session_state.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/multiplayer_notifications.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/byte_band_lookup.h"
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
#include "game/ui/confirmation_prompt_overlay.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

/* Macros shared with the file this one was split from. */
#define FT_LEVEL_MESH_DATA g_level_mesh_data
#define FT_PLACEMENT_MESH_RECORD_TABLE g_sim_level_placements

/* Origine : 0x0041FE50 InitializeRaceSessionState. */
/*
 * Clears race-session state, allocates the ghost frame buffer for ghost mode,
 * initializes per-participant counters, and publishes two result flags derived
 * from the current race participant configuration.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_race_session_state(void)
{
    int32_t zero;
    int32_t missing_value;
    int32_t active_car_count;
    int32_t race_mode;
    unsigned char *allocation;
    int32_t *limit_cursor;
    int32_t *clear_cursor;

    missing_value = -1;
    g_race_result_row_count = 0;
    g_race_revealed_result_rows = 0;
    g_race_results_screen_step = 0;
    g_app_simulation_threshold_reached = 0;
    g_dynamic_world_object_distance_gate_value = -1.0;

    /* This cursor view keeps the track read after both range stores in MSVC 4.2. */
    clear_cursor = (int32_t *)&g_race_finish_banner_timers[0];
    clear_cursor[0] = missing_value;
    clear_cursor[1] = missing_value;

    g_ghost_frame_time = 0.0;
    g_race_next_track_index = g_app_selected_track_index;
    g_race_hud_sequence_state = 0;
    g_race_is_lightning_flash = 0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_car_update_accumulator = 0.0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_simulation_step_accumulator = 0.0;
    g_race_unused_after_reveal_width = 0;
    g_app_observed_car_index = 0;
    g_race_frame_counter = 0;
    g_game_paused = 0;
    g_race_pause_menu_selection = 0;
    g_race_is_single_view = 0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_results_panel_angle_rad = 0.0;
    g_app_pending_multiplayer_event_code = 0;
    g_race_render_configuration_index_table[24] = 0;
    g_race_is_second_half_step = 0;
    g_race_retry_or_quit_choice = 0;
    g_race_is_results_retry_taken = 0;
    g_race_pause_restart_ticks = 0;
    g_race_presentation_pulse = 0.0f;
    g_ui_confirmation_prompt_mode = 0;
    g_race_hud_slot_triggered[0] = 0;
    g_race_hud_slot_triggered[1] = 0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_animated_object_step_accumulator = 0.0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_animated_object_clock = 0.0;
    g_race_timing_state = 0;
    g_race_unread_reset_value = missing_value;
    g_race_end_fade_countdown = 100;
    g_race_is_score_table_visible = 1;

    if (g_race_game_mode == 0 &&
        g_settings_race.track_index == 0 &&
        g_sim_active_car_count > 0) {
        clear_cursor = (int32_t *)&g_race_track_scores[0];
        /* A word-count loop emits REP STOSD without byte-count shifts. */
        for (active_car_count = g_sim_active_car_count;
             active_car_count > 0;
             --active_car_count) {
            *clear_cursor++ = 0;
        }
    }

    memset(g_participant_quit_handled, 0, 8u * sizeof(int32_t));

    clear_cursor = ((int32_t *)g_race_is_best_time_recorded);
    memset(clear_cursor, 0, 8u * sizeof(int32_t));

    zero = 0;
    active_car_count = g_sim_active_car_count;
    race_mode = g_race_game_mode;
    g_race_network_sync_car_index = zero;
    g_sim_remaining_participant_count = active_car_count;

    if (race_mode == 2) {
        g_ghost_recording_buffer_full = zero;
        g_ghost_frame_cursor = zero;
        allocation = (unsigned char *)ft_platform_allocate_from_memory_arena(
            g_race_memory_arena,
            302400u);
        g_ghost_frame_buffer = allocation;
        g_game_arena_allocated_byte_count += 302400u;
        if (g_ghost_frame_buffer == 0) {
            ft_app_fatal_out_of_memory();
        }
    }

    if (g_race_game_mode != 3) {
        g_race_result_reveal_row = 0;
        g_race_result_reveal_width = 0;
    } else {
        g_race_result_reveal_width = 0;
        g_race_result_reveal_row = g_sim_active_car_count - 1;
    }

    limit_cursor = (int32_t *)(void *)g_race_hud_slot_timers;
    do {
        limit_cursor[0] = 100;
        ++limit_cursor;
        limit_cursor[9] = 100;
    } while (limit_cursor < ((int32_t *)(void *)(g_race_hud_slot_timers + 40)));

    /* Form the field addresses before converting them to pointers: MSVC 4.2
     * then reloads the participant base for the second record, as in the ASM. */
    if (*(int32_t *)(((uint8_t *)g_race_participant_base) + 8) == 1 ||
        *(int32_t *)(((uint8_t *)g_race_participant_base) + 8) == 3) {
        if (*(int32_t *)(((uint8_t *)g_race_participant_base) + 84) == 1 ||
            *(int32_t *)(((uint8_t *)g_race_participant_base) + 84) == 3) {
            g_joystick_devices.joysticks[0].is_enabled = 1;
            g_joystick_devices.joysticks[1].is_enabled = 1;
            return;
        }
    }

    g_joystick_devices.joysticks[0].is_enabled = 1;
    g_joystick_devices.joysticks[1].is_enabled = 0;
}

/* Origine : 0x00420080 RebuildSpecialLevelMeshRecords. */
void ft_app_rebuild_special_level_mesh_records(void)
{
    int32_t record_index;
    FtSimPlacementTable *placements;
    uint32_t *level_mesh_data;

    ft_app_release_nested_allocation_record_table();
    placements = (FtSimPlacementTable *)(uintptr_t)FT_PLACEMENT_MESH_RECORD_TABLE;
    for (record_index = 0; record_index < placements->count; ++record_index) {
        /* Genre 250 : maillage spécial du niveau, reconstruit à chaque course. */
        if (placements->records[record_index].kind == 250) {
            level_mesh_data = (uint32_t *)FT_LEVEL_MESH_DATA;
            ft_app_build_nested_allocation_record_from_level_mesh(
                &level_mesh_data[placements->records[record_index].mesh_index],
                0);
        }
    }
}
#define FT_BYTE_BAND_LOOKUP_BASE g_gfx_byte_band_lookup_base
#define FT_BYTE_BAND_LOOKUP_ARENA_INDEX g_gfx_byte_band_lookup_arena_index

/* Origine : 0x004200D0 Initialize800x405ByteBandLookup. */
void ft_app_initialize_800x405_byte_band_lookup(void)
{
    int32_t row_offset;
    int32_t row;
    int32_t end;
    int32_t column;
    int32_t index;
    uint8_t *lookup;

    FT_BYTE_BAND_LOOKUP_BASE = (uint8_t *)ft_platform_allocate_from_memory_arena(
        FT_BYTE_BAND_LOOKUP_ARENA_INDEX,
        0x4F1A0u);

    index = 0;
    do {
        lookup = FT_BYTE_BAND_LOOKUP_BASE;
        lookup[index] = 20;
        ++index;
    } while (index < 0x4F1A0);

    row = 0;
    row_offset = 0;
    do {
        column = 400 - row;
        end = row + 400;
        while (column < end) {
            if (column >= 0 && column < 800) {
                /* Form the column address first: MSVC 4.2 then adds the row
                 * offset with the original ADD and SIB register choices. */
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 5;
            }
            ++column;
        }

        column = 401 - row;
        end = row + 399;
        while (column < end) {
            if (column >= 0 && column < 800) {
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 4;
            }
            ++column;
        }

        column = 402 - row;
        end = row + 398;
        while (column < end) {
            if (column >= 0 && column < 800) {
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 3;
            }
            ++column;
        }

        column = 403 - row;
        end = row + 397;
        while (column < end) {
            if (column >= 0 && column < 800) {
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 2;
            }
            ++column;
        }

        column = 404 - row;
        end = row + 396;
        while (column < end) {
            if (column >= 0 && column < 800) {
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 1;
            }
            ++column;
        }

        column = 405 - row;
        end = row + 395;
        while (column < end) {
            if (column >= 0 && column < 800) {
                lookup = (uint8_t *)(FT_BYTE_BAND_LOOKUP_BASE + column);
                lookup[row_offset] = 0;
            }
            ++column;
        }

        row_offset += 800;
        ++row;
    } while (row_offset < 0x4F1A0);
}
