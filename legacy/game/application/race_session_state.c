/* Race session state reset, special level meshes and the 800x405 band lookup (0x0041FE50-0x0042022F). Original file proven by its constant pool 0x00479998-0x004799AF: -1.0, then 0.0 and 0.0f, second copies after those of ft_app_reset_race_timing_state and ft_app_initialize_game_audio_assets (0x00479988, 0x00479990). */
#include "application/race_session_state.h"
#include "reconstruction/global_data_links.h"
#include "settings/game_settings.h"

/* Macros shared with the file this one was split from. */
#define FT_LEVEL_MESH_DATA g_level_mesh_data
#define FT_PLACEMENT_MESH_RECORD_TABLE g_sim_animated_object_count_pointer
#define FT_DWORD_IN(block, offset) (*(long *)(void *)((block) + (offset)))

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
    long zero;
    long missing_value;
    long active_car_count;
    long race_mode;
    unsigned char *allocation;
    long *limit_cursor;
    long *clear_cursor;

    missing_value = -1;
    g_FtRaceParticipantProcessingCountByOffset553280 = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00553070, 0)) = 0;
    g_FtRaceSetupStateByOffset5530A8 = 0;
    g_app_simulation_threshold_reached = 0;
    g_dynamic_world_object_distance_gate_value = -1.0;

    /* This cursor view keeps the track read after both range stores in MSVC 4.2. */
    clear_cursor = (long *)g_FtObservedAbsoluteData_00527F40;
    clear_cursor[0] = missing_value;
    clear_cursor[1] = missing_value;

    g_ghost_frame_time = 0.0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_005A20E0, 0)) = g_app_selected_track_index;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00563C30, 8)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_005285C4, 12)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F948, 0)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9A0, 0)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F948, 4)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9A0, 4)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00563E08, 4)) = 0;
    g_app_observed_car_index = 0;
    g_race_frame_counter = 0;
    g_game_paused = 0;
    g_FtPauseMenuSelectionByOffset563C04 = 0;
    (FT_DWORD_IN(g_track_region_name, 24)) = 0;
    (FT_DWORD_IN(g_track_region_name, 40)) = 0;
    g_app_pending_multiplayer_event_code = 0;
    (FT_DWORD_IN(g_track_region_name, 44)) = 0;
    (FT_DWORD_IN((unsigned char *)g_race_render_configuration_index_table, 96)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_005531B8, 0)) = 0;
    g_race_retry_or_quit_choice = 0;
    g_FtRaceStateFlagByOffset563DA8 = 0;
    g_FtRaceStateFlagByOffset563DB4 = 0;
    (*(float *)(void *)(g_FtObservedAbsoluteData_00525E18 + 20)) = 0.0f;
    g_ui_confirmation_prompt_mode = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_005531C0, 0)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_005531C0, 4)) = 0;
    /* Les deux mots du double sont mis à zéro un par un dans l'original. */
    g_race_animated_object_step_accumulator = 0.0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 4)) = 0;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 8)) = 0;
    g_race_timing_state = 0;
    g_race_unread_reset_value = missing_value;
    (FT_DWORD_IN(g_track_region_name, 12)) = 100;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F974, 4)) = 1;

    if (g_FtCdTrackSelectionByOffset527F6C == 0 &&
        g_settings_race.track_index == 0 &&
        g_sim_active_car_count > 0) {
        clear_cursor = (long *)g_FtObservedAbsoluteData_00563D00;
        /* A word-count loop emits REP STOSD without byte-count shifts. */
        for (active_car_count = g_sim_active_car_count;
             active_car_count > 0;
             --active_car_count) {
            *clear_cursor++ = 0;
        }
    }

    memset(g_participant_quit_handled, 0, 8u * sizeof(long));

    clear_cursor = ((long *)g_PerCarRecordProcessed);
    memset(clear_cursor, 0, 8u * sizeof(long));

    zero = 0;
    active_car_count = g_sim_active_car_count;
    race_mode = g_FtCdTrackSelectionByOffset527F6C;
    (FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 0)) = zero;
    g_FtRemainingRaceParticipantCountByOffset527F24 = active_car_count;

    if (race_mode == 2) {
        g_ghost_recording_buffer_full = zero;
        (*(long *)(g_track_region_name + 0x14)) = zero;
        allocation = (unsigned char *)ft_platform_allocate_from_memory_arena(
            g_FtMainMemoryArenaByOffset55307C,
            302400u);
        /* Preserve the 32-bit address view of the existing buffer global. */
        g_ghost_frame_buffer = (FtAddress32)allocation;
        g_FtArenaAllocatedByteCountByOffset494960 += 302400u;
        if (g_ghost_frame_buffer == (FtAddress32)zero) {
            ft_app_fatal_out_of_memory();
        }
    }

    if (g_FtCdTrackSelectionByOffset527F6C != 3) {
        (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9D0, 0)) = 0;
        (FT_DWORD_IN(g_FtObservedAbsoluteData_00563E08, 0)) = 0;
    } else {
        (FT_DWORD_IN(g_FtObservedAbsoluteData_00563E08, 0)) = 0;
        (FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9D0, 0)) = g_sim_active_car_count - 1;
    }

    limit_cursor = (long *)(void *)g_FtOpaqueZeroFillRegion_005A2070;
    do {
        limit_cursor[0] = 100;
        ++limit_cursor;
        limit_cursor[9] = 100;
    } while (limit_cursor < ((long *)(void *)(g_FtOpaqueZeroFillRegion_005A2070 + 40)));

    /* Form the field addresses before converting them to pointers: MSVC 4.2
     * then reloads the participant base for the second record, as in the ASM. */
    if (*(long *)(g_race_participant_base + 8) == 1 ||
        *(long *)(g_race_participant_base + 8) == 3) {
        if (*(long *)(g_race_participant_base + 84) == 1 ||
            *(long *)(g_race_participant_base + 84) == 3) {
            (FT_DWORD_IN(g_FtObservedAbsoluteData_004BA9E8, 4)) = 1;
            (FT_DWORD_IN((g_FtObservedAbsoluteData_004BA9E8 + 64), 8)) = 1;
            return;
        }
    }

    (FT_DWORD_IN(g_FtObservedAbsoluteData_004BA9E8, 4)) = 1;
    (FT_DWORD_IN((g_FtObservedAbsoluteData_004BA9E8 + 64), 8)) = 0;
}

/* Origine : 0x00420080 RebuildSpecialLevelMeshRecords. */
void ft_app_rebuild_special_level_mesh_records(void)
{
    uint32_t record_offset;
    int32_t record_index;
    FtPlacementMeshRecord *record;
    uint32_t *level_mesh_data;

    ft_app_release_nested_allocation_record_table();
    record_index = 0;
    if (((FtPlacementMeshRecordTable *)(uintptr_t)
             FT_PLACEMENT_MESH_RECORD_TABLE)->count > 0) {
        record_offset = 0;
        do {
            record = (FtPlacementMeshRecord *)(uintptr_t)(
                FT_PLACEMENT_MESH_RECORD_TABLE + record_offset);
            if (record->type == 250) {
                level_mesh_data = FT_LEVEL_MESH_DATA;
                ft_app_build_nested_allocation_record_from_level_mesh(
                    &level_mesh_data[record->mesh_index],
                    0);
            }
            record_offset += sizeof(FtPlacementMeshRecord);
            ++record_index;
        } while (((FtPlacementMeshRecordTable *)(uintptr_t)
                       FT_PLACEMENT_MESH_RECORD_TABLE)->count > record_index);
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

    FT_BYTE_BAND_LOOKUP_BASE = (FtAddress32)ft_platform_allocate_from_memory_arena(
        FT_BYTE_BAND_LOOKUP_ARENA_INDEX,
        0x4F1A0u);

    index = 0;
    do {
        lookup = (uint8_t *)(uintptr_t)FT_BYTE_BAND_LOOKUP_BASE;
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
