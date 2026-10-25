#ifndef FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#define FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#include "base_types.h"
#include "reconstruction/absolute_symbols.h"
#include <stdlib.h>
#include <string.h>
#include "world/world.h"
#include <math.h>
#include "math/game_math.h"

/* Recovered record views used by this unit. */
#pragma pack(push, 4)
typedef struct FtWorldObjectPackedComponentRecord {
    unsigned long packed_components;
    unsigned char unknown_04[0x10];
} FtWorldObjectPackedComponentRecord;

typedef struct FtWorldObjectSourceTable {
    long count;
    unsigned long unknown_04;
    FtWorldObjectPackedComponentRecord records[1];
} FtWorldObjectSourceTable;

typedef struct FtWorldObjectComponents {
    unsigned long component_12_15;
    unsigned long component_16_23;
    unsigned long component_24_31;
} FtWorldObjectComponents;

typedef struct FtWeatherSpatialOwner {
    FtAddress32 spatial_object;
    int32_t position_x;
    int32_t position_y;
    int32_t position_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
    int32_t movement_mode;
} FtWeatherSpatialOwner;

typedef struct FtWeatherBoundsHeader { int32_t first; int32_t second; } FtWeatherBoundsHeader;

enum {
    FT_CAR_AUXILIARY_STATE_SIZE = 0xC8,
    FT_CAR_STATE_SIZE = 0x484C
};

typedef struct FtInitialCarAuxiliaryState {
    double elevated_position_00;
    double heading_08;
    uint8_t unknown_010[0x38 - 0x10];
    double value_38;
    double limit_40;
    double limit_48;
    int32_t projection_distance_50;
    int32_t projection_distance_54;
    int32_t value_58;
    int32_t value_5c;
    double value_60;
    uint8_t unknown_068[0x78 - 0x68];
    double projected_position_78;
    double source_position_80;
    double projected_position_88;
    uint8_t unknown_090[0xA8 - 0x90];
    double copied_heading_a8;
    double copied_direction_b0;
    uint8_t unknown_0b8[0xC0 - 0xB8];
    double value_c0;
} FtInitialCarAuxiliaryState;

typedef struct FtInitialCarStateSource {
    double position_00;
    double position_08;
    double position_10;
    uint8_t unknown_018[0xF8 - 0x18];
    double heading_f8;
    uint8_t unknown_100[0x110 - 0x100];
    double direction_110;
    uint8_t unknown_118[FT_CAR_STATE_SIZE - 0x118];
} FtInitialCarStateSource;
#pragma pack(pop)

void PrepareWorldObjectComponentsByOffset41B350(void);
FtAddress32 ft_sim_initialize_renderer_byte_lookup(void);
void ft_sim_create_world_objects(void);
extern FtAddress32 g_world_object_component_table;

extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena, uint32_t size);
extern void ft_app_fatal_out_of_memory(void);
extern long ft_scene_allocate_world_spatial_object(FtAddress32 owner_slot, FtAddress32 bounds, FtAddress32 user, unsigned long field_1e, unsigned long field_20, long radius, unsigned long field_24);
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
extern long ft_scene_insert_world_spatial_object(void *owner_slot);
extern void ft_diag_debug_log(const char *format, ...);
extern long ft_sound_start_positional_sound(long a0, long a1, long a2, long a3, long a4, long a5, long a6, float a7, float a8);
extern int32_t g_race_speed_range_rule_mode;
extern long g_FtObservedAbsoluteData_00563CF4;
extern uint8_t g_FtObservedAbsoluteData_00563C30[12];
extern uint8_t g_FtObservedAbsoluteData_00553030[4];
extern uint8_t g_FtObservedAbsoluteData_00563D28[8];
extern uint8_t g_FtObservedAbsoluteData_00563D38[8];
extern int32_t g_sim_participant0_speed_range_flag;
extern int32_t g_sim_participant1_speed_range_flag;
extern uint8_t g_FtObservedAbsoluteData_00525E18[40];
extern uint8_t g_FtOpaqueZeroFillRegion_00525E50[8];
extern FtAddress32 g_sim_animated_object_count_pointer;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    int32_t arena_index,
    uint32_t size);
extern FtAddress32 ft_gfx_initialize_byte_selection_lookup_table(FtAddress32 table);
extern uint32_t g_FtArenaAllocatedByteCountByOffset494960;
extern FtAddress32 g_FtRendererByteLookupAllocationByOffset563CF8;
extern FtAddress32 g_FtRendererStateByOffset568C34;
extern FtAddress32 g_FtRenderDataByOffset5C53C4;
extern FtAddress32 g_world_renderer_state;
extern FtAddress32 g_world_dword_pool1000;
extern FtAddress32 g_level_color_file_buffer;
extern long g_race_render_configuration_group;
extern long g_FtRaceModeByOffset55306C;
extern long g_race_display_mode_code;
extern long g_race_render_configuration_index;
extern long g_sim_opponent_configuration_index;
extern FtAddress32 g_sim_animated_object_transforms;
extern long g_FtWorldRecordCountByOffset54F954;
extern long g_FtWorldRecordCountByOffset563CF0;
extern long g_FtWorldRecordCountByOffset563D78;
extern FtAddress32 g_level_mesh_data;
extern long g_app_selected_track_index;
extern FtAddress32 g_sim_animation_sequence_table;
extern FtAddress32 g_car_state_base;
extern FtAddress32 g_car_world_object_base;
extern FtAddress32 g_race_participant_base;
extern long g_sim_active_car_count;
extern FtAddress32 g_FtCarObjectTransformRecordBaseByOffset552F20;
extern int32_t g_app_system_font_handles[8];
extern long g_FtRaceModeByOffset552F10;
extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern unsigned char g_FtObservedAbsoluteData_00525E68[44];
extern long g_race_is_mip_mapping_enabled;
extern unsigned char g_FtObservedAbsoluteData_0054F904[4];
extern unsigned char g_FtObservedAbsoluteData_0054F974[8];
extern long g_FtObservedAbsoluteData_0054F9B8;
extern unsigned char g_FtObservedAbsoluteData_00553070[12];
extern unsigned char g_FtObservedAbsoluteData_00553084[4];
extern unsigned char g_FtObservedAbsoluteData_005530F0[200];
extern long g_FtObservedAbsoluteData_00553460;
extern unsigned char g_FtObservedAbsoluteData_00553780[12];
extern unsigned char g_FtObservedAbsoluteData_00563C64[12];
extern long g_FtObservedAbsoluteData_00563DA0;
extern unsigned char g_FtObservedAbsoluteData_00527F80[];
extern unsigned char g_FtObservedAbsoluteData_005537D0[];
extern unsigned char g_FtObservedAbsoluteData_0058C4E0[];
extern unsigned char g_FtObservedAbsoluteData_005C2710[];
extern long g_keyboard_cheat_toggle_flags[10];
extern long g_race_render_configuration_index_table[];
extern unsigned char g_FtObservedInitializedBlock_00498388[208];
extern char g_track_region_name[128];
extern char g_track_directory_prefix[];
extern void *ft_scene_initialize_world_memory_pools(void);
extern long ft_scene_initialize_world_spatial_index(long, long, long);
extern long ft_scene_build_texture_mipmaps(FtAddress32 *, long, long, long, long, long, long, const void *, const unsigned char *);
extern void ft_scene_load_or_build_palette_conversion_table(void *, const unsigned char *);
extern int sprintf(char *, const char *, ...);
extern long ft_render_configure_software_render_target(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern long ft_render_lft_text(const char *, long, long, long);
enum {
    FT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE = 0x20,
    FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE = 0x1900,
    FT_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320,
    FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE = 0x27100
};
extern unsigned char g_dynamic_world_object_bounds_storage[0x27100];
extern unsigned long g_FtDynamicWorldOwnerSlotsByOffset54F994;
extern unsigned char g_dynamic_world_objects[20000];
static __inline void EnsureDynamicWorldOwnerSlots(unsigned long allocation)
{
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }
}
enum {
    FT_WORLD_OBJECT_SLOT_SIZE = 0x20,
    FT_WORLD_OBJECT_SLOT_STORAGE_SIZE = 0x5780,
    FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_SIZE = 0x34,
    FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_COUNT = 700,
    FT_WORLD_OBJECT_SHARED_BOUNDS_STORAGE_SIZE =
        FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_SIZE *
        FT_WORLD_OBJECT_SHARED_BOUNDS_RECORD_COUNT
};
extern int32_t g_FtWorldObjectSlotCountByOffset5532F0;
extern FtAddress32 g_FtWorldObjectSlotRecordsByOffset563CEC;
extern uint8_t g_FtWorldObjectSharedBoundsByOffset568C40[];
extern void ft_app_configure_race_participant_vehicles(void);
extern FtAddress32 g_car_placement_data;
extern FtAddress32 g_car_mesh_data;
extern FtAddress32 g_car_motion_base;
extern FtAddress32 g_car_mesh_asset_table_anchor;
extern FtAddress32 g_ghost_wheel_mesh_table_anchor[44];
extern unsigned char g_FtObservedAbsoluteData_00563DAC[4];
extern unsigned char g_FtObservedAbsoluteData_00553300[176];
extern unsigned char g_FtObservedAbsoluteData_005533B0[176];
extern unsigned char g_FtObservedInitializedBlock_004924F8[1152];
extern unsigned char g_FtObservedAbsoluteData_00492978[104];
extern unsigned char g_FtOpaqueZeroFillRegion_0054F9F0[13200];
extern int abs(int value);
extern long g_FtRaceParticipantCountByOffset5287F8;
extern long g_FtWorldRenderWidthScaleByOffset552D80;
extern long g_app_vehicle_initial_motion_values[12];
extern unsigned char g_FtObservedInitializedBlock_00497290[32];
extern unsigned char g_FtObservedAbsoluteData_005530BC[12];
extern double g_dynamic_world_reference_position0;
extern double g_dynamic_world_reference_position1;
extern double g_dynamic_world_reference_position2;
extern double g_car_physics_accumulator0;
extern double g_car_physics_accumulator1;
extern double g_car_physics_accumulator2;
extern FtAddress32 g_car_auxiliary_state_base;
extern int32_t g_dynamic_world_object_distance_gate_flag;
extern void ft_app_select_race_render_configuration(void);
extern long ft_render_software_renderer_dispatch20(void *descriptor,
    unsigned long current_handle);
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern uint8_t g_FtObservedAbsoluteData_00563BD0[20];
extern long *g_FtObservedAbsoluteData_00563D94;
extern uint8_t g_FtObservedAbsoluteData_00563D44[16];
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern long g_FtObservedAbsoluteData_00563BF8;
extern FtAddress32 g_FtObservedAbsoluteData_005285E0[536];
extern unsigned char g_FtObservedAbsoluteData_004974D8[];
extern unsigned char g_FtObservedAbsoluteData_00497718[];
extern unsigned char g_FtObservedAbsoluteData_00497958[];
extern unsigned char g_FtObservedAbsoluteData_00497C08[];
extern unsigned char g_FtObservedAbsoluteData_00497C78[];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern FtAddress32 g_app_system_graphics_data;
extern FtAddress32 g_app_system_graphics2_data;
extern FtAddress32 g_app_pokal_pic_data;

#endif
