/**
 * @file race_loading.c
 * @brief Chargement d'une course : écran de chargement, mémoire, surface et données du circuit,
 * réglages du circuit choisi et voitures des participants (0x004185E0-0x00419A7F).
 */
#include "game/io/le_reader.h"
#include "game/application/race_loading.h"
#include "game/application/car_lamps.h"
#include "game/players/local_players.h"
#include "game/players/race_humans.h"
#include "game/views/race_view_director.h"
#include "game/application/race_load_profile.h"
#include "tests/harness/ft_harness.h"
#include "game/text/ft_language.h"
#include "game/text/ft_text.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/world/world_scene.h"
#include "render/ft_render.h"
#include "render/ft_render_scene.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "render/software/sprite_descriptor.h"
#include "game/world/world_geometry_pipeline.h"
#include "game/simulation/world_object_pools.h"
#include "game/simulation/car_physics_initialization.h"
#include "game/simulation/race_cars_and_wheels.h"
#include "game/world/track_geometry_loading.h"
#include "game/simulation/race_world_initialization.h"
#include "game/application/session_asset_loading.h"
#include "game/application/race_session_state.h"
#include "game/renderer/upload_level_palette_and_sync_render_state.h"
#include "game/renderer/indexed_rect_composite.h"
#include "game/application/race_render_and_audio_setup.h"
#include "game/renderer/configure_race_graphics_mode.h"
#include "game/application/race_session.h"
#include "game/application/fatal_error.h"
#include "platform/engine/file_utility.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "platform/ft_fs.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/multiplayer_notifications.h"
#include "game/application/race_session_loading.h"
#include "game/application/render_race_hud_status.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/timed_message_slots.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/session_selection_state.h"
#include "game/ui/pause_menu_overlay.h"
/* Recomp (étape 3) : déclarations prouvées (uint32_t) ; ce fichier les déclarait en int, d'où
 * les conversions en long des macros ci-dessous, qui gardent l'arithmétique signée. */
#include "game/data/absolute_symbols.h"
#include "game/audio/cd_audio.h"

#include "game/base_types.h"

#include <stdio.h>
#include <stdlib.h>
#include "game/renderer/region_rendering.h"
#include "game/renderer/race_render_runtime.h"

#define FT_UCHAR_PTR(address) ((unsigned char *)(uintptr_t)(address))

#define FT_PERCENT_FORMAT "%s"

#define FT_SOURCE_PICTURE g_race_source_picture_buffer
#define FT_COLOR_LOOKUP g_race_color_lookup_table
#define FT_TRACK_LOADING_RESOURCE_A g_app_shutdown_renderer_handles[0]
#define FT_TRACK_LOADING_RESOURCE_B g_app_shutdown_renderer_handles[1]
#define FT_TRACK_LOADING_RESOURCE_C g_app_shutdown_renderer_handles[2]
#define FT_TRACK_LOADING_RESOURCE_D g_app_shutdown_renderer_handles[3]
#define FT_TRACK_LOADING_RESOURCE_E g_app_additional_shutdown_renderer_handle
#define FT_SELECTED_TRACK_INDEX g_app_selected_track_index
#define FT_PROMPT_FONT_SLOT g_app_system_font_handles[1]
#define FT_BLUE_LIGHT_FONT_HANDLE g_app_system_font_handles[3]
#define FT_FRAME_WIDTH ((int32_t)g_frame_width)
#define FT_FRAME_HEIGHT ((int32_t)g_frame_height)
#define FT_RACE_LARGE_WORK_BUFFER g_race_large_work_buffer
#define FT_FRAME_BUFFER g_frame_buffer
#define FT_RENDERER_STATE g_race_color_blend_table
#define FT_LANGUAGE_INDEX g_settings_race.language
#define FT_ACTIVE_COLOR_LOOKUP g_render_active_color_lookup_table

/* Origine : 0x004185E0 DrawTrackLoadingScreen. */
/** Dessine l'écran de chargement du circuit dans la langue choisie : cadre, titre, légende et
 *  régions de la barre de progression. */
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

    /* Recomp : avec un pack de textures, l'écran est tracé par la carte graphique, comme les menus
     * (docs/TEXTURE_PACKS_PLAN.md) : fond du pack sous les sprites, qui suivent les recopies. */
    ft_render_show_screen_image(FT_UCHAR_PTR(FT_FRAME_BUFFER), FT_FRAME_WIDTH, FT_FRAME_HEIGHT);
    ft_render_track_menu_image(FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER), 320, 480000 / 320);
    ft_render_add_menu_picture(FT_UCHAR_PTR(FT_FRAME_BUFFER), FT_FRAME_WIDTH, FT_UCHAR_PTR(FT_SOURCE_PICTURE) + 846,
                               FT_FRAME_WIDTH, FT_FRAME_HEIGHT);

    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ft_render_configure_software_render_target(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        8);

    locals[0] = 0;
    locals[1] = 0;
    ft_render_draw_software_resource(FT_TRACK_LOADING_RESOURCE_A, &locals[0], 0);

    width = FT_FRAME_WIDTH - g_race_render_target_descriptor->width;
    locals[0] = width << 8;
    locals[1] = 0;
    ft_render_draw_software_resource(FT_TRACK_LOADING_RESOURCE_B, &locals[0], 0);

    locals[0] = 0;
    height = FT_FRAME_HEIGHT - g_race_render_target_descriptor->height;
    locals[1] = height << 8;
    ft_render_draw_software_resource(FT_TRACK_LOADING_RESOURCE_C, &locals[0], 0);

    locals[0] = (FT_FRAME_WIDTH - g_race_render_target_descriptor->width) << 8;
    locals[1] = (FT_FRAME_HEIGHT - g_race_render_target_descriptor->height) << 8;
    ft_render_draw_software_resource(FT_TRACK_LOADING_RESOURCE_D, &locals[0], 0);

    for (index = 0; index < 480000; ++index) {
        FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
    }
    ft_render_drop_menu_sprites(FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER), 320, 320, 480000 / 320);

    FT_ACTIVE_COLOR_LOOKUP = FT_COLOR_LOOKUP;

    track_name = ft_text(FT_TEXT_TRACK_MOOSEJAW_FALLS + FT_SELECTED_TRACK_INDEX, FT_LANGUAGE_INDEX);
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
    ft_render_copy_menu_sprites(FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER), 320, FT_FRAME_WIDTH, FT_FRAME_HEIGHT,
                                FT_UCHAR_PTR(FT_FRAME_BUFFER), FT_FRAME_WIDTH);

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }
    ft_render_drop_menu_sprites(FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER), 320, 320, FT_FRAME_HEIGHT);

    loading_text = ft_text(FT_TEXT_LOADING, FT_LANGUAGE_INDEX);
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
    ft_render_draw_software_resource(FT_TRACK_LOADING_RESOURCE_E, &locals[0], 0);
    ft_app_update_loading_progress(0);
    ft_gfx_present_frame_impl();
}


#include <stdint.h>


#define FT_LOADING_FRAME_WIDTH ((int32_t)g_frame_width)


/* Origine : 0x00418A10 UpdateLoadingProgress. */
/** @brief Avance la barre de progression du chargement et présente l'image (voir race_loading.h). */
void ft_app_update_loading_progress(int32_t scale)
{
    int32_t x;
    int32_t row;
    int32_t offset;
    int32_t index;
    int32_t center_x;

    /* Recomp : la course de démo des menus se charge sans écran de chargement. */
    if (!ft_race_load_profile()->shows_loading_screen) {
        return;
    }
    row = 0;
    do {
        x = 104;
        do {
            index = row * FT_LOADING_FRAME_WIDTH + x;
            /* Pixel de même place dans l'image de fond, décalée de 0x34E octets. */
            ((unsigned char *)g_frame_buffer)[index] = g_race_source_picture_buffer[index + 846];
            ++x;
        } while (x < 295);
        ++row;
    } while (row < 27);
    /* Recomp : la bande repeinte (lignes 0 à 29, que les deux recopies ci-dessous reprennent) perd les
     * capsules et lettres qu'y avaient posées les recopies précédentes, avec la carte graphique. */
    ft_render_drop_menu_copies((const unsigned char *)g_frame_buffer, FT_LOADING_FRAME_WIDTH, FT_LOADING_FRAME_WIDTH, 30);

    offset = (int32_t)((double)((ft_render_measure_lft_text_width(ft_text(FT_TEXT_LOADING, g_settings_race.language), g_app_system_font_handles[1]) + 20) * scale) *
        0.011899999999999999);

    ft_gfx_composite_indexed_rect_with_lookup(
        g_race_large_work_buffer, 0, 50, FT_LOADING_FRAME_WIDTH / 3 + offset, 75,
        g_frame_buffer, 0, 4, g_race_color_blend_table, 320,
        FT_LOADING_FRAME_WIDTH);

    center_x = FT_LOADING_FRAME_WIDTH / 3 + offset;
    ft_gfx_composite_indexed_rect_with_lookup(
        g_race_large_work_buffer, center_x, 100, 320, 125,
        g_frame_buffer, center_x, 4, g_race_color_blend_table, 320,
        FT_LOADING_FRAME_WIDTH);

    ft_gfx_present_frame_impl();
}

#include "game/data/absolute_symbols.h"

enum FtRaceWorkBufferConstant {
    FT_RACE_SMALL_WORK_BUFFER_SIZE = 80000,
    FT_RACE_LARGE_WORK_BUFFER_SIZE = 489600,
    FT_RACE_LARGE_WORK_BUFFER_OFFSET = 800,
    FT_RACE_PARTICIPANT_STORAGE_SIZE = 836,
    FT_PANORAMA_ALIGNMENT_BYTES = 65536,
    FT_SHADOW_ALIGNMENT_BYTES = 256,
    FT_GRAPHICS_WIDTH_320 = 320,
    FT_GRAPHICS_HEIGHT_200 = 200,
    FT_GRAPHICS_COLOR_DEPTH_8 = 8
};

#include <stdlib.h>



#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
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
#define FT_GRAPHICS_OPTION g_graphics_back_buffer_count
#define FT_COLOR_LOOKUP_TABLE g_race_color_lookup_table
#define FT_SESSION_TRACKED_ALLOCATION g_race_source_picture_buffer
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_ANIMATION_SEQUENCE_TABLE g_sim_level_pos_entries
#define FT_LEVEL_COLOR_FILE_BUFFER g_level_color_file_buffer
#define FT_INITIALIZATION_STATUS g_game_unread_graphics_error_flag
#define FT_RACE_MODE g_race_is_two_players
#define FT_RENDERER_STATE g_race_color_blend_table
#define FT_GRAPHICS_ERROR_BUFFER (g_graphics_error_buffer_anchor)
#define FT_RACE_SMALL_WORK_BUFFER_A g_race_small_work_buffer_a
#define FT_RACE_LARGE_WORK_BUFFER g_race_large_work_buffer
#define FT_RACE_SMALL_WORK_BUFFER_B g_race_small_work_buffer_b
#define FT_LEVEL_SHADOW_DATA g_level_shadow_data
#define FT_RENDER_DATA g_race_world_render_data
#define FT_ACTIVE_COLOR_LOOKUP_TABLE \
    g_render_active_color_lookup_table

#define FT_LEVEL_SHD_ALIGNED_ALLOCATION g_level_shd_aligned_allocation

#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

/* Origine : 0x00418B20 InitializeRaceSessionMemoryAndLoadLevel. */
/** Crée l'arène mémoire de la course, puis charge les réglages et les données du circuit. */
void ft_app_initialize_race_session_memory_and_load_level(void)
{
    int32_t arena;
    uint8_t *allocation;

    FT_ACTIVE_COLOR_LOOKUP_TABLE = FT_COLOR_LOOKUP_TABLE;
    arena = ft_platform_create_named_memory_arena((const char *)0);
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
    g_race_participant_base = (FtSimRaceParticipant *)allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_RACE_PARTICIPANT_STORAGE_SIZE;
    if (allocation == 0) {
        ft_app_fatal_out_of_memory();
    }

    FT_RACE_MODE = 0;
    ft_app_load_selected_track_configuration();
    ft_app_load_level_data_bundle();
}

#include "game/base_types.h"




/* Origine : 0x00418BD0 InitializeWorldAssetsWithProgress. */
/** Prépare le monde (géométrie de la piste, objets, sons...) en avançant la barre de progression. */
void ft_app_initialize_world_assets_with_progress(void)
{
    ft_sim_split_placement_kind_components();
    ft_track_build_track_surface_geometry();
    ft_app_update_loading_progress(34);

    ft_sim_initialize_renderer_byte_lookup();
    ft_app_update_loading_progress(40);

    ft_sim_initialize_race_cars_and_wheels();
    /* Recomp (docs/GRAPHICS_PLAN.md, feux par véhicule) : feux dessinés sur chaque modèle de voiture. */
    ft_app_declare_car_lamps();
    ft_app_update_loading_progress(46);

    ft_sim_initialize_car_cameras();
    ft_app_update_loading_progress(52);

    /* Recomp : la course de démo des menus est muette ; le son reste celui des menus. */
    if (ft_race_load_profile()->loads_sound) {
        ft_app_initialize_game_audio_assets();
    }
    ft_app_update_loading_progress(60);

    ft_sim_create_world_objects();
    ft_app_update_loading_progress(70);
}


/* Origine : 0x00527F30 g_FtObservedAbsoluteData_00527F30. */
/** Volume de la musique du CD : réglage is_cd_music_enabled multiplié par 10, écrit au départ
 *  de la course et lu par aucun code. */
int32_t g_race_cd_music_volume;







#include "game/data/absolute_symbols.h"

enum FtRaceLoadingConstant {
    FT_TIMED_MESSAGE_SLOT_BYTES = 120,
    FT_TIMED_MESSAGE_SLOT_COUNT = 5,
    FT_RACE_MODE_SINGLE_PLAYER = 2,
    FT_SESSION_STATE_SELECTING = 2,
    FT_SESSION_STATE_RACING = 4,
    FT_SESSION_ENTRY_FLAG_COUNT = 23
};


extern void ft_sim_build_cyclic_animation_translation_deltas(void);


#define FT_ARENA_ALLOCATED_BYTES g_game_arena_allocated_byte_count
#define FT_LEVEL_SURFACE_FORMAT "LEVELS\\%s%s.SRF"
#define FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT \
    g_audio_cd_state.is_media_present
#define FT_PENDING_MULTIPLAYER_EVENT_CODE g_app_pending_multiplayer_event_code
#define FT_PENDING_MULTIPLAYER_PARTICIPANT_INDEX \
    g_app_pending_multiplayer_participant_index
#define FT_RACE_CONTROL_TIME g_race_start_countdown_time
#define FT_SELECTED_CD_TRACK_NUMBER g_race_cd_track_number
#define FT_VOLATILE_RACE_MODE_STATE \
    (*(int *)&g_race_network_mode)
#define FT_SESSION_STAGE g_race_session_stage
#define FT_VOLATILE_SESSION_STAGE \
    (*(int *)(int *)&g_race_session_stage)
#define FT_TIMED_MESSAGE_SLOTS_ADDRESS g_app_timed_message_slots_address
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_RACE_PARTICIPANT_RECORDS g_sim_saved_car_command_sets
#define FT_HOST_QUIT_NOTIFICATION_AGE g_app_host_quit_notification_age
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix
#define FT_RACE_TRANSITION_STATE \
    g_race_last_key_code
#define FT_NETWORK_ROSTER_STATE g_race_end_request
#define FT_HOST_RESTART_NOTIFICATION_AGE g_app_host_restart_notification_age
#define FT_SESSION_ENTRY_FLAGS g_net_session_player_ready_flags
#define FT_WORLD_SPATIAL_OBJECT_POOL g_world_spatial_object_pool

/* Origine : 0x00418C30 LoadLevelSurface. */
/** Charge la surface du circuit (fichier SRF), les objets du monde et l'état propre à la course. */
void ft_app_load_level_surface(void)
{
    char surface_path[52];
    unsigned char *participant_record_cursor;
    int *session_entry_flag_cursor;
    int remaining_session_flags;
    int race_mode;
    int session_stage;
    int cd_audio_media_present;
    uint8_t *timed_message_slots;

    ft_sim_build_cyclic_animation_translation_deltas();
    ft_track_load_opponent_track_data();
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
    /* Recomp : la course de démo des menus n'a ni HUD ni fantôme. */
    if (ft_race_load_profile()->loads_interface) {
        ft_sim_initialize_race_renderer_resources();
    }
    ft_app_update_loading_progress(81);
    ft_app_initialize_race_session_state();
    ft_app_update_loading_progress(84);
    ft_app_rebuild_special_level_mesh_records();
    ft_app_update_loading_progress(90);
    if (ft_race_load_profile()->loads_ghost) {
        ft_app_load_ghost_car_recording();
    }
    ft_app_update_loading_progress(95);

    sprintf(
        surface_path,
        FT_LEVEL_SURFACE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    ft_track_load_srf_level_data(surface_path, FT_WORLD_SPATIAL_OBJECT_POOL);

    ft_app_update_loading_progress(100);
    ft_render_show_screen_image(NULL, 0, 0);
    /* Recomp : la course de démo des menus garde l'affichage des menus. */
    if (ft_race_load_profile()->sets_race_display) {
        ft_gfx_configure_race_graphics_mode();
    }

    timed_message_slots = (uint8_t *)ft_platform_allocate_from_memory_arena(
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
    if (cd_audio_media_present == FT_SESSION_STATE_RACING && ft_race_load_profile()->plays_cd_audio) {
        ft_audio_update_cd_audio_status();
        cd_audio_media_present = FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT;
        session_stage = cd_audio_media_present;
        if (session_stage == 1) {
            ft_audio_read_cd_audio_disc_track_information();
            ft_audio_play_cd_audio_track(FT_SELECTED_CD_TRACK_NUMBER);
        }
    }

    ft_app_compute_frame_delta();
    ft_app_reset_race_timing_state();
}


#define FT_PARTICIPANT(offset) \
    ((FtRaceParticipant *)((unsigned char *)g_race_participant_base + (offset)))
#define FT_TRACK_REGION_VALUE_80 g_graphics_mode_selection
/* Les sources de configuration avancent de quatre octets, indépendamment de l'enregistrement. */
#define FT_CONFIG_WORD(symbol, offset) \
    (*(int32_t *)(void *)((unsigned char *)(symbol) + (offset)))

/* Origine : 0x00418DC0 LoadLevelDataBundle. */
/** Charge les fichiers du circuit (COL, PAN, PIC, SHD, TAB, POS), puis les placements, maillages,
 *  textures, polices et le panorama. */
void ft_app_load_level_data_bundle(void)
{
    /* Original PIC buffer starts 60 bytes above the common path buffer. */
    char picture_path[52];
    char path[60];
    FtFsFile *file_handle;
    uint32_t file_size;

    sprintf(
        path,
        FT_LEVEL_COL_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(path);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = ft_fs_get_size(file_handle);
    FT_LEVEL_COLOR_FILE_BUFFER =
        ft_platform_allocate_named_memory_arena_block(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_LEVEL_COLOR_FILE_BUFFER == 0) {
        ft_app_fatal_out_of_memory();
    }
    ft_fs_read(file_handle, (void *)FT_LEVEL_COLOR_FILE_BUFFER, file_size);
    ft_fs_close(file_handle);

    sprintf(
        path,
        FT_LEVEL_PAN_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(path);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = ft_fs_get_size(file_handle);
    FT_RENDERER_STATE = ft_platform_allocate_named_memory_arena_block(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_PANORAMA_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_PANORAMA_ALIGNMENT_BYTES;
    if (FT_RENDERER_STATE == 0) {
        ft_app_fatal_out_of_memory();
    }
    FT_RENDERER_STATE = ft_align_address(FT_RENDERER_STATE, FT_PANORAMA_ALIGNMENT_BYTES);
    ft_fs_read(file_handle, (void *)FT_RENDERER_STATE, file_size);
    /* Recomp : table de couleurs lue par le moteur 3D jusqu'à la libération de la course. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, (const void *)FT_RENDERER_STATE, file_size,
                               ft_race_load_profile()->resource_owner, 0);
    ft_fs_close(file_handle);

    /* Recomp : la course de démo des menus se charge sans écran de chargement, dans l'affichage
     * des menus. */
    if (ft_race_load_profile()->shows_loading_screen) {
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
        /* Recomp : image du circuit de l'écran de chargement, pour le pack de textures. */
        ft_render_texture_pack_note_picture(picture_path, (const uint8_t *)FT_SESSION_TRACKED_ALLOCATION + 846);

        ft_app_configure_default_320x200_render_target();
        FT_GRAPHICS_WIDTH = FT_GRAPHICS_WIDTH_320;
        FT_GRAPHICS_HEIGHT = FT_GRAPHICS_HEIGHT_200;
        FT_GRAPHICS_COLOR_DEPTH = FT_GRAPHICS_COLOR_DEPTH_8;
        FT_GRAPHICS_OPTION = 1;
        if (ft_render_reinitialize_graphics_backend() == 0) {
            sprintf(FT_GRAPHICS_ERROR_BUFFER, FT_CANNOT_USE_GRAPHICS_MODE_MESSAGE);
            FT_INITIALIZATION_STATUS = 1;
            return;
        }

        ft_app_draw_track_loading_screen();
    }

    sprintf(
        path,
        FT_LEVEL_SHD_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(path);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = ft_fs_get_size(file_handle);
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
        ft_align_address(FT_LEVEL_SHD_ALIGNED_ALLOCATION, FT_PANORAMA_ALIGNMENT_BYTES);
    ft_fs_read(file_handle, (void *)FT_LEVEL_SHD_ALIGNED_ALLOCATION, file_size);
    /* Recomp : table de couleurs lue par le moteur 3D jusqu'à la libération de la course. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, (const void *)FT_LEVEL_SHD_ALIGNED_ALLOCATION, file_size,
                               ft_race_load_profile()->resource_owner, 0);
    ft_fs_close(file_handle);
    FT_RENDER_DATA = FT_LEVEL_SHD_ALIGNED_ALLOCATION;

    sprintf(
        path,
        FT_LEVEL_TAB_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(path);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = ft_fs_get_size(file_handle);
    FT_LEVEL_SHADOW_DATA = ft_platform_allocate_named_memory_arena_block(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_SHADOW_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_SHADOW_ALIGNMENT_BYTES;
    if (FT_LEVEL_SHADOW_DATA == 0) {
        ft_app_fatal_out_of_memory();
    }
    FT_LEVEL_SHADOW_DATA = ft_align_address(FT_LEVEL_SHADOW_DATA, FT_SHADOW_ALIGNMENT_BYTES);
    ft_fs_read(file_handle, (void *)FT_LEVEL_SHADOW_DATA, file_size);
    /* Recomp : table de couleurs lue par le moteur 3D jusqu'à la libération de la course. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, (const void *)FT_LEVEL_SHADOW_DATA, file_size,
                               ft_race_load_profile()->resource_owner, 0);
    ft_fs_close(file_handle);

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
    file_handle = ft_fs_open_read(path);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = ft_fs_get_size(file_handle);
    FT_ANIMATION_SEQUENCE_TABLE =
        ft_platform_allocate_named_memory_arena_block(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_ANIMATION_SEQUENCE_TABLE == 0) {
        ft_app_fatal_out_of_memory();
    }
    ft_fs_read(file_handle, (void *)FT_ANIMATION_SEQUENCE_TABLE, file_size);
    ft_le_decode_words(FT_ANIMATION_SEQUENCE_TABLE, file_size);
    ft_fs_close(file_handle);

    /* Recomp : polices et images du HUD, absent de la course de démo des menus. */
    if (ft_race_load_profile()->loads_interface) {
        ft_app_load_fonts();
        ft_app_load_ui_picture_assets();
    }
    ft_app_update_loading_progress(30);
}


/* Origine : 0x00419250 LoadSelectedTrackConfiguration. */
/** Lit les réglages du circuit choisi, publie les options de la course et remplit les
 *  participants depuis les tables de configuration chargées. */
void ft_app_load_selected_track_configuration(void)
{
    int non_computer_count;
    FtFsFile *file;
    int32_t file_size;
    int32_t value;
    int32_t other_value;
    int32_t third_value;
    int32_t mode;
    unsigned char *display_code;
    int32_t source_offset;
    unsigned char *name;
    int32_t record_offset;
    int participant;
    int remaining_participants;
    int32_t *control_type;

    /* Recomp : la course de démo des menus part des réglages des menus (fun_win.btz n'est écrit
     * qu'au premier départ), puis prend les siens (circuit, voitures de l'IA). */
    if (ft_race_load_profile()->configure_settings != NULL) {
        g_settings_race = g_settings_menu;
        ft_race_load_profile()->configure_settings(&g_settings_race);
    } else {
        file = ft_fs_open_read(g_app_settings_file_name);
        if (file == NULL) {
            ft_diag_debug_log("Error while trying to read %s\n", g_app_settings_file_name);
            _Exit(1);
        }
        file_size = ft_file_get_file_size_by_path(g_app_settings_file_name);
        ft_fs_close(file);
        /* L'original lisait le fichier entier sur g_settings_race, quelle que soit sa taille. */
        if (ft_file_read_settings(g_app_settings_file_name, &g_settings_race) == 0) {
            ft_diag_debug_log("LOAD ERROR\n");
            _Exit(1);
        }
        /* Recomp : harnais (commande autopilot), voiture du joueur conduite par l'IA du jeu
         * (essais automatiques) ; comme pour la course de démo, c'est le réglage lu qui change. */
        if (ft_harness_is_autopilot()) {
            int32_t human;

            /* Avec la commande « players », toutes les voitures des joueurs du poste. */
            for (human = 0; human < 1 || human < ft_harness_player_count(); ++human) {
                g_settings_race.participant_controls[human] = 1;
            }
        }
    }

    switch ((uint32_t)g_settings_race.game_mode) {
    case 0: g_race_game_mode = 0; break;
    case 1: g_race_game_mode = 1; break;
    case 2: g_race_game_mode = 2; break;
    case 3: g_race_game_mode = 3; break;
    }

    value = g_race_game_mode;
    if (value != 0) {
        g_app_selected_track_index = g_settings_race.track_index;
    } else {
        value = g_settings_race.difficulty;
        other_value = value;
        value <<= 3;
        value -= other_value;
        other_value = g_settings_race.track_index;
        value += other_value;
        g_app_selected_track_index = (&g_race_track_order_by_difficulty[0][0])[value];
    }

    ft_app_set_selected_track_asset_names();
    value = g_settings_race.participant_count;
    other_value = g_settings_race.resolution;
    third_value = g_settings_race.view_size_index;
    g_sim_active_car_count = value;
    value = g_settings_race.is_two_players;
    /* Recomp (docs/WIDESCREEN_PLAN.md, étape 5) : en 3D, la scène est tracée à la taille de la
     * fenêtre ; l'image du jeu (fond et interface) prend la mise en page des grandes résolutions,
     * 640 × 480. Le réglage du joueur est gardé pour le moteur logiciel. */
    if (ft_render_active_engine() != FT_RENDER_ENGINE_SOFTWARE && ft_race_load_profile()->sets_race_display) {
        other_value = 1;
    }
    FT_TRACK_REGION_VALUE_80 = other_value;
    other_value = g_settings_race.network_mode;
    g_race_render_configuration_group = third_value;
    g_race_view_size_index = third_value;
    g_race_is_two_players = value;
    third_value = g_settings_race.is_ghost_car_enabled;
    value = g_settings_race.is_mip_mapping_enabled;
    g_race_network_mode = other_value;
    g_race_is_ghost_car_enabled = third_value;
    other_value = g_settings_race.has_perspective_polygons;
    third_value = g_settings_race.has_skid_marks;
    g_race_is_mip_mapping_enabled = value;
    g_race_has_perspective_polygons = other_value;
    value = g_settings_race.has_smoke;
    other_value = g_settings_race.difficulty;
    mode = g_settings_race.is_ghost_car_enabled;
    g_race_has_skid_marks = third_value;
    third_value = g_settings_race.has_obstacles;
    g_race_has_smoke = value;
    g_sim_opponent_configuration_index = other_value;
    g_race_has_obstacles = third_value;

    if (mode == 1 && g_race_game_mode != 2) {
        g_race_is_ghost_car_enabled = 0;
    }
    if (g_race_game_mode == 0) {
        g_race_has_obstacles = 1;
    }

    if (g_settings_race.cd_track == 0) {
        value = g_app_selected_track_index;
        third_value = g_audio_cd_state.track_count;
        g_race_cd_track_number =
            g_race_default_cd_track_by_track[value];
        if (g_race_cd_track_number > third_value) {
            g_race_cd_track_number = third_value;
        }
    } else if (g_settings_race.cd_track == -1) {
        g_race_cd_track_number =
            (int32_t)(ft_math_draw_random_unit() * g_audio_cd_state.track_count +
                   1.0);
    } else {
        g_race_cd_track_number =
            g_settings_race.cd_track;
    }

    value = g_settings_race.sfx_volume;
    other_value = g_settings_race.is_cd_music_enabled;
    g_race_sound_mixer_scale_row_count = 6;
    g_race_sound_mixer_second_word = 100;
    value = (value + value * 4) * 2;
    g_race_sound_effects_volume = value;
    other_value = (other_value + other_value * 4) * 2;
    third_value = g_race_sound_effects_volume;
    g_race_cd_music_volume = other_value;
    if (third_value == 0) {
        g_race_is_sound_effects_enabled = 0;
    } else {
        g_race_is_sound_effects_enabled = 1;
    }

    participant = 0;
    if (g_sim_active_car_count > 0) {
        source_offset = 0;
        display_code = g_settings_race.key_bindings[0];
        name = (unsigned char *)g_settings_race.participant_names[0];
        record_offset = 0;
        do {
            value = FT_CONFIG_WORD(((int32_t *)&g_settings_race.participant_cars[0]), source_offset);
            FT_PARTICIPANT(record_offset)->vehicle_id = value;
            other_value = FT_CONFIG_WORD(
                ((int32_t *)&g_settings_race.participant_gearboxes[0]),
                source_offset);
            FT_PARTICIPANT(record_offset)->gearbox = other_value;
            value = FT_CONFIG_WORD(
                ((int32_t *)&g_settings_race.participant_controls[0]),
                source_offset);
            FT_PARTICIPANT(record_offset)->control_type = value;
            FT_PARTICIPANT(record_offset)->direction_change_threshold = 30;
            FT_PARTICIPANT(record_offset)->auto_accelerate = 0;
            value = FT_CONFIG_WORD(
                ((int32_t *)&g_settings_race.participant_order[0]),
                source_offset);
            (*(int32_t *)(void *)((unsigned char *)(((int32_t *)&g_race_participant_start_order[0])) + (source_offset))) = value;
            sprintf(FT_PARTICIPANT(record_offset)->name,
                    "%s",
                    (char *)name);

            if (record_offset == 0 ||
                (record_offset == 76 && g_race_is_two_players == 1)) {
                if (g_sim_opponent_configuration_index < 3) {
                    FT_PARTICIPANT(record_offset)->key_bindings[0] = display_code[0];
                    FT_PARTICIPANT(record_offset)->key_bindings[1] = display_code[1];
                } else {
                    FT_PARTICIPANT(record_offset)->key_bindings[0] = display_code[1];
                    FT_PARTICIPANT(record_offset)->key_bindings[1] = display_code[0];
                }
                FT_PARTICIPANT(record_offset)->key_bindings[2] = display_code[2];
                FT_PARTICIPANT(record_offset)->key_bindings[3] = display_code[3];
                FT_PARTICIPANT(record_offset)->key_bindings[4] = display_code[4];
                FT_PARTICIPANT(record_offset)->key_bindings[5] = display_code[5];
                FT_PARTICIPANT(record_offset)->key_bindings[6] = display_code[6];
                FT_PARTICIPANT(record_offset)->key_bindings[7] = display_code[7];
                /* Recomp (issue 11) : plus de joystick de 1997 à disposition fixe ; clavier et
                 * manette passent par les commandes des joueurs (page JOUEURS, process_race_frame_
                 * input_and_state.c), avec direction et pédales progressives à la manette. */
                FT_PARTICIPANT(record_offset)->input_device = 0;
                FT_PARTICIPANT(record_offset)->auto_accelerate =
                    FT_CONFIG_WORD(
                        ((int32_t *)&g_settings_race.player_auto_accelerate[0]),
                        source_offset);
            }
            source_offset += 4;
            display_code += 8;
            name += 15;
            record_offset += 76;
            ++participant;
        } while (participant < g_sim_active_car_count);
    }
    /* Recomp (docs/MULTIPLAYER_PLAN.md) : les joueurs du poste conduisent les premiers participants ;
     * à plus de deux, les joueurs 3 à 6 conduisent à la manette (pas de touches du jeu). */
    ft_local_players_assign_race_cars(g_race_is_two_players != 1 ? 1 : ft_local_players_count() > 2 ? ft_local_players_count() : 2);
    ft_race_view_director_reset();
    for (participant = 2; participant < ft_race_human_count() && participant < g_sim_active_car_count; ++participant) {
        FT_PARTICIPANT(participant * 76)->input_device = 0;
        FT_PARTICIPANT(participant * 76)->auto_accelerate = ft_local_player(participant)->auto_accelerate;
        memset(FT_PARTICIPANT(participant * 76)->key_bindings, 0, sizeof(FT_PARTICIPANT(participant * 76)->key_bindings));
    }

    non_computer_count = 0;
    remaining_participants = g_sim_active_car_count;
    if (remaining_participants > 0) {
        control_type = (int32_t *)(void *)((unsigned char *)g_race_participant_base + 4);
        do {
            if (*control_type != 1) {
                ++non_computer_count;
            }
            control_type = (int32_t *)((unsigned char *)control_type + 76);
            --remaining_participants;
        } while (remaining_participants != 0);
    }
    if (non_computer_count > 1) {
        g_race_is_ghost_car_enabled = 0;
    }
    g_race_player_view_count =
        g_race_is_two_players + 1;
    /* La version française imposait la langue 5 (ft_language_current : choix, système, anglais). */
    g_settings_race.language = ft_language_current();
}


#define FT_VEHICLE_TUNING g_sim_vehicle_tuning_table
#define FT_VEHICLE_CODES g_app_vehicle_code_table
#define FT_COMPUTER_ASSIGNMENTS g_sim_computer_vehicle_assignment_table
#define FT_SETUP_VALUES g_sim_vehicle_setup_value_table
#define FT_SETUP_LOOKUP g_sim_vehicle_setup_lookup_table
#define FT_OPPONENT_CONFIGURATION g_sim_opponent_configuration_index
#define FT_PARTICIPANTS \
    ((FtRaceParticipant *)(uintptr_t)g_race_participant_base)
#define FT_CARS ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count


/* Origine : 0x00419690 ConfigureRaceParticipantVehicles. */
/** Donne aux participants de l'ordinateur les voitures que les joueurs n'ont pas prises, publie
 *  leurs noms, puis règle leurs voitures. */
void ft_app_configure_race_participant_vehicles(void)
{
    struct FtVehicleAssignmentScan {
        int32_t participant_offset;
        int32_t player_count;
    } scan;
    int32_t participant_index;
    int32_t player_vehicle_ids[FT_PARTICIPANT_COUNT_LIMIT];
    int32_t *control_cursor;
    int32_t remaining;
    int32_t *destination;
    int32_t candidate_is_unused;
    int32_t initial_count;
    int32_t computer_index, replacement_index;
    int32_t *search_cursor;
    int32_t candidate_vehicle;
    int32_t search_index;
    int32_t car_offset, zero;
    const int32_t *assignment_cursor;
    FtRaceParticipant *participant;

    scan.player_count = 0;
    initial_count = FT_ACTIVE_CAR_COUNT;
    if (initial_count > 0) {
        control_cursor = (int32_t *)(void *)FT_PARTICIPANTS+1;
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
            participant = (FtRaceParticipant *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type == 1) {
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
                    /* Emploie l'ancien indice avant de l'avancer. */
                    participant->vehicle_id = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+replacement_index];
                    ++replacement_index;
                } else {
                    participant->vehicle_id = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+computer_index];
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
            participant = (FtRaceParticipant *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type == 1)
                sprintf(participant->name,"%s",&FT_VEHICLE_CODES[participant->vehicle_id*4]);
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
            participant = (FtRaceParticipant *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type == 1) {
                ((FtSimCar *)(void *)((unsigned char *)FT_CARS+car_offset))->engine_torque_bonus =
                    FT_SETUP_VALUES[FT_SETUP_LOOKUP[participant->vehicle_id]+FT_OPPONENT_CONFIGURATION*11];
                participant = (FtRaceParticipant *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
                FT_VEHICLE_TUNING[participant->vehicle_id*9+5] = FT_OPPONENT_CONFIGURATION*0.19+0.4;
            } else {
                ((FtSimCar *)(void *)((unsigned char *)FT_CARS+car_offset))->engine_torque_bonus = zero;
            }
            car_offset += (int32_t)sizeof(FtSimCar);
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
/** Choisit les noms des dossiers et fichiers du circuit choisi. */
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
    /* Recomp (docs/GRAPHICS_PLAN.md, étape 7) : le rendu 3D éclaire selon le circuit. */
    ft_render_scene_set_track(FT_SELECTED_TRACK_INDEX);
}







