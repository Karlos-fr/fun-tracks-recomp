/* Physically isolated original code (0x00441480, between other files), so a
 * separate original source file; it has no constant. */
#include "renderer/upload_level_palette_and_sync_render_state.h"

// FUNCTION: FUNWIN 0x00441480
/* Upload the level palette and synchronize renderer pointers.
 * Parameters: none. Returns: nothing. */
void UploadLevelPaletteAndSyncRenderState(void)
{
    (void)GraphicsBackendDispatch30(g_FtLevelColorFileBuffer + 8u);
    g_FtRenderLevelShadowData = g_FtLevelShadowData;
    g_FtRenderWorldRecordPoolBase = g_FtWorldRecordPoolBase;
}
