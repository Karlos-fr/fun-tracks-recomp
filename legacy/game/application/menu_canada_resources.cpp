/* Audit 2026-10-17: reconstructed bodies 0x0040C930-0x0040CDC4 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Canada/menu resource loading unit.
 *
 * Probable original compilation unit: 0x0040C930-0x0040CD40
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

/* Compiled as C++ for operator new and delete (0x004695E0, 0x004695F0,
 * called by the original routines); every name keeps C linkage. */
extern "C" {

#include "application/menu_canada_resources.h"
#include "application/menu_text_tables.h"

/* Double view of the menu preview phase at 0x004BF570 (low dword symbol
 * (*(long *)g_FtObservedAbsoluteData_004BF570), high dword g_FtMenuPlacementStateB). */
#define FT_MENU_PREVIEW_PHASE (*(double *)(void *)&(*(long *)g_FtObservedAbsoluteData_004BF570))

extern long g_FtObservedAbsoluteData_004BE734;

extern long g_FtObservedAbsoluteData_004BE814;

/* Origine : 0x0040C930 InitializeMenuCanadaSceneResources. */
/*
 * Loads the default front-end resources, prepares Canada texture/shadow lookup
 * data and initializes the menu car object records.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_menu_canada_scene_resources(void)
{
    unsigned long *fill;
    long fill_count;
    long text_width;
    long size;
    FtAddress32 allocation;
    FtAddress32 *aligned_slot;
    long render_state;
    FtAddress32 object_records;
    long object_offset;
    long mesh_cursor;
    long zero_value;

    fill = (unsigned long *)(uintptr_t)g_FtSoftwareFramebufferByOffset4BE840;
    fill_count = 16000;
    do {
        *fill++ = 0xfbfbfbfbu;
        --fill_count;
    } while (fill_count != 0);

    text_width = ft_render_measure_lft_text_width(
        ((const char * *)((unsigned char *)&g_menu_texts_by_language + 0xb8))[(*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 0x18)) * 50],
        g_app_system_font_handles[7]);
    ft_render_lft_text(
        ((const char * *)((unsigned char *)&g_menu_texts_by_language + 0xb8))[(*(long *)(g_FtObservedAbsoluteData_004BE5F4 + 0x18)) * 50],
        g_app_system_font_handles[7],
        160 - text_width / 2,
        94);

    ft_gfx_present_software_framebuffer();
    ft_render_graphics_backend_dispatch30((*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5A8 + 0x8)));

    g_app_canada_texture_load_buffer =
        (FtAddress32)(uintptr_t)operator new(1966079);
    g_app_canada_shadow_workspace_allocation =
        (FtAddress32)(uintptr_t)operator new(196607);

    g_render_sequence_record_table_byte_size = ft_file_get_file_size_by_path("baltazar\\data\\default.psq");
    g_render_sequence_record_table = (FtAddress32)(uintptr_t)operator new(
        (unsigned long)((g_render_sequence_record_table_byte_size / 4) * 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\default.psq",
        (void *)(uintptr_t)g_render_sequence_record_table,
        (unsigned long)g_render_sequence_record_table_byte_size,
        0);
    g_render_sequence_record_index = 0;
    g_render_sequence_frame_index = 0;

    (g_FtObservedAbsoluteData_004BE734) = ft_file_get_file_size_by_path("baltazar\\data\\test.pfm");
    (*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x4)) = (FtAddress32)(uintptr_t)operator new(
        (unsigned long)(((g_FtObservedAbsoluteData_004BE734) / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\test.pfm",
        (void *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x4)),
        (unsigned long)(g_FtObservedAbsoluteData_004BE734),
        0);

    ft_app_load_canada_texture_files_into_page_table();
    ft_app_load_canada_shadow_data_and_build_shade_table();
    ft_app_initialize_script_player_from_li_chunks(
        (void *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x4)),
        g_app_canada_texture_page_table_anchor,
        g_app_canada_shadow_tables);

    FT_MENU_PREVIEW_PHASE = 0.0;

    g_menu_car_placement_file_size = ft_file_get_file_size_by_path("baltazar\\data\\menucar.plc");
    (*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x10)) = (FtAddress32)(uintptr_t)operator new(
        (unsigned long)((g_menu_car_placement_file_size / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\menucar.plc",
        (void *)(uintptr_t)(*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x10)),
        (unsigned long)g_menu_car_placement_file_size,
        0);

    (*(long *)(g_FtObservedAbsoluteData_004BF570 + 0x8)) = ft_file_get_file_size_by_path("baltazar\\data\\menucar.msh");
    (*(FtAddress32 *)g_FtObservedAbsoluteData_004BE5F4) = (FtAddress32)(uintptr_t)operator new(
        (unsigned long)(((*(long *)(g_FtObservedAbsoluteData_004BF570 + 0x8)) / 4) * 4 + 4));
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\menucar.msh",
        (void *)(uintptr_t)(*(FtAddress32 *)g_FtObservedAbsoluteData_004BE5F4),
        (unsigned long)(*(long *)(g_FtObservedAbsoluteData_004BF570 + 0x8)),
        0);

    (g_FtObservedAbsoluteData_004BE814) = ft_file_get_file_size_by_path("baltazar\\data\\menucar.tex");
    (*(FtAddress32 *)g_FtObservedAbsoluteData_004BE658) = (FtAddress32)(uintptr_t)operator new(
        (unsigned long)((g_FtObservedAbsoluteData_004BE814) + 65536));
    allocation = (*(FtAddress32 *)g_FtObservedAbsoluteData_004BE658) + 65535u;
    allocation &= 0xffff0000u;
    aligned_slot = (*(FtAddress32 * *)&g_world_dword_pool1000);
    *aligned_slot = allocation;
    ft_file_read_exact_file_slice_at_offset(
        "baltazar\\data\\menucar.tex",
        (void *)(uintptr_t)*(*(FtAddress32 * *)&g_world_dword_pool1000),
        (unsigned long)(g_FtObservedAbsoluteData_004BE814),
        0);

    ft_scene_build_texture_mipmaps(
        (FtAddress32)(uintptr_t)(*(FtAddress32 * *)&g_world_dword_pool1000),
        500,
        0,
        0,
        64,
        64,
        100,
        g_gfx_active_level_shadow_data,
        (*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5A8 + 0x8)));

    render_state = g_game_main_render_state_address;
    *(double *)(uintptr_t)(render_state + 0) = 1000.0;
    render_state = g_game_main_render_state_address;
    *(double *)(uintptr_t)(render_state + 8) = 1100.0;
    render_state = g_game_main_render_state_address;
    *(double *)(uintptr_t)(render_state + 16) = 800.0;
    render_state = g_game_main_render_state_address;
    *(long *)(uintptr_t)(render_state + 112) = 1000;
    render_state = g_game_main_render_state_address;
    *(long *)(uintptr_t)(render_state + 116) = 1000;
    render_state = g_game_main_render_state_address;
    *(long *)(uintptr_t)(render_state + 120) = 1000;
    render_state = g_game_main_render_state_address;
    *(long *)(uintptr_t)(render_state + 124) = 0;
    render_state = g_game_main_render_state_address;
    *(long *)(uintptr_t)(render_state + 156) =
        (long)g_display_dimensions[g_FtDisplayModeIndexByOffset4BE730 * 2] / 2;
    render_state = g_game_main_render_state_address;
    *(double *)(uintptr_t)(render_state + 48) = 1.0;

    object_offset = 0;
    zero_value = 0;
    mesh_cursor = 0;
    /* For-loop increments retain the original argument-push scheduling. */
    for (; object_offset < 352; object_offset += 32, mesh_cursor += 20) {
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 4) = 1000;
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 8) = 1000;
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 12) = 1000;
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 16) = zero_value;
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 20) = zero_value;
        object_records = g_menu_world_object_records;
        *(long *)(uintptr_t)(object_records + object_offset + 24) = zero_value;
        ft_scene_allocate_world_spatial_object(
            g_menu_world_object_records + object_offset,
            (*(FtAddress32 *)g_FtObservedAbsoluteData_004BE5F4) +
                (*(long *)(uintptr_t)((*(FtAddress32 *)(g_FtObservedAbsoluteData_004BE5F4 + 0x10)) + mesh_cursor + 4) * 4),
            zero_value,
            zero_value,
            zero_value,
            -1,
            zero_value);
    }
}

#if !defined(FT_MENU_CANADA_SCENE_BODY_ONLY)
/* Origine : 0x0040CCA0 LoadCanadaTextureFilesIntoPageTable. */
long ft_app_load_canada_texture_files_into_page_table(void)
{
    const char *file_name;
    long file_size;
    FtAddress32 destination;
    long page_count;
    long pages_remaining;
    FtAddress32 *page_entry;

    destination = g_app_canada_texture_load_buffer;
    destination += FT_CANADA_TEXTURE_PAGE_SIZE - 1;
    page_count = 0;
    destination &= ~(FT_CANADA_TEXTURE_PAGE_SIZE - 1);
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
            (void *)(uintptr_t)destination,
            (unsigned long)file_size,
            0);

        if (file_size > 0) {
            page_entry = g_app_canada_texture_page_table_anchor + page_count;
            pages_remaining = (long)(
                (unsigned long)(file_size + FT_CANADA_TEXTURE_PAGE_SIZE - 1) >> 16);
            page_count += pages_remaining;
            do {
                *page_entry++ = destination;
                destination += FT_CANADA_TEXTURE_PAGE_SIZE;
                --pages_remaining;
            } while (pages_remaining != 0);
        }

        file_name += FT_CANADA_TEXTURE_PATH_STRIDE;
    } while (file_name < g_app_canada_texture_file_names + FT_CANADA_TEXTURE_FILE_COUNT * FT_CANADA_TEXTURE_PATH_STRIDE);

    (g_app_canada_texture_page_table_anchor)[page_count] = 0u;
    return 0;
}

/* Origine : 0x0040CD40 LoadCanadaShadowDataAndBuildShadeTable. */
long ft_app_load_canada_shadow_data_and_build_shade_table(void)
{
    unsigned char *cursor;
    long shade;

    cursor = (unsigned char *)(uintptr_t)(
        (g_app_canada_shadow_workspace_allocation +
         FT_CANADA_SHADOW_BLOCK_SIZE - 1u) &
        ~(FT_CANADA_SHADOW_BLOCK_SIZE - 1u));
    g_app_canada_shadow_tables[0] = (FtAddress32)(uintptr_t)cursor;
    ft_file_read_exact_file_slice_at_offset(
        g_app_canada_shadow_file_name,
        cursor,
        FT_CANADA_SHADOW_BLOCK_SIZE,
        0);

    cursor += FT_CANADA_SHADOW_BLOCK_SIZE;
    g_app_canada_shadow_tables[1] = (FtAddress32)(uintptr_t)cursor;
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

    return g_app_canada_shadow_tables[2] = 0;
}
#endif

} /* extern "C" */
