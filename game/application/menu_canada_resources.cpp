/**
 * @file menu_canada_resources.cpp
 * @brief Ressources de la scène du Canada et de la voiture des menus (0x0040C930-0x0040CDC4).
 */

/* Compilé en C++ pour les opérateurs new et delete (0x004695E0, 0x004695F0, appelés par les
 * routines d'origine) ; tous les noms gardent l'édition de liens C. */
extern "C" {

#include "render/ft_render_resources.h"
#include "render/ft_render_texture_pack.h"
#include "game/io/le_reader.h"
#include "game/text/ft_text.h"
#include "game/renderer/display_modes.h"
#include "game/application/menu_canada_resources.h"
#include "game/application/menu_text_tables.h"
#include "game/application/canada_shadow_loading.h"
#include "game/application/canada_texture_loading.h"
#include "game/application/system_graphics_loading.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/renderer/software_render_frame_advance.h"




/* Origine : 0x0040C930 InitializeMenuCanadaSceneResources. */
/** Charge les textures et les ombres de la scène du Canada des menus. */
void ft_app_initialize_menu_canada_scene_resources(void)
{
    uint32_t *fill;
    int32_t fill_count;
    int32_t text_width;
    FtWorldRendererState *view;
    int32_t index;

    fill = (uint32_t *)(uintptr_t)g_gfx_software_framebuffer;
    fill_count = 16000;
    do {
        *fill++ = 0xfbfbfbfbu;
        --fill_count;
    } while (fill_count != 0);

    text_width = ft_render_measure_lft_text_width(
        ft_text(FT_TEXT_MENU_FIRST + 46, g_menu_language_index),
        g_app_system_font_handles[7]);
    ft_render_lft_text(
        ft_text(FT_TEXT_MENU_FIRST + 46, g_menu_language_index),
        g_app_system_font_handles[7],
        160 - text_width / 2,
        94);

    ft_gfx_present_software_framebuffer();
    ft_render_upload_graphics_palette(g_menu_palette);

    g_app_canada_texture_load_buffer =
        (uint8_t *)operator new(1966079);
    g_app_canada_shadow_workspace_allocation =
        (uint8_t *)operator new(196607);

    g_render_sequence_record_table_byte_size = ft_file_get_file_size_by_path("baltazar\\data\\default.psq");
    g_render_sequence_record_table = (int32_t *)operator new(
        (uint32_t)((g_render_sequence_record_table_byte_size / 4) * 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\default.psq",
        g_render_sequence_record_table,
        (uint32_t)g_render_sequence_record_table_byte_size,
        0);
    ft_le_decode_words(g_render_sequence_record_table, (size_t)g_render_sequence_record_table_byte_size);
    g_render_sequence_record_index = 0;
    g_render_sequence_frame_index = 0;

    (g_menu_script_file_size) = ft_file_get_file_size_by_path("baltazar\\data\\test.pfm");
    g_menu_script_file = (uint8_t *)operator new(
        (uint32_t)(((g_menu_script_file_size) / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\test.pfm",
        (FtLiChunkHeader *)g_menu_script_file,
        (uint32_t)(g_menu_script_file_size),
        0);

    ft_app_load_canada_texture_files_into_page_table();
    ft_app_load_canada_shadow_data_and_build_shade_table();
    ft_app_initialize_script_player_from_li_chunks(
        (FtLiChunkHeader *)g_menu_script_file,
        g_app_canada_texture_page_table_anchor,
        g_app_canada_shadow_tables);

    g_menu_preview_phase = 0.0;

    g_menu_car_placement_file_size = ft_file_get_file_size_by_path("baltazar\\data\\menucar.plc");
    g_menu_car_placement_file = (uint8_t *)operator new(
        (uint32_t)((g_menu_car_placement_file_size / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\menucar.plc",
        (void *)g_menu_car_placement_file,
        (uint32_t)g_menu_car_placement_file_size,
        0);
    ft_le_decode_words(g_menu_car_placement_file, (size_t)g_menu_car_placement_file_size);

    g_menu_car_mesh_file_size = ft_file_get_file_size_by_path("baltazar\\data\\menucar.msh");
    g_menu_car_mesh_file = (uint8_t *)operator new(
        (uint32_t)((g_menu_car_mesh_file_size / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\menucar.msh",
        (void *)g_menu_car_mesh_file,
        (uint32_t)g_menu_car_mesh_file_size,
        0);
    ft_le_decode_words(g_menu_car_mesh_file, (size_t)g_menu_car_mesh_file_size);
    /* Recomp : voitures de l'aperçu, lues par le moteur 3D jusqu'à la fermeture des menus. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_MESHES, g_menu_car_mesh_file, (size_t)g_menu_car_mesh_file_size,
                               FT_RENDER_OWNER_MENUS, 0);

    /* Texture des voitures, alignée sur une page de 64 Kio : page 0 des textures du monde. */
    (g_menu_car_texture_size) = ft_file_get_file_size_by_path("baltazar\\data\\menucar.tex");
    g_menu_car_texture_allocation = (uint8_t *)operator new((uint32_t)((g_menu_car_texture_size) + 65536));
    g_world_dword_pool1000[0] = ft_align_address(g_menu_car_texture_allocation, 65536u);
    ft_file_read_exact_file_slice_at_offset("baltazar\\data\\menucar.tex", g_world_dword_pool1000[0],
                                            (uint32_t)(g_menu_car_texture_size), 0);
    ft_render_texture_pack_note_file("baltazar\\data\\menucar.tex", g_world_dword_pool1000[0],
                                     (size_t)g_menu_car_texture_size);
    ft_render_resource_declare(FT_RENDER_RESOURCE_TEXTURE_PAGES, g_world_dword_pool1000[0],
                               (size_t)g_menu_car_texture_size, FT_RENDER_OWNER_MENUS, 0);
    ft_scene_build_texture_mipmaps(g_world_dword_pool1000, 500, 0, 0, 64, 64, 100, g_gfx_active_level_shadow_data,
                                   g_menu_palette);

    /* Vue 3D des menus : caméra en (1000, 1100, 800) visant (1000, 1000, 1000). */
    view = g_game_main_render_state_address;
    view->position[0] = 1000.0;
    view->position[1] = 1100.0;
    view->position[2] = 800.0;
    view->target[0] = 1000;
    view->target[1] = 1000;
    view->target[2] = 1000;
    view->roll = 0;
    view->half_width = g_display_dimensions[((int32_t)g_gfx_display_mode_index)].width / 2;
    view->projection_scale = 1.0;

    /* Onze voitures, chacune avec le maillage donné par son placement (menucar.plc, 20 octets par
     * voiture : le mot +4 est le rang du maillage, en mots, dans menucar.msh). */
    for (index = 0; index < 11; ++index) {
        FtAnimatedObjectTransform *object = &g_menu_world_object_records[index];
        int32_t mesh_word = ((const int32_t *)(g_menu_car_placement_file + index * 20))[1];

        object->position_x = 1000;
        object->position_y = 1000;
        object->position_z = 1000;
        object->angle_x = 0;
        object->angle_y = 0;
        object->angle_z = 0;
        ft_scene_allocate_world_spatial_object(object,
                                               (const FtWorldMesh *)((const int32_t *)g_menu_car_mesh_file + mesh_word),
                                               0, 0, 0, -1, 0);
    }
}

#if !defined(FT_MENU_CANADA_SCENE_BODY_ONLY)
/* Origine : 0x0040CCA0 LoadCanadaTextureFilesIntoPageTable. */
/** @brief Lit les huit fichiers de textures du Canada dans leurs pages (voir menu_canada_resources.h). */
int32_t ft_app_load_canada_texture_files_into_page_table(void)
{
    const char *file_name;
    int32_t file_size;
    uint8_t *destination;
    int32_t page_count;
    int32_t pages_remaining;
    uint8_t **page_entry;

    destination = ft_align_address(g_app_canada_texture_load_buffer, FT_CANADA_TEXTURE_PAGE_SIZE);
    page_count = 0;
    file_name = g_app_canada_texture_file_names;

    do {
        file_size = ft_file_get_file_size_by_path(file_name);
        if (file_size <= 0) {
            return -1;
        }
        if (file_size > FT_CANADA_TEXTURE_MAX_FILE_SIZE) {
            file_size = FT_CANADA_TEXTURE_MAX_FILE_SIZE;
        }

        ft_file_read_exact_file_slice_at_offset(
            file_name,
            (void *)destination,
            (uint32_t)file_size,
            0);
        /* Recomp : pages du fichier, pour le pack de textures (docs/TEXTURE_PACKS_PLAN.md). */
        ft_render_texture_pack_note_file(file_name, destination, (size_t)file_size);

        if (file_size > 0) {
            page_entry = g_app_canada_texture_page_table_anchor + page_count;
            pages_remaining = (int32_t)(
                (uint32_t)(file_size + FT_CANADA_TEXTURE_PAGE_SIZE - 1) >> 16);
            page_count += pages_remaining;
            do {
                *page_entry++ = destination;
                destination += FT_CANADA_TEXTURE_PAGE_SIZE;
                --pages_remaining;
            } while (pages_remaining != 0);
        }

        file_name += FT_CANADA_TEXTURE_PATH_STRIDE;
    } while (file_name < g_app_canada_texture_file_names + FT_CANADA_TEXTURE_FILE_COUNT * FT_CANADA_TEXTURE_PATH_STRIDE);

    (g_app_canada_texture_page_table_anchor)[page_count] = 0;
    return 0;
}

/* Origine : 0x0040CD40 LoadCanadaShadowDataAndBuildShadeTable. */
/** @brief Lit canada.SHD et construit les tables d'ombre (voir menu_canada_resources.h). */
int32_t ft_app_load_canada_shadow_data_and_build_shade_table(void)
{
    unsigned char *cursor;
    int32_t shade;

    cursor = ft_align_address(g_app_canada_shadow_workspace_allocation, FT_CANADA_SHADOW_BLOCK_SIZE);
    g_app_canada_shadow_tables[0] = cursor;
    ft_file_read_exact_file_slice_at_offset(
        g_app_canada_shadow_file_name,
        cursor,
        FT_CANADA_SHADOW_BLOCK_SIZE,
        0);

    cursor += FT_CANADA_SHADOW_BLOCK_SIZE;
    g_app_canada_shadow_tables[1] = cursor;
    shade = 0;
    do {
        *cursor++ = (unsigned char)shade;
        ++shade;
    } while (shade < FT_CANADA_SHADE_ROW_SIZE);

    shade = 1;
    do {
        memset(cursor, (char)shade, FT_CANADA_SHADE_ROW_SIZE);
        cursor += FT_CANADA_SHADE_ROW_SIZE;
        ++shade;
    } while (shade < FT_CANADA_SHADE_ROW_SIZE);

    g_app_canada_shadow_tables[2] = 0;
    /* Recomp : tables lues par le moteur 3D jusqu'à la fermeture des menus. */
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, g_app_canada_shadow_tables[0],
                               FT_CANADA_SHADOW_BLOCK_SIZE, FT_RENDER_OWNER_MENUS, 0);
    ft_render_resource_declare(FT_RENDER_RESOURCE_COLOR_TABLE, g_app_canada_shadow_tables[1],
                               FT_CANADA_SHADE_ROW_SIZE * FT_CANADA_SHADE_ROW_SIZE, FT_RENDER_OWNER_MENUS, 0);
    return 0;
}
#endif

} /* extern "C" */
