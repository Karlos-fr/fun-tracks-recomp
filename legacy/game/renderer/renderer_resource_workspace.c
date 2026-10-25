#include "base_types.h"

extern uint32_t g_FtRendererSharedRecordField0;
extern uint32_t g_FtRendererSharedRecordField4;
extern uint8_t g_FtRendererWorkspaceA;
extern FtAddress32 g_FtRendererWorkspaceCursorB;
extern uint32_t g_FtRendererResourceTableOffset;
extern uint8_t g_FtRendererWorkspaceB;
extern FtAddress32 g_FtRendererSharedRecordPointerTable[1024];
extern uint32_t g_FtRendererResourceEntryCount;
extern FtAddress32 g_FtRendererWorkspaceCursorA;
extern uint32_t g_FtRendererCommandBuffer;
extern uint32_t g_FtRendererCommandSource;
extern uint32_t g_FtRendererCommandSourceField1;
extern uint32_t g_FtRendererCommandSourceField2;
extern uint32_t g_FtRendererCommandSourceField3;
extern FtAddress32 g_FtRendererSharedRecordPointerTableLast[4529];
#define FT_RENDERER_SHARED_RECORD_FIELD_0 g_FtRendererSharedRecordField0
#define FT_RENDERER_SHARED_RECORD_FIELD_4 g_FtRendererSharedRecordField4
#define FT_RENDERER_WORKSPACE_A g_FtRendererWorkspaceA
#define FT_RENDERER_WORKSPACE_CURSOR_B g_FtRendererWorkspaceCursorB
#define FT_RENDERER_RESOURCE_TABLE_OFFSET g_FtRendererResourceTableOffset
#define FT_RENDERER_WORKSPACE_B g_FtRendererWorkspaceB
#define FT_RENDERER_SHARED_RECORD_POINTER_TABLE \
    g_FtRendererSharedRecordPointerTable
#define FT_RENDERER_RESOURCE_ENTRY_COUNT g_FtRendererResourceEntryCount
#define FT_RENDERER_WORKSPACE_CURSOR_A g_FtRendererWorkspaceCursorA
#define FT_RENDERER_COMMAND_BUFFER g_FtRendererCommandBuffer
#define FT_RENDERER_COMMAND_SOURCE g_FtRendererCommandSource
#define FT_RENDERER_COMMAND_SOURCE_FIELD_1 g_FtRendererCommandSourceField1
#define FT_RENDERER_COMMAND_SOURCE_FIELD_2 g_FtRendererCommandSourceField2
#define FT_RENDERER_COMMAND_SOURCE_FIELD_3 g_FtRendererCommandSourceField3
#define FT_RENDERER_SHARED_RECORD_POINTER_TABLE_LAST \
    g_FtRendererSharedRecordPointerTableLast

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


// GLOBAL: FUNWIN 0x0051FB60
uint32_t g_FtRendererSharedRecordField0;
// GLOBAL: FUNWIN 0x0051FB64
uint32_t g_FtRendererSharedRecordField4;
// GLOBAL: FUNWIN 0x0051FCF8
uint8_t g_FtRendererWorkspaceA;
// GLOBAL: FUNWIN 0x0051FE28
FtAddress32 g_FtRendererWorkspaceCursorB;
// GLOBAL: FUNWIN 0x0051FE44
uint32_t g_FtRendererResourceTableOffset;
// GLOBAL: FUNWIN 0x0051FE90
uint8_t g_FtRendererWorkspaceB;
// GLOBAL: FUNWIN 0x0051FEAC
FtAddress32 g_FtRendererSharedRecordPointerTable[1024];
// GLOBAL: FUNWIN 0x00520390
uint32_t g_FtRendererResourceEntryCount;
// GLOBAL: FUNWIN 0x005203C8
FtAddress32 g_FtRendererWorkspaceCursorA;
// GLOBAL: FUNWIN 0x0051FCE0
uint32_t g_FtRendererCommandBuffer;
/* Current 3DS mesh of the parser (three_ds_loading); its manifest names this
 * file as the storage owner of 0x0051FCF0. */
// GLOBAL: FUNWIN 0x0051FCF0
struct Ft3dsMesh *g_Ft3dsCurrentMesh;
// GLOBAL: FUNWIN 0x0051FD18
uint32_t g_FtRendererCommandSource;
// GLOBAL: FUNWIN 0x0051FD1C
uint32_t g_FtRendererCommandSourceField1;
// GLOBAL: FUNWIN 0x0051FD20
uint32_t g_FtRendererCommandSourceField2;
// GLOBAL: FUNWIN 0x0051FD24
uint32_t g_FtRendererCommandSourceField3;
// GLOBAL: FUNWIN 0x00520EA8
FtAddress32 g_FtRendererSharedRecordPointerTableLast[4529];
