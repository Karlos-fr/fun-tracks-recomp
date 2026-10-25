/* Audit 2026-10-17: reconstructed bodies 0x004185E0-0x00419A7F inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Race loading screen, asset loading and level bundle setup routines.
 *
 * Reconstructed scope: 0x004185E0-0x00419A7F; original object boundary unproven
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "application/race_loading.h"
#include "settings/game_settings.h"
/* Recomp (étape 3) : déclarations prouvées (uint32_t) ; ce fichier les déclarait en int, d'où
 * les conversions en long des macros ci-dessous, qui gardent l'arithmétique signée. */
#include "reconstruction/absolute_symbols.h"
#include "audio/cd_audio.h"
/*
 * Draws the track loading screen and composes its progress text regions.
 *
 * Probable original compilation unit: 0x00418450-0x00418BD0
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#include "base_types.h"

extern int sprintf(char *destination, const char *format, ...);

extern void ft_gfx_reset_region_node_chain(void);
extern void ft_gfx_append_region_node(
    int x,
    int row,
    int width,
    int vertical_offset,
    int remap_mode);
extern void ft_gfx_render_region_node_chain_to_buffer(
    FtAddress32 target_base,
    int row_stride_bytes);
extern void ft_gfx_upload_level_palette_and_sync_render_state(void);
extern int ft_render_measure_lft_text_width(const char *text, int font_slot);
extern int ft_render_lft_text(
    const char *text,
    int font_slot,
    int x,
    int y);
extern int ft_render_configure_software_render_target(
    FtAddress32 target,
    int width,
    int height,
    int parameter4,
    int bits_per_pixel);
extern int ft_render_software_renderer_dispatch1c(
    int resource,
    const int *position,
    int transform);
extern int ft_gfx_present_frame_impl(void);

#define FT_UCHAR_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_INT_AT(address) (*(int *)(uintptr_t)(address))
extern char g_FtString00494AC0[];
extern char g_FtString00495398[];
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern int g_app_shutdown_renderer_handles[];
extern int g_app_additional_shutdown_renderer_handle;
extern int32_t g_app_system_font_handles[8];
/* Declaration order preserves MSVC 4.2 width-first products. */
extern FtAddress32 g_FtObservedAbsoluteData_00563C58;
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_FtRendererStateByOffset568C34;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

#define FT_TRACK_NAME_TEXTS g_FtString00494AC0
#define FT_LOADING_TEXTS g_FtString00495398
#define FT_PERCENT_FORMAT "%s"

#define FT_SOURCE_PICTURE g_FtSessionTrackedAllocationByOffset525E94
#define FT_COLOR_LOOKUP g_FtColorLookupTableByOffset525E64
#define FT_TRACK_LOADING_RESOURCE_A g_app_shutdown_renderer_handles[0]
#define FT_TRACK_LOADING_RESOURCE_B g_app_shutdown_renderer_handles[1]
#define FT_TRACK_LOADING_RESOURCE_C g_app_shutdown_renderer_handles[2]
#define FT_TRACK_LOADING_RESOURCE_D g_app_shutdown_renderer_handles[3]
#define FT_TRACK_LOADING_RESOURCE_E g_app_additional_shutdown_renderer_handle
#define FT_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_PROMPT_FONT_SLOT g_app_system_font_handles[1]
#define FT_BLUE_LIGHT_FONT_HANDLE g_app_system_font_handles[3]
#define FT_FRAME_WIDTH ((long)g_frame_width)
#define FT_FRAME_HEIGHT ((long)g_frame_height)
#define FT_LEVEL_DESCRIPTOR g_FtObservedAbsoluteData_00563C58
#define FT_RACE_LARGE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_FRAME_BUFFER g_frame_buffer
#define FT_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_LANGUAGE_INDEX g_settings_race.language
#define FT_ACTIVE_COLOR_LOOKUP g_FtActiveColorLookupTableByOffset5C80A8

/* Origine : 0x004185E0 DrawTrackLoadingScreen. */
/*
 * Draws the localized track loading screen, including the background frame,
 * title text, loading caption, progress regions and final frame presentation.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_draw_track_loading_screen(void)
{
    int locals[16];
    int index;
    int count;
    int width;
    int height;
    int value;
    int track_text_width;
    int loading_text_width;
    unsigned char *source;
    unsigned char *destination;
    unsigned char *lookup;
    char *text;
    const char *track_name;
    const char *loading_text;

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            source = FT_UCHAR_PTR(FT_SOURCE_PICTURE);
            destination = FT_UCHAR_PTR(FT_FRAME_BUFFER);
            destination[index] = source[index + 846];
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    ft_gfx_upload_level_palette_and_sync_render_state();

    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ft_render_configure_software_render_target(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        8);

    locals[0] = 0;
    locals[1] = 0;
    ft_render_software_renderer_dispatch1c(FT_TRACK_LOADING_RESOURCE_A, &locals[0], 0);

    width = FT_FRAME_WIDTH - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 8);
    locals[0] = width << 8;
    locals[1] = 0;
    ft_render_software_renderer_dispatch1c(FT_TRACK_LOADING_RESOURCE_B, &locals[0], 0);

    locals[0] = 0;
    height = FT_FRAME_HEIGHT - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 12);
    locals[1] = height << 8;
    ft_render_software_renderer_dispatch1c(FT_TRACK_LOADING_RESOURCE_C, &locals[0], 0);

    locals[0] = (FT_FRAME_WIDTH - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 8)) << 8;
    locals[1] = (FT_FRAME_HEIGHT - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 12)) << 8;
    ft_render_software_renderer_dispatch1c(FT_TRACK_LOADING_RESOURCE_D, &locals[0], 0);

    for (index = 0; index < 480000; ++index) {
        FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
    }

    FT_ACTIVE_COLOR_LOOKUP = FT_COLOR_LOOKUP;

    value = FT_LANGUAGE_INDEX;
    value = value * 8 - value;
    value += FT_SELECTED_TRACK_INDEX;
    value = (value + value * 2) * 5;
    track_name = FT_TRACK_NAME_TEXTS + value;
    /* The calls reuse one buffer; pending argument pushes shift ESP. */
    text = (char *)&locals[3];
    sprintf(text, FT_PERCENT_FORMAT, track_name);

    track_text_width = ft_render_measure_lft_text_width((char *)&locals[3], FT_PROMPT_FONT_SLOT);

    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(FT_FRAME_WIDTH / 3, 0, track_text_width, 18, 0);
    ft_gfx_render_region_node_chain_to_buffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ft_gfx_reset_region_node_chain();
    ft_render_configure_software_render_target(FT_RACE_LARGE_WORK_BUFFER, 320, 320, 480, 8);
    ft_render_lft_text((char *)&locals[3], FT_PROMPT_FONT_SLOT, FT_FRAME_WIDTH / 3 + 13, 30);

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            destination = FT_UCHAR_PTR(FT_FRAME_BUFFER) + index;
            source = FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER);
            value = source[index];
            value <<= 8;
            value += *destination;
            lookup = FT_UCHAR_PTR(FT_RENDERER_STATE);
            *destination = lookup[value];
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    value = FT_LANGUAGE_INDEX;
    value += value;
    value = (value + value * 2) * 5;
    loading_text = FT_LOADING_TEXTS + value;
    text = (char *)&locals[3];
    sprintf(text, FT_PERCENT_FORMAT, loading_text);

    loading_text_width = ft_render_measure_lft_text_width((char *)&locals[3], FT_PROMPT_FONT_SLOT);

    ft_gfx_append_region_node(FT_FRAME_WIDTH / 3, 0, loading_text_width, 45, 1);
    ft_gfx_append_region_node(FT_FRAME_WIDTH / 3, 1, track_text_width, 45, 1);
    ft_gfx_render_region_node_chain_to_buffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ft_gfx_reset_region_node_chain();
    ft_gfx_append_region_node(FT_FRAME_WIDTH / 3, 0, loading_text_width, 95, 0);
    ft_gfx_append_region_node(FT_FRAME_WIDTH / 3, 1, track_text_width, 95, 0);
    ft_gfx_render_region_node_chain_to_buffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ft_gfx_reset_region_node_chain();
    FT_ACTIVE_COLOR_LOOKUP = FT_COLOR_LOOKUP;
    ft_render_lft_text((char *)&locals[3], FT_BLUE_LIGHT_FONT_HANDLE, FT_FRAME_WIDTH / 3 + 13, 57);
    ft_render_lft_text((char *)&locals[3], FT_PROMPT_FONT_SLOT, FT_FRAME_WIDTH / 3 + 13, 107);

    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ft_render_configure_software_render_target(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        8);

    locals[0] = 11264;
    locals[1] = 256;
    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ft_render_software_renderer_dispatch1c(FT_TRACK_LOADING_RESOURCE_E, &locals[0], 0);
    ft_app_update_loading_progress(0);
    ft_gfx_present_frame_impl();
}


typedef signed long int32_t;
typedef unsigned long uint32_t;
typedef unsigned char uint8_t;
typedef uint32_t FtAddress32;

extern FtAddress32 g_frame_buffer;
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern char g_FtString00495398[];
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtRendererStateByOffset568C34;

#define g_FtSourcePictureBase g_FtSessionTrackedAllocationByOffset525E94
#define g_FtFontSlot g_app_system_font_handles[1]
#define g_FtSelectedTextRecord g_settings_race.language
#define g_FtTextRecordTable g_FtString00495398
#define g_FtCompositeSource g_FtRaceLargeWorkBufferByOffset563D40
#define g_FtCompositeLookup g_FtRendererStateByOffset568C34
#define FT_LOADING_FRAME_WIDTH ((long)g_frame_width)

extern void ft_gfx_composite_indexed_rect_with_lookup(
    FtAddress32 source,
    int32_t source_x,
    int32_t source_y,
    int32_t source_right,
    int32_t source_bottom,
    FtAddress32 destination,
    int32_t destination_x,
    int32_t destination_y,
    FtAddress32 color_lookup,
    int32_t source_stride,
    int32_t destination_stride);

/* Origine : 0x00418A10 UpdateLoadingProgress. */
void ft_app_update_loading_progress(long scale)
{
    long x;
    long row;
    long offset;
    long index;
    long center_x;

    row = 0;
    do {
        x = 104;
        do {
            unsigned char *pixel_base;
            index = row * FT_LOADING_FRAME_WIDTH + x;
            pixel_base = (unsigned char *)(index + 0x34e);
            ((unsigned char *)g_frame_buffer)[index] =
                pixel_base[(unsigned long)g_FtSourcePictureBase];
            ++x;
        } while (x < 295);
        ++row;
    } while (row < 27);

    offset = (long)((double)((ft_render_measure_lft_text_width(g_FtTextRecordTable + g_FtSelectedTextRecord * 30, g_FtFontSlot) + 20) * scale) *
        0.011899999999999999);

    ft_gfx_composite_indexed_rect_with_lookup(
        g_FtCompositeSource, 0, 50, FT_LOADING_FRAME_WIDTH / 3 + offset, 75,
        g_frame_buffer, 0, 4, g_FtCompositeLookup, 320,
        FT_LOADING_FRAME_WIDTH);

    center_x = FT_LOADING_FRAME_WIDTH / 3 + offset;
    ft_gfx_composite_indexed_rect_with_lookup(
        g_FtCompositeSource, center_x, 100, 320, 125,
        g_frame_buffer, center_x, 4, g_FtCompositeLookup, 320,
        FT_LOADING_FRAME_WIDTH);

    ft_gfx_present_frame_impl();
}

#include "reconstruction/absolute_symbols.h"

enum {
    FT_RACE_SMALL_WORK_BUFFER_SIZE = 0x13880,
    FT_RACE_LARGE_WORK_BUFFER_SIZE = 0x77880,
    FT_RACE_LARGE_WORK_BUFFER_OFFSET = 0x320,
    FT_RACE_PARTICIPANT_STORAGE_SIZE = 0x344,
    FT_OPEN_BINARY_READ = 0x8000,
    FT_PANORAMA_ALIGNMENT_BYTES = 0x10000,
    FT_SHADOW_ALIGNMENT_BYTES = 0x100,
    FT_GRAPHICS_WIDTH_320 = 320,
    FT_GRAPHICS_HEIGHT_200 = 200,
    FT_GRAPHICS_COLOR_DEPTH_8 = 8
};

extern int sprintf(char *destination, const char *format, ...);
extern int open(const char *path, int flags);
extern int read(int handle, void *buffer, unsigned int count);
extern int close(int handle);
extern long filelength(int handle);
#include <stdlib.h>

extern int32_t ft_platform_create_named_memory_arena(const char *name);
extern FtAddress32 ft_platform_allocate_named_memory_arena_block(
    FtAddress32 arena,
    uint32_t size);
extern void ft_app_fatal_out_of_memory(void);
extern void ft_diag_debug_log(const char *format, ...);
extern FtAddress32 ft_file_load_file_into_tracked_allocation(const char *path);
extern void ft_app_configure_default_320x200_render_target(void);
extern void ft_app_draw_track_loading_screen(void);
extern int32_t ft_render_graphics_backend_dispatch08(void);
extern void ft_app_load_placement_data(void);
extern void ft_app_load_mesh_data(void);
extern void ft_app_load_texture_data(void);
extern void ft_app_load_fonts(void);
extern void ft_app_load_ui_picture_assets(void);
extern void ft_app_load_selected_track_configuration(void);
extern int ft_app_load_level_data_bundle(void);

extern uint32_t g_FtArenaAllocatedByteCountByOffset494960;
extern int32_t g_graphics_width;
extern int32_t g_graphics_height;
extern int32_t g_graphics_color_depth;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 g_sim_animation_sequence_table;
extern long g_race_is_mip_mapping_enabled;
extern int32_t g_FtInitializationStatusByOffset54F970;
extern int32_t g_FtRaceModeByOffset55306C;
extern FtAddress32 g_FtRendererStateByOffset568C34;
extern char g_graphics_error_buffer_anchor[256];
extern FtAddress32 g_FtRaceSmallWorkBufferAByOffset563D90;
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtRaceSmallWorkBufferBByOffset563D88;
extern FtAddress32 g_FtRenderDataByOffset5C43C0;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_FtArenaAllocatedByteCountByOffset494960
#define FT_CANNOT_USE_GRAPHICS_MODE_MESSAGE "Cannot use this graphics mode.\n"
#define FT_LEVEL_POS_FORMAT "LEVELS\\%s%s.POS"
#define FT_LEVEL_TAB_FORMAT "LEVELS\\%s%s.TAB"
#define FT_LEVEL_SHD_FORMAT "LEVELS\\%s%s.SHD"
#define FT_LEVEL_LOADING_ERROR_FORMAT "Error while loading %s\n"
#define FT_LEVEL_PIC_FORMAT "LEVELS\\%s%s.PIC"
#define FT_LEVEL_PAN_FORMAT "LEVELS\\%s%s.PAN"
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_LEVEL_COL_FORMAT "LEVELS\\%s%s.COL"
#define FT_GRAPHICS_WIDTH g_graphics_width
#define FT_GRAPHICS_HEIGHT g_graphics_height
#define FT_GRAPHICS_COLOR_DEPTH g_graphics_color_depth
#define FT_GRAPHICS_OPTION g_FtGraphicsOptionByOffset4BA6E4
#define FT_COLOR_LOOKUP_TABLE g_FtColorLookupTableByOffset525E64
#define FT_SESSION_TRACKED_ALLOCATION g_FtSessionTrackedAllocationByOffset525E94
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_ANIMATION_SEQUENCE_TABLE g_sim_animation_sequence_table
#define FT_LEVEL_COLOR_FILE_BUFFER g_level_color_file_buffer
#define FT_INITIALIZATION_STATUS g_FtInitializationStatusByOffset54F970
#define FT_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_GRAPHICS_ERROR_BUFFER (g_graphics_error_buffer_anchor)
#define FT_RACE_SMALL_WORK_BUFFER_A g_FtRaceSmallWorkBufferAByOffset563D90
#define FT_RACE_LARGE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_RACE_SMALL_WORK_BUFFER_B g_FtRaceSmallWorkBufferBByOffset563D88
#define FT_LEVEL_SHADOW_DATA g_level_shadow_data
#define FT_RENDER_DATA g_FtRenderDataByOffset5C43C0
#define FT_ACTIVE_COLOR_LOOKUP_TABLE \
    g_FtActiveColorLookupTableByOffset5C80A8

#define FT_LEVEL_SHD_ALIGNED_ALLOCATION g_level_shd_aligned_allocation

extern char g_track_region_name[128];
extern long g_graphics_mode_selection;
extern char g_track_directory_prefix[64];
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

extern FtAddress32 ft_platform_allocate_from_memory_arena(
    FtAddress32 arena,
    uint32_t size);
/* Origine : 0x00418B20 InitializeRaceSessionMemoryAndLoadLevel. */
void ft_app_initialize_race_session_memory_and_load_level(void)
{
    FtAddress32 arena;
    FtAddress32 allocation;

    FT_ACTIVE_COLOR_LOOKUP_TABLE = FT_COLOR_LOOKUP_TABLE;
    arena = (FtAddress32)ft_platform_create_named_memory_arena((const char *)0);
    FT_MAIN_MEMORY_ARENA = arena;

    FT_RACE_SMALL_WORK_BUFFER_A = ft_platform_allocate_from_memory_arena(
        arena,
        FT_RACE_SMALL_WORK_BUFFER_SIZE);

    arena = FT_MAIN_MEMORY_ARENA;
    allocation = ft_platform_allocate_from_memory_arena(arena, FT_RACE_LARGE_WORK_BUFFER_SIZE);
    FT_RACE_LARGE_WORK_BUFFER = allocation + FT_RACE_LARGE_WORK_BUFFER_OFFSET;

    arena = FT_MAIN_MEMORY_ARENA;
    FT_RACE_SMALL_WORK_BUFFER_B = ft_platform_allocate_from_memory_arena(
        arena,
        FT_RACE_SMALL_WORK_BUFFER_SIZE);

    arena = FT_MAIN_MEMORY_ARENA;
    allocation = ft_platform_allocate_from_memory_arena(
        arena,
        FT_RACE_PARTICIPANT_STORAGE_SIZE);
    g_race_participant_base = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_RACE_PARTICIPANT_STORAGE_SIZE;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }

    FT_RACE_MODE = 0;
    ft_app_load_selected_track_configuration();
    ft_app_load_level_data_bundle();
}

#include "base_types.h"

void PrepareWorldObjectComponentsByOffset41B350(void);
void ft_track_build_track_surface_geometry(void);
void ft_app_update_loading_progress(int32_t progress);
FtAddress32 ft_sim_initialize_renderer_byte_lookup(void);
void ft_sim_initialize_race_cars_and_wheels(void);
void InitializeCarPhysicsByOffset41E730(void);
void ft_app_initialize_game_audio_assets(void);
void ft_sim_create_world_objects(void);

// GLOBAL: FUNWIN 0x00563DC0
extern FtAddress32 g_car_state_base;


/* Origine : 0x00418BD0 InitializeWorldAssetsWithProgress. */
void ft_app_initialize_world_assets_with_progress(void)
{
    PrepareWorldObjectComponentsByOffset41B350();
    ft_track_build_track_surface_geometry();
    ft_app_update_loading_progress(34);

    ft_sim_initialize_renderer_byte_lookup();
    ft_app_update_loading_progress(40);

    ft_sim_initialize_race_cars_and_wheels();
    ft_app_update_loading_progress(46);

    InitializeCarPhysicsByOffset41E730();
    ft_app_update_loading_progress(52);

    ft_app_initialize_game_audio_assets();
    ft_app_update_loading_progress(60);

    ft_sim_create_world_objects();
    ft_app_update_loading_progress(70);
}


// GLOBAL: FUNWIN 0x00527F30
long g_FtObservedAbsoluteData_00527F30;

// GLOBAL: FUNWIN 0x00563D54
extern FtAddress32 g_car_motion_base;

// GLOBAL: FUNWIN 0x00563DFC
extern FtAddress32 g_car_world_object_base;





#include "reconstruction/absolute_symbols.h"

enum {
    FT_TIMED_MESSAGE_SLOT_BYTES = 120,
    FT_TIMED_MESSAGE_SLOT_COUNT = 5,
    FT_RACE_MODE_SINGLE_PLAYER = 2,
    FT_SESSION_STATE_SELECTING = 2,
    FT_SESSION_STATE_RACING = 4,
    FT_SESSION_ENTRY_FLAG_COUNT = 23
};

extern int sprintf(char *destination, const char *format, ...);

extern void ft_sim_build_cyclic_animation_translation_deltas(void);
extern void ft_track_load_track_triangle_data(void);
extern void ft_sim_initialize_dynamic_world_object_pool(void);
extern void ft_sim_initialize_race_renderer_resources(void);
extern void ft_app_initialize_race_session_state(void);
extern void ft_app_rebuild_special_level_mesh_records(void);
extern void ft_app_load_ghost_car_recording(void);
extern void ft_track_load_srf_level_data(const char *path, FtAddress32 pool);
extern long ft_gfx_configure_race_graphics_mode(void);
extern FtAddress32 ft_platform_allocate_from_memory_arena(FtAddress32 arena, unsigned long size);
extern void ft_app_fatal_out_of_memory(void);
extern long ft_audio_update_cd_audio_status(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern long ft_audio_play_cd_audio_track(long track_number);
extern double ft_app_compute_frame_delta(void);
extern void ft_app_reset_race_timing_state(void);

extern unsigned long g_FtArenaAllocatedByteCountByOffset494960;
extern int g_app_pending_multiplayer_event_code;
extern int g_app_pending_multiplayer_participant_index;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern int g_FtObservedAbsoluteData_00552F18;
extern FtAddress32 g_app_timed_message_slots_address;
extern char g_track_region_name[128];
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern unsigned char g_FtObservedAbsoluteData_005531D0[176];
extern int g_app_host_quit_notification_age;
extern char g_track_directory_prefix[64];
extern uint8_t g_FtObservedAbsoluteData_00563C14[8];
extern int g_FtObservedAbsoluteData_00563D8C;
extern int g_app_host_restart_notification_age;
extern int g_net_session_player_ready_flags[237];
extern FtAddress32 g_world_spatial_object_pool;

#define FT_ARENA_ALLOCATED_BYTES g_FtArenaAllocatedByteCountByOffset494960
#define FT_LEVEL_SURFACE_FORMAT "LEVELS\\%s%s.SRF"
#define FT_CD_AUDIO_MEDIA_PRESENT (*(int *)&g_cd_audio_state_storage)
#define FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT \
    (*(int *)&g_cd_audio_state_storage)
#define FT_PENDING_MULTIPLAYER_EVENT_CODE g_app_pending_multiplayer_event_code
#define FT_PENDING_MULTIPLAYER_PARTICIPANT_INDEX \
    g_app_pending_multiplayer_participant_index
#define FT_RACE_CONTROL_TIME g_FtRaceControlTimeValueByOffset552E48
#define FT_SELECTED_CD_TRACK_NUMBER g_FtSelectedCdTrackNumberByOffset552E54
#define FT_RACE_MODE_STATE g_FtRaceModeByOffset552F10
#define FT_VOLATILE_RACE_MODE_STATE \
    (*(int *)&g_FtRaceModeByOffset552F10)
#define FT_SESSION_STAGE g_FtObservedAbsoluteData_00552F18
#define FT_VOLATILE_SESSION_STAGE \
    (*(int *)&g_FtObservedAbsoluteData_00552F18)
#define FT_TIMED_MESSAGE_SLOTS_ADDRESS g_app_timed_message_slots_address
#define FT_VOLATILE_TIMED_MESSAGE_SLOTS_ADDRESS \
    (*(FtAddress32 *)&g_app_timed_message_slots_address)
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_RACE_PARTICIPANT_RECORDS g_FtObservedAbsoluteData_005531D0
#define FT_HOST_QUIT_NOTIFICATION_AGE g_app_host_quit_notification_age
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix
#define FT_RACE_TRANSITION_STATE \
    (*(int *)(g_FtObservedAbsoluteData_00563C14 + 0x4))
#define FT_NETWORK_ROSTER_STATE g_FtObservedAbsoluteData_00563D8C
#define FT_HOST_RESTART_NOTIFICATION_AGE g_app_host_restart_notification_age
#define FT_SESSION_ENTRY_FLAGS g_net_session_player_ready_flags
#define FT_WORLD_SPATIAL_OBJECT_POOL g_world_spatial_object_pool

/* Origine : 0x00418C30 LoadLevelSurface. */
/*
 * Initializes the level surface, world records and per-race transient state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_load_level_surface(void)
{
    char surface_path[52];
    unsigned char *participant_record_cursor;
    int *session_entry_flag_cursor;
    int remaining_session_flags;
    int race_mode;
    int session_stage;
    int cd_audio_media_present;
    FtAddress32 timed_message_slots;

    ft_sim_build_cyclic_animation_translation_deltas();
    ft_track_load_track_triangle_data();
    ft_app_update_loading_progress(75);

    participant_record_cursor = FT_RACE_PARTICIPANT_RECORDS;
    do {
        *(int *)participant_record_cursor = 0;
        participant_record_cursor += 16;
        *(int *)(participant_record_cursor - 12) = 0;
        *(int *)(participant_record_cursor - 8) = 0;
        *(int *)(participant_record_cursor - 4) = 0;
    } while (participant_record_cursor < FT_RACE_PARTICIPANT_RECORDS + 176);

    ft_sim_initialize_dynamic_world_object_pool();
    ft_app_update_loading_progress(78);
    ft_sim_initialize_race_renderer_resources();
    ft_app_update_loading_progress(81);
    ft_app_initialize_race_session_state();
    ft_app_update_loading_progress(84);
    ft_app_rebuild_special_level_mesh_records();
    ft_app_update_loading_progress(90);
    ft_app_load_ghost_car_recording();
    ft_app_update_loading_progress(95);

    sprintf(
        surface_path,
        FT_LEVEL_SURFACE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    ft_track_load_srf_level_data(surface_path, FT_WORLD_SPATIAL_OBJECT_POOL);

    ft_app_update_loading_progress(100);
    ft_gfx_configure_race_graphics_mode();

    timed_message_slots = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        FT_TIMED_MESSAGE_SLOT_COUNT * FT_TIMED_MESSAGE_SLOT_BYTES);
    FT_TIMED_MESSAGE_SLOTS_ADDRESS = timed_message_slots;
    FT_ARENA_ALLOCATED_BYTE_COUNT += 600;
    if (timed_message_slots == 0) {
        ft_app_fatal_out_of_memory();
    }

    race_mode = FT_VOLATILE_RACE_MODE_STATE;
    remaining_session_flags = race_mode;
    FT_RACE_TRANSITION_STATE = 0;
    FT_NETWORK_ROSTER_STATE = 0;
    if (remaining_session_flags != FT_RACE_MODE_SINGLE_PLAYER) {
        session_entry_flag_cursor = FT_SESSION_ENTRY_FLAGS;
        remaining_session_flags = FT_SESSION_ENTRY_FLAG_COUNT;
        FT_SESSION_STAGE = FT_SESSION_STATE_SELECTING;
        do {
            *session_entry_flag_cursor++ = 0;
            --remaining_session_flags;
        } while (remaining_session_flags != 0);
    } else {
        FT_SESSION_STAGE = FT_SESSION_STATE_RACING;
        FT_RACE_CONTROL_TIME = 0.0;
    }

    FT_PENDING_MULTIPLAYER_EVENT_CODE = 0;
    FT_PENDING_MULTIPLAYER_PARTICIPANT_INDEX = 0;
    FT_HOST_QUIT_NOTIFICATION_AGE = 0;
    FT_HOST_RESTART_NOTIFICATION_AGE = 0;
    session_stage = FT_VOLATILE_SESSION_STAGE;
    cd_audio_media_present = session_stage;
    if (cd_audio_media_present == FT_SESSION_STATE_RACING) {
        ft_audio_update_cd_audio_status();
        cd_audio_media_present = FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT;
        session_stage = cd_audio_media_present;
        if (session_stage == 1) {
            ReadCdAudioDiscTrackInformation();
            ft_audio_play_cd_audio_track(FT_SELECTED_CD_TRACK_NUMBER);
        }
    }

    ft_app_compute_frame_delta();
    ft_app_reset_race_timing_state();
}


#define FT_PARTICIPANT(offset) \
    ((FtRaceParticipantRecord *)((unsigned char *)g_race_participant_base + (offset)))
#define FT_TRACK_REGION_VALUE_80 g_graphics_mode_selection
/* The configuration sources advance by four bytes independently of the record. */
#define FT_CONFIG_WORD(symbol, offset) \
    (*(long *)(void *)((unsigned char *)(symbol) + (offset)))

/* Origine : 0x00418DC0 LoadLevelDataBundle. */
/*
 * Loads level data files for the active race: COL, PAN, PIC, SHD, TAB and POS,
 * then dispatches placement, mesh, texture, font and panorama loaders.
 *
 * Parameters: none.
 * Returns zero when graphics initialization fails; callers ignore the result.
 * The original success path has no defined result assignment.
 */
int ft_app_load_level_data_bundle(void)
{
    /* Original PIC buffer starts 60 bytes above the common path buffer. */
    char picture_path[52];
    char path[60];
    int file_handle;
    unsigned long file_size;

    sprintf(
        path,
        FT_LEVEL_COL_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_COLOR_FILE_BUFFER =
        ft_platform_allocate_named_memory_arena_block(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_LEVEL_COLOR_FILE_BUFFER == 0) {
        ft_app_fatal_out_of_memory();
    }
    read(file_handle, (void *)FT_LEVEL_COLOR_FILE_BUFFER, file_size);
    close(file_handle);

    sprintf(
        path,
        FT_LEVEL_PAN_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_RENDERER_STATE = ft_platform_allocate_named_memory_arena_block(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_PANORAMA_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_PANORAMA_ALIGNMENT_BYTES;
    if (FT_RENDERER_STATE == 0) {
        ft_app_fatal_out_of_memory();
    }
    FT_RENDERER_STATE =
        (FT_RENDERER_STATE + FT_PANORAMA_ALIGNMENT_BYTES - 1) & 0xffff0000u;
    read(file_handle, (void *)FT_RENDERER_STATE, file_size);
    close(file_handle);

    sprintf(
        picture_path,
        FT_LEVEL_PIC_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    FT_SESSION_TRACKED_ALLOCATION = ft_file_load_file_into_tracked_allocation(picture_path);
    if (FT_SESSION_TRACKED_ALLOCATION == 0) {
        ft_diag_debug_log(FT_LEVEL_LOADING_ERROR_FORMAT, picture_path);
        exit(1);
    }

    ft_app_configure_default_320x200_render_target();
    FT_GRAPHICS_WIDTH = FT_GRAPHICS_WIDTH_320;
    FT_GRAPHICS_HEIGHT = FT_GRAPHICS_HEIGHT_200;
    FT_GRAPHICS_COLOR_DEPTH = FT_GRAPHICS_COLOR_DEPTH_8;
    FT_GRAPHICS_OPTION = 1;
    if (ft_render_graphics_backend_dispatch08() == 0) {
        sprintf(FT_GRAPHICS_ERROR_BUFFER, FT_CANNOT_USE_GRAPHICS_MODE_MESSAGE);
        FT_INITIALIZATION_STATUS = 1;
        return 0;
    }

    ft_app_draw_track_loading_screen();

    sprintf(
        path,
        FT_LEVEL_SHD_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_SHD_ALIGNED_ALLOCATION = ft_platform_allocate_named_memory_arena_block(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_PANORAMA_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_PANORAMA_ALIGNMENT_BYTES;
    if (FT_LEVEL_SHD_ALIGNED_ALLOCATION == 0) {
        ft_app_fatal_out_of_memory();
    }
    FT_LEVEL_SHD_ALIGNED_ALLOCATION =
        (FT_LEVEL_SHD_ALIGNED_ALLOCATION + FT_PANORAMA_ALIGNMENT_BYTES - 1) &
        0xffff0000u;
    read(file_handle, (void *)FT_LEVEL_SHD_ALIGNED_ALLOCATION, file_size);
    close(file_handle);
    FT_RENDER_DATA = FT_LEVEL_SHD_ALIGNED_ALLOCATION;

    sprintf(
        path,
        FT_LEVEL_TAB_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_SHADOW_DATA = ft_platform_allocate_named_memory_arena_block(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_SHADOW_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_SHADOW_ALIGNMENT_BYTES;
    if (FT_LEVEL_SHADOW_DATA == 0) {
        ft_app_fatal_out_of_memory();
    }
    FT_LEVEL_SHADOW_DATA =
        (FT_LEVEL_SHADOW_DATA + FT_SHADOW_ALIGNMENT_BYTES - 1) & 0xffffff00u;
    read(file_handle, (void *)FT_LEVEL_SHADOW_DATA, file_size);
    close(file_handle);

    ft_app_update_loading_progress(5);
    ft_app_load_placement_data();
    ft_app_update_loading_progress(12);
    ft_app_load_mesh_data();
    ft_app_update_loading_progress(18);
    ft_app_load_texture_data();
    ft_app_update_loading_progress(25);

    sprintf(
        path,
        FT_LEVEL_POS_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_ANIMATION_SEQUENCE_TABLE =
        ft_platform_allocate_named_memory_arena_block(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_ANIMATION_SEQUENCE_TABLE == 0) {
        ft_app_fatal_out_of_memory();
    }
    read(file_handle, (void *)FT_ANIMATION_SEQUENCE_TABLE, file_size);
    close(file_handle);

    ft_app_load_fonts();
    ft_app_load_ui_picture_assets();
    ft_app_update_loading_progress(30);
}


/* Origine : 0x00419250 LoadSelectedTrackConfiguration. */
/*
 * Reads the selected track settings, publishes race options, and fills the
 * participant records from the loaded configuration arrays.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_load_selected_track_configuration(void)
{
    int non_computer_count;
    int file;
    long file_size;
    long value;
    long other_value;
    long third_value;
    long mode;
    unsigned char *display_code;
    long source_offset;
    unsigned char *name;
    long record_offset;
    int participant;
    int remaining_participants;
    long *control_type;

    file = open(g_FtObservedPointer_00494AB8, 32768);
    if (file < 0) {
        ft_diag_debug_log("Error while trying to read %s\n", g_FtObservedPointer_00494AB8);
        _exit(1);
    }
    file_size = ft_file_get_file_size_by_path(g_FtObservedPointer_00494AB8);
    close(file);
    /* Bizarrerie d'origine : le fichier est lu en entier, quelle que soit sa taille ; un fichier
     * de plus de 1 431 octets déborderait de g_settings_race. */
    if (ft_file_read_exact_file_slice_at_offset(g_FtObservedPointer_00494AB8,
                                   &g_settings_race, file_size, 0) == 0) {
        ft_diag_debug_log("LOAD ERROR\n");
        _exit(1);
    }

    switch ((unsigned long)g_settings_race.game_mode) {
    case 0: g_FtCdTrackSelectionByOffset527F6C = 0; break;
    case 1: g_FtCdTrackSelectionByOffset527F6C = 1; break;
    case 2: g_FtCdTrackSelectionByOffset527F6C = 2; break;
    case 3: g_FtCdTrackSelectionByOffset527F6C = 3; break;
    }

    value = g_FtCdTrackSelectionByOffset527F6C;
    if (value != 0) {
        g_app_selected_track_index = g_settings_race.track_index;
    } else {
        value = g_settings_race.difficulty;
        other_value = value;
        value <<= 3;
        value -= other_value;
        other_value = g_settings_race.track_index;
        value += other_value;
        g_app_selected_track_index = g_FtObservedInitializedBlock_00498480[value];
    }

    ft_app_set_selected_track_asset_names();
    value = g_settings_race.participant_count;
    other_value = g_settings_race.resolution;
    third_value = g_settings_race.view_size_index;
    g_sim_active_car_count = value;
    value = g_settings_race.is_two_players;
    FT_TRACK_REGION_VALUE_80 = other_value;
    other_value = g_settings_race.network_mode;
    g_race_render_configuration_group = third_value;
    (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = third_value;
    g_FtRaceModeByOffset55306C = value;
    third_value = g_settings_race.is_ghost_car_enabled;
    value = g_settings_race.is_mip_mapping_enabled;
    g_FtRaceModeByOffset552F10 = other_value;
    g_FtObservedAbsoluteData_00553068 = third_value;
    other_value = g_settings_race.has_perspective_polygons;
    third_value = g_settings_race.has_skid_marks;
    g_race_is_mip_mapping_enabled = value;
    g_FtObservedAbsoluteData_00525E68 = other_value;
    value = g_settings_race.has_smoke;
    other_value = g_settings_race.difficulty;
    mode = g_settings_race.is_ghost_car_enabled;
    g_FtObservedAbsoluteData_00552E58 = third_value;
    third_value = g_settings_race.has_obstacles;
    (*(long *)(g_FtObservedAbsoluteData_00563BD0 + 0x10)) = value;
    g_sim_opponent_configuration_index = other_value;
    g_FtObservedAbsoluteData_00553084 = third_value;

    if (mode == 1 && g_FtCdTrackSelectionByOffset527F6C != 2) {
        g_FtObservedAbsoluteData_00553068 = 0;
    }
    if (g_FtCdTrackSelectionByOffset527F6C == 0) {
        g_FtObservedAbsoluteData_00553084 = 1;
    }

    if (g_settings_race.cd_track == 0) {
        value = g_app_selected_track_index;
        third_value = (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124));
        g_FtSelectedCdTrackNumberByOffset552E54 =
            ((long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[value];
        if (g_FtSelectedCdTrackNumberByOffset552E54 > third_value) {
            g_FtSelectedCdTrackNumberByOffset552E54 = third_value;
        }
    } else if (g_settings_race.cd_track == -1) {
        g_FtSelectedCdTrackNumberByOffset552E54 =
            (long)(ft_math_draw_random_unit() * (*(long *)((unsigned char *)&g_cd_audio_state_storage + 0x124)) +
                   1.0);
    } else {
        g_FtSelectedCdTrackNumberByOffset552E54 =
            g_settings_race.cd_track;
    }

    value = g_settings_race.sfx_volume;
    other_value = g_settings_race.is_cd_music_enabled;
    g_FtObservedAbsoluteData_0054F958 = 6;
    g_FtObservedAbsoluteData_00527F20 = 100;
    value = (value + value * 4) * 2;
    (*(long *)(g_FtObservedAbsoluteData_0058A434 + 0x4)) = value;
    other_value = (other_value + other_value * 4) * 2;
    third_value = (*(long *)(g_FtObservedAbsoluteData_0058A434 + 0x4));
    g_FtObservedAbsoluteData_00527F30 = other_value;
    /* MSVC 4.2 hoists the zero arm between the first scale calculation and
     * its publication. Keep both arms to preserve the original scheduling. */
    if (third_value == 0) {
        g_FtObservedAbsoluteData_00563DBC = 0;
    } else {
        g_FtObservedAbsoluteData_00563DBC = 1;
    }

    participant = 0;
    if (g_sim_active_car_count > 0) {
        source_offset = 0;
        display_code = g_settings_race.key_bindings[0];
        name = (unsigned char *)g_settings_race.participant_names[0];
        record_offset = 0;
        do {
            value = FT_CONFIG_WORD(((long *)&g_settings_race.participant_cars[0]), source_offset);
            FT_PARTICIPANT(record_offset)->vehicle_id = value;
            other_value = FT_CONFIG_WORD(
                ((long *)&g_settings_race.participant_gearboxes[0]),
                source_offset);
            FT_PARTICIPANT(record_offset)->value_0c = other_value;
            value = FT_CONFIG_WORD(
                ((long *)&g_settings_race.participant_controls[0]),
                source_offset);
            FT_PARTICIPANT(record_offset)->control_type = value;
            FT_PARTICIPANT(record_offset)->value_14 = 30;
            FT_PARTICIPANT(record_offset)->value_18 = 0;
            value = FT_CONFIG_WORD(
                ((long *)&g_settings_race.participant_order[0]),
                source_offset);
            FT_CONFIG_WORD(g_FtObservedInitializedBlock_00497290,
                           source_offset) = value;
            sprintf(FT_PARTICIPANT(record_offset)->display_name,
                    "%s",
                    (char *)name);

            if (record_offset == 0 ||
                (record_offset == 76 && g_FtRaceModeByOffset55306C == 1)) {
                if (g_sim_opponent_configuration_index < 3) {
                    FT_PARTICIPANT(record_offset)->display_code[0] = display_code[0];
                    FT_PARTICIPANT(record_offset)->display_code[1] = display_code[1];
                } else {
                    FT_PARTICIPANT(record_offset)->display_code[0] = display_code[1];
                    FT_PARTICIPANT(record_offset)->display_code[1] = display_code[0];
                }
                FT_PARTICIPANT(record_offset)->display_code[2] = display_code[2];
                FT_PARTICIPANT(record_offset)->display_code[3] = display_code[3];
                FT_PARTICIPANT(record_offset)->display_code[4] = display_code[4];
                FT_PARTICIPANT(record_offset)->display_code[5] = display_code[5];
                FT_PARTICIPANT(record_offset)->display_code[6] = display_code[6];
                FT_PARTICIPANT(record_offset)->display_code[7] = display_code[7];
                FT_PARTICIPANT(record_offset)->value_08 =
                    FT_CONFIG_WORD(((long *)&g_settings_race.player_controls[0]),
                                   source_offset);
                FT_PARTICIPANT(record_offset)->value_18 =
                    FT_CONFIG_WORD(
                        ((long *)&g_settings_race.player_auto_accelerate[0]),
                        source_offset);
            }
            source_offset += 4;
            display_code += 8;
            name += 15;
            record_offset += 76;
            ++participant;
        } while (participant < g_sim_active_car_count);
    }

    non_computer_count = 0;
    remaining_participants = g_sim_active_car_count;
    if (remaining_participants > 0) {
        control_type = (long *)(void *)((unsigned char *)g_race_participant_base + 4);
        do {
            if (*control_type != 1) {
                ++non_computer_count;
            }
            control_type = (long *)((unsigned char *)control_type + 76);
            --remaining_participants;
        } while (remaining_participants != 0);
    }
    if (non_computer_count > 1) {
        g_FtObservedAbsoluteData_00553068 = 0;
    }
    (*(long *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) =
        g_FtRaceModeByOffset55306C + 1;
    g_settings_race.language = 5;
}


#define FT_VEHICLE_TUNING g_sim_vehicle_tuning_table
#define FT_VEHICLE_CODES g_app_vehicle_code_table
#define FT_COMPUTER_ASSIGNMENTS g_sim_computer_vehicle_assignment_table
#define FT_SETUP_VALUES g_sim_vehicle_setup_value_table
#define FT_SETUP_LOOKUP g_sim_vehicle_setup_lookup_table
#define FT_OPPONENT_CONFIGURATION g_sim_opponent_configuration_index
#define FT_PARTICIPANTS \
    ((FtVehicleParticipantPartial *)(uintptr_t)g_race_participant_base)
#define FT_CARS ((FtVehicleSetupCarPartial *)(uintptr_t)g_car_state_base)
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count


/* Origine : 0x00419690 ConfigureRaceParticipantVehicles. */
/* Assign unused vehicle IDs to computer participants, publish their labels,
 * then initialize their setup and tuning. Parameters: none. Returns: nothing. */
void ft_app_configure_race_participant_vehicles(void)
{
    /* Keep the participant index separate from the scan counters: MSVC 4.2
     * can then load both loop counters before publishing either increment.
     * Five stack-displacement bytes still differ from the original. */
    struct {
        long participant_offset;
        long player_count;
    } scan;
    long participant_index;
    /* This declaration order preserves the original first-pass register use. */
    long player_vehicle_ids[FT_PARTICIPANT_COUNT_LIMIT];
    long *control_cursor;
    long remaining;
    long *destination;
    long candidate_is_unused;
    long initial_count;
    long computer_index, replacement_index;
    /* This order retains EDI for the flag and EBP for the search cursor. */
    long *search_cursor;
    long candidate_vehicle;
    long search_index;
    long car_offset, zero;
    const int32_t *assignment_cursor;
    FtVehicleParticipantPartial *participant;

    scan.player_count = 0;
    initial_count = FT_ACTIVE_CAR_COUNT;
    if (initial_count > 0) {
        control_cursor = (long *)(void *)FT_PARTICIPANTS+1;
        destination = player_vehicle_ids;
        remaining = initial_count;
        do {
            if (*control_cursor == 0 || *control_cursor == 2) {
                *destination++ = control_cursor[-1];
                ++scan.player_count;
            }
            control_cursor += 19;
            --remaining;
        } while (remaining != 0);
    }
    computer_index = 0;
    replacement_index = 5;
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1) {
                candidate_is_unused = 1;
                if (scan.player_count > 0) {
                    search_cursor = player_vehicle_ids;
                    candidate_vehicle = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+computer_index];
                    remaining = scan.player_count;
                    do {
                        if (*search_cursor == candidate_vehicle)
                            candidate_is_unused = 0;
                        ++search_cursor;
                        --remaining;
                    } while (remaining != 0);
                }
                if (candidate_is_unused == 0) {
                    search_index = 0;
                    if (scan.player_count > 0) {
                        assignment_cursor = &FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+replacement_index];
                        do {
                            candidate_vehicle = *assignment_cursor;
                            if (player_vehicle_ids[search_index] == candidate_vehicle) {
                                ++assignment_cursor;
                                ++replacement_index;
                                search_index = -1;
                            }
                            ++search_index;
                        } while (search_index < scan.player_count);
                    }
                    /* Use the old index before advancing it. MSVC schedules
                     * INC first and retains -1 in the address calculation. */
                    participant->vehicle_id_00 = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+replacement_index];
                    ++replacement_index;
                } else {
                    participant->vehicle_id_00 = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+computer_index];
                }
                ++computer_index;
            }
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1)
                sprintf(participant->display_code_3c,"%s",&FT_VEHICLE_CODES[participant->vehicle_id_00*4]);
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
    zero = 0;
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        car_offset = 0;
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1) {
                *(long *)(void *)((unsigned char *)FT_CARS+car_offset+0x524) =
                    FT_SETUP_VALUES[FT_SETUP_LOOKUP[participant->vehicle_id_00]+FT_OPPONENT_CONFIGURATION*11];
                participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
                FT_VEHICLE_TUNING[participant->vehicle_id_00*9+5] = FT_OPPONENT_CONFIGURATION*0.19+0.4;
            } else {
                *(long *)(void *)((unsigned char *)FT_CARS+car_offset+0x524) = zero;
            }
            car_offset += 18508;
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
}


#define FT_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_TRACK_LEVEL_NAME g_track_level_name
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix
#define FT_TRACK_DIRECTORY_ICELAND "ICELAND\\"
#define FT_TRACK_REGION_ICELAND "ICELAND"
#define FT_TRACK_NAME_CAPE_THOR "CAPETHOR"
#define FT_TRACK_DIRECTORY_CANADA "CANADA\\"
#define FT_TRACK_REGION_CANADA "CANADA"
#define FT_TRACK_NAME_MOOSE_JAW "MOOSEJAW"
#define FT_TRACK_DIRECTORY_USA "USA\\"
#define FT_TRACK_REGION_USA "USA"
#define FT_TRACK_NAME_GOLD_RUSH "GOLDRUSH"
#define FT_TRACK_DIRECTORY_CARIB "CARIB\\"
#define FT_TRACK_REGION_CARIB "CARIB"
#define FT_TRACK_NAME_SNAKE_ISL "SNAKEISL"
#define FT_TRACK_DIRECTORY_AUSTRIA "AUSTRIA\\"
#define FT_TRACK_REGION_AUSTRIA "AUSTRIA"
#define FT_TRACK_NAME_YODEL_PEA "YODELPEA"
#define FT_TRACK_DIRECTORY_JAPAN "JAPAN\\"
#define FT_TRACK_REGION_JAPAN "JAPAN"
#define FT_TRACK_NAME_TOKYO_BUL "TOKYOBUL"
#define FT_TRACK_DIRECTORY_BRAZIL "BRAZIL\\"
#define FT_TRACK_REGION_BRAZIL "BRAZIL"
#define FT_TRACK_NAME_LOST_RUIN "LOSTRUIN"

#define FT_SET_TRACK_NAMES(directory, region, level) \
    sprintf(FT_TRACK_DIRECTORY_PREFIX, directory); \
    sprintf(FT_TRACK_REGION_NAME, region); \
    sprintf(FT_TRACK_LEVEL_NAME, level)

/* Origine : 0x004198C0 SetSelectedTrackAssetNames. */
void ft_app_set_selected_track_asset_names(void)
{
    if (FT_SELECTED_TRACK_INDEX == 5) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_ICELAND,
            FT_TRACK_REGION_ICELAND,
            FT_TRACK_NAME_CAPE_THOR);
    }
    if (FT_SELECTED_TRACK_INDEX == 0) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_CANADA,
            FT_TRACK_REGION_CANADA,
            FT_TRACK_NAME_MOOSE_JAW);
    }
    if (FT_SELECTED_TRACK_INDEX == 1) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_USA,
            FT_TRACK_REGION_USA,
            FT_TRACK_NAME_GOLD_RUSH);
    }
    if (FT_SELECTED_TRACK_INDEX == 2) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_CARIB,
            FT_TRACK_REGION_CARIB,
            FT_TRACK_NAME_SNAKE_ISL);
    }
    if (FT_SELECTED_TRACK_INDEX == 4) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_AUSTRIA,
            FT_TRACK_REGION_AUSTRIA,
            FT_TRACK_NAME_YODEL_PEA);
    }
    if (FT_SELECTED_TRACK_INDEX == 6) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_JAPAN,
            FT_TRACK_REGION_JAPAN,
            FT_TRACK_NAME_TOKYO_BUL);
    }
    if (FT_SELECTED_TRACK_INDEX == 3) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_BRAZIL,
            FT_TRACK_REGION_BRAZIL,
            FT_TRACK_NAME_LOST_RUIN);
    }
}

/* Data of this object in original address order, moved from the
 * reconstruction scaffolding (original .data layout). */


/* Defined by game_lifecycle_graphics.c (0x00494AB8). */
extern char *g_FtObservedPointer_00494AB8;

/* Defined by game_lifecycle_graphics.c (0x00494AC0). */
extern char g_FtString00494AC0[632];

/* Defined by game_lifecycle_graphics.c (0x00495398). */
extern char g_FtString00495398[184];

/* Defined by game_lifecycle_graphics.c (0x00498480). */
extern long g_FtObservedInitializedBlock_00498480[38];

/* End of moved data. */
