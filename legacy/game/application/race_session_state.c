/* Race session state reset, special level meshes and the 800x405 band lookup (0x0041FE50-0x0042022F). Original file proven by its constant pool 0x00479998-0x004799AF: -1.0, then 0.0 and 0.0f, second copies after those of ft_app_reset_race_timing_state and ft_app_initialize_game_audio_assets (0x00479988, 0x00479990). */
#include "application/race_session_state.h"
#include "settings/game_settings.h"

/* Macros shared with the file this one was split from. */
#define FT_TRACK_RECORD_VALUE_004BA9EC \
    FT_DWORD_IN(g_FtObservedAbsoluteData_004BA9E8, 4)
#define FT_TRACK_RECORD_VALUE_004BAA30 \
    FT_DWORD_IN((g_FtObservedAbsoluteData_004BA9E8 + 64), 8)
#define FT_UNKNOWN_00525E2C \
    (*(float *)(void *)(g_FtObservedAbsoluteData_00525E18 + 20))
#define FT_UNKNOWN_005285D0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_005285C4, 12)
#define FT_RACE_DOUBLE_LO_0054F948 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F948, 0)
#define FT_RACE_DOUBLE_HI_0054F94C \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F948, 4)
#define FT_RACE_FLAG_0054F978 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F974, 4)
#define FT_RACE_STATE_0054F988 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F988, 0)
#define FT_RACE_DOUBLE_LO_0054F9A0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9A0, 0)
#define FT_RACE_DOUBLE_HI_0054F9A4 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9A0, 4)
#define FT_RACE_VALUE_0054F9D0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_0054F9D0, 0)
#define FT_RACE_VALUE_00553070 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00553070, 0)
#define FT_RACE_VALUE_005531B8 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_005531B8, 0)
#define FT_RACE_VALUE_005531C0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_005531C0, 0)
#define FT_RACE_VALUE_005531C4 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_005531C0, 4)
#define FT_RACE_VALUE_00563BD0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563BD0, 0)
#define FT_RACE_VALUE_00563BD4 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563BD0, 4)
#define FT_RACE_VALUE_00563C38 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563C30, 8)
#define FT_RACE_VALUE_00563C64 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563C64, 0)
#define FT_RACE_VALUE_00563CE0 \
    FT_DWORD_IN((unsigned char *)g_race_render_configuration_index_table, 96)
#define FT_RACE_VALUE_00563D44 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 0)
#define FT_RACE_VALUE_00563D48 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 4)
#define FT_RACE_VALUE_00563D4C \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563D44, 8)
#define FT_RACE_VALUE_00563E08 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563E08, 0)
#define FT_RACE_VALUE_00563E0C \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00563E08, 4)
#define FT_RACE_VALUE_005A20E0 \
    FT_DWORD_IN(g_FtObservedAbsoluteData_005A20E0, 0)
#define FT_NETWORK_OR_GRID_FLAG_005C2263 g_settings_race.track_index
#define FT_RACE_VALUE_00552F4C FT_DWORD_IN(g_track_region_name, 12)
#define FT_RACE_VALUE_00552F58 FT_DWORD_IN(g_track_region_name, 24)
#define FT_RACE_VALUE_00552F68 FT_DWORD_IN(g_track_region_name, 40)
#define FT_RACE_VALUE_00552F6C FT_DWORD_IN(g_track_region_name, 44)
#define FT_RACE_TABLE_00553010 ((long *)g_PerCarRecordProcessed)
#define FT_RACE_LIMIT_TABLE_005A2098 \
    ((long *)(void *)(g_FtOpaqueZeroFillRegion_005A2070 + 40))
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
    FT_RACE_VALUE_00553070 = 0;
    g_FtRaceSetupStateByOffset5530A8 = 0;
    g_app_simulation_threshold_reached = 0;
    g_dynamic_world_object_distance_gate_value = -1.0;

    /* This cursor view keeps the track read after both range stores in MSVC 4.2. */
    clear_cursor = (long *)g_FtObservedAbsoluteData_00527F40;
    clear_cursor[0] = missing_value;
    clear_cursor[1] = missing_value;

    g_ghost_frame_time = 0.0;
    FT_RACE_VALUE_005A20E0 = g_app_selected_track_index;
    FT_RACE_VALUE_00563C38 = 0;
    FT_UNKNOWN_005285D0 = 0;
    FT_RACE_DOUBLE_LO_0054F948 = 0;
    FT_RACE_DOUBLE_LO_0054F9A0 = 0;
    FT_RACE_DOUBLE_HI_0054F94C = 0;
    FT_RACE_DOUBLE_HI_0054F9A4 = 0;
    FT_RACE_VALUE_00563E0C = 0;
    g_app_observed_car_index = 0;
    g_race_frame_counter = 0;
    g_game_paused = 0;
    g_FtPauseMenuSelectionByOffset563C04 = 0;
    FT_RACE_VALUE_00552F58 = 0;
    FT_RACE_VALUE_00552F68 = 0;
    g_app_pending_multiplayer_event_code = 0;
    FT_RACE_VALUE_00552F6C = 0;
    FT_RACE_VALUE_00563CE0 = 0;
    FT_RACE_VALUE_005531B8 = 0;
    FT_RACE_STATE_0054F988 = 0;
    g_FtRaceStateFlagByOffset563DA8 = 0;
    g_FtRaceStateFlagByOffset563DB4 = 0;
    FT_UNKNOWN_00525E2C = 0.0f;
    g_ui_confirmation_prompt_mode = 0;
    FT_RACE_VALUE_005531C0 = 0;
    FT_RACE_VALUE_005531C4 = 0;
    FT_RACE_VALUE_00563BD0 = 0;
    FT_RACE_VALUE_00563D48 = 0;
    FT_RACE_VALUE_00563BD4 = 0;
    FT_RACE_VALUE_00563D4C = 0;
    g_race_timing_state = 0;
    FT_RACE_VALUE_00563C64 = missing_value;
    FT_RACE_VALUE_00552F4C = 100;
    FT_RACE_FLAG_0054F978 = 1;

    if (g_FtCdTrackSelectionByOffset527F6C == 0 &&
        FT_NETWORK_OR_GRID_FLAG_005C2263 == 0 &&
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

    clear_cursor = FT_RACE_TABLE_00553010;
    memset(clear_cursor, 0, 8u * sizeof(long));

    zero = 0;
    active_car_count = g_sim_active_car_count;
    race_mode = g_FtCdTrackSelectionByOffset527F6C;
    FT_RACE_VALUE_00563D44 = zero;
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
        FT_RACE_VALUE_0054F9D0 = 0;
        FT_RACE_VALUE_00563E08 = 0;
    } else {
        FT_RACE_VALUE_00563E08 = 0;
        FT_RACE_VALUE_0054F9D0 = g_sim_active_car_count - 1;
    }

    limit_cursor = (long *)(void *)g_FtOpaqueZeroFillRegion_005A2070;
    do {
        limit_cursor[0] = 100;
        ++limit_cursor;
        limit_cursor[9] = 100;
    } while (limit_cursor < FT_RACE_LIMIT_TABLE_005A2098);

    /* Form the field addresses before converting them to pointers: MSVC 4.2
     * then reloads the participant base for the second record, as in the ASM. */
    if (*(long *)(g_race_participant_base + 8) == 1 ||
        *(long *)(g_race_participant_base + 8) == 3) {
        if (*(long *)(g_race_participant_base + 84) == 1 ||
            *(long *)(g_race_participant_base + 84) == 3) {
            FT_TRACK_RECORD_VALUE_004BA9EC = 1;
            FT_TRACK_RECORD_VALUE_004BAA30 = 1;
            return;
        }
    }

    FT_TRACK_RECORD_VALUE_004BA9EC = 1;
    FT_TRACK_RECORD_VALUE_004BAA30 = 0;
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
