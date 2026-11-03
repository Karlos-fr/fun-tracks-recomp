/**
 * @file session_asset_loading.c
 * @brief Chargement des données de la course : placements, maillages, textures, polices et images de
 * l'interface (0x00419A80-0x0041B344).
 */
#include <string.h>
#include "game/io/le_reader.h"
#include "game/application/session_asset_loading.h"
#include "game/application/race_load_profile.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "render/software/lft_font.h"
#include "game/application/fatal_error.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/application_diagnostics.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session.h"
#include "game/application/track_asset_names.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/renderer/tfx_atlases.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/update_car_track_interaction.h"

/*
 * Placement, mesh, texture, font, and UI picture asset loading.
 *
 * Probable original compilation unit: 0x00419A80-0x0041B060
 * Compiler profile: MSVC 4.2 /O2
 */


/* Source: src/application/placement_data_loading.c */




#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CAR_PLACEMENT_FILE_NAME "CARS\\CARS.PLC"
#define FT_LEVEL_PLACEMENT_PATH_FORMAT "LEVELS\\%s%s.PLC"
#define FT_LEVEL_PLACEMENT_DATA g_sim_level_placements
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_CAR_PLACEMENT_DATA g_car_placement_data
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

/* Origine : 0x00419A80 LoadPlacementData. */
/** Charge les placements des voitures et du circuit (fichiers .PLC). */
void ft_app_load_placement_data(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    uint32_t file_size;
    void *allocation;

    sprintf(
        file_name,
        FT_LEVEL_PLACEMENT_PATH_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (uint32_t)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_LEVEL_PLACEMENT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_LEVEL_PLACEMENT_DATA;
    }
    FT_LEVEL_PLACEMENT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    ft_le_decode_words(allocation, file_size);
    (void)ft_fs_close(file_handle);

    sprintf(file_name, FT_CAR_PLACEMENT_FILE_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (uint32_t)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_CAR_PLACEMENT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_CAR_PLACEMENT_DATA;
    }
    FT_CAR_PLACEMENT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    ft_le_decode_words(allocation, file_size);
    (void)ft_fs_close(file_handle);
}


/* Source: src/application/mesh_data_loading.c */




#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_CAR_ASSET_DIRECTORY_NAME g_car_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CAR_MESH_PATH_FORMAT "%sCARS.MSH"
#define FT_LEVEL_MESH_PATH_FORMAT "LEVELS\\%s%s.MSH"
#define FT_LEVEL_MESH_DATA g_level_mesh_data
#define FT_CAR_MESH_DATA g_car_mesh_data
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

/* Origine : 0x00419BC0 LoadMeshData. */
/** Charge les maillages des voitures et du circuit (fichiers .MSH). */
void ft_app_load_mesh_data(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    uint32_t file_size;
    void *allocation;

    sprintf(
        file_name,
        FT_LEVEL_MESH_PATH_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (uint32_t)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_LEVEL_MESH_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_LEVEL_MESH_DATA;
    }
    FT_LEVEL_MESH_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    ft_le_decode_words(allocation, file_size);
    (void)ft_fs_close(file_handle);
    /* Recomp : maillages du circuit, lus par le moteur 3D jusqu'à la libération de la course ; le jeu
     * en réécrit en course (eau animée) : zone dynamique. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, allocation, file_size, ft_race_load_profile()->resource_owner, 1);

    sprintf(file_name, FT_CAR_MESH_PATH_FORMAT, FT_CAR_ASSET_DIRECTORY_NAME);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (uint32_t)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_CAR_MESH_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_CAR_MESH_DATA;
    }
    FT_CAR_MESH_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    ft_le_decode_words(allocation, file_size);
    (void)ft_fs_close(file_handle);
    /* Recomp : maillages des voitures, lus par le moteur 3D jusqu'à la libération de la course ; le
     * jeu en réécrit selon l'état des voitures : zone dynamique. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, allocation, file_size, ft_race_load_profile()->resource_owner, 1);
}


/* Source: src/application/texture_data_loading.c */





#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_CAR_TEXTURE_DIRECTORY g_car_asset_directory_name
#define FT_GENERAL_LIGHT_NAME g_app_light_sprite_name
#define FT_GENERAL_SMOKE_NAME g_app_smoke_sprite_name
#define FT_GENERAL_DARKSMOK_NAME g_app_dark_smoke_sprite_name
#define FT_GENERAL_BOOM_NAME g_app_explosion_sprite_name
#define FT_GENERAL_EXSMOKE_NAME g_app_explosion_smoke_sprite_name
#define FT_GENERAL_DIVSPR_NAME g_app_misc_sprite_name
#define FT_GENERAL_TEXTURE_DIRECTORY g_app_general_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_CARS_TEXTURE_JOINED_FORMAT "%sCARS.TEX"
#define FT_TEXTURE_EXTENSION ".TEX" /* literal of this unit, 0x00498BB8 */
#define FT_CARS_TEXTURE_SEPARATED_FORMAT "%s\\CARS.TEX"
#define FT_LEVEL_TEXTURE_FORMAT "LEVELS\\%s%s.TEX"
#define FT_TRACK_REGION_NAME g_track_region_name
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_TRACK_DIRECTORY_PREFIX g_track_directory_prefix

#define FT_ALIGNED_TEX_SIZE(size_value) \
    (((uint32_t)(size_value) + (FT_TEXTURE_ALIGNMENT_BYTES - 1)) & \
     ~(uint32_t)(FT_TEXTURE_ALIGNMENT_BYTES - 1))

#define FT_TEXTURE_LEVEL_BASE g_race_level_texture_addresses[0]
#define FT_VOLATILE_TEXTURE_LEVEL_BASE g_race_level_texture_addresses[0]
#define FT_TEXTURE_CARS_BASE g_race_level_texture_addresses[1]
#define FT_TEXTURE_DIVSPR_BASE g_race_level_texture_addresses[2]
#define FT_TEXTURE_LIGHT_BASE g_race_level_texture_addresses[3]
#define FT_TEXTURE_SMOKE_BASE g_race_level_texture_addresses[4]
#define FT_TEXTURE_DARKSMOK_BASE g_race_level_texture_addresses[5]
#define FT_TEXTURE_BOOM_BASE g_race_level_texture_addresses[6]
#define FT_TEXTURE_EXSMOKE_BASE g_race_level_texture_addresses[7]
#define FT_TEXTURE_END_BASE g_race_level_texture_addresses[8]
#define FT_LEVEL_TEXTURE_ALIGNED_SIZE (*(uint32_t *)&g_race_level_texture_size)

/* Origine : 0x00419D00 LoadTextureData. */
/** Charge les textures du circuit, des voitures et les textures communes dans une
 *  seule allocation alignée, puis range l'adresse de chaque paquet. */
void ft_app_load_texture_data(void)
{
    FtTextureLoadWorkspace workspace;
    FtFsFile *texture_file;
    uint32_t light_texture_size;
    uint32_t total_texture_size;
    uint8_t *allocation_base;
    uint8_t *aligned_allocation_base;
    /* Décalage de chaque paquet dans l'allocation (indices de g_race_level_texture_addresses). */
    uint32_t texture_offsets[9];
    int32_t texture_index;

    sprintf(
        workspace.texture_path,
        FT_LEVEL_TEXTURE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    total_texture_size = FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.level_texture_size = total_texture_size;
    FT_LEVEL_TEXTURE_ALIGNED_SIZE = total_texture_size;
    ft_fs_close(texture_file);

    sprintf(workspace.texture_path, FT_CARS_TEXTURE_SEPARATED_FORMAT, FT_CAR_TEXTURE_DIRECTORY);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[1] = total_texture_size; /* FT_TEXTURE_CARS_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.cars_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_LIGHT_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[3] = total_texture_size; /* FT_TEXTURE_LIGHT_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    light_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_SMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[4] = total_texture_size; /* FT_TEXTURE_SMOKE_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.smoke_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DARKSMOK_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[5] = total_texture_size; /* FT_TEXTURE_DARKSMOK_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.darksmok_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_BOOM_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[6] = total_texture_size; /* FT_TEXTURE_BOOM_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.boom_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_EXSMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[7] = total_texture_size; /* FT_TEXTURE_EXSMOKE_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.exsmoke_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DIVSPR_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    texture_offsets[2] = total_texture_size; /* FT_TEXTURE_DIVSPR_BASE */
    total_texture_size += FT_ALIGNED_TEX_SIZE(ft_fs_get_size(texture_file));
    workspace.divspr_texture_size = ft_fs_get_size(texture_file);
    ft_fs_close(texture_file);

    texture_offsets[8] = total_texture_size; /* FT_TEXTURE_END_BASE */
    total_texture_size += FT_TEXTURE_ALIGNMENT_BYTES;
    allocation_base = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        total_texture_size + (FT_TEXTURE_ALIGNMENT_BYTES - 1));
    FT_TEXTURE_LEVEL_BASE = allocation_base;
    allocation_base = FT_VOLATILE_TEXTURE_LEVEL_BASE;
    FT_ARENA_ALLOCATED_BYTE_COUNT += total_texture_size +
                                     (FT_TEXTURE_ALIGNMENT_BYTES - 1);
    if (allocation_base == 0) {
        ft_app_fatal_out_of_memory();
    }

    aligned_allocation_base = ft_align_address(FT_TEXTURE_LEVEL_BASE, FT_TEXTURE_ALIGNMENT_BYTES);
    FT_VOLATILE_TEXTURE_LEVEL_BASE = aligned_allocation_base;
    for (texture_index = 1; texture_index <= 8; ++texture_index) {
        g_race_level_texture_addresses[texture_index] = aligned_allocation_base + texture_offsets[texture_index];
    }
    /* Recomp : pages de texture du circuit, des voitures et des effets, d'un seul bloc aligné. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_TEXTURE_PAGES, aligned_allocation_base, total_texture_size,
                               ft_race_load_profile()->resource_owner, 0);

    sprintf(
        workspace.texture_path,
        FT_LEVEL_TEXTURE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_LEVEL_BASE, workspace.level_texture_size);
    ft_fs_close(texture_file);
    /* Recomp : pages de chaque fichier de textures, pour le pack de textures (docs/TEXTURE_PACKS_PLAN.md). */
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_LEVEL_BASE, (size_t)workspace.level_texture_size);
    /* Recomp (docs/3DFX_PLAN.md) : cases redessinées de l'édition 3dfx, avec le réglage DÉCOR. */
    ft_tfx_apply_track_supplement(workspace.texture_path, FT_TEXTURE_LEVEL_BASE, workspace.level_texture_size);

    sprintf(workspace.texture_path, FT_CARS_TEXTURE_JOINED_FORMAT, FT_CAR_TEXTURE_DIRECTORY);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_CARS_BASE, workspace.cars_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_CARS_BASE, (size_t)workspace.cars_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_LIGHT_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_LIGHT_BASE, light_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_LIGHT_BASE, (size_t)light_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_SMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_SMOKE_BASE, workspace.smoke_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_SMOKE_BASE, (size_t)workspace.smoke_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DARKSMOK_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_DARKSMOK_BASE, workspace.darksmok_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_DARKSMOK_BASE, (size_t)workspace.darksmok_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_BOOM_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_BOOM_BASE, workspace.boom_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_BOOM_BASE, (size_t)workspace.boom_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_EXSMOKE_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_EXSMOKE_BASE, workspace.exsmoke_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_EXSMOKE_BASE, (size_t)workspace.exsmoke_texture_size);

    strcpy(workspace.texture_path, FT_GENERAL_TEXTURE_DIRECTORY);
    strcpy(workspace.texture_name, FT_GENERAL_DIVSPR_NAME);
    strcat(workspace.texture_path, workspace.texture_name);
    strcat(workspace.texture_path, FT_TEXTURE_EXTENSION);
    texture_file = ft_fs_open_read(workspace.texture_path);
    if (texture_file == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, workspace.texture_path);
        exit(1);
    }
    ft_fs_read(texture_file, (void *)FT_TEXTURE_DIVSPR_BASE, workspace.divspr_texture_size);
    ft_fs_close(texture_file);
    ft_render_texture_pack_note_file(workspace.texture_path, (const void *)FT_TEXTURE_DIVSPR_BASE, (size_t)workspace.divspr_texture_size);
    /* Recomp (docs/3DFX_PLAN.md) : atlas d'effets de l'édition 3dfx, avec le réglage EFFETS. */
    ft_tfx_apply_effect_atlases(FT_GENERAL_TEXTURE_DIRECTORY, g_race_level_texture_addresses);
}







#define FT_ARENA_ALLOCATED_BYTE_COUNT g_game_arena_allocated_byte_count
#define FT_FONT_DIRECTORY g_font_asset_directory_name
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_SPEED_H_FONT_PATH "%s\\speed_h.lft"
#define FT_POS_H_FONT_PATH "%s\\pos_h.lft"
#define FT_YELLOW_H_FONT_PATH "%s\\yellow_h.lft"
#define FT_SPEED_FONT_PATH "%s\\speed.lft"
#define FT_POS_FONT_PATH "%s\\pos.lft"
#define FT_YELLOW_FONT_PATH "%s\\yellow.lft"
#define FT_SPEED_S_FONT_PATH "%s\\speed_s.lft"
#define FT_POS_S_FONT_PATH "%s\\pos_s.lft"
#define FT_FONT_HANDLE_ERROR "Cannot get a font handle\n"
#define FT_YELLOW_S_FONT_PATH "%s\\yellow_s.lft"
#define FT_IGNITION_FONT_PATH "%s\\IGNITION.FNT"
#define FT_IGNITION_FONT_DATA g_sim_ignition_bitmap_font_data
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

#define FT_LOAD_FONT(destination, path_format) \
    do { \
        sprintf(file_name, (path_format), FT_FONT_DIRECTORY); \
        (destination) = ft_render_load_lft_font(file_name, 0); \
        if ((destination) == -1) { \
            ft_diag_debug_log(FT_FONT_HANDLE_ERROR); \
            exit(-1); \
        } \
    } while (0)

/* Origine : 0x0041AC30 LoadFonts. */
/** Charge les polices de la course (IGNITION.FNT...). */
void ft_app_load_fonts(void)
{
    char file_name[52];
    FtFsFile *file_handle;
    uint32_t file_size;
    void *allocation;

    sprintf(file_name, FT_IGNITION_FONT_PATH, FT_FONT_DIRECTORY);
    file_handle = ft_fs_open_read(file_name);
    if (file_handle == NULL) {
        ft_diag_debug_log(FT_FILE_READ_ERROR_FORMAT, file_name);
        exit(1);
    }
    file_size = (uint32_t)ft_fs_get_size(file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA,
        file_size);
    FT_IGNITION_FONT_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_IGNITION_FONT_DATA;
    }
    FT_IGNITION_FONT_DATA = allocation;
    (void)ft_fs_read(file_handle, (void *)allocation, file_size);
    (void)ft_fs_close(file_handle);

    FT_LOAD_FONT(g_race_font_handles.yellow[0], FT_YELLOW_S_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.position[0], FT_POS_S_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.speed[0], FT_SPEED_S_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.yellow[1], FT_YELLOW_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.position[1], FT_POS_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.speed[1], FT_SPEED_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.yellow[2], FT_YELLOW_H_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.position[2], FT_POS_H_FONT_PATH);
    FT_LOAD_FONT(g_race_font_handles.speed[2], FT_SPEED_H_FONT_PATH);
}


/* Source: src/application/ui_picture_assets_exact.c */




#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena

#define FT_S_PANGFX_FILE "s_pangfx.pic"
#define FT_S_PANGFX_ERROR "Error while trying to read S_PANGFX.PIC\n"
#define FT_N_PANGFX_FILE "n_pangfx.pic"
#define FT_N_PANGFX_ERROR "Error while trying to read N_PANGFX.PIC\n"
#define FT_H_PAN1_FILE "h_pan1.pic"
#define FT_H_PAN1_ERROR "Error while trying to read H_PAN1.PIC\n"
#define FT_H_PAN2_FILE "h_pan2.pic"
#define FT_H_PAN2_ERROR "Error while trying to read H_PAN2.PIC\n"
#define FT_S_SIGNS_FILE "s_signs.pic"
#define FT_S_SIGNS_ERROR "Error while trying to read S_SIGNS.PIC\n"
#define FT_N_SIGNS_FILE "n_signs.pic"
#define FT_N_SIGNS_ERROR "Error while trying to read N_SIGNS.PIC\n"
#define FT_H_SIGNS_FILE "h_signs.pic"
#define FT_H_SIGNS_ERROR "Error while trying to read H_SIGNS.PIC\n"
#define FT_POKAL_FILE "pokal.pic"
#define FT_POKAL_ERROR "Error while trying to read POKAL.PIC\n"

#define FT_S_PANGFX_DATA g_app_s_pan_gfx_pic_data
#define FT_N_PANGFX_DATA g_app_n_pan_gfx_pic_data
#define FT_H_PAN1_DATA g_app_h_pan1_pic_data
#define FT_H_PAN2_DATA g_app_h_pan2_pic_data
#define FT_S_SIGNS_DATA g_app_s_signs_pic_data
#define FT_N_SIGNS_DATA g_app_n_signs_pic_data
#define FT_H_SIGNS_DATA g_app_h_signs_pic_data
#define FT_POKAL_DATA g_app_pokal_pic_data

#define FT_LOAD_UI_PICTURE(file_name, error_message, destination) \
    do { \
        file_handle = ft_fs_open_read((file_name)); \
        if (file_handle == NULL) { \
            ft_diag_debug_log((error_message)); \
            exit(1); \
        } \
        file_size = (uint32_t)ft_fs_get_size(file_handle); \
        allocation = ft_platform_allocate_named_memory_arena_block( \
            (int32_t)FT_MAIN_MEMORY_ARENA, file_size); \
        (destination) = allocation; \
        FT_ARENA_ALLOCATED_BYTE_COUNT += file_size; \
        if (allocation == 0u) { \
            ft_app_fatal_out_of_memory(); \
            allocation = (destination); \
        } \
        (destination) = allocation; \
        (void)ft_fs_read(file_handle, (void *)allocation, file_size); \
        (void)ft_fs_close(file_handle); \
        ft_render_texture_pack_note_picture((file_name), (const uint8_t *)allocation + 846); \
    } while (0)

/* Origine : 0x0041AF60 LoadUiPictureAssets. */
/** Charge les images de l'interface de course : tableaux de bord, panneaux et
 *  coupe. */
void ft_app_load_ui_picture_assets(void)
{
    FtFsFile *file_handle;
    uint32_t file_size;
    void *allocation;
    uint32_t pokal_file_size;
    FtFsFile *pokal_file_handle;

    FT_LOAD_UI_PICTURE(
        FT_S_PANGFX_FILE, FT_S_PANGFX_ERROR, FT_S_PANGFX_DATA);
    FT_LOAD_UI_PICTURE(
        FT_N_PANGFX_FILE, FT_N_PANGFX_ERROR, FT_N_PANGFX_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_PAN1_FILE, FT_H_PAN1_ERROR, FT_H_PAN1_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_PAN2_FILE, FT_H_PAN2_ERROR, FT_H_PAN2_DATA);
    FT_LOAD_UI_PICTURE(
        FT_S_SIGNS_FILE, FT_S_SIGNS_ERROR, FT_S_SIGNS_DATA);
    FT_LOAD_UI_PICTURE(
        FT_N_SIGNS_FILE, FT_N_SIGNS_ERROR, FT_N_SIGNS_DATA);
    FT_LOAD_UI_PICTURE(
        FT_H_SIGNS_FILE, FT_H_SIGNS_ERROR, FT_H_SIGNS_DATA);
    pokal_file_handle = ft_fs_open_read(FT_POKAL_FILE);
    if (pokal_file_handle == NULL) {
        ft_diag_debug_log(FT_POKAL_ERROR);
        exit(1);
    }
    pokal_file_size = (uint32_t)ft_fs_get_size(pokal_file_handle);
    allocation = ft_platform_allocate_named_memory_arena_block(
        (int32_t)FT_MAIN_MEMORY_ARENA, pokal_file_size);
    FT_POKAL_DATA = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += pokal_file_size;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
        allocation = FT_POKAL_DATA;
    }
    FT_POKAL_DATA = allocation;
    (void)ft_fs_read(pokal_file_handle, (void *)allocation, pokal_file_size);
    (void)ft_fs_close(pokal_file_handle);
    /* Recomp : planches de l'interface, pour le pack de textures (docs/TEXTURE_PACKS_PLAN.md). */
    ft_render_texture_pack_note_picture(FT_POKAL_FILE, (const uint8_t *)allocation + 846);
}



/* Origine : 0x00525E60 g_FtLevelMeshData. */
uint8_t *g_level_mesh_data;

/* Origine : 0x00527F34 g_FtCarMeshData. */
uint8_t *g_car_mesh_data;

/* Origine : 0x00552FC8 g_FtCarPlacementData. */
uint8_t *g_car_placement_data;

/* Origine : 0x00563C08 g_FtSPanGfxPicData. */
uint8_t *g_app_s_pan_gfx_pic_data;

/* Origine : 0x00563C00 g_FtNPanGfxPicData. */
uint8_t *g_app_n_pan_gfx_pic_data;

/* Origine : 0x0058A430 g_FtHPan1PicData. */
uint8_t *g_app_h_pan1_pic_data;

/* Origine : 0x0058A440 g_FtHPan2PicData. */
uint8_t *g_app_h_pan2_pic_data;

/* Origine : 0x0054F990 g_FtSSignsPicData. */
uint8_t *g_app_s_signs_pic_data;

/* Origine : 0x0054F910 g_FtNSignsPicData. */
uint8_t *g_app_n_signs_pic_data;

/* Origine : 0x0054F950 g_FtHSignsPicData. */
uint8_t *g_app_h_signs_pic_data;

/* Origine : 0x0058A43C g_FtPokalPicData. */
uint8_t *g_app_pokal_pic_data;









