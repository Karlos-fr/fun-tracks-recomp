/**
 * @file track_asset_names.h
 * @brief Données globales définies par track_asset_names.c.
 */
#ifndef FT_GAME_APPLICATION_TRACK_ASSET_NAMES_H
#define FT_GAME_APPLICATION_TRACK_ASSET_NAMES_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int32_t g_app_selected_track_index;
extern int32_t g_ghost_frame_cursor;
extern int32_t g_graphics_mode_selection;
extern int32_t g_race_car_arrow_bounds[14];
extern FtAnimatedObjectTransform *g_race_car_body_transforms;
extern FtAnimatedObjectTransform *g_race_car_wheel_transforms;
extern int32_t g_race_end_fade_countdown;
extern int32_t g_race_is_single_view;
extern double g_race_results_panel_angle_rad;
extern int32_t g_race_track_effect_emitter_count;
extern FtSimTrackSegment *g_race_track_segments;
extern int32_t g_race_view_height;
extern int32_t g_race_view_height_scale;
extern char g_track_directory_prefix[64];
extern char g_track_level_name[12];
extern char g_track_region_name[12];

#ifdef __cplusplus
}
#endif

#endif
