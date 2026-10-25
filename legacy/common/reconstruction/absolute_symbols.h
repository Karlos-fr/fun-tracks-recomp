/**
 * @file absolute_symbols.h
 * @brief Déclarations partagées de globales de l'original, héritées du decomp.
 *
 * Généré à l'origine depuis les preuves de symboles du decomp, ce fichier n'est plus généré :
 * il ne garde que les déclarations encore employées (les autres ont été retirées à l'étape 4).
 * Chaque globale est définie dans le fichier de son module ; l'adresse d'origine et l'état de
 * la preuve suivent chaque déclaration.
 */
#ifndef FUNTRACKS_ABSOLUTE_SYMBOLS_H
#define FUNTRACKS_ABSOLUTE_SYMBOLS_H

#include "base_types.h"
#include "renderer/software_render_parameters.h"

extern const double g_sim_zero_double_constant; /* 0x00479398, proven */
extern long g_app_high_resolution_timer_available; /* 0x00493700, proven */
extern long g_application_lifecycle_phase; /* 0x00493714, proven */
extern long g_application_clock_milliseconds; /* 0x0049371C, proven */
extern long g_application_initialization_dispatched; /* 0x00493790, proven */
extern long g_application_shutdown_completed; /* 0x00493794, proven */
extern unsigned char g_app_flying_parts_smoke_frames[400]; /* 0x004980F8, proven_role_not_named */
extern unsigned char g_app_flying_parts_flame_frames[256]; /* 0x00498288, proven_role_not_named */
extern int32_t g_FtWorldState49C9A4; /* 0x0049C9A4, proven_role_not_named */
extern int32_t g_FtWorldState49C9B4; /* 0x0049C9B4, proven_role_not_named */
extern int32_t g_raster_edge_rows_allocated; /* 0x004B3CDC, proven */
extern int32_t g_direct_input_timer_mode_enabled; /* 0x004BA654, proven */
extern uint8_t g_keyboard_code_to_text[84]; /* 0x004BA658, proven */
extern int32_t g_graphics_width; /* 0x004BA6D8, proven */
extern int32_t g_graphics_height; /* 0x004BA6DC, proven */
extern int32_t g_graphics_color_depth; /* 0x004BA6E0, proven */
extern int32_t g_graphics_back_buffer_count; /* 0x004BA6E4, proven */
extern int32_t g_sound_system_state; /* 0x004BA79C, proven */
extern char g_diag_default_debug_log_file_name[256]; /* 0x004BAB80, proven */
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_diag_debug_log_switches;
extern long g_render_lookup_edges_allocated; /* 0x004BACDC, proven_role_not_named */
extern long g_render_sample_edges_allocated; /* 0x004BACE0, proven_role_not_named */
extern uint8_t g_render_lookup_span_carry; /* 0x004BAD58, proven_role_not_named */
extern uint32_t g_render_lookup_span_step; /* 0x004BAD5C, proven_role_not_named */
extern FtAddress32 g_render_lookup_span_source; /* 0x004BAD60, proven_role_not_named */
extern FtAddress32 g_render_lookup_span_table; /* 0x004BAD64, proven_role_not_named */
extern uint8_t g_render_sample_span_carry; /* 0x004BAEF4, proven_role_not_named */
extern uint32_t g_render_sample_span_step; /* 0x004BAEF8, proven_role_not_named */
extern FtAddress32 g_render_sample_span_source; /* 0x004BAEFC, proven_role_not_named */
extern FtAddress32 g_l3d_named_record_list_head; /* 0x004BAF0C, proven */
extern int32_t g_FtPaletteGreenChromaRatioByIndex[256]; /* 0x004BDD60, proven */
extern int32_t g_gfx_is_sound_queue_enabled; /* 0x004BE874, proven_role_not_named */
extern double g_menu_start_race_fade_time; /* 0x004BE8A0, proven_role_not_named */
extern double g_menu_quit_fade_time; /* 0x004BE8C0, proven_role_not_named */
extern int32_t g_app_max_doubled_chunk_size; /* 0x004C4C54, proven_role_not_named */
extern int32_t g_menu_input_lock_time; /* 0x004C4E5C, proven_role_not_named */
extern FtAddress32 g_input_state_byte_table_base; /* 0x004C50E0, proven */
extern int32_t g_menu_sound_queue_flag_address; /* 0x004C50F4, proven_role_not_named */
extern long g_application_subsystems_initialized; /* 0x004C5390, proven */
extern FtAddress32 g_game_main_window; /* 0x004C539C, proven */
extern int32_t g_FtRasterizerFlagByOffset50DD6C; /* 0x0050DD6C, proven_role_not_named */
extern FtAddress32 g_keyboard_text_ring_cursor; /* 0x0050DE10, proven */
extern FtCodePtr32 g_keyboard_event_hook; /* 0x0050DE14, proven_role_not_named */
extern uint8_t g_keyboard_text_ring[65]; /* 0x0050DE18, proven */
extern uint8_t g_keyboard_key_states[256]; /* 0x0050DE60, proven */
extern uint32_t g_keyboard_repeat_delay_ms; /* 0x0050DF64, proven_role_not_named */
extern uint32_t g_keyboard_repeat_interval_ms; /* 0x0050E274, proven_role_not_named */
extern FtCodePtr32 g_direct_input_timer_poll_hook; /* 0x0050E678, proven_role_not_named */
extern uint32_t g_direct_input_timer_period_ms; /* 0x0050E67C, proven */
extern FtCodePtr32 g_graphics_backend_slot00_by_offset; /* 0x0050EB68, proven */
extern FtCodePtr32 g_graphics_backend_initialize; /* 0x0050EB6C, proven */
extern FtCodePtr32 g_graphics_backend_slot08_by_offset; /* 0x0050EB70, proven */
extern FtCodePtr32 g_graphics_backend_slot0c_by_offset; /* 0x0050EB74, proven */
extern FtCodePtr32 g_graphics_backend_slot10_by_offset; /* 0x0050EB78, proven */
extern FtCodePtr32 g_graphics_backend_slot18_by_offset; /* 0x0050EB80, proven */
extern FtCodePtr32 g_graphics_backend_slot1c_by_offset; /* 0x0050EB84, proven */
extern FtCodePtr32 g_graphics_backend_slot20_by_offset; /* 0x0050EB88, proven */
extern FtCodePtr32 g_graphics_backend_slot24_by_offset; /* 0x0050EB8C, proven */
extern FtCodePtr32 g_graphics_backend_slot28_by_offset; /* 0x0050EB90, proven */
extern FtCodePtr32 g_graphics_backend_slot2c_by_offset; /* 0x0050EB94, proven */
extern FtCodePtr32 g_graphics_backend_palette_or_upload; /* 0x0050EB98, proven */
extern FtCodePtr32 g_graphics_backend_restore_surfaces; /* 0x0050EB9C, proven */
extern FtCodePtr32 g_software_renderer_post_initialize; /* 0x0050EBA0, proven */
extern FtCodePtr32 g_software_renderer_slot04_by_offset; /* 0x0050EBA4, proven */
extern FtCodePtr32 g_software_renderer_slot08_by_offset; /* 0x0050EBA8, proven */
extern FtCodePtr32 g_software_renderer_slot0c_by_offset; /* 0x0050EBAC, proven */
extern FtCodePtr32 g_software_renderer_configure_target; /* 0x0050EBB0, proven */
extern FtCodePtr32 g_software_renderer_set_viewport; /* 0x0050EBB4, proven */
extern FtCodePtr32 g_software_renderer_slot18_by_offset; /* 0x0050EBB8, proven */
extern FtCodePtr32 g_software_renderer_slot1c_by_offset; /* 0x0050EBBC, proven */
extern FtCodePtr32 g_software_renderer_slot20_by_offset; /* 0x0050EBC0, proven */
extern FtCodePtr32 g_software_renderer_slot24_by_offset; /* 0x0050EBC4, read_proven_writer_unresolved */
extern FtCodePtr32 g_software_renderer_slot28_by_offset; /* 0x0050EBC8, read_proven_writer_unresolved */
extern FtCodePtr32 g_software_renderer_slot2c_by_offset; /* 0x0050EBCC, read_proven_writer_unresolved */
extern FtCodePtr32 g_software_renderer_slot30_by_offset; /* 0x0050EBD0, read_proven_writer_unresolved */
extern FtCodePtr32 g_software_renderer_slot34_by_offset; /* 0x0050EBD4, proven */
extern FtCodePtr32 g_software_renderer_slot38_by_offset; /* 0x0050EBD8, proven */
extern FtCodePtr32 g_software_renderer_slot3c_by_offset; /* 0x0050EBDC, proven */
extern FtCodePtr32 g_software_renderer_slot40_by_offset; /* 0x0050EBE0, proven */
extern FtCodePtr32 g_software_renderer_slot44_by_offset; /* 0x0050EBE4, proven */
extern FtCodePtr32 g_software_renderer_apply_config; /* 0x0050EBE8, proven */
extern FtCodePtr32 g_software_renderer_get_config; /* 0x0050EBEC, proven */
extern long g_sound_disabled; /* 0x0050ED40, proven */
extern FtAddress32 g_sound_resource_bank_table_anchor[8]; /* 0x0050F528, proven */
extern FtAddress32 g_software_renderer_resource_free_slot_table_anchor[2000]; /* 0x00512C58, proven */
extern uint32_t g_software_renderer_resource_descriptor_scratch_anchor[16]; /* 0x00514B98, proven */
extern unsigned long g_software_renderer_resource_handle_pool_anchor[6000]; /* 0x00514BD8, proven */
extern FtAddress32 g_software_renderer_resource_free_slot_cursor; /* 0x0051A998, proven */
extern long g_render_lookup_cleared_word; /* 0x0051A9CC, proven_role_not_named */
extern FtAddress32 g_render_lookup_upper_edge; /* 0x0051A9D8, proven_role_not_named */
extern FtAddress32 g_render_lookup_long_edge; /* 0x0051A9DC, proven_role_not_named */
extern FtAddress32 g_render_lookup_lower_edge; /* 0x0051A9E0, proven_role_not_named */
extern long g_render_sample_cleared_word; /* 0x0051AA50, proven_role_not_named */
extern FtAddress32 g_render_sample_upper_edge; /* 0x0051AA5C, proven_role_not_named */
extern FtAddress32 g_render_sample_long_edge; /* 0x0051AA60, proven_role_not_named */
extern FtAddress32 g_render_sample_lower_edge; /* 0x0051AA64, proven_role_not_named */
extern struct FtDefaultResourceRecord g_render_default_resource_record; /* 0x0051AAE0, proven */
extern uint32_t g_render_unread_hash_table[4]; /* 0x0051FC20, proven_role_not_named */
extern FtAddress32 g_render_ds_chunk_cursor; /* 0x0051FCD4, proven */
extern FtAddress32 g_render_image_page_list_head; /* 0x0051FE40, proven */
extern uint32_t g_render_registry_row_buckets; /* 0x0051FF58, proven_role_not_named */
extern FtAddress32 g_sound_mixer_workspace_allocation; /* 0x005203E4, proven */
extern FtAddress32 g_sound_mixer_auxiliary_allocation; /* 0x0052040C, proven_role_not_named */
extern FtAddress32 g_resource_chunk_cursor; /* 0x0052560C, proven */
extern int32_t g_game_is_race_running; /* 0x00525E5C, proven_role_not_named */
extern FtAddress32 g_level_color_file_buffer; /* 0x0054F900, proven */
extern int32_t g_game_unread_graphics_error_flag; /* 0x0054F970, proven_role_not_named */
extern uint8_t g_sim_car_direction_tables[13200];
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
extern FtAddress32 g_race_participant_base; /* 0x00552FFC, proven */
extern uint32_t g_frame_width; /* 0x00553000, proven */
extern int32_t g_game_race_loading_step; /* 0x00553290, proven_role_not_named */
extern FtAddress32 g_level_shadow_data; /* 0x00563BE4, proven */
extern int32_t g_game_is_race_ending; /* 0x00563BF4, proven_role_not_named */
extern uint32_t g_frame_height; /* 0x00563C10, proven */
extern int32_t g_game_is_frontend_running; /* 0x00563C3C, proven_role_not_named */
extern FtAddress32 g_car_motion_base; /* 0x00563D54, proven */
extern int32_t g_game_is_frontend_done; /* 0x00563DA4, proven_role_not_named */
extern FtAddress32 g_frame_buffer; /* 0x00563DB0, proven */
extern FtAddress32 g_car_state_base; /* 0x00563DC0, proven */
extern FtAddress32 g_car_mesh_asset_table_anchor; /* 0x00563DD0, proven */
extern FtAddress32 g_car_world_object_base; /* 0x00563DFC, proven */
extern char g_graphics_error_buffer_anchor[256]; /* 0x0058C3C0, proven_role_not_named */
extern uint32_t g_car_mesh_buffer_anchor[22000]; /* 0x0058C8B0, proven */
extern int32_t g_game_lifecycle_state; /* 0x005C2164, proven */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DE8; /* 0x005C2DE8, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DEC; /* 0x005C2DEC, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2DF4; /* 0x005C2DF4, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2F14; /* 0x005C2F14, proven_role_not_named */
extern FtAddress32 g_FtWorkAllocationByOffset5C2F18; /* 0x005C2F18, proven_role_not_named */
extern unsigned char g_collision_spatial_scratch[400]; /* 0x005C2F40, proven_role_not_named */
extern int32_t g_script_player_memory_arena_index; /* 0x005C30D0, proven */
extern FtAddress32 g_raster_plain_edge_rows; /* 0x005C42E8, proven_role_not_named */
extern FtAddress32 g_raster_textured_edge_rows; /* 0x005C42EC, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F0; /* 0x005C42F0, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F4; /* 0x005C42F4, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42F8; /* 0x005C42F8, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C42FC; /* 0x005C42FC, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4310; /* 0x005C4310, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4314; /* 0x005C4314, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C4318; /* 0x005C4318, proven_role_not_named */
extern FtCodePtr32 g_FtSoftwareRasterizerBranchTargetByOffset5C431C; /* 0x005C431C, proven_role_not_named */
extern FtAddress32 g_race_world_render_data; /* 0x005C43C0, proven_role_not_named */
extern int32_t g_world_memory_pool_descriptor_count; /* 0x005C5380, proven */
extern FtAddress32 g_world_transparent_overlay_table; /* 0x005C5384, proven_role_not_named */
extern FtAddress32 g_world_record_pool_base; /* 0x005C538C, proven */
extern FtAddress32 g_world_owned_allocation_table; /* 0x005C53A0, proven */
extern int32_t g_world_owned_allocation_count; /* 0x005C53A4, proven */
extern FtAddress32 g_diag_debug_log_stream; /* 0x005C5458, proven */
extern FtAddress32 g_memory_arena_table[256]; /* 0x005C5470, proven */

#endif /* FUNTRACKS_ABSOLUTE_SYMBOLS_H */
