/**
 * @file race_session.c
 * @brief Session de course : préparation, ressources et horloge des images (0x0041F390-0x00420CF6).
 *
 * Fichier d'origine de ft_app_load_ghost_car_recording et ft_app_compute_frame_delta : aucune
 * valeur ne se répète entre leurs réserves (0x004799B0-0x004799F7) ;
 * ft_app_update_frame_and_race_timers répète 0,036 (0x004799B8 ici, 0x00479A00 là). race_session.h
 * garde les déclarations de tous les anciens fichiers de la session de course.
 */
#include "game/race/ghost_file.h"
#include "game/application/race_session.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "render/world/world_context.h"
#include "render/software/sprite_descriptor.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/application/level_mesh_processing.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/application_main_window.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/render_race_hud_status.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/renderer/byte_band_lookup.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/pause_menu_overlay.h"

/* Defined by region_rendering.c. */
#include "game/renderer/region_rendering.h"

#define FT_RESOURCE_DESCRIPTOR (*(int32_t * *)&g_race_panel_layout)


/* Première voiture : la voiture du joueur, dont le fantôme reprend la pose de départ. */
#define FT_GHOST_FIRST_CAR ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_GHOST_FRAME_BUFFER_BYTES ((unsigned char *)(uintptr_t)g_ghost_frame_buffer)
#define FT_GHOST_RECORDING_BYTES 302412
#define FT_GHOST_FRAME_BYTES 302400
#define FT_GHOST_FRAME_STRIDE 14
#define FT_GHOST_TRANSFORM_BYTES (5 * (int32_t)sizeof(FtAnimatedObjectTransform))
#define FT_GHOST_FILE_TIME_FALLBACK 3000000
#define FT_GHOST_BODY_RESOURCE_LIMIT 2000
/* Maillages des roues du fantôme (2 080 octets chacun), 8 octets après le début de leur réserve. */
#define FT_GHOST_WHEEL_MESHES (g_race_ghost_wheel_meshes + 8)

/**
 * @brief Nombre de mots d'un maillage : en-tête, sommets (3 mots) et commandes (11 mots).
 * @param mesh Maillage.
 * @return Le nombre de mots.
 */
static int32_t ghost_mesh_value_count(const FtWorldMesh *mesh)
{
    return mesh->vertex_count * 3 + mesh->command_count * 11 + 2;
}

/**
 * @brief Recopie un maillage (en-tête, sommets et commandes) vers la copie du fantôme.
 * @param mesh Maillage d'origine.
 * @param destination Copie du fantôme.
 */
static void copy_ghost_mesh_values(const FtWorldMesh *mesh, FtWorldMesh *destination)
{
    memcpy(destination, mesh, (size_t)ghost_mesh_value_count(mesh) * sizeof(int32_t));
}

/**
 * @brief Réduit sur place chaque commande du maillage (11 mots) à un triangle de 5 mots : type 20, ses trois
 *        sommets, couleur 1 (le fantôme est dessiné d'un seul ton).
 * @param mesh Maillage réduit.
 */
static void pack_ghost_mesh_triangles(FtWorldMesh *mesh)
{
    int32_t *commands = &mesh->vertices[mesh->vertex_count][0];
    int32_t index;

    for (index = 0; index < mesh->command_count; ++index) {
        const int32_t *source = commands + index * 11;
        int32_t *packed = commands + index * 5;

        packed[0] = 20;
        packed[1] = source[1];
        packed[2] = source[2];
        packed[3] = source[3];
        packed[4] = 1;
    }
}

/* Origine : 0x00420230 LoadGhostCarRecording. */
/** Charge le fantôme du circuit quand il est demandé : recopie ses images
 *  enregistrées, puis prépare les maillages de la caisse et des quatre roues. */
void ft_app_load_ghost_car_recording(void)
{
    /* Local order and independent wheel-offset advances retain closer MSVC codegen. */
    char local_frame[52];
    FtGhostFileHeader ghost_header;
    int32_t frame_offset;
    unsigned char *recording;
    const FtWorldMesh *body_mesh;
    FtWorldMesh *ghost_mesh;
    int32_t recording_arena;
    int32_t polygon_index;
    int32_t track_index;
    int32_t wheel_x_offset;
    int32_t wheel_z_offset;
    int32_t transform_offset; /* roue en cours (0 à 3) */

    recording_arena = ft_platform_create_named_memory_arena(0);
    recording = (unsigned char *)(uintptr_t)ft_platform_allocate_from_memory_arena(
        recording_arena,
        FT_GHOST_RECORDING_BYTES);

    if (g_race_game_mode != 2) {
        goto cleanup;
    }

    if (g_race_is_ghost_car_enabled == 1) {
        sprintf(local_frame, "GHOSTS\\%s.GST", g_track_level_name);
        /* Fantôme facultatif : absent tant que le circuit n'a pas de meilleur temps enregistré. */
        if (!ft_fs_exists(local_frame) || ft_file_read_exact_file_slice_at_offset(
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

    /* Fichier lu champ par champ (game/race/ghost_file.c). */
    ft_ghost_file_decode(recording, &ghost_header, 0);
    g_ghost_playback_car_index = ghost_header.car_index;
    track_index = ghost_header.track_index;
    g_race_ghost_time_cs = ghost_header.time_cs;
    sprintf(g_race_ghost_driver_name, "%s", ghost_header.driver_name);

    if (g_app_selected_track_index == track_index) {
        /* Les images, entiers de 16 bits, dans la mémoire des images du fantôme. */
        ft_ghost_file_decode(recording, &ghost_header, (int16_t *)(void *)g_ghost_frame_buffer);

        g_ghost_object_transforms = ft_platform_allocate_from_memory_arena(
            g_race_memory_arena,
            FT_GHOST_TRANSFORM_BYTES);
        g_game_arena_allocated_byte_count += FT_GHOST_TRANSFORM_BYTES;
        if (g_ghost_object_transforms == 0) {
            ft_app_fatal_out_of_memory();
        }

        g_ghost_object_transforms[0].position_x =
            (int32_t)FT_GHOST_FIRST_CAR->position_x;
        g_ghost_object_transforms[0].position_y =
            (int32_t)FT_GHOST_FIRST_CAR->position_y;
        g_ghost_object_transforms[0].position_z =
            (int32_t)FT_GHOST_FIRST_CAR->position_z;
        g_ghost_object_transforms[0].angle_x =
            (int32_t)(FT_GHOST_FIRST_CAR->roll_rad *
                572.957795130822);
        g_ghost_object_transforms[0].angle_y =
            (int32_t)(FT_GHOST_FIRST_CAR->heading_rad *
                572.957795130822);
        g_ghost_object_transforms[0].angle_z =
            (int32_t)(FT_GHOST_FIRST_CAR->pitch_rad *
                572.957795130822);

        /* Recomp : maillages de la voiture fantôme, recopiés par le jeu, lus par le moteur 3D. */
        ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_ghost_body_mesh_vertex_count,
                                   sizeof(g_ghost_body_mesh_vertex_count), FT_RENDER_OWNER_PERMANENT, 1);
        ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_race_ghost_wheel_meshes,
                                   sizeof(g_race_ghost_wheel_meshes), FT_RENDER_OWNER_PERMANENT, 1);
        body_mesh = g_car_mesh_table[g_ghost_playback_car_index];
        if (ghost_mesh_value_count(body_mesh) > FT_GHOST_BODY_RESOURCE_LIMIT) {
            ft_diag_debug_log("TO LITTLE CAR MSH MEMORY!!\n");
            exit(1);
        }
        copy_ghost_mesh_values(body_mesh, (FtWorldMesh *)(void *)g_ghost_body_mesh_vertex_count);
        pack_ghost_mesh_triangles((FtWorldMesh *)(void *)g_ghost_body_mesh_vertex_count);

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
            body_mesh = g_ghost_wheel_mesh_table_anchor[track_index + g_ghost_playback_car_index * 4];
            if (ghost_mesh_value_count(body_mesh) > 520) {
                ft_diag_debug_log("TO LITTLE WHEEL MSH MEMORY!!\n");
                exit(1);
            }
            ghost_mesh = (FtWorldMesh *)(void *)(FT_GHOST_WHEEL_MESHES + frame_offset);
            copy_ghost_mesh_values(body_mesh, ghost_mesh);

            /* Sommets de la roue décalés à sa place sur la voiture. */
            wheel_x_offset = g_race_wheel_offsets_x[track_index + g_ghost_playback_car_index * 4];
            wheel_z_offset = g_race_wheel_offsets_z[track_index + g_ghost_playback_car_index * 4];
            for (polygon_index = 0; polygon_index < body_mesh->vertex_count; ++polygon_index) {
                ghost_mesh->vertices[polygon_index][0] += wheel_x_offset;
                ghost_mesh->vertices[polygon_index][2] += wheel_z_offset;
            }
            pack_ghost_mesh_triangles(ghost_mesh);

            g_ghost_object_transforms[transform_offset + 1].position_x =
                (int32_t)FT_GHOST_FIRST_CAR->position_x;
            g_ghost_object_transforms[transform_offset + 1].position_y =
                (int32_t)FT_GHOST_FIRST_CAR->position_y;
            g_ghost_object_transforms[transform_offset + 1].position_z =
                (int32_t)FT_GHOST_FIRST_CAR->position_z;
            g_ghost_object_transforms[transform_offset + 1].angle_x =
                (int32_t)(FT_GHOST_FIRST_CAR->roll_rad *
                    572.957795130822);
            g_ghost_object_transforms[transform_offset + 1].angle_y =
                (int32_t)(FT_GHOST_FIRST_CAR->heading_rad *
                    572.957795130822);
            g_ghost_object_transforms[transform_offset + 1].angle_z =
                (int32_t)(FT_GHOST_FIRST_CAR->pitch_rad *
                    572.957795130822);

            if (ft_scene_allocate_world_spatial_object(
                    &g_ghost_object_transforms[transform_offset + 1],
                    (void *)(FT_GHOST_WHEEL_MESHES + frame_offset),
                    1,
                    200,
                    0,
                    -1,
                    0) != 0) {
                ft_diag_debug_log("Error while creating ghost wheel\n");
                exit(1);
            }

            ++transform_offset;
            frame_offset += 2080;
            ++track_index;
        }

    } else {
        g_ghost_recording_buffer_full = 1;
    }

cleanup:
    ft_platform_release_named_memory_arena(recording_arena);
}
#define FT_FRAME_BUFFER_BYTE_COUNT 480000
#define FT_SESSION_TRACKED_ALLOCATION g_race_source_picture_buffer
#define FT_FUN_WIN_BTZ_FILE_NAME "fun_win.btz"
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

/* Origine : 0x00420860 ReloadSessionResources. */
/** Recharge la palette et efface l'image au retour en course. */
void ft_app_reload_session_resources(void)
{
    int32_t byte_index;

    ft_render_upload_graphics_palette(g_graphics_backend_config_block);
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

    /* Recomp : l'image de l'écran de chargement quitte le pack de textures avec sa mémoire. */
    if (FT_SESSION_TRACKED_ALLOCATION != 0) {
        ft_render_texture_pack_forget_image((const uint8_t *)FT_SESSION_TRACKED_ALLOCATION + 846);
    }
    ft_platform_release_tracked_allocation(0, FT_SESSION_TRACKED_ALLOCATION);
    ft_render_release_lft_font(g_race_font_handles.yellow[0]);
    ft_render_release_lft_font(g_race_font_handles.position[0]);
    ft_render_release_lft_font(g_race_font_handles.speed[0]);
    ft_render_release_lft_font(g_race_font_handles.yellow[1]);
    ft_render_release_lft_font(g_race_font_handles.position[1]);
    ft_render_release_lft_font(g_race_font_handles.speed[1]);
    ft_render_release_lft_font(g_race_font_handles.yellow[2]);
    ft_render_release_lft_font(g_race_font_handles.position[2]);
    ft_render_release_lft_font(g_race_font_handles.speed[2]);

    ft_app_release_session_resource_collection();
    ft_file_write_settings(FT_FUN_WIN_BTZ_FILE_NAME, &g_settings_race);
    for (byte_index = 0;
         byte_index < FT_FRAME_BUFFER_BYTE_COUNT;
         ++byte_index) {
        ((char *)(uintptr_t)g_frame_buffer)[byte_index] = 0;
    }
    ft_gfx_present_frame();
    /* Recomp : le rendu oublie les zones de la course avant que son arène ne soit rendue. */
    ft_render_resource_release_owner(FT_RENDER_OWNER_RACE);
    ft_platform_release_named_memory_arena(FT_MAIN_MEMORY_ARENA);
    /* Recomp : le monde de la course est libéré ; ses globales ne désignent plus sa mémoire. */
    ft_world_context_clear();
    /* Recomp : plus de voitures en mémoire ; rien ne doit lire celles de la course, libérées avec
     * son arène (le relevé du harnais les lisait au retour dans les menus). */
    g_car_state_base = 0;
    g_sim_active_car_count = 0;
}

/* Origine : 0x00420980 ReleaseRendererSessionResourcesByOffset420980. */
/** Libère les ressources du moteur de rendu tenues par la course. */
void ft_app_release_renderer_session_resources(void)
{
    FtSoftwareRendererResourceHandle **cursor;
    int32_t outer_count;
    int32_t inner_count;
    /* Keep the matrix cursor separate: MSVC 4.2 assigns EBX here. */
    FtSoftwareRendererResourceHandle **matrix_cursor;

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(0)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(1)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(2)]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(3)]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(4)]);
    cursor = &g_race_resource_handles[5];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[14]);

    cursor = &g_race_resource_handles[14];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[17]);

    cursor = &g_race_resource_handles[29];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[33]);

    cursor = &g_race_resource_handles[33];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[49]);

    cursor = &g_race_resource_handles[69];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[75]);

    cursor = &g_race_resource_handles[75];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[87]);

    cursor = &g_race_resource_handles[87];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[97]);

    cursor = &g_race_resource_handles[97];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[109]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(0) + 131]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(1) + 131]);
    ft_render_manage_software_resource_handle(0, g_race_resource_handles[(2) + 131]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[109]);
    cursor = &g_race_resource_handles[110];
    do {
        ft_render_manage_software_resource_handle(0, *cursor);
        ++cursor;
    } while (cursor < &g_race_resource_handles[113]);

    ft_render_manage_software_resource_handle(0, g_race_resource_handles[130]);
    matrix_cursor = &g_race_resource_handles[118];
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
#undef FT_GHOST_WHEEL_MESHES
#undef FT_FRAME_BUFFER_BYTE_COUNT
#undef FT_SESSION_TRACKED_ALLOCATION
#undef FT_FUN_WIN_BTZ_FILE_NAME
#undef FT_MAIN_MEMORY_ARENA
#define FT_FRAME_RATE_SAMPLE_TOTAL g_frame_rate_sample_total
#define FT_FRAME_RATE_SAMPLE_COUNT g_frame_rate_sample_count
#define FT_SHUTDOWN_RENDERER_HANDLES g_app_shutdown_renderer_handles
#define FT_ADDITIONAL_SHUTDOWN_RENDERER_HANDLE \
    g_app_additional_shutdown_renderer_handle

/* Car model names, indexed by the participant model number (9 bytes each). */



/* Origine : 0x0049916C ft_app_shutdown_game_core. */
/* A literal retains MSVC 4.2's 4-byte string alignment; a named array emits8. */
#define FT_NORMAL_SHUTDOWN_FORMAT "Funtracks has been shutdown normaly. Average framerate:%d\n"

/* Origine : 0x00420B60 ShutdownGameCore. */
/** Arrête le cœur du jeu : CD audio, manettes, fond des menus, ressources et
 *  arène mémoire. */
void ft_app_shutdown_game_core(void)
{
    FtSoftwareRendererResourceHandle **handle;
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
/**
 * @brief Temps écoulé depuis l'image précédente, en unités de jeu (millisecondes × 0,036)
 *        (voir race_session.h).
 */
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



/* Origine : 0x0054F948 g_FtObservedAbsoluteData_0054F948. */
double g_race_car_update_accumulator;

/* Origine : 0x0054F960 g_FtShutdownRendererHandles. */
FtSoftwareRendererResourceHandle *g_app_shutdown_renderer_handles[4];

/* Origine : 0x00552D84 g_FtAdditionalShutdownRendererHandle. */
FtSoftwareRendererResourceHandle *g_app_additional_shutdown_renderer_handle;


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


/* Origine : 0x00525E98 g_FtOpaqueZeroFillRegion_00525E98. */
/** Maillages des quatre roues du fantôme (2 080 octets chacun, à partir de l'octet 8). Bizarrerie
 *  d'origine : le code les adresse depuis 32 octets avant chaque maillage, donc avant le début du
 *  tableau pour le premier. */
uint8_t g_race_ghost_wheel_meshes[8328];

/* Origine : 0x00553470 g_FtGraphicsBackendConfigBlock. */
uint8_t g_graphics_backend_config_block[768];

/* Origine : 0x00525E94 g_FtSessionTrackedAllocationByOffset525E94. */
/** Image source suivie par la session de course (libérée avec elle). */
uint8_t *g_race_source_picture_buffer;

/* Origine : 0x005285C4 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_split_view_width;
/* Origine : 0x005285C8 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_is_prompt_active;
/* Origine : 0x005285CC g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_panel_resource_pitch;
/* Origine : 0x005285D0 g_FtObservedAbsoluteData_005285C4. */
int32_t g_race_is_lightning_flash;

/* Origine : 0x005285E0 g_FtObservedAbsoluteData_005285E0. */
FtSoftwareRendererResourceHandle *g_race_resource_handles[134];

/* Recomp (étape 8.3) : polices des cases 17 à 28 de g_race_resource_handles. */
FtRaceFontHandles g_race_font_handles;











/* Origine : 0x005C2170 g_FtFunWinBtzBuffer. */
FtSettings g_settings_race;


