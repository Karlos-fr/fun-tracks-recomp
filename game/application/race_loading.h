#ifndef FUNTRACKS_RACE_LOADING_H
#define FUNTRACKS_RACE_LOADING_H

#include "game/base_types.h"
#include "game/world/world.h"
#include "platform/engine/file_utility.h"
#include "platform/engine/application_diagnostics.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/math/game_math.h"
#include "game/simulation/car.h"

void ft_app_draw_track_loading_screen(void);
void ft_app_update_loading_progress(int32_t progress);
void ft_app_initialize_race_session_memory_and_load_level(void);
void ft_app_initialize_world_assets_with_progress(void);
void ft_app_load_level_surface(void);
void ft_app_load_level_data_bundle(void);

/* Existing storage owners remain separate until their layouts are proven. */
extern FtSimCar *g_car_state_base;
extern FtSimCarBody *g_car_motion_base;
extern FtAnimatedObjectTransform *g_car_world_object_base;
extern uint8_t *g_race_color_lookup_table;
extern int32_t g_race_is_two_players;
extern uint8_t *g_race_large_work_buffer;
extern uint8_t *g_race_small_work_buffer_b;
extern uint8_t *g_race_small_work_buffer_a;
extern uint8_t *g_render_active_color_lookup_table;
extern FtSimRaceParticipant *g_race_participant_base;
extern uint8_t *g_level_color_file_buffer;
extern uint8_t *g_race_world_render_data;
extern uint8_t *g_level_shadow_data;


/* Staged declarations preserve the six existing exact bodies and improve
 * configuration code from 86.2132% to 96.4154% in the measured MSVC 4.2 unit.
 * Other translation units see all declarations on their first include. */
#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_CONFIGURATION)
#ifndef FUNTRACKS_RACE_LOADING_CONFIGURATION_H
#define FUNTRACKS_RACE_LOADING_CONFIGURATION_H
extern void _exit(int status);
extern void ft_app_set_selected_track_asset_names(void);
extern int sprintf(char *destination, const char *format, ...);

extern char *g_app_settings_file_name;
extern int32_t g_race_game_mode;
extern int32_t g_app_selected_track_index;
extern int32_t g_race_cd_track_number;
extern char g_track_region_name[12];
extern int32_t g_race_end_fade_countdown;
extern int32_t g_race_view_height;
extern int32_t g_ghost_frame_cursor;
extern int32_t g_race_is_single_view;
extern int32_t g_race_view_height_scale;
extern FtSimTrackSegment *g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAnimatedObjectTransform *g_race_car_body_transforms;
extern int32_t g_race_track_effect_emitter_count;
extern int32_t g_race_car_arrow_bounds[14];
extern FtAnimatedObjectTransform *g_race_car_wheel_transforms;
extern int32_t g_race_render_configuration_group;
extern int32_t g_race_is_two_players;
extern int32_t g_race_network_mode;
extern uint8_t *g_level_shd_aligned_allocation;
extern int32_t g_sim_opponent_configuration_index;
extern int32_t g_sim_active_car_count;
extern int32_t g_race_cd_music_volume;
extern FtSimRaceParticipant *g_race_participant_base;


void ft_app_load_selected_track_configuration(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_VEHICLES)
#ifndef FUNTRACKS_RACE_LOADING_VEHICLES_H
#define FUNTRACKS_RACE_LOADING_VEHICLES_H
enum FtRaceVehicleSetupConstant {
    FT_PARTICIPANT_COUNT_LIMIT = 8,
    FT_PARTICIPANT_STRIDE = 0x4C,
    /* FT_CAR_STATE_STRIDE : simulation/car.h. */
    FT_VEHICLE_COUNT = 10,
    FT_VEHICLE_CODE_SIZE = 4,
    FT_TUNING_VALUES_PER_VEHICLE = 9,
    FT_SETUP_VALUES_PER_CONFIGURATION = 11,
    /* Lignes de g_sim_player_car_friction_table (configurations des adversaires). */
    FT_PLAYER_FRICTION_CONFIGURATION_COUNT = 4
};



extern double g_sim_vehicle_tuning_table[(FT_VEHICLE_COUNT + 1) * FT_TUNING_VALUES_PER_VEHICLE];
extern char g_app_vehicle_code_table[(FT_VEHICLE_COUNT + 1) * FT_VEHICLE_CODE_SIZE];
extern int32_t g_sim_computer_vehicle_assignment_table[40];
extern int32_t g_sim_vehicle_setup_value_table[44];
extern int32_t g_sim_vehicle_setup_lookup_table[11];
extern int32_t g_sim_opponent_configuration_index;

void ft_app_configure_race_participant_vehicles(void);

#endif
#endif

#if !defined(FT_RACE_LOADING_IMPLEMENTATION) || defined(FT_RACE_LOADING_ASSET_NAMES)
#ifndef FUNTRACKS_RACE_LOADING_ASSET_NAMES_H
#define FUNTRACKS_RACE_LOADING_ASSET_NAMES_H
extern char g_track_region_name[12];
extern int32_t g_race_end_fade_countdown;
extern int32_t g_race_view_height;
extern int32_t g_ghost_frame_cursor;
extern int32_t g_race_is_single_view;
extern int32_t g_race_view_height_scale;
extern FtSimTrackSegment *g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAnimatedObjectTransform *g_race_car_body_transforms;
extern int32_t g_race_track_effect_emitter_count;
extern int32_t g_race_car_arrow_bounds[14];
extern FtAnimatedObjectTransform *g_race_car_wheel_transforms;
extern int32_t g_app_selected_track_index;
extern char g_track_level_name[12];
extern char g_track_directory_prefix[64];


#endif
#endif
#endif
