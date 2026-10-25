/**
 * @file renderer_resource_workspace.c
 * @brief Données de travail du moteur de rendu (enregistrements partagés, curseurs, commandes).
 *
 * Données seules, placées ici par l'ordre de l'original ; leurs routines sont dans le moteur de
 * rendu (engine/renderer).
 */
#include "base_types.h"

/* Origine : 0x0051FB60 g_FtRendererSharedRecordField0. */
uint32_t g_render_shared_record_field0;
/* Origine : 0x0051FB64 g_FtRendererSharedRecordField4. */
uint32_t g_render_shared_record_field4;
/* Origine : 0x0051FCF8 g_FtRendererWorkspaceA. */
uint8_t g_render_workspace_a;
/* Origine : 0x0051FE28 g_FtRendererWorkspaceCursorB. */
FtAddress32 g_render_workspace_cursor_b;
/* Origine : 0x0051FE44 g_FtRendererResourceTableOffset. */
uint32_t g_render_resource_table_offset;
/* Origine : 0x0051FE90 g_FtRendererWorkspaceB. */
uint8_t g_render_workspace_b;
/* Origine : 0x0051FEAC g_FtRendererSharedRecordPointerTable. */
FtAddress32 g_render_shared_record_pointer_table[1024];
/* Origine : 0x00520390 g_FtRendererResourceEntryCount. */
uint32_t g_render_resource_entry_count;
/* Origine : 0x005203C8 g_FtRendererWorkspaceCursorA. */
FtAddress32 g_render_workspace_cursor_a;
/* Origine : 0x0051FCE0 g_FtRendererCommandBuffer. */
uint32_t g_render_command_buffer;
/* Current 3DS mesh of the parser (three_ds_loading); its manifest names this
 * file as the storage owner of 0x0051FCF0. */
/* Origine : 0x0051FCF0 g_Ft3dsCurrentMesh. */
struct Ft3dsMesh *g_gfx_ds_current_mesh;
/* Origine : 0x0051FD18 g_FtRendererCommandSource. */
uint32_t g_render_command_source;
/* Origine : 0x0051FD1C g_FtRendererCommandSourceField1. */
uint32_t g_render_command_source_field1;
/* Origine : 0x0051FD20 g_FtRendererCommandSourceField2. */
uint32_t g_render_command_source_field2;
/* Origine : 0x0051FD24 g_FtRendererCommandSourceField3. */
uint32_t g_render_command_source_field3;
/* Origine : 0x00520EA8 g_FtRendererSharedRecordPointerTableLast. */
FtAddress32 g_render_shared_record_pointer_table_last[4529];
