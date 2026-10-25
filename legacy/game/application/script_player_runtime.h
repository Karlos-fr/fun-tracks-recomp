#ifndef FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H
#define FUNTRACKS_SCRIPT_PLAYER_RUNTIME_H

/* Script player: LI chunk loading, renderer menu state and placements. */

#include "base_types.h"
#include "renderer/software_render_command_stream.h"
#include <string.h>
#include <stdlib.h>

#undef 
#undef FT_STDCALL
#define FT_STDCALL __stdcall

/* LI chunk tags ("li00".."li03", "lixx"). */
#define FT_LI_CHUNK_END 0x7878696Cu
#define FT_LI00_CHUNK 0x3030696Cu
#define FT_LI01_CHUNK 0x3130696Cu
#define FT_LI02_CHUNK 0x3230696Cu
#define FT_LI03_CHUNK 0x3330696Cu

/* ---- Types ---------------------------------------------------------- */

typedef struct FtLiChunkHeader {
    uint32_t tag;
    int32_t payload_size;
    uint8_t payload[1];
} FtLiChunkHeader;

typedef struct FtLi00Record {
    FtAddress32 li00_payload;
    FtAddress32 li01_payload;
    int32_t li01_word_count;
} FtLi00Record;

typedef struct FtLi00ChunkHeader {
    uint32_t tag;
    int32_t size;
} FtLi00ChunkHeader;

typedef struct FtChunkHeader {
    uint32_t tag;
    int32_t size;
} FtChunkHeader;

typedef struct FtLi02SourceRecord {
    uint16_t value_00;
    uint16_t value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    int32_t lookup_index_0c;
} FtLi02SourceRecord;

typedef struct FtLi02Record {
    uint32_t value_00;
    uint32_t value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint32_t lookup_value_18;
} FtLi02Record;

typedef struct FtLi03SourceRecord {
    int16_t signed_value_00;
    int16_t signed_value_02;
    uint16_t value_04;
    uint16_t value_06;
    uint16_t value_08;
    uint16_t value_0a;
    uint16_t primary_lookup_index_0c;
    uint16_t secondary_lookup_index_0e;
} FtLi03SourceRecord;

typedef struct FtLi03Record {
    int32_t signed_value_00;
    int32_t signed_value_04;
    uint32_t value_08;
    uint32_t value_0c;
    uint32_t value_10;
    uint32_t value_14;
    uint32_t primary_lookup_value_18;
    uint32_t secondary_lookup_value_1c;
} FtLi03Record;

typedef struct FtRendererResourcePair {
    FtAddress32 first;
    FtAddress32 second;
} FtRendererResourcePair;

#pragma pack(push, 1)
typedef struct FtRenderPlacementRecord {
    FtAddress32 primary_00;
    short x0_04;
    short y0_06;
    unsigned char unknown_08[6];
    FtAddress32 secondary_0e;
    short x1_12;
    short y1_14;
    short table_index_16;
} FtRenderPlacementRecord;
#pragma pack(pop)

typedef struct FtRendererResourcePairForScriptPlayer {
    FtAddress32 primary_00;
    FtAddress32 secondary_04;
} FtRendererResourcePairForScriptPlayer;

typedef void (*FtInputPollHook)(void);
typedef int32_t (FT_STDCALL *FtDestroyWindowProc)(FtAddress32 window);
typedef long (*FtMenuObjectCallback)(long input_index, unsigned char input_value);
typedef void (*FtMenuEntryCallback)(FtAddress32 entry_context, long input_value);

#pragma pack(push, 1)
typedef struct FtRendererEntryDetail {
    uint8_t reserved_00[4];
    FtAddress32 label_04;
    uint8_t reserved_08[12];
    int16_t type_14;
} FtRendererEntryDetail;

typedef struct FtRendererEntry {
    uint8_t reserved_00[0x16];
    FtAddress32 detail_16;
    int16_t forward_available_1A;
} FtRendererEntry;
#pragma pack(pop)

typedef struct FtRendererObject {
    uint32_t reserved_00[2];
    FtAddress32 title_08;
    int32_t entry_count_0C;
    FtAddress32 entries_10;
    int32_t selected_entry_14;
} FtRendererObject;

typedef struct FtRendererTransitionCell {
    int16_t required_selection_plus_one_00;
    int16_t target_02;
} FtRendererTransitionCell;

typedef struct FtRendererTransitionRecord {
    FtRendererTransitionCell slot[16];
} FtRendererTransitionRecord;

typedef void (*FtRendererTransitionCallback)(int32_t, int32_t);

#ifndef FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
#define FUNTRACKS_FT_FIXED_SCREEN_POSITION_PARTIAL_DEFINED
typedef struct FtFixedScreenPositionPartial {
    int32_t x_00;
    int32_t y_04;
    int32_t field_08;
} FtFixedScreenPositionPartial;
#endif

#pragma pack(push, 1)
typedef struct FtSoftwareResourceDescriptor {
    uint32_t unknown_00;
    int32_t metric_x_04;
    int32_t metric_y_08;
    uint32_t unknown_0c;
    FtAddress32 payload_10;
    int32_t metric_z_14;
    int32_t reserved_18;
    int32_t reserved_1c;
} FtSoftwareResourceDescriptor;
#pragma pack(pop)


/* ---- Globals -------------------------------------------------------- */

extern int32_t g_FtScriptPlayerMemoryArenaIndex;
extern int32_t g_FtMaxDoubledChunkSizeByOffset4C4C54;
extern int32_t g_FtMaxSixfoldLi00ChunkSize;
extern FtAddress32 g_FtLi00RecordTable;
extern FtAddress32 g_FtLi02RecordTable;
extern FtAddress32 g_FtLi03RecordTable;
extern FtAddress32 g_FtLi00QuarterScratchBuffer;
extern FtAddress32 g_FtLi01ScratchBuffer;
extern uint32_t g_FtLi03SecondaryLookupTable[16];
extern FtAddress32 g_FtLi00ScratchBuffer;

extern FtRendererResourcePair g_FtRendererResourcePairs4C4CB0[50];
extern FtRendererResourcePair g_FtRendererResourcePairsEnd4C4E40[1];
extern uint8_t g_FtObservedAbsoluteData_004C4E48[8];
extern unsigned char g_FtObservedAbsoluteData_004C4E54[];
extern int16_t g_FtRendererMode4C4E58;
extern int32_t g_FtInputCounterByOffset4C4E5C;
extern int32_t g_FtRendererUpdateActiveByOffset4C4E80;
extern int32_t g_FtRendererSelectionBySlot4C4E88[79];
extern uint8_t g_FtObservedAbsoluteData_004C4FC7[261];
extern int32_t g_FtRendererCurrentEntryIndex4C50CC;
extern FtAddress32 g_FtRendererDefaultEntryByOffset4C50D8;
extern FtAddress32 g_FtObservedDataBlock_00404A40_004C50DC;
extern unsigned char g_FtObservedDataBlock_00404A40_004C50E4[];
extern int32_t g_FtSoundQueueEnabledByOffset4C50F4;
extern uint8_t g_FtObservedDataBlock_00404A40_004C50F8[13];
extern FtAddress32 g_FtRendererResourcePairAllocation4C5108[1];
extern long g_FtObservedAbsoluteData_004C510C;
extern unsigned char g_FtObservedDescriptorBlock_004C5110[32];
extern int32_t g_FtRendererAbortRequestedByOffset4C5134;
extern uint8_t g_FtObservedAbsoluteData_004C5138[4];
extern int32_t g_FtRendererStringLengthByOffset4C513C;
extern FtAddress32 g_FtRendererEntryBySlot4C5140[16];
extern uint8_t g_FtObservedAbsoluteData_004C5180[8];
extern FtAddress32 g_FtRendererCurrentObject4C5298;
extern int32_t g_FtRendererCurrentSlot4C529C;
extern FtAddress32 g_FtRendererSavedEntryBySlot4C52A0[16];
extern int32_t g_FtRendererSavedSelectionBySlot4C52E0[16];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern FtAddress32 g_FtRendererSavedResourceValue4C5324;
extern int32_t g_FtRendererSavedCurrentSlot4C5328;
extern int32_t g_FtRendererSavedCurrentEntryIndex4C532C;
extern int32_t g_FtRendererSavedSelectionIndex4C5330;
extern int16_t g_FtRendererSavedMode4C5334;
extern uint8_t g_FtObservedAbsoluteData_004C5336[4];
extern FtAddress32 g_FtInputStateByteTableBase;
extern uint32_t g_FtRendererStateByOffset51FC20[4];

extern double g_FtPreviousScaledRendererClock;

extern long g_FtApplicationClockMilliseconds;
extern uint8_t *g_FtKeyboardScanCodeNames[256];
extern unsigned char g_FtKeyboardScanCodeToCharacter[84];
extern uint8_t g_FtKeyboardKeyNameStorage[1976]; /* 0x00492AF0; +1720 = default empty title */

extern int32_t g_FtFullscreenGraphicsModeEnabled;
extern int32_t g_FtGraphicsModeSwitchInProgress;
extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];
extern uint8_t g_FtObservedAbsoluteData_004BE634[4];
extern int32_t g_FtSkipDisplayModePrepassOnce;
extern uint8_t g_FtObservedAbsoluteData_004BE710[4];
extern uint8_t g_FtObservedAbsoluteData_004BE718[4];
extern FtAddress32 g_FtMainWindow;
extern int32_t g_FtNetworkModeByOffset50F9E4;
extern FtCodePtr32 g_FtImportDestroyWindow;

extern uint8_t g_FtObservedDataBlock_00404A40_004C50D0[5];
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;

/* ---- External routines ---------------------------------------------- */

extern int32_t CreateNamedMemoryArena(const char *name);
extern FtAddress32 AllocateNamedMemoryArenaBlock(int32_t arena_index, uint32_t size);
extern int32_t ReleaseNamedMemoryArena(int32_t arena_index);
/* Operator new / delete of the original C++ runtime (0x004695E0/0x004695F0). */
extern int32_t SoftwareRendererDispatch20(uint32_t a0, uint32_t a1);
extern int32_t SoftwareRendererDispatch1C(
    uint32_t resource,
    FtFixedScreenPositionPartial *position,
    void *transform);
extern void InitializeStateRecordWith128ByteBuffer(void *state);
extern int32_t ProcessSoundQueue(void);
extern int32_t ConfigureCurrentDisplayMode(void);
extern int32_t ResetSessionSelectionState(FtAddress32 state);
extern int32_t ShutdownDirectInput(void);
extern int32_t ReinitializeDirectInput(void);
extern int32_t InitializeGraphicsBackend(void);
extern int32_t ShutdownGraphicsBackend(void);
extern int32_t GraphicsBackendDispatch30(FtAddress32 palette_data);
extern int32_t SuspendSoundSystem(void);
extern int32_t ResumeSoundSystem(void);
extern int32_t InitializeDirectPlayStateAndOpenConfigurationDialog(void);
extern int32_t ShutdownDirectPlaySession(void);
extern void RenderLftText(FtAddress32 object, FtAddress32 table_value, int32_t x, int32_t y);

/* ---- Routines of this unit ------------------------------------------ */

int32_t InitializeScriptPlayerFromLiChunks(
    FtLiChunkHeader *first_chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_values);
void BuildLi00RecordTable(FtLiChunkHeader *chunk);
void UpdateMaximumSixfoldLi00ChunkSize(FtAddress32 chunk_address);
void UpdateMaximumDoubledChunkSize(FtAddress32 chunk_address);
int32_t LoadLi02RecordTable(
    const FtLiChunkHeader *chunk,
    const uint32_t *lookup_table);
int32_t LoadLi03RecordTable(
    const FtLiChunkHeader *chunk,
    const uint32_t *primary_lookup_table,
    const uint32_t *secondary_lookup_table);
unsigned long BuildSoftwareRenderCommandStreamByIndex(long command_index);
int32_t ReleaseScriptPlayerMemoryArena(void);
int32_t InitializeRendererInteractionState(void);
int AdvanceScriptPlayerFrame(void);
long SubmitScriptPlayerRenderPlacements(void);
int32_t ReleaseRendererResourcePairTable(void);
int32_t SetInputCounterByOffset4C4E5C(int32_t value);
void UpdateAndRenderScriptPlayer(void);
void SnapshotRendererState(void);
uint8_t ClearInputStateByteIfSet(int16_t state_index);
double ReadRendererFrameDelta(void);
int32_t ProcessSoundQueueIfEnabled(void);
int32_t MoveRendererSelection(int16_t direction);
void SubmitRenderPlacementRecord(FtRenderPlacementRecord *record, FtAddress32 context);
int32_t DrawSoftwareResourceAtPixelPositionByOffset411A50(
    uint32_t resource,
    int32_t x,
    int32_t y);
int32_t BuildRendererEntryResource(
    int32_t entry_index,
    int32_t use_secondary_resource,
    int32_t is_current_entry);

#endif
