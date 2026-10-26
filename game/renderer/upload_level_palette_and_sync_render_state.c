/* Physically isolated original code (0x00441480, between other files), so a
 * separate original source file; it has no constant. */
#include "game/renderer/upload_level_palette_and_sync_render_state.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/renderer/empty_render_submission.h"

/* Origine : 0x00441480 UploadLevelPaletteAndSyncRenderState. */
/* Upload the level palette and synchronize renderer pointers.
 * Parameters: none. Returns: nothing. */
void ft_gfx_upload_level_palette_and_sync_render_state(void)
{
    (void)ft_render_upload_graphics_palette(g_level_color_file_buffer + 8u);
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.command_list = g_world_record_pool_base;
}
