/* Physically isolated original code (0x00441480, between other files), so a
 * separate original source file; it has no constant. */
#include "renderer/upload_level_palette_and_sync_render_state.h"
#include "renderer/software_render_parameters.h"

// FUNCTION: FUNWIN 0x00441480
/* Upload the level palette and synchronize renderer pointers.
 * Parameters: none. Returns: nothing. */
void UploadLevelPaletteAndSyncRenderState(void)
{
    (void)GraphicsBackendDispatch30(g_FtLevelColorFileBuffer + 8u);
    g_FtSoftwareRenderParameters.level_shadow_data = g_FtLevelShadowData;
    g_FtSoftwareRenderParameters.world_record_pool_base = g_FtWorldRecordPoolBase;
}
