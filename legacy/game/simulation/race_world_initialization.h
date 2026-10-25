#ifndef FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#define FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#include "base_types.h"
#include "reconstruction/global_data_links.h"
#include "simulation/car.h"
#include "reconstruction/absolute_symbols.h"
#include <stdlib.h>
#include <string.h>
#include "world/world.h"
#include <math.h>
#include "math/game_math.h"

#include "simulation/world_object_records.h"

#pragma pack(push, 4)
/** Composantes extraites du mot de genre d'un objet de placement (12 octets par objet). */
typedef struct FtWorldObjectComponents {
    unsigned long component_12_15; /**< Bits 12 à 15, passés à l'objet spatial de l'objet. */
    unsigned long component_16_23; /**< Bits 16 à 23. */
    unsigned long component_24_31; /**< Bits 24 à 31. */
} FtWorldObjectComponents;

/** Objet spatial d'un flocon ou d'une goutte (world_object_pools.c), 32 octets. */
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

/** En-tête d'une zone de météo : deux mots remis à zéro par caméra. */
typedef struct FtWeatherBoundsHeader { int32_t first; int32_t second; } FtWeatherBoundsHeader;

/** Tailles des enregistrements de voiture. */
enum FtSimCarRecordSize {
    FT_CAR_AUXILIARY_STATE_SIZE = 0xC8,
    FT_CAR_STATE_SIZE = 0x484C
};
#pragma pack(pop)

void ft_sim_split_placement_kind_components(void);
FtAddress32 ft_sim_initialize_renderer_byte_lookup(void);
void ft_sim_create_world_objects(void);
extern FtAddress32 g_world_object_component_table;

extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena, uint32_t size);
extern void ft_app_fatal_out_of_memory(void);
extern long ft_scene_allocate_world_spatial_object(FtAddress32 owner_slot, FtAddress32 bounds, FtAddress32 user, unsigned long object_kind, unsigned long track_segment, long radius, unsigned long component_value);
extern long ft_scene_insert_world_spatial_object(void *owner_slot);
extern void ft_diag_debug_log(const char *format, ...);
extern long ft_sound_start_positional_sound(long a0, long a1, long a2, long a3, long a4, long a5, long a6, float a7, float a8);
extern int32_t g_race_speed_range_rule_mode;
extern long g_sim_weather_phase;
extern int32_t g_sim_participant0_speed_range_flag;
extern int32_t g_sim_participant1_speed_range_flag;
extern uint8_t g_sim_weather_sound_handles[8];
extern FtAddress32 g_sim_level_placements;
extern FtAddress32 g_race_memory_arena;
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    int32_t arena_index,
    uint32_t size);
extern FtAddress32 ft_gfx_initialize_byte_selection_lookup_table(FtAddress32 table);
extern uint32_t g_game_arena_allocated_byte_count;
extern FtAddress32 g_race_transparent_overlay_table;
extern FtAddress32 g_race_color_blend_table;
extern FtAddress32 g_world_color_blend_table;
extern FtAddress32 g_world_renderer_state;
extern FtAddress32 g_world_dword_pool1000;
extern FtAddress32 g_level_color_file_buffer;
extern long g_race_render_configuration_group;
extern int32_t g_race_is_two_players;
extern long g_race_display_mode_code;
extern long g_race_render_configuration_index;
extern int32_t g_sim_opponent_configuration_index;
extern FtAddress32 g_sim_level_object_transforms;
extern long g_sim_collision_object_count;
extern long g_sim_world_object_sound_count;
extern long g_sim_world_object_kind_count;
extern FtAddress32 g_level_mesh_data;
extern int32_t g_app_selected_track_index;
extern FtAddress32 g_sim_level_pos_entries;
extern FtAddress32 g_car_state_base;
extern FtAddress32 g_car_world_object_base;
extern FtAddress32 g_race_participant_base;
extern int32_t g_sim_active_car_count;
extern FtAddress32 g_race_car_object_transforms;
extern int32_t g_app_system_font_handles[8];
extern long g_race_network_mode;
extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_race_color_lookup_table;
extern FtAddress32 g_render_active_color_lookup_table;
extern int32_t g_render_lft_font_slots[13093];
extern long g_race_is_mip_mapping_enabled;
extern long g_sim_lens_flare_count;
extern FtAddress32 g_sim_lens_flare_objects;
extern long g_sim_unread_world_reset_word;
extern unsigned char g_sim_car_special_bounds[];
extern unsigned char g_sim_car_wheel_meshes[];
extern unsigned char g_sim_car_shadow_bounds[];
extern FtSimCarNameSprite g_sim_car_name_sprites[8];
extern long g_keyboard_cheat_toggle_flags[10];
extern long g_race_render_configuration_index_table[];
extern char g_track_region_name[12];
extern long g_race_end_fade_countdown;
extern long g_race_view_height;
extern long g_ghost_frame_cursor;
extern long g_race_is_single_view;
extern long g_race_view_height_scale;
extern FtAddress32 g_race_track_segments;
extern double g_race_results_panel_angle_rad;
extern FtAddress32 g_race_car_body_transforms;
extern long g_race_track_effect_emitter_count;
extern long g_race_car_arrow_bounds[14];
extern FtAddress32 g_race_car_wheel_transforms;
extern char g_track_directory_prefix[];
extern void *ft_scene_initialize_world_memory_pools(void);
extern long ft_scene_initialize_world_spatial_index(long, long, long);
extern long ft_scene_build_texture_mipmaps(FtAddress32 *, long, long, long, long, long, long, const void *, const unsigned char *);
extern void ft_scene_load_or_build_palette_conversion_table(void *, const unsigned char *);
extern int sprintf(char *, const char *, ...);
extern long ft_render_configure_software_render_target(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern int32_t ft_render_lft_text(const char *, int32_t, int32_t, int32_t);
/** Disposition de la réserve des objets dynamiques (world_object_pools.c). */
enum FtSimDynamicWorldPoolLayout {
    FT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE = 0x20,
    FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE = 0x1900,
    FT_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320,
    FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE = 0x27100
};
extern unsigned char g_dynamic_world_object_bounds_storage[0x27100];
extern unsigned long g_sim_dynamic_world_owner_slots;
extern unsigned char g_dynamic_world_objects[20000];
static __inline void ensure_dynamic_world_owner_slots(unsigned long allocation)
{
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }
}
/** Disposition de l'anneau des traces de pneus (world_object_slot_pool.c). */
enum FtSimSkidMarkPoolLayout {
    FT_SIM_SKID_MARK_COUNT = 700,
    FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE = 0x20,
    FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE,
    FT_SIM_SKID_MARK_GEOMETRY_SIZE = 196,
    FT_SIM_SKID_MARK_GEOMETRY_STORAGE_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_GEOMETRY_SIZE
};
extern int32_t g_sim_skid_mark_next_index;
extern FtAddress32 g_sim_skid_mark_spatial_slots;
extern uint8_t g_sim_skid_mark_geometry[];
extern void ft_app_configure_race_participant_vehicles(void);
extern FtAddress32 g_car_placement_data;
extern FtAddress32 g_car_mesh_data;
extern FtAddress32 g_car_motion_base;
extern FtAddress32 g_car_mesh_asset_table_anchor;
extern FtAddress32 g_ghost_wheel_mesh_table_anchor[44];
extern unsigned char g_sim_car_direction_tables[13200];
extern int abs(int value);
extern int32_t g_sim_track_segment_count;
extern long g_race_view_width_scale;
extern long g_app_vehicle_initial_motion_values[12];
extern long g_sim_first_car_start_position[3];
extern double g_dynamic_world_reference_position0;
extern double g_dynamic_world_reference_position1;
extern double g_dynamic_world_reference_position2;
extern double g_car_physics_accumulator0;
extern double g_car_physics_accumulator1;
extern double g_car_physics_accumulator2;
extern FtAddress32 g_sim_car_camera_base;
extern int32_t g_dynamic_world_object_distance_gate_flag;
extern void ft_app_select_race_render_configuration(void);
extern long ft_render_manage_software_resource_handle(void *descriptor,
    unsigned long current_handle);
extern FtAddress32 g_app_s_pan_gfx_pic_data;
extern FtAddress32 g_app_n_pan_gfx_pic_data;
extern FtAddress32 g_app_h_pan1_pic_data;
extern FtAddress32 g_app_h_pan2_pic_data;
extern FtAddress32 g_app_s_signs_pic_data;
extern FtAddress32 g_app_n_signs_pic_data;
extern FtAddress32 g_app_h_signs_pic_data;
extern FtAddress32 g_app_system_graphics_data;
extern FtAddress32 g_app_system_graphics2_data;
extern FtAddress32 g_app_pokal_pic_data;

#endif
