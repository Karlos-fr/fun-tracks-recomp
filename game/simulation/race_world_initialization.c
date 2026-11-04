/**
 * @file race_world_initialization.c
 * @brief Création du monde de la course : composantes des placements, table de mélange des
 * couleurs, objets du décor et des voitures.
 *
 * Origine : FUN_WIN.EXE 0x0041B350-0x0041F38D (frontière du fichier d'origine non prouvée).
 */
#include "game/simulation/race_world_initialization.h"
#include "game/world/world.h"
#include "game/data/global_data_links.h"
#include "game/world/track_geometry_loading.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_render_configuration.h"
#include "game/simulation/race_timing_reset.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/application/race_load_profile.h"
#include "render/ft_render_resources.h"
#include "render/ft_render_scene.h"

#include <SDL3/SDL.h>

/* Nombre d'objets de placement 354 (reflets du soleil) comptés par ft_sim_create_world_objects.
 * Origine : 0x0054F9B8 g_FtObservedAbsoluteData_0054F9B8. */
int32_t g_sim_lens_flare_count;

/* Origine : 0x00552E40 g_FtWorldObjectComponentTable. */
FtWorldObjectComponents *g_world_object_component_table;

/* Position de départ de la première voiture (x, y, z arrondis), écrite par
 * ft_sim_initialize_race_cars_and_wheels ; aucun lecteur dans l'original.
 * Origine : 0x005530BC g_FtObservedAbsoluteData_005530BC. */
int32_t g_sim_first_car_start_position[3];

/* Objets spatiaux des reflets du soleil (32 octets chacun), dans l'arène de course.
 * Origine : 0x00553460 g_FtObservedAbsoluteData_00553460. */
FtAnimatedObjectTransform *g_sim_lens_flare_objects;

/* Mis à zéro à la fin de ft_sim_create_world_objects ; aucun lecteur dans l'original.
 * Origine : 0x00563DA0 g_FtObservedAbsoluteData_00563DA0. */
int32_t g_sim_unread_world_reset_word;

/* Sprites des noms des voitures, un par voiture (8 au plus).
 * Origine : 0x005C2710 g_FtObservedAbsoluteData_005C2710. */
FtSimCarNameSprite g_sim_car_name_sprites[8];


/* Origine : 0x0041B350 PrepareWorldObjectComponentsByOffset41B350. */
/*
 * Sépare le mot de genre de chaque objet de placement : les bits 12 à 15, 16 à 23 et 24 à 31
 * vont dans g_world_object_component_table (trois mots par objet), seuls les bits 0 à 11 (le
 * genre) restent dans la table de placement.
 */
void ft_sim_split_placement_kind_components(void)
{
    int32_t index;
    uint32_t packed;
    FtSimPlacementTable *placements;
    FtWorldObjectComponents *components;

    placements = g_sim_level_placements;
    g_world_object_component_table = (FtWorldObjectComponents *)ft_platform_allocate_from_memory_arena(
        g_race_memory_arena,
        placements->count * sizeof(FtWorldObjectComponents));
    components = g_world_object_component_table;
    for (index = 0; index < placements->count; ++index) {
        packed = (uint32_t)placements->records[index].kind;
        components[index].component_12_15 = (packed & 0xF000) >> 12;
        components[index].component_16_23 = (packed & 0xFF0000) >> 16;
        components[index].component_24_31 = packed >> 24;
        placements->records[index].kind &= 0xFFF;
    }
}

/* Origine : 0x0041B3F0 InitializeRendererByteLookup. */
/* Alloue la table de sélection d'octets du rendu (64 Kio alignés sur 64 Kio) et la partage avec le
 * rendu du monde, qui reçoit aussi la table de mélange des couleurs de la course. */
/**
 * @brief Alloue la table de sélection d'octets du rendu (64 Kio alignés sur 64 Kio) et la partage avec le
 *        rendu du monde, qui reçoit aussi la table de mélange des couleurs de la course
 *        (voir race_world_initialization.h).
 */
uint8_t *ft_sim_initialize_renderer_byte_lookup(void)
{
    uint8_t *result;

    g_race_transparent_overlay_table =
        (uint8_t *)ft_platform_allocate_from_memory_arena(g_race_memory_arena, 131072u);
    g_game_arena_allocated_byte_count += 131072u;
    if (g_race_transparent_overlay_table == 0) {
        ft_app_fatal_out_of_memory();
    }
    g_race_transparent_overlay_table = ft_align_address(g_race_transparent_overlay_table, 65536u);
    result = ft_gfx_initialize_byte_selection_lookup_table(g_race_transparent_overlay_table);
    /* Recomp : table lue par le moteur 3D jusqu'à la libération de la course. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, g_race_transparent_overlay_table, 65536u,
                               ft_race_load_profile()->resource_owner, 0);
    g_world_transparent_overlay_table = g_race_transparent_overlay_table;
    g_world_color_blend_table = g_race_color_blend_table;
    return result;
}

/* Angle de la voiture (radians) en dixièmes de degré des objets spatiaux. */
#define FT_SIM_RADIANS_TO_TENTH_DEGREES 572.957795130822
/* Décalage entre les coordonnées de placement et celles du monde (centre de la carte). */
#define FT_SIM_PLACEMENT_WORLD_OFFSET 25600

/**
 * @brief Pose un objet spatial du monde à l'emplacement d'une voiture, avec son orientation.
 * @param transform Objet spatial.
 * @param car Voiture.
 */
static void place_transform_on_car(FtAnimatedObjectTransform *transform, const FtSimCar *car)
{
    transform->position_x = (int32_t)car->position_x;
    transform->position_y = (int32_t)car->position_y;
    transform->position_z = (int32_t)car->position_z;
    transform->angle_x = (int32_t)(car->roll_rad * FT_SIM_RADIANS_TO_TENTH_DEGREES);
    transform->angle_y = (int32_t)(car->heading_rad * FT_SIM_RADIANS_TO_TENTH_DEGREES);
    transform->angle_z = (int32_t)(car->pitch_rad * FT_SIM_RADIANS_TO_TENTH_DEGREES);
}

/**
 * @brief Pose un objet spatial du monde sur un objet de la table de placement, sans rotation.
 * @param transform Objet spatial.
 * @param placement Objet de la table de placement.
 * @param height_offset Décalage vertical.
 */
static void place_transform_on_placement(FtAnimatedObjectTransform *transform,
    const FtSimPlacement *placement, int32_t height_offset)
{
    transform->position_x = placement->x + FT_SIM_PLACEMENT_WORLD_OFFSET;
    transform->position_y = placement->y + height_offset;
    transform->position_z = placement->z + FT_SIM_PLACEMENT_WORLD_OFFSET;
    transform->angle_x = 0;
    transform->angle_y = 0;
    transform->angle_z = 0;
}

/**
 * @brief Alignement horizontal d'une police LFT.
 * @param font_handle Place de la police.
 * @param alignment Alignement (1 : texte centré).
 */
static void set_lft_font_alignment(int32_t font_handle, int32_t alignment)
{
    g_render_lft_font_slots[font_handle].horizontal_alignment = alignment;
}

/**
 * @brief Recomp : déclare au rendu 3D les tronçons du circuit qui viennent d'être posés (genres inférieurs
 *        à 100), pour ses normales lissées et ses formes arrondies calculées sur tout le circuit
 *        (ft_render_scene_set_track_objects).
 * @param placements Table de placement du niveau.
 * @param transforms Positions des objets posés, dans l'ordre de la table.
 */
static void declare_track_objects(const FtSimPlacementTable *placements, const FtAnimatedObjectTransform *transforms)
{
    FtRenderObject *objects = (FtRenderObject *)SDL_calloc((size_t)(placements->count > 0 ? placements->count : 1),
                                                           sizeof(FtRenderObject));
    int count = 0;
    int32_t index;

    if (objects == NULL) {
        return;
    }
    for (index = 0; index < placements->count; ++index) {
        const FtSimPlacement *placement = &placements->records[index];

        if (placement->kind >= 100) {
            continue;
        }
        objects[count].mesh = (const int *)(const void *)(g_level_mesh_data + placement->mesh_index * 4);
        objects[count].position[0] = transforms[index].position_x;
        objects[count].position[1] = transforms[index].position_y;
        objects[count].position[2] = transforms[index].position_z;
        objects[count].tag = (short)placement->kind;
        ++count;
    }
    ft_render_scene_set_track_objects(objects, count);
    SDL_free(objects);
}

/* Origine : 0x0041B460 CreateWorldObjects. */
/* Crée les objets spatiaux du décor d'après la table de placement du niveau, les tables des objets
 * de collision, des sons, des objets animés et des émetteurs, puis les objets des voitures (caisse,
 * roues, ombre, nom, flèche du joueur) ; prépare aussi les textures du niveau et la vue du rendu.
 * L'appelant (0x00418BD0) ignore le résultat. */
void ft_sim_create_world_objects(void)
{
    int phase;
    int32_t zero, one, two;
    int32_t object_index;
    /* L'original réutilise ce mot : objet 357 retenu, puis ligne du nom dans la texture. */
    int auxiliary_offset;
    int32_t placement_type;
    int32_t kind_index;
    int32_t remaining, text_y;
    int32_t texture_index;
    FtSimPlacementTable *placements;
    FtSimPlacement *placement;
    FtAnimatedObjectTransform *transforms;
    FtAnimatedObjectTransform *lens_flare;
    FtAnimatedObjectTransform *wheel;
    FtSimCollisionObject *collision_object;
    FtSimWorldObjectSound *sound;
    FtSimWorldObjectKindRecord *kinds;
    FtSimTrackEffectEmitter *emitter;
    FtSimCar *cars;
    FtSimRaceParticipant *participants;
    FtSimCarNameSprite *name_sprite;
    FtSimCarLabelMesh *arrow_mesh;
    FtSimWorldViewState *view;
    const int32_t *pos_entries;
    unsigned char *shadow_bounds_cursor, *wheel_mesh_cursor, *special_bounds_cursor;
    uint8_t *temporary_palette, *aligned_palette;
    char path[52];

    auxiliary_offset = -1;
    phase = 0;
    ft_scene_initialize_world_memory_pools();
    view = (FtSimWorldViewState *)(uintptr_t)g_world_renderer_state;
    view->has_perspective_polygons = g_race_has_perspective_polygons;
    if (g_sim_opponent_configuration_index < 3) {
        view->projection_scale = 1.0;
    } else {
        view->projection_scale = -1.0;
    }
    /* Les neuf textures du niveau, puis leurs réductions (mip-mapping ou non). */
    for (texture_index = 0; texture_index < 9; ++texture_index) {
        g_world_dword_pool1000[texture_index] = g_race_level_texture_addresses[texture_index];
    }
    temporary_palette = (uint8_t *)calloc(131072,1);
    aligned_palette = ft_align_address(temporary_palette, 65536u);
    if (g_race_is_mip_mapping_enabled == 0) {
        for (texture_index = 0; texture_index < 9; ++texture_index) {
            ft_scene_build_texture_mipmaps(&g_world_dword_pool1000[texture_index],500,0,0,64,64,100,aligned_palette,(unsigned char *)(uintptr_t)g_level_color_file_buffer+8);
        }
    } else if (g_race_is_mip_mapping_enabled == 1) {
        ft_scene_load_or_build_palette_conversion_table(aligned_palette,(unsigned char *)(uintptr_t)g_level_color_file_buffer+8);
        ft_scene_build_texture_mipmaps(g_world_dword_pool1000,800,0,3,64,64,g_race_level_texture_size/256,aligned_palette,(unsigned char *)(uintptr_t)g_level_color_file_buffer+8);
        for (texture_index = 1; texture_index < 9; ++texture_index) {
            ft_scene_build_texture_mipmaps(&g_world_dword_pool1000[texture_index],500,0,0,64,64,100,aligned_palette,(unsigned char *)(uintptr_t)g_level_color_file_buffer+8);
        }
    }
    free(temporary_palette);
    one = 1;
    zero = 0;
    g_race_render_configuration_index_table[0] = one;
    g_race_render_configuration_index_table[1] = phase;
    g_race_render_configuration_index_table[2] = phase;
    g_race_render_configuration_index_table[3] = phase;
    g_race_render_configuration_index_table[4] = phase;
    two = 2;
    g_race_render_configuration_index_table[5] = phase;
    g_race_render_configuration_index_table[6] = phase;
    g_race_render_configuration_index_table[7] = phase;
    g_race_render_configuration_index_table[8] = two;
    g_race_render_configuration_index_table[9] = one;
    g_race_render_configuration_index_table[10] = one;
    g_race_render_configuration_index_table[11] = one;
    g_race_render_configuration_index_table[12] = one;
    g_race_render_configuration_index_table[13] = one;
    g_race_render_configuration_index_table[14] = one;
    g_race_render_configuration_index_table[15] = phase;
    g_race_render_configuration_index_table[16] = two;
    g_race_render_configuration_index_table[17] = one;
    g_race_render_configuration_index_table[18] = one;
    g_race_render_configuration_index_table[19] = one;
    g_race_render_configuration_index_table[20] = one;
    g_race_render_configuration_index_table[21] = one;
    g_race_render_configuration_index_table[22] = one;
    g_race_render_configuration_index_table[23] = phase;

    g_race_render_configuration_index = g_race_render_configuration_index_table[g_race_is_two_players + (g_race_render_configuration_group + g_graphics_mode_selection * 4) * 2];
    g_race_display_mode_code = 6;
    if (g_graphics_mode_selection != 0) g_race_display_mode_code = 7;
    if (ft_scene_initialize_world_spatial_index(51200,51200,1500) == -1) ft_app_fatal_out_of_memory();

    placements = (FtSimPlacementTable *)(uintptr_t)g_sim_level_placements;
    pos_entries = g_sim_level_pos_entries;
    g_sim_level_object_transforms = ft_platform_allocate_from_memory_arena(g_race_memory_arena,placements->count * (int32_t)sizeof(FtAnimatedObjectTransform));
    g_game_arena_allocated_byte_count = g_game_arena_allocated_byte_count + (placements->count * (int32_t)sizeof(FtAnimatedObjectTransform));
    if (g_sim_level_object_transforms == 0) ft_app_fatal_out_of_memory();
    transforms = (FtAnimatedObjectTransform *)(uintptr_t)g_sim_level_object_transforms;
    g_sim_collision_object_count = 0;
    g_sim_world_object_sound_count = 0;
    g_sim_world_object_kind_count = 0;
    g_race_track_effect_emitter_count = 0;
    g_sim_lens_flare_count = 0;

    /* Première passe : objets de piste (genres inférieurs à 100). */
    for (object_index = 0; object_index < placements->count; ++object_index) {
        placement = &placements->records[object_index];
        placement_type = placement->kind;
        if (placement_type < 100) {
            if (ft_scene_allocate_world_spatial_object(&transforms[object_index],(const FtWorldMesh *)(g_level_mesh_data+placement->mesh_index*4),0,placement_type,((const FtSurfaceDirectionHalf *)(uintptr_t)g_race_track_section_table)[object_index].placement,-1,g_world_object_component_table[object_index].component_12_15) == -1) {
                ft_diag_debug_log("Error while creating the world");
                exit(1);
            }
            place_transform_on_placement(&transforms[object_index], placement, 0);
            ft_scene_insert_world_spatial_object(&transforms[object_index]);
        }
    }
    declare_track_objects(placements, transforms);
    sprintf(path,"LEVELS\\%s%s.SRF",g_track_directory_prefix,g_track_region_name);
    /* Deuxième passe : objets du décor, comptés par famille. Sans obstacles (g_race_has_obstacles),
     * les objets spéciaux, de collision et 357 sont omis, ainsi que 350 et 351 animés. */
    for (object_index = 0; object_index < placements->count; ++object_index) {
        placement = &placements->records[object_index];
        placement_type = placement->kind;
        if (placement_type < 100) continue;
        if (placement_type >= 300 && placement_type < 350 && g_race_has_obstacles == 0) continue;
        if (placement_type >= 150 && placement_type <= 199 && g_race_has_obstacles == 0) continue;
        if (placement_type == 357 && g_race_has_obstacles == 0) continue;
        if ((placement_type == 350 || placement_type == 351) && pos_entries[object_index] != -1 && g_race_has_obstacles == 0) continue;
        if (ft_scene_allocate_world_spatial_object(&transforms[object_index],(const FtWorldMesh *)(g_level_mesh_data+placement->mesh_index*4),0,placement_type,((const FtSurfaceDirectionHalf *)(uintptr_t)g_race_track_section_table)[object_index].placement,-1,g_world_object_component_table[object_index].component_12_15) == -1) {
            ft_diag_debug_log("Error while creating the world");
            exit(1);
        }
        place_transform_on_placement(&transforms[object_index], placement, 0);
        ft_scene_insert_world_spatial_object(&transforms[object_index]);
        /* Le genre est relu après chaque compteur, comme dans l'original. */
        if (placement->kind >= 150 && placement->kind < 200) ++g_sim_collision_object_count;
        if (400 <= placement->kind && placement->kind < 500) {
            if (placement->kind != 406 || g_app_selected_track_index != 1 || g_race_has_obstacles != 0) ++g_sim_world_object_sound_count;
        }
        if ((placement->kind >= 350 && placement->kind < 360) || placement->kind == 304) {
            if (placement->kind != 357 || g_race_has_obstacles != 0) {
                ++g_sim_world_object_kind_count;
                if (placement->kind == 357 && auxiliary_offset == -1) {
                    /* Le premier objet 357 porte aussi un son. */
                    ++g_sim_world_object_sound_count;
                    auxiliary_offset = object_index;
                }
            }
        }
        if (300 <= placement->kind && placement->kind < 350) {
            if (placement->kind != 302 || g_app_selected_track_index != 1 || g_race_has_obstacles != 0) ++g_race_track_effect_emitter_count;
        }
        if (placement->kind == 354) ++g_sim_lens_flare_count;
    }

    if (g_sim_collision_object_count > 0) {
        g_sim_collision_object_table = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_collision_object_count*(int32_t)sizeof(FtSimCollisionObject));
        g_game_arena_allocated_byte_count += g_sim_collision_object_count*(int32_t)sizeof(FtSimCollisionObject);
        if (g_sim_collision_object_table == 0) ft_app_fatal_out_of_memory();
        collision_object = (FtSimCollisionObject *)(uintptr_t)g_sim_collision_object_table;
        for (object_index = 0; object_index < placements->count; ++object_index) {
            placement_type = placements->records[object_index].kind;
            if (placement_type >= 150 && placement_type < 200) {
                collision_object->placement_index = object_index;
                ++collision_object;
            }
        }
        collision_object = (FtSimCollisionObject *)(uintptr_t)g_sim_collision_object_table;
        zero = 0;
        for (object_index = 0; object_index < g_sim_collision_object_count; ++object_index) {
            placement = &placements->records[collision_object->placement_index];
            collision_object->kind = placement->kind-150;
            collision_object->position_x = (double)(placement->x+FT_SIM_PLACEMENT_WORLD_OFFSET);
            collision_object->position_y = (double)placement->y;
            collision_object->position_z = (double)(placement->z+FT_SIM_PLACEMENT_WORLD_OFFSET);
            collision_object->velocity_x = 0.0;
            collision_object->velocity_y = 0.0;
            collision_object->velocity_z = 0.0;
            collision_object->angle_x = 0.0;
            collision_object->angle_y = 0.0;
            collision_object->angle_z = 0.0;
            collision_object->angular_velocity_x = 0.0;
            collision_object->angular_velocity_y = 0.0;
            collision_object->angular_velocity_z = 0.0;
            collision_object->contact_response_x = 0.0;
            collision_object->contact_response_z = 0.0;
            collision_object->contact_response = 0.0;
            collision_object->is_moving = zero;
            placement_type = placement->kind;
            if (placement_type == 150) {
                collision_object->contact_scale = 0.3f;
                collision_object->contact_divisor = 100.0f;
                /* Les objets qui fument décalent leur période de 4 images l'un après l'autre. */
                collision_object->smoke_frame = (float)phase;
                phase += 4;
                collision_object->smoke_period_frames = 30;
                if (collision_object->smoke_period_frames <= phase) phase = 0;
            } else if (placement_type == 152) {
                collision_object->contact_scale = 25.0f;
                collision_object->contact_divisor = 8000.0f;
            } else if (placement_type == 153) {
                collision_object->contact_scale = 2.0f;
                collision_object->contact_divisor = 1500.0f;
            } else if (placement_type == 154) {
                collision_object->contact_scale = 0.3f;
                collision_object->contact_divisor = 100.0f;
                collision_object->smoke_frame = (float)phase;
                phase += 4;
                collision_object->smoke_period_frames = 30;
                if (collision_object->smoke_period_frames <= phase) phase = 0;
            } else {
                ft_diag_debug_log("Ingen info om kollisions objektet!!\n");
                exit(zero);
            }
            ++collision_object;
        }
    }
    if (0 < g_sim_world_object_sound_count) {
        g_sim_world_object_sound_table = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_world_object_sound_count*(int32_t)sizeof(FtSimWorldObjectSound));
        g_game_arena_allocated_byte_count += g_sim_world_object_sound_count*(int32_t)sizeof(FtSimWorldObjectSound);
        if (g_sim_world_object_sound_table == 0) ft_app_fatal_out_of_memory();
        zero = 0;
        sound = (FtSimWorldObjectSound *)(uintptr_t)g_sim_world_object_sound_table;
        for (object_index = 0; object_index < placements->count; ++object_index) {
            placement = &placements->records[object_index];
            placement_type = placement->kind;
            if ((placement_type >= 400 && placement_type < 499) || object_index == auxiliary_offset) {
                if (placement_type != 406 || g_app_selected_track_index != 1 || g_race_has_obstacles != 0 || object_index == auxiliary_offset) {
                    sound->placement_index = object_index;
                    if (object_index != auxiliary_offset) {
                        sound->sound_handle = ft_sound_start_positional_sound(1,0,placement->kind-400,-1,0,11000,0,0.0f,0.0f);
                    } else {
                        sound->sound_handle = ft_sound_start_positional_sound(1,0,0,-1,0,11000,0,0.0f,0.0f);
                    }
                    ++sound;
                }
            }
        }
    }
    if (g_sim_world_object_kind_count > 0) {
        g_race_world_object_kind_table = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_world_object_kind_count*(int32_t)sizeof(FtSimWorldObjectKindRecord));
        g_game_arena_allocated_byte_count += g_sim_world_object_kind_count*(int32_t)sizeof(FtSimWorldObjectKindRecord);
        if (g_race_world_object_kind_table == 0) ft_app_fatal_out_of_memory();
        if (g_sim_lens_flare_count > 0) {
            g_sim_lens_flare_objects = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_lens_flare_count*(int32_t)sizeof(FtAnimatedObjectTransform));
            g_game_arena_allocated_byte_count += g_sim_lens_flare_count*(int32_t)sizeof(FtAnimatedObjectTransform);
            if (g_sim_lens_flare_objects == 0) ft_app_fatal_out_of_memory();
        }
        kinds = (FtSimWorldObjectKindRecord *)(uintptr_t)g_race_world_object_kind_table;
        lens_flare = (FtAnimatedObjectTransform *)(uintptr_t)g_sim_lens_flare_objects;
        kind_index = 0;
        for (object_index = 0; object_index < placements->count; ++object_index) {
            placement = &placements->records[object_index];
            placement_type = placement->kind;
            if (placement_type >= 350 && placement_type < 360 &&
                    (placement_type != 357 || g_race_has_obstacles != 0) &&
                    ((placement_type != 350 && placement_type != 351) || pos_entries[object_index] == -1 || g_race_has_obstacles != 0)) {
                kinds[kind_index].placement_index = object_index;
                kinds[kind_index].kind = placement->kind-350;
                if (kinds[kind_index].kind == 4 && 0 < g_sim_lens_flare_count) {
                    /* Genre 354 : reflet du soleil, 80 unités sous le point placé. */
                    if (ft_scene_allocate_world_spatial_object(lens_flare,(const FtWorldMesh *)&g_world_lens_flare_object_descriptor[0],3,200,0,-1,0) == -1) {
                        ft_diag_debug_log("Error while creating lens flaires");
                        exit(1);
                    }
                    place_transform_on_placement(lens_flare, placement, 80);
                    ft_scene_insert_world_spatial_object(lens_flare);
                    ++lens_flare;
                }
                ++kind_index;
            }
            /* Bizarrerie d'origine : le genre rangé pour 304 vaut 304 - 350 = -46. */
            if (placement->kind == 304 && 1 == g_race_has_obstacles) {
                kinds[kind_index].placement_index = object_index;
                kinds[kind_index].kind = placement->kind-350;
                kind_index += 1;
            }
        }
    }
    if (g_race_track_effect_emitter_count > 0) {
        g_race_track_effect_emitters = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_race_track_effect_emitter_count*(int32_t)sizeof(FtSimTrackEffectEmitter));
        g_game_arena_allocated_byte_count += g_race_track_effect_emitter_count*(int32_t)sizeof(FtSimTrackEffectEmitter);
        if (g_race_track_effect_emitters == 0) ft_app_fatal_out_of_memory();
        zero = 0;
        phase = 0;
        emitter = (FtSimTrackEffectEmitter *)(uintptr_t)g_race_track_effect_emitters;
        for (object_index = 0; object_index < placements->count; ++object_index) {
            placement = &placements->records[object_index];
            placement_type = placement->kind;
            if (placement_type >= 300 && placement_type < 350) {
                if (placement_type != 302 || g_app_selected_track_index != 1 || g_race_has_obstacles != 0) {
                    emitter->object_index = object_index;
                    emitter->object_type = placement->kind;
                    if (placement->kind != 305) {
                        emitter->frame_counter = zero;
                    } else {
                        /* Les émetteurs 305 démarrent décalés de 8 images (0 à 32). */
                        emitter->frame_counter = phase;
                        phase += 8;
                        if (phase > 32) phase = 0;
                    }
                    emitter->burst_step = zero;
                    ++emitter;
                }
            }
        }
    }
    g_car_world_object_base = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform));
    g_game_arena_allocated_byte_count += g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform);
    if (g_car_world_object_base == 0) ft_app_fatal_out_of_memory();
    g_race_car_name_objects = ft_platform_allocate_from_memory_arena(g_race_memory_arena,(g_sim_active_car_count+2)*(int32_t)sizeof(FtAnimatedObjectTransform));
    /* Bizarrerie d'origine : le compte de l'arène omet les deux flèches ajoutées. */
    g_game_arena_allocated_byte_count = g_game_arena_allocated_byte_count + (g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform));
    if (g_race_car_name_objects == 0) ft_app_fatal_out_of_memory();
    g_race_car_wheel_transforms = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_active_car_count*4*(int32_t)sizeof(FtAnimatedObjectTransform));
    g_game_arena_allocated_byte_count += g_sim_active_car_count*4*(int32_t)sizeof(FtAnimatedObjectTransform);
    if (g_race_car_wheel_transforms == 0) ft_app_fatal_out_of_memory();
    g_race_car_body_transforms = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform));
    g_game_arena_allocated_byte_count += g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform);
    if (g_race_car_body_transforms == 0) ft_app_fatal_out_of_memory();
    g_race_car_object_transforms = ft_platform_allocate_from_memory_arena(g_race_memory_arena,g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform));
    g_game_arena_allocated_byte_count = g_game_arena_allocated_byte_count + (g_sim_active_car_count*(int32_t)sizeof(FtAnimatedObjectTransform));
    if (g_race_car_object_transforms == 0) ft_app_fatal_out_of_memory();

    /* Recomp : maillages des voitures que le jeu réécrit à chaque image (roues, ombres, pièces,
     * noms, flèches) et descripteur des reflets ; tableaux du programme, lus par le moteur 3D. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_car_wheel_meshes, sizeof(g_sim_car_wheel_meshes),
                               FT_RENDER_OWNER_PERMANENT, 1);
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_car_shadow_bounds, sizeof(g_sim_car_shadow_bounds),
                               FT_RENDER_OWNER_PERMANENT, 1);
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_car_special_bounds, sizeof(g_sim_car_special_bounds),
                               FT_RENDER_OWNER_PERMANENT, 1);
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_car_name_sprites, sizeof(g_sim_car_name_sprites),
                               FT_RENDER_OWNER_PERMANENT, 1);
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_race_car_arrow_bounds, sizeof(g_race_car_arrow_bounds),
                               FT_RENDER_OWNER_PERMANENT, 1);
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_world_lens_flare_object_descriptor,
                               sizeof(g_world_lens_flare_object_descriptor), FT_RENDER_OWNER_PERMANENT, 0);
    /* Voitures écrasées (change_car_mesh_for_state.c, update_car_race_state.c) : copie aplatie du
     * maillage de la voiture, écrite quand elle est écrasée. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_car_mesh_buffers, sizeof(g_sim_car_mesh_buffers),
                               FT_RENDER_OWNER_PERMANENT, 1);
    /* Éclair de l'orage (ft_sim_update_lightning_object) : tableau fixe du programme. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_sim_lightning_mesh, sizeof(g_sim_lightning_mesh),
                               FT_RENDER_OWNER_PERMANENT, 0);
    /* Recomp (docs/GRAPHICS_PLAN.md, étape 8) : la nuit, les lampadaires (éclats) éclairent. */
    ft_render_scene_set_lamp_mesh(g_world_lens_flare_object_descriptor);

    cars = (FtSimCar *)(uintptr_t)g_car_state_base;
    participants = (FtSimRaceParticipant *)(uintptr_t)g_race_participant_base;
    wheel = (FtAnimatedObjectTransform *)(uintptr_t)g_race_car_wheel_transforms;
    name_sprite = g_sim_car_name_sprites;
    auxiliary_offset = 0;
    shadow_bounds_cursor = g_sim_car_shadow_bounds;
    special_bounds_cursor = g_sim_car_special_bounds;
    wheel_mesh_cursor = g_sim_car_wheel_meshes;
    for (object_index = 0; object_index < g_sim_active_car_count; ++object_index) {
        FtAnimatedObjectTransform *body = &((FtAnimatedObjectTransform *)(uintptr_t)g_car_world_object_base)[object_index];
        FtAnimatedObjectTransform *special = &((FtAnimatedObjectTransform *)(uintptr_t)g_race_car_body_transforms)[object_index];
        FtAnimatedObjectTransform *shadow = &((FtAnimatedObjectTransform *)(uintptr_t)g_race_car_object_transforms)[object_index];
        FtAnimatedObjectTransform *name = &((FtAnimatedObjectTransform *)(uintptr_t)g_race_car_name_objects)[object_index];

        /* Caisse de la voiture : maillage de son modèle. */
        place_transform_on_car(body, &cars[object_index]);
        if (ft_scene_allocate_world_spatial_object(body,g_car_mesh_table[participants[object_index].vehicle_model],1,(short)(object_index+100),0,-1,0) != 0) {
            ft_diag_debug_log("Error while creating car\n");
            exit(1);
        }
        if (g_keyboard_cheat_toggle_flags[4] == 0) ft_scene_insert_world_spatial_object(body);
        /* Quatre roues, chacune avec son maillage de 2080 octets. */
        remaining = 4;
        do {
            place_transform_on_car(wheel, &cars[object_index]);
            if (ft_scene_allocate_world_spatial_object(wheel,(const FtWorldMesh *)wheel_mesh_cursor,1,210,0,-1,0) != 0) {
                ft_diag_debug_log("Error while creating wheel\n");
                exit(1);
            }
            ft_scene_insert_world_spatial_object(wheel);
            ++wheel;
            wheel_mesh_cursor += 2080;
            remaining -= 1;
        } while (remaining != 0);
        /* Modèle 7 : objet supplémentaire (g_sim_car_special_bounds). */
        if (participants[object_index].vehicle_model == 7 && g_keyboard_cheat_toggle_flags[4] == 0) {
            place_transform_on_car(special, &cars[object_index]);
            if (ft_scene_allocate_world_spatial_object(special,(const FtWorldMesh *)special_bounds_cursor,2,200,0,-1,0) != 0) {
                ft_diag_debug_log("Error while creating car\n");
                exit(1);
            }
            ft_scene_insert_world_spatial_object(special);
        }
        /* Ombre. */
        place_transform_on_car(shadow, &cars[object_index]);
        if (ft_scene_allocate_world_spatial_object(shadow,(const FtWorldMesh *)shadow_bounds_cursor,0,200,0,-1,0) != 0) {
            ft_diag_debug_log("Error while creating shadow\n");
            exit(1);
        }
        if (g_keyboard_cheat_toggle_flags[4] == 0) ft_scene_insert_world_spatial_object(shadow);
        /* Nom au-dessus des voitures des joueurs distants (sauf la première) : sprite pris dans
         * la texture où les noms sont écrits plus bas, une ligne de 24 texels par voiture. */
        if (participants[object_index].driver_kind == 2 && 0 != object_index) {
            name->position_x = (int32_t)cars[object_index].position_x;
            name->position_y = (int32_t)cars[object_index].position_y;
            name->position_z = (int32_t)cars[object_index].position_z;
            name->angle_x = 0;
            name->angle_y = 0;
            name->angle_z = 0;
            name_sprite->mesh.vertex_count = 1;
            name_sprite->mesh.polygon_count = 1;
            name_sprite->mesh.vertex_x = 0;
            name_sprite->mesh.vertex_y = -100;
            name_sprite->mesh.vertex_z = 0;
            name_sprite->mesh.polygon_type = 8;
            name_sprite->mesh.polygon_vertex_index = 0;
            name_sprite->mesh.texture_coords[0] = auxiliary_offset;
            name_sprite->mesh.texture_coords[1] = 0;
            name_sprite->mesh.texture_coords[2] = auxiliary_offset+5888;
            name_sprite->mesh.texture_coords[3] = 2304;
            name_sprite->mesh.texture_extra = 0;
            name_sprite->mesh.width = 98304;
            name_sprite->mesh.height = 91750;
            if (ft_scene_allocate_world_spatial_object(name,(const FtWorldMesh *)&name_sprite->mesh,8,200,0,100,0) != 0) {
                ft_diag_debug_log("Error while creating car name obj\n");
                exit(1);
            }
            ft_scene_insert_world_spatial_object(name);
        }
        ++name_sprite;
        auxiliary_offset += 6144;
        shadow_bounds_cursor += 120;
        special_bounds_cursor += 200;
    }
    /* Flèche au-dessus de la voiture du joueur (et du second joueur), après les noms. */
    one = 1;
    zero = 0;
    arrow_mesh = (FtSimCarLabelMesh *)(void *)g_race_car_arrow_bounds;
    arrow_mesh->vertex_count = one;
    arrow_mesh->polygon_count = one;
    arrow_mesh->vertex_x = zero;
    arrow_mesh->vertex_z = zero;
    arrow_mesh->vertex_y = -100;
    arrow_mesh->polygon_type = 8;
    arrow_mesh->texture_coords[0] = 7936;
    arrow_mesh->texture_coords[1] = 29952;
    arrow_mesh->texture_coords[2] = 18944;
    arrow_mesh->texture_coords[3] = 39168;
    arrow_mesh->polygon_vertex_index = zero;
    arrow_mesh->texture_extra = zero;
    arrow_mesh->width = 49152;
    arrow_mesh->height = 45875;
    {
        FtAnimatedObjectTransform *arrow = &((FtAnimatedObjectTransform *)(uintptr_t)g_race_car_name_objects)[g_sim_active_car_count];
        arrow->position_x = (int32_t)cars[0].position_x;
        arrow->position_y = (int32_t)cars[0].position_y;
        arrow->position_z = (int32_t)cars[0].position_z;
        arrow->angle_x = 0;
        arrow->angle_y = 0;
        arrow->angle_z = 0;
        if (ft_scene_allocate_world_spatial_object(arrow,(const FtWorldMesh *)arrow_mesh,2,200,0,100,0) != 0) {
            ft_diag_debug_log("Error while creating car arrow obj\n");
            exit(1);
        }
        if (g_race_is_two_players == 1) {
            ++arrow;
            arrow->position_x = (int32_t)cars[1].position_x;
            arrow->position_y = (int32_t)cars[1].position_y;
            arrow->position_z = (int32_t)cars[1].position_z;
            arrow->angle_x = 0;
            arrow->angle_y = 0;
            arrow->angle_z = 0;
            if (ft_scene_allocate_world_spatial_object(arrow,(const FtWorldMesh *)arrow_mesh,2,200,0,100,0) != 0) {
                ft_diag_debug_log("Error while creating car arrow obj\n");
                exit(1);
            }
        }
    }
    /* Hors partie en réseau en attente : noms des participants écrits, centrés, dans la texture 8
     * du niveau (256 × 256), une ligne tous les 24 texels. */
    if (g_race_network_mode != 2) {
        ft_render_configure_software_render_target(g_race_level_texture_addresses[8],256,256,10,8);
        g_render_active_color_lookup_table = g_race_color_lookup_table;
        set_lft_font_alignment(g_app_system_font_handles[6], 1);
        text_y = 12;
        for (object_index = 0; object_index < g_sim_active_car_count; ++object_index) {
            ft_render_lft_text(participants[object_index].name,g_app_system_font_handles[6],text_y,0);
            text_y += 24;
        }
        set_lft_font_alignment(g_app_system_font_handles[6], 0);
        g_render_active_color_lookup_table = g_race_color_blend_table;
        ft_render_configure_software_render_target(g_frame_buffer,g_frame_width,g_frame_width,g_frame_height,8);
    }
    g_sim_unread_world_reset_word = 0;
    if (g_app_selected_track_index == 2) view->view_cell_span = 25;
    else view->view_cell_span = 0;
}
#undef FT_SIM_RADIANS_TO_TENTH_DEGREES
#undef FT_SIM_PLACEMENT_WORLD_OFFSET
