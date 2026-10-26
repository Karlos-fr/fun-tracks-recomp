/* Audit 2026-10-17: reconstructed bodies 0x0045C920-0x00461BB2 inclusive; 2 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "render/software/software_renderer_resource.h"
#include "render/software/resource_memory.h"
#include "game/data/absolute_symbols.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"

/*
 * Software renderer resource handle and rasterizer bridge helpers.
 *
 * Probable original compilation unit: 0x0045C920-0x0045CB80
 * Compiler profile: MSVC 4.2 /O2
 */

/* Origine : 0x0045C920 InitializeSoftwareRendererResourceHandlePool. */
/* Met les 2000 poignées dans la pile des poignées libres et prépare le descripteur de travail. */
int32_t ft_render_initialize_software_renderer_resource_handle_pool(void)
{
    int32_t index;

    for (index = 0; index < FT_SOFTWARE_RENDERER_HANDLE_COUNT; ++index) {
        g_software_renderer_resource_free_handles[index] = &g_software_renderer_resource_handles[index];
        g_software_renderer_resource_handles[index].resource_id = 0;
    }
    g_software_renderer_resource_free_handle_count = FT_SOFTWARE_RENDERER_HANDLE_COUNT;

    ft_render_copy_renderer_resource_descriptor_by_index(&g_software_renderer_resource_descriptor_scratch, 0);
    return 1;
}

/* Origine : 0x0045C960 ManageSoftwareRendererResourceHandle. */
/* Crée (handle nul), remplace ou libère (descriptor nul) l'image d'une poignée.
 * Rend la poignée, ou 0 (plus de poignée libre, poignée vide, ou libération). */
FtSoftwareRendererResourceHandle *ft_render_manage_software_renderer_resource_handle(
    const FtSpriteDescriptor *descriptor,
    FtSoftwareRendererResourceHandle *handle)
{
    FtRendererResourceDescriptor *scratch = &g_software_renderer_resource_descriptor_scratch;

    if (handle == 0) {
        if (descriptor == 0) {
            return 0;
        }
        if (g_software_renderer_resource_free_handle_count == 0) {
            return 0;
        }

        --g_software_renderer_resource_free_handle_count;
        handle = g_software_renderer_resource_free_handles[g_software_renderer_resource_free_handle_count];
        handle->resource_id = 0;
    } else {
        if (handle->resource_id == 0) {
            return 0;
        }
        if (descriptor == 0) {
            (void)ft_render_manage_renderer_resource_descriptor(
                0,
                (int32_t)handle->resource_id);
            handle->resource_id = 0;
            g_software_renderer_resource_free_handles[g_software_renderer_resource_free_handle_count] = handle;
            ++g_software_renderer_resource_free_handle_count;
            return 0;
        }
    }

    scratch->name = 0;
    scratch->row_bytes = descriptor->width;
    scratch->row_count = descriptor->height;
    scratch->reserved_0c = descriptor->reserved_0c;
    scratch->data = (uint8_t *)descriptor->pixels;
    scratch->row_stride = descriptor->pitch;
    handle->resource_id = (uint32_t)ft_render_manage_renderer_resource_descriptor(
        scratch,
        (int32_t)handle->resource_id);
    handle->origin_x = descriptor->origin_x;
    handle->origin_y = descriptor->origin_y;
    return handle;
}

/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/* Origine : 0x0051A9D8 g_FtRendererScratchBufferByOffset51A9D8. */
uint8_t *g_render_lookup_upper_edge;

/* Origine : 0x0051A9DC g_FtRendererScratchBufferByOffset51A9DC. */
uint8_t *g_render_lookup_long_edge;

/* Origine : 0x0051A9E0 g_FtRendererScratchBufferByOffset51A9E0. */
uint8_t *g_render_lookup_lower_edge;

/* Origine : 0x0051AA5C g_FtRendererScratchBufferByOffset51AA5C. */
uint8_t *g_render_sample_upper_edge;

/* Origine : 0x0051AA60 g_FtRendererScratchBufferByOffset51AA60. */
uint8_t *g_render_sample_long_edge;

/* Origine : 0x0051AA64 g_FtRendererScratchBufferByOffset51AA64. */
uint8_t *g_render_sample_lower_edge;

/* Defined by software_lookup_rasterization.c (0x004BACDC). */

/* Defined by software_sample_rasterization.c (0x004BACE0). */

/* Origine : 0x0051A9CC g_FtRendererScratchStateByOffset51A9CC. */
int32_t g_render_lookup_cleared_word;

/* Origine : 0x0051AA50 g_FtRendererScratchStateByOffset51AA50. */
int32_t g_render_sample_cleared_word;

/* Recomp (étape 8.3) : l'original gardait les poignées libres dans une pile d'adresses suivie du
 * descripteur de travail, puis des 2000 poignées (un seul bloc) ; ici trois données typées et un
 * compte de poignées libres à la place du curseur dans la pile. */
/* Origine : 0x00512C58 g_FtSoftwareRendererResourceFreeSlotTableAnchor. */
FtSoftwareRendererResourceHandle *g_software_renderer_resource_free_handles[FT_SOFTWARE_RENDERER_HANDLE_COUNT];

/* Origine : 0x00514B98 g_FtSoftwareRendererResourceDescriptorScratchAnchor. */
FtRendererResourceDescriptor g_software_renderer_resource_descriptor_scratch;

/* Origine : 0x00514BD8 g_FtSoftwareRendererResourceHandlePoolAnchor. */
FtSoftwareRendererResourceHandle g_software_renderer_resource_handles[FT_SOFTWARE_RENDERER_HANDLE_COUNT];

/* Origine : 0x0051A998 g_FtSoftwareRendererResourceFreeSlotCursor. */
int32_t g_software_renderer_resource_free_handle_count;
