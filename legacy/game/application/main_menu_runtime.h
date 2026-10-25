#ifndef FUNTRACKS_MAIN_MENU_RUNTIME_H
#define FUNTRACKS_MAIN_MENU_RUNTIME_H
/* Shared declarations of the three original main-menu files (0x00404A40-0x0040C926):
 * process_main_menu_input_and_state.c, update_and_render_main_menu.c and
 * render_main_menu_screen.c. */
#include "base_types.h"
#include "application/record_bank_initialization.h"
#include "application/menu_object_records.h"
int ProcessMainMenuInputAndState(unsigned char input_code, signed char command);
void ProcessKeyboardCheatCodes(void);
void UpdateAndRenderMainMenu(void);
int32_t DrawSoftwareResourceAtPixelPosition(uint32_t resource, int32_t x, int32_t y);
int32_t DrawSoftwareResourceAtPixelPositionWithTransform(uint32_t resource, int32_t x, int32_t y, float scale, float angle);
void RenderMainMenuScreen(void);
void RenderRaceResults(void);
char *FormatDurationForRaceResults(double elapsed_seconds);
void RenderMenuWorldObjectPreview(long object_key, long angle_delta, double preview_scale, long x_offset, long y_offset);
void AdvanceAndSubmitSoftwareRenderFrame(void);
void InitializeInputDefaults(void);
extern unsigned char g_FtObservedAbsoluteData_004BF580[1431];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE8C8[600];
/* File reads and default initialization cover this complete serialized block.
 * Individual fields remain byte views: this is not a recovered full schema. */
typedef struct FtInputDefaultsSerializedBlock {
    unsigned char bytes[1431];
} FtInputDefaultsSerializedBlock;
#endif

#ifndef FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
#define FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
typedef struct FtFixedScreenPositionPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t field_08;
} FtFixedScreenPositionPartial;
#endif

#ifndef FUNTRACKS_FT_SOFTWARE_RENDER_TRANSFORM_DEFINED
#define FUNTRACKS_FT_SOFTWARE_RENDER_TRANSFORM_DEFINED
typedef struct FtSoftwareRenderTransform {
    float scale_00;
    float angle_04;
} FtSoftwareRenderTransform;
#endif

#ifndef FUNTRACKS_FT_CHEAT_TARGET_RECORD_DEFINED
#define FUNTRACKS_FT_CHEAT_TARGET_RECORD_DEFINED
typedef struct FtCheatTargetRecord {
    uint8_t unknown_00[16];
    FtAddress32 target_state_10;
} FtCheatTargetRecord;
#endif

#ifndef FUNTRACKS_FT_CHEAT_TARGET_STATE_DEFINED
#define FUNTRACKS_FT_CHEAT_TARGET_STATE_DEFINED
typedef struct FtCheatTargetState {
    uint8_t unknown_00[8];
    int32_t selection_08;
} FtCheatTargetState;
#endif

#ifndef FUNTRACKS_FT_RENDER_SEQUENCE_RECORD_DEFINED
#define FUNTRACKS_FT_RENDER_SEQUENCE_RECORD_DEFINED
typedef struct FtRenderSequenceRecord {
    int32_t first_command_index;
    int32_t frame_count;
    int32_t unknown_08;
} FtRenderSequenceRecord;
#endif

#ifndef FUNTRACKS_FT_DISPLAY_DIMENSIONS_DEFINED
#define FUNTRACKS_FT_DISPLAY_DIMENSIONS_DEFINED
typedef struct FtDisplayDimensions {
    uint32_t width;
    uint32_t height;
} FtDisplayDimensions;
#endif

#ifndef FUNTRACKS_FT_SOFTWARE_RENDER_STATE_DEFINED
#define FUNTRACKS_FT_SOFTWARE_RENDER_STATE_DEFINED
typedef struct FtSoftwareRenderState {
    FtAddress32 command_stream;
    FtAddress32 workspace_a;
    FtAddress32 workspace_b;
    FtAddress32 level_shadow_data;
    int32_t viewport_left;
    int32_t viewport_top;
    int32_t viewport_right;
    int32_t viewport_bottom;
} FtSoftwareRenderState;

#endif

/* Phase-local typed views refer to the same existing storage. They introduce
 * neither definitions nor new owners; their byte widths come from the old C. */

#ifndef FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#define FUNTRACKS_FT_EXCLUSION_LOCALS_DEFINED
#pragma pack(push, 1)
typedef struct FtExclusionLocals {
    volatile int count;
    signed char indices[4];
} FtExclusionLocals;
#pragma pack(pop)
#endif

#ifndef FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
#define FUNTRACKS_FT_MENU_UPDATE_SCRATCH_DEFINED
typedef union FtMenuUpdateScratch {
    double scale;
    long preview_keys[4];
    long participant_positions[72];
} FtMenuUpdateScratch;
#endif

#if (!0 || 0)  && !defined(FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES)
#define FUNTRACKS_MAIN_MENU_RENDER_CALLBACK_TYPES
typedef int (*FtConfigureTargetFn)(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
typedef int (*FtMeasureTextFn)(const char *, long);
typedef int (*FtDrawBoxFn)(long, long, long, long, long);
typedef int (*FtCopyTargetFn)(unsigned long, unsigned long);
typedef int (*FtDrawTextFn)(const char *, long, long, long);
#endif

#ifndef FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
#define FUNTRACKS_FT_MENU_DISPLAY_DIMENSIONS_DEFINED
typedef struct FtMenuDisplayDimensions {
    long width;  /* 0x00 */
    long height; /* 0x04 */
} FtMenuDisplayDimensions;
#endif

#ifndef FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED
#define FUNTRACKS_FT_MENU_PREVIEW_RENDER_STATE_DEFINED
typedef struct FtMenuPreviewRenderState {
    FtAddress32 world_record_pool; /* 0x00 */
    FtAddress32 workspace_a;       /* 0x04 */
    FtAddress32 workspace_b;       /* 0x08 */
    FtAddress32 level_shadow_data; /* 0x0c */
    long viewport_left;            /* 0x10 */
    long viewport_top;             /* 0x14 */
    long viewport_right;           /* 0x18 */
    long viewport_bottom;          /* 0x1c */
} FtMenuPreviewRenderState;

#endif

#if !0 && !defined(FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS)
#define FUNTRACKS_MAIN_MENU_GLOBAL_DECLARATIONS
/* Shared storage remains in its owning subsystem. Observed interior views
 * resolve to the existing storage through the documented COFF aliases. */
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_FtActiveDirectPlayPlayerCount;
extern FtAddress32 g_FtActiveLevelShadowData;
extern int32_t g_FtApplicationClockMilliseconds;
extern int32_t g_FtCheatIndexCountByOffset4BE858;
extern int32_t g_FtCheatIndexOrderByOffset4BE6E0[11];
extern int32_t g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern int32_t g_FtCheatStateDirtyFlagByOffset4BE58C;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
/* Raw owner storage; FtDisplayDimensions provides the established 8-byte view. */
extern uint8_t g_FtDisplayDimensions[24];
extern uint32_t g_FtDisplayModeIndexByOffset4BE730;
extern double g_FtFrameDeltaTime;
extern double g_FtInputRateBField4BE8A0;
extern FtAddress32 g_FtInputStateByteTableBase;
extern int32_t g_FtNetworkModeByOffset50F9E4;
extern uint8_t g_FtObservedAbsoluteData_004BA9E8[264];
extern uint8_t g_FtObservedAbsoluteData_004BE560[16];
extern unsigned char g_FtObservedAbsoluteData_004BE578[20];
extern unsigned char g_FtObservedAbsoluteData_004BE594[16];
extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];
extern uint8_t g_FtObservedAbsoluteData_004BE710[4];
extern uint8_t g_FtObservedAbsoluteData_004BE718[4];
extern uint8_t g_FtObservedAbsoluteData_004BE720[8];
extern uint8_t g_FtMenuResourceDescriptor[32];
extern uint8_t g_FtObservedAbsoluteData_004BE800[4];
extern uint8_t g_FtObservedAbsoluteData_004BE820[12];
extern unsigned char g_FtObservedAbsoluteData_004BE844[20];
extern uint8_t g_FtObservedAbsoluteData_004BE878[32];
extern uint8_t g_FtObservedAbsoluteData_004BE8B0[16];
extern uint8_t g_FtObservedAbsoluteData_004BF550[24];
extern uint8_t g_FtObservedAbsoluteData_004BF570[12];
extern unsigned char g_FtObservedAbsoluteData_004BF580[1431];
extern uint8_t g_FtObservedAbsoluteData_004C5336[4];
extern uint8_t g_FtObservedAbsoluteData_00563C58[8];
extern uint8_t g_FtObservedByteLookup_0047DC68[256];
extern uint8_t g_FtObservedByteLookup_0047DD68[256];
extern uint8_t g_FtObservedDataBlock_00404A40_004BE768[100];
extern uint8_t g_FtObservedInitializedBlock_0047E4D8[128];
extern int32_t g_FtMenuRendererOffsets[8];
extern uint8_t g_FtOpaqueZeroFillRegion_004BE7D0[48];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern unsigned short g_FtRendererSavedMode4C5334;
extern uint32_t g_FtShutdownRendererHandles[4];
extern unsigned char * g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_FtSoftwareRenderSharedWorkspace;
extern int32_t g_FtSystemFontHandles[8];
/* Screen, result formatting and render-state dependencies. Definitions remain
 * in the single storage owners recorded by reconstruction/units/main_menu_runtime.json. */
extern char g_FtRaceResultTimeTextBuffer[32];
extern FtAddress32 g_FtKeyboardCheatCodeTable[7];
extern int32_t g_FtKeyboardCheatToggleFlags[10];
extern FtAddress32 g_FtSoftwareRenderWorkspaceA;
extern FtAddress32 g_FtSoftwareRenderWorkspaceB;
extern int32_t g_FtSoftwareRenderViewportLeft;
extern int32_t g_FtSoftwareRenderViewportTop;
extern int32_t g_FtSoftwareRenderViewportRight;
extern int32_t g_FtSoftwareRenderViewportBottom;
extern int32_t g_FtRendererClipMaximumXFixed;
extern int32_t g_FtRenderSequenceRecordIndex;
extern FtAddress32 g_FtRenderSequenceRecordTable;
extern int32_t g_FtRenderSequenceFrameIndex;
extern int32_t g_FtRenderSequenceRecordTableByteSize;
extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];
extern int g_FtRendererSavedCurrentEntryIndex4C532C;
extern uint8_t g_FtObservedAbsoluteData_004BE6D8[4];
extern uint8_t g_FtObservedDataBlock_00404A40_004C50E4[16];
extern uint8_t g_FtObservedDataBlock_00404A40_004BEB20[24];
extern uint8_t g_FtObservedAbsoluteData_0047DC60[4];
extern int g_FtMenuFramebufferClearField1;
extern uint8_t g_FtObservedAbsoluteData_004BE5B8[36];
extern unsigned char g_FtKeyboardScanCodeNames[];
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern void (__cdecl *g_FtRendererDefaultTransitionCallbacks[5])(long unused, unsigned char code);
extern uint8_t g_FtRendererDefaultAuxiliaryTable[256];
extern int16_t g_FtRendererDefaultTransitions[25][32];
extern FtAddress32 g_FtWorldRecordPoolBase;
extern FtAddress32 g_FtRenderWorldRecordPoolBase;
extern FtAddress32 g_FtRenderLevelShadowData;
extern FtAddress32 g_FtMenuWorldObjectRecords;
extern FtAddress32 g_FtMainRenderStateAddress;
extern FtAddress32 g_FtWorldDwordPool1500;

int InitializeTrackLabelRecordBanks(void);
#endif
