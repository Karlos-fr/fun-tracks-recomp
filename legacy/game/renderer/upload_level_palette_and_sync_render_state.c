/* Physically isolated original code (0x00441480, between other files), so a
 * separate original source file; it has no constant. */
#include "renderer/upload_level_palette_and_sync_render_state.h"
#include "renderer/software_render_parameters.h"

/* Origine : 0x00441480 UploadLevelPaletteAndSyncRenderState. */
/* Upload the level palette and synchronize renderer pointers.
 * Parameters: none. Returns: nothing. */
void ft_gfx_upload_level_palette_and_sync_render_state(void)
{
    (void)ft_render_graphics_backend_dispatch30(g_level_color_file_buffer + 8u);
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.world_record_pool_base = g_world_record_pool_base;
}
