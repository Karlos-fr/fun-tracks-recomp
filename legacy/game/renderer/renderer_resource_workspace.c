#include "base_types.h"

extern uint32_t g_render_shared_record_field0;
extern uint32_t g_render_shared_record_field4;
extern uint8_t g_render_workspace_a;
extern FtAddress32 g_render_workspace_cursor_b;
extern uint32_t g_render_resource_table_offset;
extern uint8_t g_render_workspace_b;
extern FtAddress32 g_render_shared_record_pointer_table[1024];
extern uint32_t g_render_resource_entry_count;
extern FtAddress32 g_render_workspace_cursor_a;
extern uint32_t g_render_command_buffer;
extern uint32_t g_render_command_source;
extern uint32_t g_render_command_source_field1;
extern uint32_t g_render_command_source_field2;
extern uint32_t g_render_command_source_field3;
extern FtAddress32 g_render_shared_record_pointer_table_last[4529];
#define FT_RENDERER_SHARED_RECORD_FIELD_0 g_render_shared_record_field0
#define FT_RENDERER_SHARED_RECORD_FIELD_4 g_render_shared_record_field4
#define FT_RENDERER_WORKSPACE_A g_render_workspace_a
#define FT_RENDERER_WORKSPACE_CURSOR_B g_render_workspace_cursor_b
#define FT_RENDERER_RESOURCE_TABLE_OFFSET g_render_resource_table_offset
#define FT_RENDERER_WORKSPACE_B g_render_workspace_b
#define FT_RENDERER_SHARED_RECORD_POINTER_TABLE \
    g_render_shared_record_pointer_table
#define FT_RENDERER_RESOURCE_ENTRY_COUNT g_render_resource_entry_count
#define FT_RENDERER_WORKSPACE_CURSOR_A g_render_workspace_cursor_a
#define FT_RENDERER_COMMAND_BUFFER g_render_command_buffer
#define FT_RENDERER_COMMAND_SOURCE g_render_command_source
#define FT_RENDERER_COMMAND_SOURCE_FIELD_1 g_render_command_source_field1
#define FT_RENDERER_COMMAND_SOURCE_FIELD_2 g_render_command_source_field2
#define FT_RENDERER_COMMAND_SOURCE_FIELD_3 g_render_command_source_field3
#define FT_RENDERER_SHARED_RECORD_POINTER_TABLE_LAST \
    g_render_shared_record_pointer_table_last

/* Canonical routine moved to the renderer compilation unit. */


typedef struct FtRendererBucketLink {
    FtAddress32 next_00;
    uint32_t source_dword_offset_04;
} FtRendererBucketLink;

typedef struct FtRendererDispatchCommand {
    FtAddress32 state_00;
    FtAddress32 data_04;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t unknown_14[9];
} FtRendererDispatchCommand;


extern int32_t ft_render_software_renderer_dispatch18(uint32_t command);

/* Canonical routine moved to the renderer compilation unit. */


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
