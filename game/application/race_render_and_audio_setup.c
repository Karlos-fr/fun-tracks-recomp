/* Race render configuration, renderer resources, race timing reset and game audio assets (0x0041F390-0x0041FE4F). Original file proven by its constant pool 0x00479988-0x00479997 (0.0, 0.0f, 5000.0f): the next file repeats 0.0 and 0.0f. */
#include "game/application/race_render_and_audio_setup.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/renderer/race_panel_sprites.h"
#include "game/application/application_main_window.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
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
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"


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
    int32_t graphics_mode;
    int32_t table_offset;
    int32_t configuration_index;

    graphics_mode = g_graphics_mode_selection;
    table_offset = g_race_render_configuration_group + graphics_mode * 4;
    /* Keep the display-code store before the table read, as in the ASM. */
    *(int32_t *)&g_race_display_mode_code = 6;
    configuration_index = g_race_render_configuration_index_table[
        g_race_is_two_players + table_offset * 2];
    if (graphics_mode != 0) {
        *(int32_t *)&g_race_display_mode_code = 7;
    }
    if (configuration_index == 0) {
        g_sim_active_race_render_configuration = g_race_render_configuration_preset0;
    }
    if (configuration_index == 1) {
        g_sim_active_race_render_configuration = g_race_render_configuration_preset1;
    }
    g_race_render_configuration_index = configuration_index;
    if (configuration_index == 2) {
        g_sim_active_race_render_configuration = g_race_render_configuration_preset2;
    }
}
/* Origine : 0x0041F400 ApplyRaceRendererResourceSet. */
/* Remet à jour les images du tableau de bord pour la configuration de rendu choisie. */
void ft_app_apply_race_renderer_resource_set(void)
{
    ft_gfx_select_race_panel_pictures();
    ft_gfx_build_race_panel_sprites(1);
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
#define FT_LEVEL_MESH_DATA g_level_mesh_data
#define FT_PLACEMENT_MESH_RECORD_TABLE g_sim_level_placements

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
            car_offset = car_index * sizeof(FtSimCar);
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

/* Enregistrement de voiture à un décalage en octets de g_car_state_base. */
#define FT_AUDIO_CAR_AT(car_offset) ((FtSimCar *)(uintptr_t)(((uint8_t *)g_car_state_base) + (car_offset)))
#define FT_SOUND_REQUEST_BLOCK ((void *)g_audio_sound_request)
#define FT_PARTICIPANT_TABLE_BYTES ((unsigned char *)(uintptr_t)g_race_participant_base)
#define FT_CAR_RECORD_STRIDE 18508
#define FT_CAR_NAME_STRIDE 76
#define FT_ENGINE_SAMPLE_BYTES 200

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
    int32_t coordinate_value;
    int32_t car_offset;
    int32_t active_car_index;
    uint8_t *engine_info;
    int32_t sound_car_offset;
    int32_t name_offset;
    int32_t sample_index;
    int32_t sound_position_x;
    int32_t sound_position_y;
    int32_t audio_scale;

    g_race_sound_initialization_config.unread_setting = g_race_sound_mixer_second_word;
    g_race_sound_initialization_config.mixed_voice_count = (short)g_race_sound_mixer_scale_row_count;
    g_race_sound_initialization_config.output_lead_frame_count = 10;
    if (ft_audio_initialize_sound_system(&g_race_sound_initialization_config) == 0) {
        ft_diag_debug_log("Error while initiating sound\n");
        exit(1);
    }

    sprintf(sound_path, "%sSOUND\\ROLL", g_app_general_asset_directory_name);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 0) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\SKID", g_app_general_asset_directory_name);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 1) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\COLL", g_app_general_asset_directory_name);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 2) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\BOOST", g_app_general_asset_directory_name);
    if (ft_audio_load_sound_resource_directory_slot(sound_path, 0, 3) == 0) {
        ft_diag_debug_log("Error while loading sound\n");
        exit(1);
    }
    sprintf(sound_path, "%sSOUND\\DIV", g_app_general_asset_directory_name);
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
                g_app_car_model_names[*(int32_t *)(void *)(FT_PARTICIPANT_TABLE_BYTES + name_offset)]);
            if (ft_audio_load_sound_resource_directory_slot(sound_path, 2, active_car_index) == 0) {
                ft_diag_debug_log("Error while loading sound\n");
                exit(1);
            }

            sprintf(
                sound_path,
                "%s%s\\SOUND\\ENGINE.INF",
                g_car_asset_directory_name,
                g_app_car_model_names[*(int32_t *)(void *)(FT_PARTICIPANT_TABLE_BYTES + name_offset)]);
            engine_info = ft_file_load_file_into_tracked_allocation(sound_path);
            if (engine_info == 0u) {
                ft_diag_debug_log("Error while loading %s\n", sound_path);
                exit(1);
            }

            sample_index = 0;
            do {
                /* ENGINE.INF : quatre tables de 200 octets, dans l'ordre des champs. */
                FT_AUDIO_CAR_AT(sound_car_offset)->engine_pitch_table_a[sample_index] =
                    ((signed char *)engine_info)[sample_index];
                FT_AUDIO_CAR_AT(sound_car_offset)->engine_volume_table_a[sample_index] =
                    ((signed char *)engine_info)[sample_index + 200];
                FT_AUDIO_CAR_AT(sound_car_offset)->engine_pitch_table_b[sample_index] =
                    ((signed char *)engine_info)[sample_index + 400];
                FT_AUDIO_CAR_AT(sound_car_offset)->engine_volume_table_b[sample_index] =
                    ((signed char *)engine_info)[sample_index + 600];
                ++sample_index;
            } while (sample_index < FT_ENGINE_SAMPLE_BYTES);

            ft_platform_release_tracked_allocation(0, engine_info);
            sound_car_offset += FT_CAR_RECORD_STRIDE;
            name_offset += FT_CAR_NAME_STRIDE;
            ++active_car_index;
        } while (g_sim_active_car_count > active_car_index);
    }

    ft_audio_initialize_default_sound_request(FT_SOUND_REQUEST_BLOCK);
    audio_scale = g_race_sound_effects_volume;
    ft_audio_set_sound_output_level((audio_scale + ((audio_scale + (audio_scale << 6)) * 2)) * 5);

    active_car_index = 0;
    if (g_sim_active_car_count > 0) {
        car_offset = 0;
        /* The for increments preserve the original interleaving with call pushes. */
        for (; g_sim_active_car_count > active_car_index; car_offset += FT_CAR_RECORD_STRIDE, ++active_car_index) {
            FT_AUDIO_CAR_AT(car_offset)->engine_voice_handles[0] =
                ft_sound_start_positional_sound(
                    2,
                    active_car_index,
                    0,
                    -1,
                    65536,
                    5000,
                    0,
                    (float)(int32_t)FT_AUDIO_CAR_AT(car_offset)->rear_axle_x,
                    (float)(int32_t)FT_AUDIO_CAR_AT(car_offset)->rear_axle_z);

            FT_AUDIO_CAR_AT(car_offset)->engine_voice_handles[1] =
                ft_sound_start_positional_sound(
                    2,
                    active_car_index,
                    1,
                    -1,
                    65536,
                    5000,
                    0,
                    (float)(int32_t)FT_AUDIO_CAR_AT(car_offset)->rear_axle_x,
                    (float)(int32_t)FT_AUDIO_CAR_AT(car_offset)->rear_axle_z);

            FT_AUDIO_CAR_AT(car_offset)->response_sound_handles[0] =
                ft_sound_start_positional_sound(0, 0, 0, -1, 0, 5000, 0, 0.0f, 0.0f);
            sound_position_y = 0;
            sound_position_x = 0;
            FT_AUDIO_CAR_AT(car_offset)->response_sound_handles[1] =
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

    if (g_race_is_ghost_car_enabled == 1) {
        g_race_ghost_car_sound_handle = ft_sound_start_positional_sound(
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
