#ifndef FUNTRACKS_TRACK_GEOMETRY_LOADING_H
#define FUNTRACKS_TRACK_GEOMETRY_LOADING_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"
#pragma pack(push, 1)
typedef struct FtTriangleLoadedRoad {
    unsigned char field_00;
    unsigned char field_01;
    long x0_02, y0_06, z0_0a;
    long x1_0e, y1_12, z1_16;
    long x0_inner_1a, z0_inner_1e, x1_inner_22, z1_inner_26;
    float angle_2a, angle_2e, angle_32, angle_36;
    float angle_3a, angle_3e, angle_42, angle_46;
    unsigned char mode_4a;
} FtTriangleLoadedRoad;
#pragma pack(pop)
typedef char *FtAiEnvironmentEntry;
#pragma pack(push, 4)
typedef struct FtSurfaceDirectionHalf {
    long placement;
    double heading;
} FtSurfaceDirectionHalf;
#pragma pack(pop)
#pragma pack(push, 4)
typedef struct FtSurfaceDirection {
    FtSurfaceDirectionHalf forward;
    FtSurfaceDirectionHalf reverse;
} FtSurfaceDirection;
#pragma pack(pop)

long ft_track_load_track_triangle_data(void);
int32_t ft_track_release_five_global_work_allocations(void);
void ft_track_build_track_triangle_connectivity_index(void);
void ft_track_draw_debug_pixel_no_op(
    int32_t x,
    int32_t y,
    int8_t color);
void ft_track_find_next_valid_track_grid_entry(short entry_index, short side,
    short step);
void ft_track_dump_ai_environment_lists(long environment_count);
long ft_track_build_track_surface_geometry(void);

extern unsigned char g_FtObservedAbsoluteData_00493940[40];
extern long g_sim_active_car_count;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_race_participant_base;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DEC;
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F14;
extern FtAddress32 g_FtWorkAllocationByOffset5C2F18;
extern unsigned char g_FtObservedAbsoluteData_005C2F20[12];
extern FtAddress32 g_FtObservedAbsoluteData_005C2F30;
extern FtAddress32 g_FtObservedAbsoluteData_005C2F34;
extern FtAddress32 g_level_mesh_data;
extern FtAddress32 g_sim_level_placements;
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_world_render_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern char g_track_directory_prefix[64];
extern unsigned char g_FtObservedAbsoluteData_005C28F0[20];
extern unsigned char g_FtObservedAbsoluteData_005C29D8[20];
extern long g_FtObservedAbsoluteData_005C2DF8;
extern long g_FtObservedAbsoluteData_005C2E00;
extern FtAddress32 g_FtObservedAbsoluteData_005C2F10;
extern int g_track_retained_triangle_indices[50];
extern int g_track_selected_vertex_indices[50];
extern FtAddress32 g_FtObservedAbsoluteData_005C2D10;
extern volatile long g_FtObservedAbsoluteData_005C2DF0;
extern long g_app_selected_track_index;
extern FtAddress32 g_race_memory_arena;
#endif /* FUNTRACKS_TRACK_GEOMETRY_LOADING_H */
/* Declaration phases preserve the measured MSVC 4.2 source context. */

