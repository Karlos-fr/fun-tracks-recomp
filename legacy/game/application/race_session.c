/* Race-session setup, resources and frame clock (0x0041F390-0x00420CF6).
 * Original file of ft_app_load_ghost_car_recording and ft_app_compute_frame_delta: no value
 * repeated between their pools (0x004799B0-0x004799F7);
 * ft_app_update_frame_and_race_timers repeats 0.036 (0x004799B8 here, 0x00479A00 there).
 * The declarations of all the former race session files stay in
 * race_session.h.
 */
#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
#include "settings/game_settings.h"
extern long g_graphics_mode_selection;
#include "application/level_mesh_processing.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Defined by region_rendering.c. */
void ft_gfx_release_menu_background_data(void);

#define FT_RESOURCE_DESCRIPTOR (g_FtObservedAbsoluteData_00563D94)

/* Load ghost recordings and prepare their playback meshes and transforms.
 * Reconstructed grouping; original object boundary remains unproven.
 */

#define FT_LONG_IN(bytes) (*(long *)(void *)(bytes))
#define FT_DOUBLE_IN(bytes) (*(double *)(void *)(bytes))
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
#define FT_GHOST_WHEEL_MESH_STORAGE_BASE (g_FtOpaqueZeroFillRegion_00525E98 - 24)
#define FT_GHOST_WHEEL_MESH_BOUNDS_BASE (g_FtOpaqueZeroFillRegion_00525E98 + 8)
#define FT_GHOST_WHEEL_MESH_COPY_BASE (g_FtOpaqueZeroFillRegion_00525E98 + 8)
/* The body mesh copy is addressed the same way, from 32 bytes before it. */
#define FT_GHOST_BODY_MESH_STORAGE_BASE ((unsigned char *)g_ghost_body_mesh_vertex_count - 32)

/* The inline copy has its own index lifetime: MSVC 4.2 then uses the
 * original source/destination registers in the wheel loop. This boundary is
 * measured codegen context, not evidence of an original helper. */
static __inline void CopyGhostMeshValues(long *mesh, long *destination)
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
    long frame_offset;
    unsigned char *recording;
    int copied_values;
    int body_mesh_value_count;
    unsigned char *body_mesh;
    FtAddress32 recording_arena;
    long polygon_offset;
    long polygon_index;
    long vertex_triplets;
    long track_index;
    long *body_mesh_cursor;
    long *ghost_body_cursor;
    long vertex_byte_offset;
    long wheel_x_offset;
    long wheel_z_offset;
    long transform_offset;
    int wheel_vertex_value;
    long polygon_position;
    long body_source_offset;

    recording_arena = ft_platform_create_named_memory_arena(0);
    recording = (unsigned char *)(uintptr_t)ft_platform_allocate_from_memory_arena(
        recording_arena,
        FT_GHOST_RECORDING_BYTES);

    if (g_FtCdTrackSelectionByOffset527F6C != 2) {
        goto cleanup;
    }

    if (FT_LONG_IN(g_FtObservedAbsoluteData_00553068) == 1) {
        sprintf(local_frame, "GHOSTS\\%s.GST", g_track_level_name);
        if (ft_file_read_exact_file_slice_at_offset(
                local_frame,
                recording,
                FT_GHOST_RECORDING_BYTES,
                0) != 1) {
            FT_LONG_IN(g_FtObservedAbsoluteData_00553068) = 0;
            FT_LONG_IN(g_FtObservedAbsoluteData_00525E44) =
                FT_GHOST_FILE_TIME_FALLBACK;
        }
    }

    if (g_FtCdTrackSelectionByOffset527F6C != 2) {
        goto cleanup;
    }
    if (FT_LONG_IN(g_FtObservedAbsoluteData_00553068) != 1) {
        goto cleanup;
    }

    g_ghost_playback_car_index = (long)*(short *)(void *)recording;
    track_index = (long)*(short *)(void *)(recording + 2);
    FT_LONG_IN(g_FtObservedAbsoluteData_00525E44) =
        (long)*(short *)(void *)(recording + 4);
    sprintf(g_FtObservedAbsoluteData_0058A450,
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
            g_FtMainMemoryArenaByOffset55307C,
            FT_GHOST_TRANSFORM_BYTES);
        g_FtArenaAllocatedByteCountByOffset494960 += FT_GHOST_TRANSFORM_BYTES;
        if (g_ghost_object_transforms == 0) {
            ft_app_fatal_out_of_memory();
        }

        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 4) =
            (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base);
        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 8) =
            (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 8);
        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 12) =
            (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 16);
        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 16) =
            (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 264) *
                572.957795130822);
        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 20) =
            (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 248) *
                572.957795130822);
        *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms + 24) =
            (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 272) *
                572.957795130822);

        body_mesh = (unsigned char *)(uintptr_t)
            ((FtAddress32 *)(void *)&g_car_mesh_asset_table_anchor)[g_ghost_playback_car_index];
        body_mesh_value_count =
            *(long *)(void *)body_mesh * 3 + *(long *)(void *)(body_mesh + 4) * 11 + 2;
        if (body_mesh_value_count > FT_GHOST_BODY_RESOURCE_LIMIT) {
            ft_diag_debug_log("TO LITTLE CAR MSH MEMORY!!\n");
            exit(1);
        }

        copied_values = 0;
        if (*(long *)(void *)body_mesh * 3 +
                *(long *)(void *)(body_mesh + 4) * 11 + 2 > 0) {
            body_mesh_cursor = (long *)(void *)body_mesh;
            ghost_body_cursor = (long *)(void *)&g_ghost_body_mesh_vertex_count;
            do {
                *ghost_body_cursor = *body_mesh_cursor;
                ++body_mesh_cursor;
                ++ghost_body_cursor;
                ++copied_values;
                body_mesh_value_count =
                    *(long *)(void *)body_mesh * 3 +
                    *(long *)(void *)(body_mesh + 4) * 11 + 2;
            } while (copied_values < body_mesh_value_count);
        }

        polygon_index = 0;
        if (*(long *)(void *)(body_mesh + 4) > 0) {
            body_source_offset = 0;
            /* Reuse the later wheel ordinal for this body byte offset;
             * separate lifetimes restore the destination register. */
            polygon_position = 0;
            do {
                body_source_offset += 44;
                ++polygon_index;
                vertex_triplets = *(long *)(void *)body_mesh * 3;
                *(long *)(void *)(FT_GHOST_BODY_MESH_STORAGE_BASE +
                    vertex_triplets * 4 + polygon_position + 40) = 20;
                vertex_triplets = *(long *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(long *)((unsigned char *)((unsigned long)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 44) =
                    *(long *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset);
                vertex_triplets = *(long *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(long *)((unsigned char *)((unsigned long)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 48) =
                    *(long *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset + 4);
                vertex_triplets = *(long *)(void *)body_mesh * 3;
                vertex_byte_offset = vertex_triplets * 4;
                *(long *)((unsigned char *)((unsigned long)FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset) + polygon_position + 52) =
                    *(long *)(FT_GHOST_BODY_MESH_STORAGE_BASE + vertex_byte_offset + body_source_offset + 8);
                vertex_triplets = *(long *)(void *)body_mesh * 3;
                *(long *)(void *)(FT_GHOST_BODY_MESH_STORAGE_BASE +
                    vertex_triplets * 4 + polygon_position + 56) = 1;
                polygon_position += 20;
            } while (polygon_index < *(long *)(void *)(body_mesh + 4));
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
                *(long *)(void *)body_mesh * 3 +
                *(long *)(void *)(body_mesh + 4) * 11 + 2;
            if (body_mesh_value_count > 520) {
                ft_diag_debug_log("TO LITTLE WHEEL MSH MEMORY!!\n");
                exit(1);
            }

            CopyGhostMeshValues((long *)body_mesh,
                (long *)(FT_GHOST_WHEEL_MESH_COPY_BASE + frame_offset));

            polygon_index = 0;
            if (*(long *)(void *)body_mesh > 0) {
                ghost_body_cursor = (long *)(void *)(FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                    frame_offset + 40);
                /* The original captures both wheel offsets before any vertex write. */
                wheel_x_offset = ((long *)(void *)g_FtObservedAbsoluteData_005533B0)
                    [track_index + g_ghost_playback_car_index * 4];
                wheel_z_offset = ((long *)(void *)g_FtObservedAbsoluteData_00553300)
                    [track_index + g_ghost_playback_car_index * 4];
                do {
                    wheel_vertex_value = *ghost_body_cursor;
                    ghost_body_cursor += 3;
                    wheel_vertex_value += wheel_x_offset;
                    ++polygon_index;
                    ghost_body_cursor[-3] = wheel_vertex_value;
                    ghost_body_cursor[-1] += wheel_z_offset;
                } while (*(long *)(void *)body_mesh > polygon_index);
            }

            polygon_position = 0;
            if (*(long *)(void *)(body_mesh + 4) > 0) {
                source_polygon_offset = 0;
                polygon_offset = frame_offset;
                do {
                    vertex_triplets = *(long *)(void *)body_mesh * 3;
                    polygon_offset += 20;
                    *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_triplets * 4 + polygon_offset + 20) = 20;
                    vertex_triplets = *(long *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 24) =
                        *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 44);
                    vertex_triplets = *(long *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 28) =
                        *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 48);
                    vertex_triplets = *(long *)(void *)body_mesh * 3;
                    vertex_byte_offset = vertex_triplets * 4;
                    *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_byte_offset + polygon_offset + 32) =
                        *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                            frame_offset + vertex_byte_offset + source_polygon_offset + 52);
                    vertex_triplets = *(long *)(void *)body_mesh * 3;
                    *(long *)(void *)((unsigned char *)FT_GHOST_WHEEL_MESH_STORAGE_BASE +
                        vertex_triplets * 4 + polygon_offset + 36) = 1;
                    source_polygon_offset += 44;
                    ++polygon_position;
                } while (*(long *)(void *)(body_mesh + 4) > polygon_position);
            }

            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 36) =
                (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base);
            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 40) =
                (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 8);
            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 44) =
                (long)FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 16);
            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 48) =
                (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 264) *
                    572.957795130822);
            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 52) =
                (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 248) *
                    572.957795130822);
            *(long *)(void *)((unsigned char *)(uintptr_t)g_ghost_object_transforms +
                    transform_offset + 56) =
                (long)(FT_DOUBLE_IN((unsigned char *)(uintptr_t)g_car_state_base + 272) *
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
#define FT_SESSION_TRACKED_ALLOCATION g_FtSessionTrackedAllocationByOffset525E94
#define FT_LFT_FONT_528624 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x44))
#define FT_LFT_FONT_52863C (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x5c))
#define FT_LFT_FONT_528648 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x68))
#define FT_LFT_FONT_528628 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x48))
#define FT_LFT_FONT_528640 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x60))
#define FT_LFT_FONT_52864C (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x6c))
#define FT_LFT_FONT_52862C (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x4c))
#define FT_LFT_FONT_528644 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x64))
#define FT_LFT_FONT_528650 (*(long *)(g_FtObservedAbsoluteData_005285E0 + 0x70))
#define FT_FUN_WIN_BTZ_BUFFER ((void *)&g_settings_race)
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C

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
    ReleaseRendererSessionResourcesByOffset420980();
    ft_track_release_five_global_work_allocations();
    ft_scene_shutdown_world_memory_pools();
    ft_audio_shutdown_sound_system();
    ft_app_save_fun_win_btz_state();

    ft_platform_release_tracked_allocation(0, FT_SESSION_TRACKED_ALLOCATION);
    ft_render_release_lft_font(FT_LFT_FONT_528624);
    ft_render_release_lft_font(FT_LFT_FONT_52863C);
    ft_render_release_lft_font(FT_LFT_FONT_528648);
    ft_render_release_lft_font(FT_LFT_FONT_528628);
    ft_render_release_lft_font(FT_LFT_FONT_528640);
    ft_render_release_lft_font(FT_LFT_FONT_52864C);
    ft_render_release_lft_font(FT_LFT_FONT_52862C);
    ft_render_release_lft_font(FT_LFT_FONT_528644);
    ft_render_release_lft_font(FT_LFT_FONT_528650);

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

// FUNCTION: FUNWIN 0x00420980
/*
 * Unregisters the renderer resources held by the race/session resource tables.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ReleaseRendererSessionResourcesByOffset420980(void)
{
    FtAddress32 *cursor;
    long outer_count;
    long inner_count;
    /* Keep the matrix cursor separate: MSVC 4.2 assigns EBX here. */
    FtAddress32 *matrix_cursor;

    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD(g_FtObservedAbsoluteData_005285E0, 0));
    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD(g_FtObservedAbsoluteData_005285E0, 1));
    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD(g_FtObservedAbsoluteData_005285E0, 2));
    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD(g_FtObservedAbsoluteData_005285E0, 3));

    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD(g_FtObservedAbsoluteData_005285E0, 4));
    cursor = ((FtAddress32 *)(void *)&g_FtObservedAbsoluteData_005285E0[20]);
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 56)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 56));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 68)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 116));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 132)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 132));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 196)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 276));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 300)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 300));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 348)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 348));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 388)));

    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 388));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 436)));

    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD((g_FtObservedAbsoluteData_005285E0 + 524), 0));
    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD((g_FtObservedAbsoluteData_005285E0 + 524), 1));
    ft_render_manage_software_resource_handle(0, FT_SESSION_DWORD((g_FtObservedAbsoluteData_005285E0 + 524), 2));

    ft_render_manage_software_resource_handle(0, *((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 436)));
    cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 440));
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 452)));

    ft_render_manage_software_resource_handle(0, (*(FtAddress32 *)(g_FtObservedAbsoluteData_005285E0 + 0x208)));
    matrix_cursor = ((FtAddress32 *)(void *)(g_FtObservedAbsoluteData_005285E0 + 472));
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
#undef FT_TRACK_RECORD_VALUE_004BA9EC
#undef FT_TRACK_RECORD_VALUE_004BAA30
#undef FT_UNKNOWN_00525E2C
#undef FT_UNKNOWN_005285D0
#undef FT_RACE_DOUBLE_LO_0054F948
#undef FT_RACE_DOUBLE_HI_0054F94C
#undef FT_RACE_FLAG_0054F978
#undef FT_RACE_STATE_0054F988
#undef FT_RACE_DOUBLE_LO_0054F9A0
#undef FT_RACE_DOUBLE_HI_0054F9A4
#undef FT_RACE_VALUE_0054F9D0
#undef FT_RACE_VALUE_00553070
#undef FT_RACE_VALUE_005531B8
#undef FT_RACE_VALUE_005531C0
#undef FT_RACE_VALUE_005531C4
#undef FT_RACE_VALUE_00563BD0
#undef FT_RACE_VALUE_00563BD4
#undef FT_RACE_VALUE_00563C38
#undef FT_RACE_VALUE_00563C64
#undef FT_RACE_VALUE_00563CE0
#undef FT_RACE_VALUE_00563D44
#undef FT_RACE_VALUE_00563D48
#undef FT_RACE_VALUE_00563D4C
#undef FT_RACE_VALUE_00563E08
#undef FT_RACE_VALUE_00563E0C
#undef FT_RACE_VALUE_005A20E0
#undef FT_NETWORK_OR_GRID_FLAG_005C2263
#undef FT_RACE_VALUE_00552F4C
#undef FT_RACE_VALUE_00552F58
#undef FT_RACE_VALUE_00552F68
#undef FT_RACE_VALUE_00552F6C
#undef FT_RACE_TABLE_00553010
#undef FT_RACE_LIMIT_TABLE_005A2098
#undef FT_LEVEL_MESH_DATA
#undef FT_PLACEMENT_MESH_RECORD_TABLE
#undef FT_WORD_IN
#undef FT_BYTE_AT
#undef FT_QWORD_AT
#undef FT_SOUND_CONFIG_VALUE_005530D0
#undef FT_SOUND_CONFIG_VALUE_005530D4
#undef FT_SOUND_CONFIG_VALUE_005530D8
#undef FT_UNKNOWN_VALUE_00527F20
#undef FT_UNKNOWN_VALUE_0054F958
#undef FT_RACE_MODE_VALUE_00553068
#undef FT_AUDIO_HANDLE_0058C8A8
#undef FT_AUDIO_SCALE_0058A438
#undef FT_SOUND_REQUEST_BLOCK
#undef FT_PARTICIPANT_TABLE_BYTES
#undef FT_CAR_RECORD_STRIDE
#undef FT_CAR_NAME_STRIDE
#undef FT_ENGINE_SAMPLE_BYTES
#undef FT_ENGINE_SAMPLE_BLOCK_A
#undef FT_ENGINE_SAMPLE_BLOCK_B
#undef FT_ENGINE_SAMPLE_BLOCK_C
#undef FT_ENGINE_SAMPLE_BLOCK_D
#undef FT_ENGINE_SOUND_HANDLE_A
#undef FT_ENGINE_SOUND_HANDLE_B
#undef FT_SOUND_HANDLE_FIELD_A
#undef FT_SOUND_HANDLE_FIELD_B
#undef FT_BYTE_BAND_LOOKUP_BASE
#undef FT_BYTE_BAND_LOOKUP_ARENA_INDEX
#undef FT_LONG_IN
#undef FT_DOUBLE_IN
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
#undef FT_LFT_FONT_528624
#undef FT_LFT_FONT_52863C
#undef FT_LFT_FONT_528648
#undef FT_LFT_FONT_528628
#undef FT_LFT_FONT_528640
#undef FT_LFT_FONT_52864C
#undef FT_LFT_FONT_52862C
#undef FT_LFT_FONT_528644
#undef FT_LFT_FONT_528650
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
extern char g_FtString00494A50[11][9];

/* Not referenced by the code; kept next to the car names. */
/* Defined by game_lifecycle_graphics.c (0x00494AB4). */
extern char *g_FtString00494AB4;



// GLOBAL: FUNWIN 0x0049916C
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
#define FT_RACE_MODE g_FtRaceModeByOffset552F10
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

// GLOBAL: FUNWIN 0x0054F948
uint8_t g_FtObservedAbsoluteData_0054F948[8];

/* Origine : 0x0054F960 g_FtShutdownRendererHandles. */
uint32_t g_app_shutdown_renderer_handles[4];

/* Origine : 0x00552D84 g_FtAdditionalShutdownRendererHandle. */
uint32_t g_app_additional_shutdown_renderer_handle;

/* Defined by game_lifecycle_graphics.c (0x00494964). */
extern int32_t g_app_current_frame_rate;

/* Origine : 0x0058C8A0 g_FtPreviousScaledFrameClock. */
double g_app_previous_scaled_frame_clock;

// GLOBAL: FUNWIN 0x005530D0
uint8_t g_FtObservedAbsoluteData_005530D0[10];

/* Origine : 0x005530E0 g_FtRaceFrameCounter. */
int32_t g_race_frame_counter;

// GLOBAL: FUNWIN 0x005531B8
uint8_t g_FtObservedAbsoluteData_005531B8[4];

/* Origine : 0x005532C8 g_FtRaceTimingState. */
int32_t g_race_timing_state;

/* Origine : 0x00563C60 g_FtSimulationThresholdReached. */
int32_t g_app_simulation_threshold_reached;

/* Defined by game_lifecycle_graphics.c (0x00494970). */
extern int32_t g_game_paused;

// GLOBAL: FUNWIN 0x00525E98
uint8_t g_FtOpaqueZeroFillRegion_00525E98[8328];

/* Origine : 0x00553470 g_FtGraphicsBackendConfigBlock. */
uint8_t g_graphics_backend_config_block[768];

// GLOBAL: FUNWIN 0x00525e94
FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;

// GLOBAL: FUNWIN 0x005285C4
uint8_t g_FtObservedAbsoluteData_005285C4[16];

// GLOBAL: FUNWIN 0x005285E0
uint8_t g_FtObservedAbsoluteData_005285E0[536];











/* Origine : 0x005C2170 g_FtFunWinBtzBuffer. */
FtSettings g_settings_race;


/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
