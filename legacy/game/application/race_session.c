/* Race-session setup, resources and frame clock (0x0041F390-0x00420CF6).
 * Original file of ft_app_load_ghost_car_recording and ft_app_compute_frame_delta: no value
 * repeated between their pools (0x004799B0-0x004799F7);
 * ft_app_update_frame_and_race_timers repeats 0.036 (0x004799B8 here, 0x00479A00 there).
 * The declarations of all the former race session files stay in
 * race_session.h.
 */
#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
#include "reconstruction/global_data_links.h"
#include "settings/game_settings.h"
extern int32_t g_graphics_mode_selection;
#include "application/level_mesh_processing.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Defined by region_rendering.c. */
void ft_gfx_release_menu_background_data(void);

#define FT_RESOURCE_DESCRIPTOR (*(int32_t * *)&g_race_panel_layout)

/* Load ghost recordings and prepare their playback meshes and transforms.
 * Reconstructed grouping; original object boundary remains unproven.
 */

/* Première voiture : la voiture du joueur, dont le fantôme reprend la pose de départ. */
#define FT_GHOST_FIRST_CAR ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_GHOST_FRAME_BUFFER_BYTES ((unsigned char *)(uintptr_t)g_ghost_frame_buffer)
#define FT_GHOST_RECORDING_BYTES 302412
#define FT_GHOST_FRAME_BYTES 302400
#define FT_GHOST_FRAME_STRIDE 14
#define FT_GHOST_TRANSFORM_BYTES 160
#define FT_GHOST_FILE_TIME_FALLBACK 3000000
#define FT_GHOST_BODY_RESOURCE_LIMIT 2000
/* The wheel meshes (2080 bytes each) start 8 bytes into 0x00525E98. The
 * original addresses them from 32 bytes before a mesh: +40 is its vertex
 * data, +44 its polygon data. */
#define FT_GHOST_WHEEL_MESH_STORAGE_BASE (g_race_ghost_wheel_meshes - 24)
#define FT_GHOST_WHEEL_MESH_BOUNDS_BASE (g_race_ghost_wheel_meshes + 8)
#define FT_GHOST_WHEEL_MESH_COPY_BASE (g_race_ghost_wheel_meshes + 8)
/* The body mesh copy is addressed the same way, from 32 bytes before it. */
#define FT_GHOST_BODY_MESH_STORAGE_BASE ((unsigned char *)g_ghost_body_mesh_vertex_count - 32)

/* The inline copy has its own index lifetime: MSVC 4.2 then uses the
 * original source/destination registers in the wheel loop. This boundary is
 * measured codegen context, not evidence of an original helper. */
static __inline void copy_ghost_mesh_values(int32_t *mesh, int32_t *destination)
{
    int index = 0;
    if (mesh[0] * 3 + mesh[1] * 11 + 2 > 0) {
        do {
            destination[index] = mesh[index];
            ++index;
        } while (index < mesh[0] * 3 + mesh[1] * 11 + 2);
    }
}

/* Origine : 0x00420230 LoadGhostCarRecording. */
/*
 * Loads a ghost recording when race playback is enabled, copies the saved frame
 * stream into the ghost frame buffer, then prepares the body and four wheel
 * meshes and spatial object transforms.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_load_ghost_car_recording(void)
{
    /* MSVC 4.2: keep this declaration order. Moving track_index below the
     * polygon locals restores CMP EDI,ECX; the cursor order restores the
     * original body-copy source/destination registers. */
    /* Local order and independent wheel-offset advances retain closer MSVC codegen. */
    char local_frame[52];
    int source_polygon_offset;
    unsigned char *frame_source;
    int32_t frame_offset;
    unsigned char *recording;
    int copied_values;
    int body_mesh_value_count;
    unsigned char *body_mesh;
    FtAddress32 recording_arena;
    int32_t polygon_offset;
    int32_t polygon_index;
    int32_t vertex_triplets;
    int32_t track_index;
    int32_t *body_mesh_cursor;
    int32_t *ghost_body_cursor;
    int32_t vertex_byte_offset;
    int32_t wheel_x_offset;
    int32_t wheel_z_offset;
    int32_t transform_offset;
    int wheel_vertex_value;
    int32_t polygon_position;
    int32_t body_source_offset;

    recording_arena = ft_platform_create_named_memory_arena(0);
    recording = (unsigned char *)(uintptr_t)ft_platform_allocate_from_memory_arena(
        recording_arena,
        FT_GHOST_RECORDING_BYTES);

    if (g_race_game_mode != 2) {
        goto cleanup;
    }

    if (g_race_is_ghost_car_enabled == 1) {
        sprintf(local_frame, "GHOSTS\\%s.GST", g_track_level_name);
        if (ft_file_read_exact_file_slice_at_offset(
                local_frame,
                recording,
                FT_GHOST_RECORDING_BYTES,
                0) != 1) {
            g_race_is_ghost_car_enabled = 0;
            g_race_ghost_time_cs =
                FT_GHOST_FILE_TIME_FALLBACK;
        }
    }

    if (g_race_game_mode != 2) {
        goto cleanup;
    }
    if (g_race_is_ghost_car_enabled != 1) {
        goto cleanup;
    }

    g_ghost_playback_car_index = (int32_t)*(short *)(void *)recording;
    track_index = (int32_t)*(short *)(void *)(recording + 2);
    g_race_ghost_time_cs =
        (int32_t)*(short *)(void *)(recording + 4);
    sprintf(g_race_ghost_driver_name,
        "%s",
        recording + 6);

    if (g_app_selected_track_index == track_index) {
        frame_source = recording + 10;
        frame_offset = 0;
        while (frame_offset < FT_GHOST_FRAME_BYTES) {
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset) =
                *(short *)(void *)(frame_source);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 2) =
                *(short *)(void *)(frame_source + 2);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 4) =
                *(short *)(void *)(frame_source + 4);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 6) =
                *(short *)(void *)(frame_source + 6);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 8) =
                *(short *)(void *)(frame_source + 8);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 10) =
                *(short *)(void *)(frame_source + 10);
            *(short *)(void *)(FT_GHOST_FRAME_BUFFER_BYTES + frame_offset + 12) =
                *(short *)(void *)(frame_source + 12);
            frame_source += FT_GHOST_FRAME_STRIDE;
            frame_offset += FT_GHOST_FRAME_STRIDE;
        }

        g_ghost_object_transforms = ft_platform_allocate_from_memory_arena(
            g_race_memory_arena,
            FT_GHOST_TRANSFORM_BYTES);
        g_game_arena_allocated_byte_count += FT_GHOST_TRANSFORM_BYTES;
        if (g_ghost_object_transforms == 0) {
            ft_app_fatal_out_of_memory();
        }

        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 4) =
            (int32_t)FT_GHOST_FIRST_CAR->position_x;
        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 8) =
            (int32_t)FT_GHOST_FIRST_CAR->position_y;
        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 12) =
            (int32_t)FT_GHOST_FIRST_CAR->position_z;
        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 16) =
            (int32_t)(FT_GHOST_FIRST_CAR->roll_rad *
                572.957795130822);
        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 20) =
            (int32_t)(FT_GHOST_FIRST_CAR->heading_rad *
                572.957795130822);
        *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 24) =
            (int32_t)(FT_GHOST_FIRST_CAR->pitch_rad *
                572.957795130822);

        body_mesh = (unsigned char *)(uintptr_t)
            g_car_mesh_table[g_ghost_playback_car_index];
        body_mesh_value_count =
            *(int32_t *)(void *)body_mesh * 3 + *(int32_t *)(void *)(body_mesh + 4) * 11 + 2;
        if (body_mesh_value_count > FT_GHOST_BODY_RESOURCE_LIMIT) {
            ft_diag_debug_log("TO LITTLE CAR MSH MEMORY!!\n");
            exit(1);
        }

        copied_values = 0;
        if (*(int32_t *)(void *)body_mesh * 3 +
                *(int32_t *)(void *)(body_mesh + 4) * 11 + 2 > 0) {
            body_mesh_cursor = (int32_t *)(void *)body_mesh;
            ghost_body_cursor = (int32_t *)(void *)&g_ghost_body_mesh_vertex_count;
            do {
                *ghost_body_cursor = *body_mesh_cursor;
                ++body_mesh_cursor;
                ++ghost_body_cursor;
                ++copied_values;
                body_mesh_value_count =
                    *(int32_t *)(void *)body_mesh * 3 +
                    *(int32_t *)(void *)(body_mesh + 4) * 11 + 2;
            } while (copied_values < body_mesh_value_count);
        }

        polygon_index = 0;
        if (*(int32_t *)(void *)(body_mesh + 4) > 0) {
            body_source_offset = 0;
            /* Reuse the later wheel ordinal for this body byte offset;
             * separate lifetimes restore the destination register. */
            polygon_position = 0;
            do {
                body_source_offset += 44;
                ++polygon_index;
                vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                *(int32_t *)(void *)(FT_GHOST_BODY_MESH_STORAGE_BASE +
                    vertex_triplets * 4 + polygon_position + 40) = 20;
                vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(int32_t *)((unsigned char *)((uint32_t)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 44) =
                    *(int32_t *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset);
                vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(int32_t *)((unsigned char *)((uint32_t)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 48) =
                    *(int32_t *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset + 4);
                vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(int32_t *)((unsigned char *)((uint32_t)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 52) =
                    *(int32_t *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset + 8);
                vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                *(int32_t *)(void *)(FT_GHOST_BODY_MESH_STORAGE_BASE +
                    vertex_triplets * 4 + polygon_position + 56) = 1;
                polygon_position += 20;
            } while (polygon_index < *(int32_t *)(void *)(body_mesh + 4));
        }

        if (ft_scene_allocate_world_spatial_object(
                (void *)(uintptr_t)g_ghost_object_transforms,
                (void *)&g_ghost_body_mesh_vertex_count,
                0,
                110,
                0,
                -1,
                0) != 0) {
            ft_diag_debug_log("Error while creating ghostcar\n");
            exit(1);
        }

        track_index = 0;
        frame_offset = 0;
        transform_offset = 0;
        while (frame_offset < 8320) {
            body_mesh = (unsigned char *)(uintptr_t)
                ((FtAddress32 *)(void *)&g_ghost_wheel_mesh_table_anchor)
                    [track_index + g_ghost_playback_car_index * 4];
            body_mesh_value_count =
                *(int32_t *)(void *)body_mesh * 3 +
                *(int32_t *)(void *)(body_mesh + 4) * 11 + 2;
            if (body_mesh_value_count > 520) {
                ft_diag_debug_log("TO LITTLE WHEEL MSH MEMORY!!\n");
                exit(1);
            }

            copy_ghost_mesh_values((int32_t *)body_mesh,
                (int32_t *)(FT_GHOST_WHEEL_MESH_COPY_BASE + frame_offset));

            polygon_index = 0;
            if (*(int32_t *)(void *)body_mesh > 0) {
                ghost_body_cursor = (int32_t *)(void *)(FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                    frame_offset + 40);
                /* The original captures both wheel offsets before any vertex write. */
                wheel_x_offset = g_race_wheel_offsets_x[track_index + g_ghost_playback_car_index * 4];
                wheel_z_offset = g_race_wheel_offsets_z[track_index + g_ghost_playback_car_index * 4];
                do {
                    wheel_vertex_value = *ghost_body_cursor;
                    ghost_body_cursor += 3;
                    wheel_vertex_value += wheel_x_offset;
                    ++polygon_index;
                    ghost_body_cursor[-3] = wheel_vertex_value;
                    ghost_body_cursor[-1] += wheel_z_offset;
                } while (*(int32_t *)(void *)body_mesh > polygon_index);
            }

            polygon_position = 0;
            if (*(int32_t *)(void *)(body_mesh + 4) > 0) {
                source_polygon_offset = 0;
                polygon_offset = frame_offset;
                do {
                    vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                    polygon_offset += 20;
                    *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_triplets * 4 + polygon_offset + 20) = 20;
                    vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 24) =
                        *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 44);
                    vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 28) =
                        *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 48);
                    vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 32) =
                        *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 52);
                    vertex_triplets = *(int32_t *)(void *)body_mesh * 3;
                    *(int32_t *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_triplets * 4 + polygon_offset + 36) = 1;
                    source_polygon_offset += 44;
                    ++polygon_position;
                } while (*(int32_t *)(void *)(body_mesh + 4) > polygon_position);
            }

            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 36) =
                (int32_t)FT_GHOST_FIRST_CAR->position_x;
            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 40) =
                (int32_t)FT_GHOST_FIRST_CAR->position_y;
            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 44) =
                (int32_t)FT_GHOST_FIRST_CAR->position_z;
            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 48) =
                (int32_t)(FT_GHOST_FIRST_CAR->roll_rad *
                    572.957795130822);
            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 52) =
                (int32_t)(FT_GHOST_FIRST_CAR->heading_rad *
                    572.957795130822);
            *(int32_t *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 56) =
                (int32_t)(FT_GHOST_FIRST_CAR->pitch_rad *
                    572.957795130822);

            if (ft_scene_allocate_world_spatial_object(
                    (void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                        transform_offset + 32),
                    (void *)(FT_GHOST_WHEEL_MESH_BOUNDS_BASE + frame_offset),
                    1,
                    200,
                    0,
                    -1,
                    0) != 0) {
                ft_diag_debug_log("Error while creating ghost wheel\n");
                exit(1);
            }

            transform_offset += 32;
            frame_offset += 2080;
            ++track_index;
        }

    } else {
        g_ghost_recording_buffer_full = 1;
    }

cleanup:
    ft_platform_release_named_memory_arena((FtAddress32)recording_arena);
}
#define FT_FRAME_BUFFER_BYTE_COUNT 0x75300
#define FT_FUN_WIN_BTZ_SIZE 1431
#define FT_SESSION_DWORD(block, index) \
    (((FtAddress32 *)(void *)(block))[index])
#define FT_GRAPHICS_BACKEND_CONFIG_ADDRESS \
    ((uint32_t)(uintptr_t)g_graphics_backend_config_block)
#define FT_SESSION_TRACKED_ALLOCATION g_race_source_picture_buffer
#define FT_FUN_WIN_BTZ_BUFFER ((void *)&g_settings_race)
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

/* Origine : 0x00420860 ReloadSessionResources. */
void ft_app_reload_session_resources(void)
{
    int32_t byte_index;

    ft_render_upload_graphics_palette(FT_GRAPHICS_BACKEND_CONFIG_ADDRESS);
    for (byte_index = 0;
         byte_index < FT_FRAME_BUFFER_BYTE_COUNT;
         ++byte_index) {
        ((char *)(uintptr_t)g_frame_buffer)[byte_index] = 0;
    }
    ft_gfx_present_frame();
    ft_audio_stop_cd_audio_playback();
    ft_track_release_loaded_srf_buffer();
    ft_app_release_renderer_session_resources();
    ft_track_release_opponent_track_data();
    ft_scene_shutdown_world_memory_pools();
    ft_audio_shutdown_sound_system();
    ft_app_save_fun_win_btz_state();

    ft_platform_release_tracked_allocation(0, FT_SESSION_TRACKED_ALLOCATION);
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[17]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[23]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[26]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[18]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[24]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[27]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[19]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[25]));
    ft_render_release_lft_font((*(int32_t *)&g_race_resource_handles[28]));

    ft_app_release_session_resource_collection();
    ft_file_write_exact_file_contents(
        FT_FUN_WIN_BTZ_FILE_NAME,
        FT_FUN_WIN_BTZ_BUFFER,
        FT_FUN_WIN_BTZ_SIZE);
    for (byte_index = 0;
         byte_index < FT_FRAME_BUFFER_BYTE_COUNT;
         ++byte_index) {
        ((char *)(uintptr_t)g_frame_buffer)[byte_index] = 0;
    }
    ft_gfx_present_frame();
    ft_platform_release_named_memory_arena(FT_MAIN_MEMORY_ARENA);
}

/* Origine : 0x00420980 ReleaseRendererSessionResourcesByOffset420980. */
/*
 * Unregisters the renderer resources held by the race/session resource tables.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_release_renderer_session_resources(void)
{
    FtAddress32 *cursor;
    int32_t outer_count;
    int32_t inner_count;
    /* Keep the matrix cursor separate: MSVC 4.2 assigns EBX here. */
    FtAddress32 *matrix_cursor;

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(0)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(1)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(2)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(3)]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(4)]);
    cursor = ((FtAddress32 *)(void *)&(*((uint8_t *)&g_race_resource_handles[5])));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[14]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[14]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[17]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[29]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[33]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[33]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[49]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[69]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[75]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[75]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[87]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[87]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[97]));

    cursor = ((FtAddress32 *)&g_race_resource_handles[97]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[109]));

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(0) + 131]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(1) + 131]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(2) + 131]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[109]);
    cursor = ((FtAddress32 *)&g_race_resource_handles[110]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)&g_race_resource_handles[113]));

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[130]);
    matrix_cursor = ((FtAddress32 *)&g_race_resource_handles[118]);
    outer_count = 4;
    do {
        inner_count = 3;
        do {
            ft_render_manage_software_resource_handle(0, *matrix_cursor);
            ++matrix_cursor;
            --inner_count;
        } while (inner_count != 0);
        --outer_count;
    } while (outer_count != 0);
}
#undef FT_RESOURCE_DESCRIPTOR
#undef FT_RACE_RENDERER_RESOURCE_HANDLES
#undef FT_RACE_CLOCK_BASELINE
#undef FT_CURRENT_LAP_RECORD
#undef FT_TRACK_LAP_RECORD_ANCHOR
#undef FT_SELECTED_TRACK_INDEX
#undef FT_CAR_STATE_BASE
#undef FT_APPLICATION_CLOCK
#undef FT_CAR_TIMER
#undef FT_SELECTED_TRACK_LAP_RECORD
#undef FT_DWORD_AT
#undef FT_DWORD_IN
#undef FT_LEVEL_MESH_DATA
#undef FT_PLACEMENT_MESH_RECORD_TABLE
#undef FT_WORD_IN
#undef FT_BYTE_AT
#undef FT_SOUND_REQUEST_BLOCK
#undef FT_PARTICIPANT_TABLE_BYTES
#undef FT_CAR_RECORD_STRIDE
#undef FT_CAR_NAME_STRIDE
#undef FT_ENGINE_SAMPLE_BYTES
#undef FT_BYTE_BAND_LOOKUP_BASE
#undef FT_BYTE_BAND_LOOKUP_ARENA_INDEX
#undef FT_GHOST_FIRST_CAR
#undef FT_GHOST_FRAME_BUFFER_BYTES
#undef FT_GHOST_RECORDING_BYTES
#undef FT_GHOST_FRAME_BYTES
#undef FT_GHOST_FRAME_STRIDE
#undef FT_GHOST_TRANSFORM_BYTES
#undef FT_GHOST_FILE_TIME_FALLBACK
#undef FT_GHOST_BODY_RESOURCE_LIMIT
#undef FT_GHOST_WHEEL_MESH_STORAGE_BASE
#undef FT_GHOST_WHEEL_MESH_BOUNDS_BASE
#undef FT_GHOST_WHEEL_MESH_COPY_BASE
#undef FT_GHOST_BODY_MESH_STORAGE_BASE
#undef FT_FRAME_BUFFER_BYTE_COUNT
#undef FT_FUN_WIN_BTZ_SIZE
#undef FT_SESSION_DWORD
#undef FT_GRAPHICS_BACKEND_CONFIG_ADDRESS
#undef FT_SESSION_TRACKED_ALLOCATION
#undef FT_FUN_WIN_BTZ_BUFFER
#undef FT_FUN_WIN_BTZ_FILE_NAME
#undef FT_MAIN_MEMORY_ARENA
#define FT_FRAME_RATE_SAMPLE_TOTAL g_frame_rate_sample_total
#define FT_FRAME_RATE_SAMPLE_COUNT g_frame_rate_sample_count
#define FT_SHUTDOWN_RENDERER_HANDLES g_app_shutdown_renderer_handles
#define FT_ADDITIONAL_SHUTDOWN_RENDERER_HANDLE \
    g_app_additional_shutdown_renderer_handle

/* Car model names, indexed by the participant model number (9 bytes each). */
/* Defined by game_lifecycle_graphics.c (0x00494A50). */
extern char g_app_car_model_names[11][9];

/* Not referenced by the code; kept next to the car names. */
/* Defined by game_lifecycle_graphics.c (0x00494AB4). */
extern char *g_app_test_ais_file_name;



/* Origine : 0x0049916C ft_app_shutdown_game_core. */
/* A literal retains MSVC 4.2's 4-byte string alignment; a named array emits8. */
#define FT_NORMAL_SHUTDOWN_FORMAT "Funtracks has been shutdown normaly. Average framerate:%d\n"

/* Origine : 0x00420B60 ShutdownGameCore. */
void ft_app_shutdown_game_core(void)
{
    uint32_t *handle;
    int32_t sample_count;

    (void)ft_audio_stop_cd_audio_playback();
    (void)ft_audio_close_cd_audio_device();
    (void)ft_platform_shutdown_joystick_input();
    ft_gfx_release_menu_background_data();

    handle = FT_SHUTDOWN_RENDERER_HANDLES;
    do {
        (void)ft_render_manage_software_resource_handle(0, *handle);
        ++handle;
    } while (handle < FT_SHUTDOWN_RENDERER_HANDLES + 4);
    (void)ft_render_manage_software_resource_handle(
        0,
        FT_ADDITIONAL_SHUTDOWN_RENDERER_HANDLE);

    sample_count = FT_FRAME_RATE_SAMPLE_COUNT;
    if (sample_count == 0)
        sample_count = 1;
    FT_FRAME_RATE_SAMPLE_COUNT = sample_count;
    (void)ft_diag_debug_log(
        FT_NORMAL_SHUTDOWN_FORMAT,
        FT_FRAME_RATE_SAMPLE_TOTAL / sample_count);
    (void)ft_diag_shutdown_debug_log();
    (void)ft_platform_release_named_memory_arena((int32_t)g_gfx_byte_band_lookup_arena_index);
}
#undef FT_FRAME_RATE_SAMPLE_TOTAL
#undef FT_FRAME_RATE_SAMPLE_COUNT
#undef FT_SHUTDOWN_RENDERER_HANDLES
#undef FT_ADDITIONAL_SHUTDOWN_RENDERER_HANDLE
#undef FT_NORMAL_SHUTDOWN_FORMAT
#define FT_CURRENT_FRAME_RATE g_app_current_frame_rate
#define FT_FRAME_RATE_SAMPLE_TOTAL g_frame_rate_sample_total
#define FT_FRAME_RATE_SAMPLE_COUNT g_frame_rate_sample_count
#define FT_GAME_PAUSED g_game_paused
#define FT_RACE_MODE g_race_network_mode
#define FT_RACE_CLOCK_BASELINE g_race_clock_baseline_milliseconds
#define FT_RACE_ELAPSED_SECONDS g_race_elapsed_seconds
#define FT_PREVIOUS_SCALED_FRAME_CLOCK g_app_previous_scaled_frame_clock

/* Origine : 0x00420BF0 ComputeFrameDelta. */
double ft_app_compute_frame_delta(void)
{
    int32_t current_clock;
    double scaled_clock;
    double frame_delta;

    current_clock = g_application_clock_milliseconds;
    scaled_clock = (double)current_clock * 0.036;
    frame_delta = scaled_clock - FT_PREVIOUS_SCALED_FRAME_CLOCK;
    if (1.0 <= frame_delta) {
        FT_PREVIOUS_SCALED_FRAME_CLOCK = scaled_clock;
        FT_CURRENT_FRAME_RATE =
            (int32_t)(36.0 / frame_delta);
        FT_FRAME_RATE_SAMPLE_TOTAL += FT_CURRENT_FRAME_RATE;
        ++FT_FRAME_RATE_SAMPLE_COUNT;

        /* The literal factor preserves FLD delta before FMUL constant in MSVC 4.2. */
        if (FT_GAME_PAUSED == 1 && FT_RACE_MODE == 2) {
            FT_RACE_CLOCK_BASELINE = (int32_t)(
                (double)FT_RACE_CLOCK_BASELINE +
                frame_delta * 27.77777777777778);
        }

        FT_RACE_ELAPSED_SECONDS =
            (double)(current_clock - FT_RACE_CLOCK_BASELINE) *
            0.001;

        if (frame_delta == 0.0) {
            frame_delta = 0.01;
        } else if (frame_delta > 10.799999999999999) {
            frame_delta = 10.799999999999999;
        }
    }
    return frame_delta;
}
#undef FT_CURRENT_FRAME_RATE
#undef FT_FRAME_RATE_SAMPLE_TOTAL
#undef FT_FRAME_RATE_SAMPLE_COUNT
#undef FT_GAME_PAUSED
#undef FT_RACE_MODE
#undef FT_RACE_CLOCK_BASELINE
#undef FT_RACE_ELAPSED_SECONDS
#undef FT_PREVIOUS_SCALED_FRAME_CLOCK

/* Definitions retained from the merged owners. Each initialized contribution
 * is compared separately; this does not prove original object placement. */
/* Defined by game_lifecycle_graphics.c (0x00494968). */
extern int32_t g_frame_rate_sample_total;

/* Defined by game_lifecycle_graphics.c (0x0049496C). */
extern int32_t g_frame_rate_sample_count;

/* Origine : 0x0054F948 g_FtObservedAbsoluteData_0054F948. */
double g_race_car_update_accumulator;

/* Origine : 0x0054F960 g_FtShutdownRendererHandles. */
uint32_t g_app_shutdown_renderer_handles[4];

/* Origine : 0x00552D84 g_FtAdditionalShutdownRendererHandle. */
uint32_t g_app_additional_shutdown_renderer_handle;

/* Defined by game_lifecycle_graphics.c (0x00494964). */
extern int32_t g_app_current_frame_rate;

/* Origine : 0x0058C8A0 g_FtPreviousScaledFrameClock. */
double g_app_previous_scaled_frame_clock;

/* Origine : 0x005530D0 g_FtObservedAbsoluteData_005530D0. */
FtAudioSystemConfig g_race_sound_initialization_config;

/* Origine : 0x005530E0 g_FtRaceFrameCounter. */
int32_t g_race_frame_counter;

/* Origine : 0x005531B8 g_FtObservedAbsoluteData_005531B8. */
int32_t g_race_is_second_half_step;

/* Origine : 0x005532C8 g_FtRaceTimingState. */
int32_t g_race_timing_state;

/* Origine : 0x00563C60 g_FtSimulationThresholdReached. */
int32_t g_app_simulation_threshold_reached;

/* Defined by game_lifecycle_graphics.c (0x00494970). */
extern int32_t g_game_paused;

/* Origine : 0x00525E98 g_FtOpaqueZeroFillRegion_00525E98. */
/** Maillages des quatre roues du fantôme (2 080 octets chacun, à partir de l'octet 8). Bizarrerie
 *  d'origine : le code les adresse depuis 32 octets avant chaque maillage, donc avant le début du
 *  tableau pour le premier. */
uint8_t g_race_ghost_wheel_meshes[8328];

/* Origine : 0x00553470 g_FtGraphicsBackendConfigBlock. */
uint8_t g_graphics_backend_config_block[768];

/* Origine : 0x00525E94 g_FtSessionTrackedAllocationByOffset525E94. */
/** Image source suivie par la session de course (libérée avec elle). */
FtAddress32 g_race_source_picture_buffer;

/* Origine : 0x005285C4 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_split_view_width;
/* Origine : 0x005285C8 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_is_prompt_active;
/* Origine : 0x005285CC g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_panel_resource_pitch;
/* Origine : 0x005285D0 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_is_lightning_flash;

/* Origine : 0x005285E0 g_FtObservedAbsoluteData_005285E0. */
FtAddress32 g_race_resource_handles[134];











/* Origine : 0x005C2170 g_FtFunWinBtzBuffer. */
FtSettings g_settings_race;


/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
