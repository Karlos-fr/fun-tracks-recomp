/* Race render configuration, renderer resources, race timing reset and game audio assets (0x0041F390-0x0041FE4F). Original file proven by its constant pool 0x00479988-0x00479997 (0.0, 0.0f, 5000.0f): the next file repeats 0.0 and 0.0f. */
#include "application/race_render_and_audio_setup.h"
#include "settings/game_settings.h"
extern long g_graphics_mode_selection;

/* Macros shared with the file this one was split from. */
#define FT_RESOURCE_DESCRIPTOR (g_FtObservedAbsoluteData_00563D94)

/* Output indices below are observed address deltas from 0x005285E0,
 * spanning several original data owners; this declares no storage extent. */

/* Initialization moved to the canonical race-world unit. */

/* Origine : 0x0041F390 SelectRaceRenderConfiguration. */
/*
 * Parameters: none.
 * Returns: nothing; publishes the display code, index and active preset address.
 * Indices outside 0..2 leave the active preset address unchanged.
 */
void ft_app_select_race_render_configuration(void)
{
    long graphics_mode;
    long table_offset;
    long configuration_index;

    graphics_mode = g_graphics_mode_selection;
    table_offset = g_race_render_configuration_group + graphics_mode * 4;
    /* Keep the display-code store before the table read, as in the ASM. */
    *(long *)&g_race_display_mode_code = 6;
    configuration_index = g_race_render_configuration_index_table[
        g_FtRaceModeByOffset55306C + table_offset * 2];
    if (graphics_mode != 0) {
        *(long *)&g_race_display_mode_code = 7;
    }
    if (configuration_index == 0) {
        g_sim_active_race_render_configuration = (FtAddress32)g_race_render_configuration_preset0;
    }
    if (configuration_index == 1) {
        g_sim_active_race_render_configuration = (FtAddress32)g_race_render_configuration_preset1;
    }
    g_race_render_configuration_index = configuration_index;
    if (configuration_index == 2) {
        g_sim_active_race_render_configuration = (FtAddress32)g_race_render_configuration_preset2;
    }
}
#define FT_RACE_RENDERER_RESOURCE_HANDLES ((FtAddress32 *)g_FtObservedAbsoluteData_005285E0)
/* Origine : 0x0041F400 ApplyRaceRendererResourceSet. */
/* Applies 37 existing handles; first 14 calls discard the returned handle.
 * Parameters: none. Returns: nothing. */
void ft_app_apply_race_renderer_resource_set(void)
{
    /* Words 0 and 3 are untouched in the original 32-byte descriptor. */
    long command[8];
    long *descriptor;
    FtAddress32 signs_picture;
    int source_offset;
    int pitch;
    FtAddress32 primary_picture;
    FtAddress32 *output;
    int column;
    int row;
    /* Narrow stores keep the two preset publications in original
     * order; ordinary stores move the descriptor ahead of the picture loads. */
    if (g_race_render_configuration_index == 0) {
        primary_picture = g_app_s_pan_gfx_pic_data;
        signs_picture = g_app_s_signs_pic_data;
        *(FtAddress32 *)&(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) = primary_picture;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0x8)) = primary_picture;
        *(long **)&g_FtObservedAbsoluteData_00563D94 = (long *)g_FtObservedAbsoluteData_004974D8;
        *(FtAddress32 *)&g_FtObservedAbsoluteData_00553780 = (FtAddress32)(uintptr_t)g_FtObservedAbsoluteData_00497C08;
        *(long *)&(*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8)) = 123;
        *(long *)&g_FtObservedAbsoluteData_00563BF8 = 56;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563D44 + 0xc)) = signs_picture;
    }
    if (g_race_render_configuration_index == 1) {
        primary_picture = g_app_n_pan_gfx_pic_data;
        signs_picture = g_app_n_signs_pic_data;
        *(FtAddress32 *)&(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) = primary_picture;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0x8)) = primary_picture;
        *(long **)&g_FtObservedAbsoluteData_00563D94 = (long *)g_FtObservedAbsoluteData_00497718;
        *(FtAddress32 *)&g_FtObservedAbsoluteData_00553780 = (FtAddress32)(uintptr_t)g_FtObservedAbsoluteData_00497C78;
        *(long *)&(*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8)) = 227;
        *(long *)&g_FtObservedAbsoluteData_00563BF8 = 112;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563D44 + 0xc)) = signs_picture;
    }
    if (g_race_render_configuration_index == 2) {
        primary_picture = g_app_h_pan1_pic_data;
        signs_picture = g_app_h_signs_pic_data;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) = primary_picture;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0x8)) = g_app_h_pan2_pic_data;
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563D44 + 0xc)) = signs_picture;
        (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8)) = 256;
        g_FtObservedAbsoluteData_00563D94 = (long *)g_FtObservedAbsoluteData_00497958;
        g_FtObservedAbsoluteData_00553780 = (FtAddress32)(uintptr_t)g_FtObservedAbsoluteData_00497CE8;
        g_FtObservedAbsoluteData_00563BF8 = 256;
    }
    /* Keep the shared table base and original DWORD field offsets; advancing
     * this local pointer changes the emitted address calculations. */
    descriptor = FT_RESOURCE_DESCRIPTOR;
    command[1] = descriptor[2];
    pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
    command[2] = descriptor[3];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[1] * pitch + descriptor[0] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
    (void)ft_render_manage_software_resource_handle((void *)command,
        (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[0]);
    descriptor = FT_RESOURCE_DESCRIPTOR;
    command[1] = descriptor[6];
    pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
    command[2] = descriptor[7];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[5] * pitch + descriptor[4] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
    (void)ft_render_manage_software_resource_handle((void *)command,
        (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[1]);
    descriptor = FT_RESOURCE_DESCRIPTOR;
    command[1] = descriptor[10];
    pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
    command[2] = descriptor[11];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[9] * pitch + descriptor[8] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
    (void)ft_render_manage_software_resource_handle((void *)command,
        (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[2]);
    descriptor = FT_RESOURCE_DESCRIPTOR;
    command[1] = descriptor[14];
    pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
    command[2] = descriptor[15];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[13] * pitch + descriptor[12] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
    (void)ft_render_manage_software_resource_handle((void *)command,
        (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[3]);
    descriptor = FT_RESOURCE_DESCRIPTOR;
    command[1] = descriptor[106];
    pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
    command[2] = descriptor[107];
    command[5] = pitch;
    command[6] = 0;
    command[7] = 0;
    command[4] = descriptor[105] * pitch + descriptor[104] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
    (void)ft_render_manage_software_resource_handle((void *)command,
        (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[4]);
    output = FT_RACE_RENDERER_RESOURCE_HANDLES + 5;
    source_offset = 0;
    do {
        descriptor = (long *)((unsigned char *)FT_RESOURCE_DESCRIPTOR + source_offset);
        command[1] = descriptor[18];
        pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
        command[2] = descriptor[19];
        command[5] = pitch;
        command[6] = 0;
        command[7] = 0;
        command[4] = descriptor[17] * pitch + descriptor[16] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0x8)) + 846;
        (void)ft_render_manage_software_resource_handle((void *)command,
            (unsigned long)*output);
        ++output;
        source_offset += 16;
    } while (source_offset < 144);
    /* These three updates retain packet words 6/7 from the previous call;
     * the original does not clear them again inside this loop. */
    output = FT_RACE_RENDERER_RESOURCE_HANDLES + 14;
    source_offset = 0;
    do {
        descriptor = (long *)((unsigned char *)FT_RESOURCE_DESCRIPTOR + source_offset);
        command[1] = descriptor[110];
        pitch = (*(long *)(g_FtObservedAbsoluteData_005285C4 + 0x8));
        command[2] = descriptor[111];
        command[5] = pitch;
        command[4] = descriptor[109] * pitch + descriptor[108] + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563BD0 + 0xc)) + 846;
        *output =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command, (unsigned long)*output);
        ++output;
        source_offset += 16;
    } while (source_offset < 48);
    row = 0;
    pitch = 227;
    do {
        descriptor = FT_RESOURCE_DESCRIPTOR;
        command[1] = descriptor[134];
        command[2] = descriptor[135];
        command[5] = pitch;
        command[6] = 0;
        command[7] = 0;
        command[4] = (descriptor[135] * row + descriptor[133]) * 227 +
            descriptor[132] + (long)g_app_n_pan_gfx_pic_data + 846;
        ++row;
        FT_RACE_RENDERER_RESOURCE_HANDLES[(0x00528650 - 0x005285E0) / 4 + row] =
            (FtAddress32)ft_render_manage_software_resource_handle((void *)command,
            (unsigned long)FT_RACE_RENDERER_RESOURCE_HANDLES[(0x00528650 - 0x005285E0) / 4 + row]);
    } while (row < 4);
    row = 0;
    do {
        column = 0;
        do {
            descriptor = FT_RESOURCE_DESCRIPTOR;
            pitch = g_FtObservedAbsoluteData_00563BF8;
            command[1] = descriptor[138];
            command[2] = descriptor[139];
            command[5] = pitch;
            command[6] = 0;
            command[7] = 0;
            /* Finish the relative pixel offset before advancing the column. */
            source_offset = (descriptor[139] * row + descriptor[137]) *
                g_FtObservedAbsoluteData_00563BF8 + descriptor[138] * column +
                descriptor[136];
            command[4] = source_offset + (long)(*(FtAddress32 *)(g_FtObservedAbsoluteData_00563D44 + 0xc)) + 846;
            output = FT_RACE_RENDERER_RESOURCE_HANDLES +
                (0x00528664 - 0x005285E0) / 4 + row * 4 + column;
            *output = (FtAddress32)ft_render_manage_software_resource_handle((void *)command,
                (unsigned long)*output);
            ++column;
        } while (column < 4);
        ++row;
    } while (row < 4);
}

/* Reset race timing and session state and rebuild special level mesh records.
 * Reconstructed grouping; original object boundary remains unproven.
 */

#define FT_RACE_CLOCK_BASELINE g_race_clock_baseline_milliseconds
#define FT_CURRENT_LAP_RECORD g_sim_current_lap_record_time
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_TRACK_LAP_RECORD_ANCHOR ((double *)&g_settings_race.track_records[0].lap.times_s[0])
#define FT_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_CAR_STATE_BASE g_car_state_base
#define FT_APPLICATION_CLOCK g_application_clock_milliseconds
#define FT_CAR_TIMER(car_offset, timer_offset) \
    (*(double *)((uint8_t *)(uintptr_t)FT_CAR_STATE_BASE + \
        (car_offset) + (timer_offset)))
#define FT_SELECTED_TRACK_LAP_RECORD \
    (*(double *)((uint8_t *)FT_TRACK_LAP_RECORD_ANCHOR + \
        FT_SELECTED_TRACK_INDEX * FT_TRACK_RECORD_STRIDE))
#define FT_TRACK_RECORD_VALUE_004BA9EC \
    g_joystick_devices.joysticks[0].is_enabled
#define FT_TRACK_RECORD_VALUE_004BAA30 \
    g_joystick_devices.joysticks[1].is_enabled
#define FT_UNKNOWN_00525E2C \
    FT_DWORD_IN(g_FtObservedAbsoluteData_00525E18, 20)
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

/* Origine : 0x0041F8E0 ResetRaceTimingState. */
void ft_app_reset_race_timing_state(void)
{
    int32_t car_offset;
    int32_t car_index;
    int32_t car_count;
    double selected_lap_record;
    uint8_t *car_state;

    car_index = 0;
    car_count = FT_ACTIVE_CAR_COUNT;
    if (car_count > car_index) {
        car_offset = 0;
        do {
            car_offset = car_index * sizeof(FtCarStatePartial);
            selected_lap_record = FT_SELECTED_TRACK_LAP_RECORD;
            car_state = (uint8_t *)(uintptr_t)FT_CAR_STATE_BASE;
            FT_CURRENT_LAP_RECORD = selected_lap_record;
            *(double *)(car_state + car_offset +
                FT_CAR_LAP_RECORD_OFFSET) = 0.0;
            FT_CAR_TIMER(
                car_offset,
                FT_CAR_TRACK_RECORD_OFFSET) = 0.0;
            FT_CAR_TIMER(
                car_offset,
                FT_CAR_LAP_ONE_OFFSET) = 0.0;
            FT_CAR_TIMER(
                car_offset,
                FT_CAR_LAP_TWO_OFFSET) = 0.0;
            FT_CAR_TIMER(
                car_offset,
                FT_CAR_LAP_THREE_OFFSET) = 0.0;
            ++car_index;
        } while (car_index < FT_ACTIVE_CAR_COUNT);
    }

    FT_RACE_CLOCK_BASELINE = FT_APPLICATION_CLOCK;
}

/* Initialize and load the shared and per-car race audio assets.
 * Reconstructed grouping; original object boundary remains unproven.
 */

/*
 * Initializes and loads game audio resources for races.
 *
 * Probable original compilation unit: 0x0041F9A0-0x0041FE49
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#define FT_DWORD_IN(block, offset) (*(long *)(void *)((block) + (offset)))
#define FT_WORD_IN(block, offset) (*(short *)(void *)((block) + (offset)))
#define FT_BYTE_AT(address) (*(unsigned char *)(uintptr_t)(address))
#define FT_DWORD_AT(address) (*(long *)(uintptr_t)(address))
#define FT_QWORD_AT(address) (*(double *)(uintptr_t)(address))
#define FT_SOUND_CONFIG_VALUE_005530D0 FT_DWORD_IN(g_FtObservedAbsoluteData_005530D0, 0)
#define FT_SOUND_CONFIG_VALUE_005530D4 FT_DWORD_IN(g_FtObservedAbsoluteData_005530D0, 4)
#define FT_SOUND_CONFIG_VALUE_005530D8 FT_WORD_IN(g_FtObservedAbsoluteData_005530D0, 8)
#define FT_UNKNOWN_VALUE_00527F20 FT_DWORD_IN(g_FtObservedAbsoluteData_00527F20, 0)
#define FT_UNKNOWN_VALUE_0054F958 FT_DWORD_IN(g_FtObservedAbsoluteData_0054F958, 0)
#define FT_RACE_MODE_VALUE_00553068 FT_DWORD_IN(g_FtObservedAbsoluteData_00553068, 0)
#define FT_AUDIO_HANDLE_0058C8A8 FT_DWORD_IN(g_FtObservedAbsoluteData_0058C8A8, 0)
#define FT_AUDIO_SCALE_0058A438 FT_DWORD_IN(g_FtObservedAbsoluteData_0058A434, 4)
#define FT_SOUND_REQUEST_BLOCK ((void *)g_FtObservedAbsoluteData_005532D0)
#define FT_PARTICIPANT_TABLE_BYTES ((unsigned char *)(uintptr_t)g_race_participant_base)
#define FT_CAR_RECORD_STRIDE 18508
#define FT_CAR_NAME_STRIDE 76
#define FT_ENGINE_SAMPLE_BYTES 200
#define FT_ENGINE_SAMPLE_BLOCK_A 1624
#define FT_ENGINE_SAMPLE_BLOCK_B 1824
#define FT_ENGINE_SAMPLE_BLOCK_C 2024
#define FT_ENGINE_SAMPLE_BLOCK_D 2224
#define FT_ENGINE_SOUND_HANDLE_A 1616
#define FT_ENGINE_SOUND_HANDLE_B 1620
#define FT_SOUND_HANDLE_FIELD_A 2424
#define FT_SOUND_HANDLE_FIELD_B 2428

/* Origine : 0x0041F9A0 InitializeGameAudioAssets. */
/*
 * Initializes the sound system, loads shared and track sound resources, then
 * prepares per-car engine samples and positional sound handles.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_game_audio_assets(void)
{
    char sound_path[100];
    long coordinate_value;
    long car_offset;
    long active_car_index;
    FtAddress32 engine_info;
    long sound_car_offset;
    long name_offset;
    long sample_index;
    long sound_position_x;
    long sound_position_y;
    long audio_scale;

    FT_SOUND_CONFIG_VALUE_005530D4 = FT_UNKNOWN_VALUE_00527F20;
    FT_SOUND_CONFIG_VALUE_005530D8 = (short)FT_UNKNOWN_VALUE_0054F958;
    FT_SOUND_CONFIG_VALUE_005530D0 = 10;
    if (ft_audio_initialize_sound_system(g_FtObservedAbsoluteData_005530D0) == 0) {
        ft_diag_debug_log("Error while initiating sound\n");
        exit(1);
    }

    sprintf(sound_path, "%sSOUND\\ROLL", g_FtString00497270);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 0) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\SKID", g_FtString00497270);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 1) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\COLL", g_FtString00497270);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 2) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\BOOST", g_FtString00497270);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 3) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\DIV", g_FtString00497270);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 4) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "LEVELS\\%sSOUND", g_track_directory_prefix);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 1, 0) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }

    active_car_index = 0;
    if (g_sim_active_car_count > 0) {
        sound_car_offset = 0;
        name_offset = 0;
        do {
            sprintf(
                sound_path,
                "%s%s\\SOUND",
                g_car_asset_directory_name,
                g_FtString00494A50[*(long *)(void *)(FT_PARTICIPANT_TABLE_BYTES + name_offset)]);
            if (ft_audio_load_sound_resource_directory_slot(sound_path, 2, active_car_index) == 0) {
                ft_diag_debug_log("Error while loading sound\n");
                exit(1);
            }

            sprintf(
                sound_path,
                "%s%s\\SOUND\\ENGINE.INF",
                g_car_asset_directory_name,
                g_FtString00494A50[*(long *)(void *)(FT_PARTICIPANT_TABLE_BYTES + name_offset)]);
            engine_info = ft_file_load_file_into_tracked_allocation(sound_path);
            if (engine_info == 0u) {
                ft_diag_debug_log("Error while loading %s\n", sound_path);
                exit(1);
            }

            sample_index = 0;
            do {
                FT_BYTE_AT(g_car_state_base + sample_index + sound_car_offset + FT_ENGINE_SAMPLE_BLOCK_A) =
                    FT_BYTE_AT(engine_info + sample_index);
                FT_BYTE_AT(g_car_state_base + sample_index + sound_car_offset + FT_ENGINE_SAMPLE_BLOCK_B) =
                    FT_BYTE_AT(engine_info + sample_index + 200);
                FT_BYTE_AT(g_car_state_base + sample_index + sound_car_offset + FT_ENGINE_SAMPLE_BLOCK_C) =
                    FT_BYTE_AT(engine_info + sample_index + 400);
                FT_BYTE_AT(g_car_state_base + sample_index + sound_car_offset + FT_ENGINE_SAMPLE_BLOCK_D) =
                    FT_BYTE_AT(engine_info + sample_index + 600);
                ++sample_index;
            } while (sample_index < FT_ENGINE_SAMPLE_BYTES);

            ft_platform_release_tracked_allocation(0, engine_info);
            sound_car_offset += FT_CAR_RECORD_STRIDE;
            name_offset += FT_CAR_NAME_STRIDE;
            ++active_car_index;
        } while (g_sim_active_car_count > active_car_index);
    }

    ft_audio_initialize_default_sound_request(FT_SOUND_REQUEST_BLOCK);
    audio_scale = FT_AUDIO_SCALE_0058A438;
    ft_audio_set_sound_output_level((audio_scale + ((audio_scale + (audio_scale << 6)) * 2)) * 5);

    active_car_index = 0;
    if (g_sim_active_car_count > 0) {
        car_offset = 0;
        /* The for increments preserve the original interleaving with call pushes. */
        for (; g_sim_active_car_count > active_car_index; car_offset += FT_CAR_RECORD_STRIDE, ++active_car_index) {
            FT_DWORD_AT(g_car_state_base + car_offset + FT_ENGINE_SOUND_HANDLE_A) =
                ft_sound_start_positional_sound(
                    2,
                    active_car_index,
                    0,
                    -1,
                    65536,
                    5000,
                    0,
                    (float)(long)FT_QWORD_AT(g_car_state_base + car_offset + 0x48),
                    (float)(long)FT_QWORD_AT(g_car_state_base + car_offset + 0x50));

            FT_DWORD_AT(g_car_state_base + car_offset + FT_ENGINE_SOUND_HANDLE_B) =
                ft_sound_start_positional_sound(
                    2,
                    active_car_index,
                    1,
                    -1,
                    65536,
                    5000,
                    0,
                    (float)(long)FT_QWORD_AT(g_car_state_base + car_offset + 0x48),
                    (float)(long)FT_QWORD_AT(g_car_state_base + car_offset + 0x50));

            FT_DWORD_AT(g_car_state_base + car_offset + FT_SOUND_HANDLE_FIELD_A) =
                ft_sound_start_positional_sound(0, 0, 0, -1, 0, 5000, 0, 0.0f, 0.0f);
            sound_position_y = 0;
            sound_position_x = 0;
            FT_DWORD_AT(g_car_state_base + car_offset + FT_SOUND_HANDLE_FIELD_B) =
                ft_sound_start_positional_sound(
                    0,
                    0,
                    1,
                    -1,
                    0,
                    5000,
                    0,
                    (float)sound_position_x,
                    (float)sound_position_y);
        }
    }

    if (FT_RACE_MODE_VALUE_00553068 == 1) {
        FT_AUDIO_HANDLE_0058C8A8 = ft_sound_start_positional_sound(
            0,
            4,
            4,
            -1,
            20480,
            22000,
            0,
            5000.0f,
            5000.0f);
    }

    (void)coordinate_value;
}
