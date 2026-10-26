/**
 * @file upload_level_palette_and_sync_render_state.c
 * @brief Palette du niveau et état du rendu (0x00441480), fichier d'origine à
 * part, sans constante.
 */
#include "game/renderer/upload_level_palette_and_sync_render_state.h"
#include "render/software/software_render_parameters.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/renderer/empty_render_submission.h"

/* Origine : 0x00441480 UploadLevelPaletteAndSyncRenderState. */
/** Envoie la palette du niveau et met à jour les pointeurs du
 *  rendu. */
void ft_gfx_upload_level_palette_and_sync_render_state(void)
{
    (void)ft_render_upload_graphics_palette(g_level_color_file_buffer + 8u);
    g_software_render_parameters.level_shadow_data = g_level_shadow_data;
    g_software_render_parameters.command_list = g_world_record_pool_base;
}
