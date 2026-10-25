/* Audit 2026-10-17: reconstructed bodies 0x004185E0-0x00419A7F inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/*
 * Race loading screen, asset loading and level bundle setup routines.
 *
 * Reconstructed scope: 0x004185E0-0x00419A7F; original object boundary unproven
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "application/race_loading.h"
#include "audio/cd_audio.h"
/*
 * Draws the track loading screen and composes its progress text regions.
 *
 * Probable original compilation unit: 0x00418450-0x00418BD0
 * Compiler profile: MSVC 4.2 /O2 /G5
 */

#include "base_types.h"

extern int sprintf(char *destination, const char *format, ...);

extern void ResetRegionNodeChain(void);
extern void AppendRegionNode(
    int x,
    int row,
    int width,
    int vertical_offset,
    int remap_mode);
extern void RenderRegionNodeChainToBuffer(
    FtAddress32 target_base,
    int row_stride_bytes);
extern void UploadLevelPaletteAndSyncRenderState(void);
extern int MeasureLftTextWidth(const char *text, int font_slot);
extern int RenderLftText(
    const char *text,
    int font_slot,
    int x,
    int y);
extern int ConfigureSoftwareRenderTarget(
    FtAddress32 target,
    int width,
    int height,
    int parameter4,
    int bits_per_pixel);
extern int SoftwareRendererDispatch1C(
    int resource,
    const int *position,
    int transform);
extern void UpdateLoadingProgress(int scale);
extern int PresentFrameImpl(void);

#define FT_UCHAR_PTR(address) ((unsigned char *)(uintptr_t)(address))
#define FT_INT_AT(address) (*(int *)(uintptr_t)(address))
extern char g_FtString00494AC0[];
extern char g_FtString00495398[];
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern int g_FtShutdownRendererHandles[];
extern int g_FtAdditionalShutdownRendererHandle;
extern int g_FtSelectedTrackIndex;
extern int32_t g_FtSystemFontHandles[8];
/* Declaration order preserves MSVC 4.2 width-first products. */
extern int g_FtFrameHeight;
extern int g_FtFrameWidth;
extern FtAddress32 g_FtObservedAbsoluteData_00563C58;
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtFrameBuffer;
extern FtAddress32 g_FtRendererStateByOffset568C34;
extern uint8_t g_FtFunWinBtzBuffer[1431];
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

#define FT_TRACK_NAME_TEXTS g_FtString00494AC0
#define FT_LOADING_TEXTS g_FtString00495398
#define FT_PERCENT_FORMAT "%s"

#define FT_SOURCE_PICTURE g_FtSessionTrackedAllocationByOffset525E94
#define FT_COLOR_LOOKUP g_FtColorLookupTableByOffset525E64
#define FT_TRACK_LOADING_RESOURCE_A g_FtShutdownRendererHandles[0]
#define FT_TRACK_LOADING_RESOURCE_B g_FtShutdownRendererHandles[1]
#define FT_TRACK_LOADING_RESOURCE_C g_FtShutdownRendererHandles[2]
#define FT_TRACK_LOADING_RESOURCE_D g_FtShutdownRendererHandles[3]
#define FT_TRACK_LOADING_RESOURCE_E g_FtAdditionalShutdownRendererHandle
#define FT_SELECTED_TRACK_INDEX g_FtSelectedTrackIndex
#define FT_PROMPT_FONT_SLOT g_FtSystemFontHandles[1]
#define FT_BLUE_LIGHT_FONT_HANDLE g_FtSystemFontHandles[3]
#define FT_FRAME_WIDTH g_FtFrameWidth
#define FT_FRAME_HEIGHT g_FtFrameHeight
#define FT_LEVEL_DESCRIPTOR g_FtObservedAbsoluteData_00563C58
#define FT_RACE_LARGE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_FRAME_BUFFER g_FtFrameBuffer
#define FT_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_LANGUAGE_INDEX (*(int *)(g_FtFunWinBtzBuffer + 0x593))
#define FT_ACTIVE_COLOR_LOOKUP g_FtActiveColorLookupTableByOffset5C80A8

// FUNCTION: FUNWIN 0x004185E0
/*
 * Draws the localized track loading screen, including the background frame,
 * title text, loading caption, progress regions and final frame presentation.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void DrawTrackLoadingScreen(void)
{
    int locals[16];
    int index;
    int count;
    int width;
    int height;
    int value;
    int track_text_width;
    int loading_text_width;
    unsigned char *source;
    unsigned char *destination;
    unsigned char *lookup;
    char *text;
    const char *track_name;
    const char *loading_text;

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            source = FT_UCHAR_PTR(FT_SOURCE_PICTURE);
            destination = FT_UCHAR_PTR(FT_FRAME_BUFFER);
            destination[index] = source[index + 846];
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    UploadLevelPaletteAndSyncRenderState();

    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ConfigureSoftwareRenderTarget(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        8);

    locals[0] = 0;
    locals[1] = 0;
    SoftwareRendererDispatch1C(FT_TRACK_LOADING_RESOURCE_A, &locals[0], 0);

    width = FT_FRAME_WIDTH - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 8);
    locals[0] = width << 8;
    locals[1] = 0;
    SoftwareRendererDispatch1C(FT_TRACK_LOADING_RESOURCE_B, &locals[0], 0);

    locals[0] = 0;
    height = FT_FRAME_HEIGHT - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 12);
    locals[1] = height << 8;
    SoftwareRendererDispatch1C(FT_TRACK_LOADING_RESOURCE_C, &locals[0], 0);

    locals[0] = (FT_FRAME_WIDTH - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 8)) << 8;
    locals[1] = (FT_FRAME_HEIGHT - FT_INT_AT(FT_LEVEL_DESCRIPTOR + 12)) << 8;
    SoftwareRendererDispatch1C(FT_TRACK_LOADING_RESOURCE_D, &locals[0], 0);

    for (index = 0; index < 480000; ++index) {
        FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
    }

    FT_ACTIVE_COLOR_LOOKUP = FT_COLOR_LOOKUP;

    value = FT_LANGUAGE_INDEX;
    value = value * 8 - value;
    value += FT_SELECTED_TRACK_INDEX;
    value = (value + value * 2) * 5;
    track_name = FT_TRACK_NAME_TEXTS + value;
    /* The calls reuse one buffer; pending argument pushes shift ESP. */
    text = (char *)&locals[3];
    sprintf(text, FT_PERCENT_FORMAT, track_name);

    track_text_width = MeasureLftTextWidth((char *)&locals[3], FT_PROMPT_FONT_SLOT);

    ResetRegionNodeChain();
    AppendRegionNode(FT_FRAME_WIDTH / 3, 0, track_text_width, 18, 0);
    RenderRegionNodeChainToBuffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ResetRegionNodeChain();
    ConfigureSoftwareRenderTarget(FT_RACE_LARGE_WORK_BUFFER, 320, 320, 480, 8);
    RenderLftText((char *)&locals[3], FT_PROMPT_FONT_SLOT, FT_FRAME_WIDTH / 3 + 13, 30);

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            destination = FT_UCHAR_PTR(FT_FRAME_BUFFER) + index;
            source = FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER);
            value = source[index];
            value <<= 8;
            value += *destination;
            lookup = FT_UCHAR_PTR(FT_RENDERER_STATE);
            *destination = lookup[value];
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    index = 0;
    count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
    if (count > 0) {
        do {
            FT_UCHAR_PTR(FT_RACE_LARGE_WORK_BUFFER)[index] = 0;
            ++index;
            count = FT_FRAME_WIDTH * FT_FRAME_HEIGHT;
        } while (count > index);
    }

    value = FT_LANGUAGE_INDEX;
    value += value;
    value = (value + value * 2) * 5;
    loading_text = FT_LOADING_TEXTS + value;
    text = (char *)&locals[3];
    sprintf(text, FT_PERCENT_FORMAT, loading_text);

    loading_text_width = MeasureLftTextWidth((char *)&locals[3], FT_PROMPT_FONT_SLOT);

    AppendRegionNode(FT_FRAME_WIDTH / 3, 0, loading_text_width, 45, 1);
    AppendRegionNode(FT_FRAME_WIDTH / 3, 1, track_text_width, 45, 1);
    RenderRegionNodeChainToBuffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ResetRegionNodeChain();
    AppendRegionNode(FT_FRAME_WIDTH / 3, 0, loading_text_width, 95, 0);
    AppendRegionNode(FT_FRAME_WIDTH / 3, 1, track_text_width, 95, 0);
    RenderRegionNodeChainToBuffer(FT_RACE_LARGE_WORK_BUFFER, 320);

    ResetRegionNodeChain();
    FT_ACTIVE_COLOR_LOOKUP = FT_COLOR_LOOKUP;
    RenderLftText((char *)&locals[3], FT_BLUE_LIGHT_FONT_HANDLE, FT_FRAME_WIDTH / 3 + 13, 57);
    RenderLftText((char *)&locals[3], FT_PROMPT_FONT_SLOT, FT_FRAME_WIDTH / 3 + 13, 107);

    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    ConfigureSoftwareRenderTarget(
        FT_FRAME_BUFFER,
        FT_FRAME_WIDTH,
        FT_FRAME_WIDTH,
        FT_FRAME_HEIGHT,
        8);

    locals[0] = 11264;
    locals[1] = 256;
    FT_ACTIVE_COLOR_LOOKUP = FT_RENDERER_STATE;
    SoftwareRendererDispatch1C(FT_TRACK_LOADING_RESOURCE_E, &locals[0], 0);
    UpdateLoadingProgress(0);
    PresentFrameImpl();
}


typedef signed long int32_t;
typedef unsigned long uint32_t;
typedef unsigned char uint8_t;
typedef uint32_t FtAddress32;

extern int32_t g_FtFrameWidth;
extern FtAddress32 g_FtFrameBuffer;
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern char g_FtString00495398[];
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtRendererStateByOffset568C34;

#define g_FtSourcePictureBase g_FtSessionTrackedAllocationByOffset525E94
#define g_FtFontSlot g_FtSystemFontHandles[1]
#define g_FtSelectedTextRecord (*(int *)(g_FtFunWinBtzBuffer + 0x593))
#define g_FtTextRecordTable g_FtString00495398
#define g_FtCompositeSource g_FtRaceLargeWorkBufferByOffset563D40
#define g_FtCompositeLookup g_FtRendererStateByOffset568C34
#define FT_LOADING_FRAME_WIDTH g_FtFrameWidth

extern int32_t MeasureLftTextWidth(const char *text, int32_t font_slot);
extern void CompositeIndexedRectWithLookup(
    FtAddress32 source,
    int32_t source_x,
    int32_t source_y,
    int32_t source_right,
    int32_t source_bottom,
    FtAddress32 destination,
    int32_t destination_x,
    int32_t destination_y,
    FtAddress32 color_lookup,
    int32_t source_stride,
    int32_t destination_stride);
extern int32_t PresentFrameImpl(void);

// FUNCTION: FUNWIN 0x00418A10
void UpdateLoadingProgress(long scale)
{
    long x;
    long row;
    long offset;
    long index;
    long center_x;

    row = 0;
    do {
        x = 104;
        do {
            unsigned char *pixel_base;
            index = row * FT_LOADING_FRAME_WIDTH + x;
            pixel_base = (unsigned char *)(index + 0x34e);
            ((unsigned char *)g_FtFrameBuffer)[index] =
                pixel_base[(unsigned long)g_FtSourcePictureBase];
            ++x;
        } while (x < 295);
        ++row;
    } while (row < 27);

    offset = (long)((double)((MeasureLftTextWidth(g_FtTextRecordTable + g_FtSelectedTextRecord * 30, g_FtFontSlot) + 20) * scale) *
        0.011899999999999999);

    CompositeIndexedRectWithLookup(
        g_FtCompositeSource, 0, 50, FT_LOADING_FRAME_WIDTH / 3 + offset, 75,
        g_FtFrameBuffer, 0, 4, g_FtCompositeLookup, 320,
        FT_LOADING_FRAME_WIDTH);

    center_x = FT_LOADING_FRAME_WIDTH / 3 + offset;
    CompositeIndexedRectWithLookup(
        g_FtCompositeSource, center_x, 100, 320, 125,
        g_FtFrameBuffer, center_x, 4, g_FtCompositeLookup, 320,
        FT_LOADING_FRAME_WIDTH);

    PresentFrameImpl();
}

#include "reconstruction/absolute_symbols.h"

enum {
    FT_RACE_SMALL_WORK_BUFFER_SIZE = 0x13880,
    FT_RACE_LARGE_WORK_BUFFER_SIZE = 0x77880,
    FT_RACE_LARGE_WORK_BUFFER_OFFSET = 0x320,
    FT_RACE_PARTICIPANT_STORAGE_SIZE = 0x344,
    FT_OPEN_BINARY_READ = 0x8000,
    FT_PANORAMA_ALIGNMENT_BYTES = 0x10000,
    FT_SHADOW_ALIGNMENT_BYTES = 0x100,
    FT_GRAPHICS_WIDTH_320 = 320,
    FT_GRAPHICS_HEIGHT_200 = 200,
    FT_GRAPHICS_COLOR_DEPTH_8 = 8
};

extern int sprintf(char *destination, const char *format, ...);
extern int open(const char *path, int flags);
extern int read(int handle, void *buffer, unsigned int count);
extern int close(int handle);
extern long filelength(int handle);
extern void exit(int status);

extern int32_t CreateNamedMemoryArena(const char *name);
extern FtAddress32 AllocateNamedMemoryArenaBlock(
    FtAddress32 arena,
    uint32_t size);
extern void FatalOutOfMemory(void);
extern void DebugLog(const char *format, ...);
extern FtAddress32 LoadFileIntoTrackedAllocation(const char *path);
extern void ConfigureDefault320x200RenderTarget(void);
extern void DrawTrackLoadingScreen(void);
extern int32_t GraphicsBackendDispatch08(void);
extern void UpdateLoadingProgress(int progress);
extern void LoadPlacementData(void);
extern void LoadMeshData(void);
extern void LoadTextureData(void);
extern void LoadFonts(void);
extern void LoadUiPictureAssets(void);
extern void LoadSelectedTrackConfiguration(void);
extern int LoadLevelDataBundle(void);

extern uint32_t g_FtArenaAllocatedByteCountByOffset494960;
extern int32_t g_FtGraphicsWidth;
extern int32_t g_FtGraphicsHeight;
extern int32_t g_FtGraphicsColorDepth;
extern int32_t g_FtGraphicsOptionByOffset4BA6E4;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 g_FtAnimationSequenceTable;
extern long g_FtPaletteMode;
extern int32_t g_FtInitializationStatusByOffset54F970;
extern int32_t g_FtRaceModeByOffset55306C;
extern FtAddress32 g_FtRendererStateByOffset568C34;
extern char g_FtGraphicsErrorBufferAnchor[256];
extern FtAddress32 g_FtRaceSmallWorkBufferAByOffset563D90;
extern FtAddress32 g_FtRaceLargeWorkBufferByOffset563D40;
extern FtAddress32 g_FtRaceSmallWorkBufferBByOffset563D88;
extern FtAddress32 g_FtRenderDataByOffset5C43C0;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_FtArenaAllocatedByteCountByOffset494960
#define FT_CANNOT_USE_GRAPHICS_MODE_MESSAGE "Cannot use this graphics mode.\n"
#define FT_LEVEL_POS_FORMAT "LEVELS\\%s%s.POS"
#define FT_LEVEL_TAB_FORMAT "LEVELS\\%s%s.TAB"
#define FT_LEVEL_SHD_FORMAT "LEVELS\\%s%s.SHD"
#define FT_LEVEL_LOADING_ERROR_FORMAT "Error while loading %s\n"
#define FT_LEVEL_PIC_FORMAT "LEVELS\\%s%s.PIC"
#define FT_LEVEL_PAN_FORMAT "LEVELS\\%s%s.PAN"
#define FT_FILE_READ_ERROR_FORMAT "Error while trying to read %s\n"
#define FT_LEVEL_COL_FORMAT "LEVELS\\%s%s.COL"
#define FT_GRAPHICS_WIDTH g_FtGraphicsWidth
#define FT_GRAPHICS_HEIGHT g_FtGraphicsHeight
#define FT_GRAPHICS_COLOR_DEPTH g_FtGraphicsColorDepth
#define FT_GRAPHICS_OPTION g_FtGraphicsOptionByOffset4BA6E4
#define FT_COLOR_LOOKUP_TABLE g_FtColorLookupTableByOffset525E64
#define FT_SESSION_TRACKED_ALLOCATION g_FtSessionTrackedAllocationByOffset525E94
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_ANIMATION_SEQUENCE_TABLE g_FtAnimationSequenceTable
#define FT_LEVEL_COLOR_FILE_BUFFER g_FtLevelColorFileBuffer
#define FT_INITIALIZATION_STATUS g_FtInitializationStatusByOffset54F970
#define FT_RACE_MODE g_FtRaceModeByOffset55306C
#define FT_RENDERER_STATE g_FtRendererStateByOffset568C34
#define FT_GRAPHICS_ERROR_BUFFER (g_FtGraphicsErrorBufferAnchor)
#define FT_RACE_SMALL_WORK_BUFFER_A g_FtRaceSmallWorkBufferAByOffset563D90
#define FT_RACE_LARGE_WORK_BUFFER g_FtRaceLargeWorkBufferByOffset563D40
#define FT_RACE_SMALL_WORK_BUFFER_B g_FtRaceSmallWorkBufferBByOffset563D88
#define FT_LEVEL_SHADOW_DATA g_FtLevelShadowData
#define FT_RENDER_DATA g_FtRenderDataByOffset5C43C0
#define FT_ACTIVE_COLOR_LOOKUP_TABLE \
    g_FtActiveColorLookupTableByOffset5C80A8

#define FT_LEVEL_SHD_ALIGNED_ALLOCATION g_FtLevelShdAlignedAllocation

extern char g_FtTrackRegionName[128];
extern long g_FtGraphicsModeSelection;
extern char g_FtTrackDirectoryPrefix[64];
#define FT_TRACK_REGION_NAME g_FtTrackRegionName
#define FT_TRACK_DIRECTORY_PREFIX g_FtTrackDirectoryPrefix

extern FtAddress32 AllocateFromMemoryArena(
    FtAddress32 arena,
    uint32_t size);
// FUNCTION: FUNWIN 0x00418B20
void InitializeRaceSessionMemoryAndLoadLevel(void)
{
    FtAddress32 arena;
    FtAddress32 allocation;

    FT_ACTIVE_COLOR_LOOKUP_TABLE = FT_COLOR_LOOKUP_TABLE;
    arena = (FtAddress32)CreateNamedMemoryArena((const char *)0);
    FT_MAIN_MEMORY_ARENA = arena;

    FT_RACE_SMALL_WORK_BUFFER_A = AllocateFromMemoryArena(
        arena,
        FT_RACE_SMALL_WORK_BUFFER_SIZE);

    arena = FT_MAIN_MEMORY_ARENA;
    allocation = AllocateFromMemoryArena(arena, FT_RACE_LARGE_WORK_BUFFER_SIZE);
    FT_RACE_LARGE_WORK_BUFFER = allocation + FT_RACE_LARGE_WORK_BUFFER_OFFSET;

    arena = FT_MAIN_MEMORY_ARENA;
    FT_RACE_SMALL_WORK_BUFFER_B = AllocateFromMemoryArena(
        arena,
        FT_RACE_SMALL_WORK_BUFFER_SIZE);

    arena = FT_MAIN_MEMORY_ARENA;
    allocation = AllocateFromMemoryArena(
        arena,
        FT_RACE_PARTICIPANT_STORAGE_SIZE);
    g_FtRaceParticipantBase = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_RACE_PARTICIPANT_STORAGE_SIZE;
    if (allocation == 0u) {
        FatalOutOfMemory();
    }

    FT_RACE_MODE = 0;
    LoadSelectedTrackConfiguration();
    LoadLevelDataBundle();
}

#include "base_types.h"

void PrepareWorldObjectComponentsByOffset41B350(void);
void BuildTrackSurfaceGeometry(void);
void UpdateLoadingProgress(int32_t progress);
FtAddress32 InitializeRendererByteLookup(void);
void InitializeRaceCarsAndWheels(void);
void InitializeCarPhysicsByOffset41E730(void);
void InitializeGameAudioAssets(void);
void CreateWorldObjects(void);

// GLOBAL: FUNWIN 0x00563DC0
extern FtAddress32 g_FtCarStateBase;


// FUNCTION: FUNWIN 0x00418BD0
void InitializeWorldAssetsWithProgress(void)
{
    PrepareWorldObjectComponentsByOffset41B350();
    BuildTrackSurfaceGeometry();
    UpdateLoadingProgress(34);

    InitializeRendererByteLookup();
    UpdateLoadingProgress(40);

    InitializeRaceCarsAndWheels();
    UpdateLoadingProgress(46);

    InitializeCarPhysicsByOffset41E730();
    UpdateLoadingProgress(52);

    InitializeGameAudioAssets();
    UpdateLoadingProgress(60);

    CreateWorldObjects();
    UpdateLoadingProgress(70);
}


// GLOBAL: FUNWIN 0x00527F30
long g_FtObservedAbsoluteData_00527F30;

// GLOBAL: FUNWIN 0x00563D54
extern FtAddress32 g_FtCarMotionBase;

// GLOBAL: FUNWIN 0x00563DFC
extern FtAddress32 g_FtCarWorldObjectBase;





#include "reconstruction/absolute_symbols.h"

enum {
    FT_TIMED_MESSAGE_SLOT_BYTES = 120,
    FT_TIMED_MESSAGE_SLOT_COUNT = 5,
    FT_RACE_MODE_SINGLE_PLAYER = 2,
    FT_SESSION_STATE_SELECTING = 2,
    FT_SESSION_STATE_RACING = 4,
    FT_SESSION_ENTRY_FLAG_COUNT = 23
};

extern int sprintf(char *destination, const char *format, ...);

extern void BuildCyclicAnimationTranslationDeltas(void);
extern void LoadTrackTriangleData(void);
extern void UpdateLoadingProgress(int progress);
extern void InitializeDynamicWorldObjectPool(void);
extern void InitializeRaceRendererResources(void);
extern void InitializeRaceSessionState(void);
extern void RebuildSpecialLevelMeshRecords(void);
extern void LoadGhostCarRecording(void);
extern void LoadSrfLevelData(const char *path, FtAddress32 pool);
extern long ConfigureRaceGraphicsMode(void);
extern FtAddress32 AllocateFromMemoryArena(FtAddress32 arena, unsigned long size);
extern void FatalOutOfMemory(void);
extern long UpdateCdAudioStatus(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern long PlayCdAudioTrack(long track_number);
extern double ComputeFrameDelta(void);
extern void ResetRaceTimingState(void);

extern unsigned long g_FtArenaAllocatedByteCountByOffset494960;
extern int g_FtPendingMultiplayerEventCode;
extern int g_FtPendingMultiplayerParticipantIndex;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern int g_FtSelectedCdTrackNumberByOffset552E54;
extern int g_FtRaceModeByOffset552F10;
extern int g_FtObservedAbsoluteData_00552F18;
extern FtAddress32 g_FtTimedMessageSlotsAddress;
extern char g_FtTrackRegionName[128];
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern unsigned char g_FtObservedAbsoluteData_005531D0[176];
extern int g_FtHostQuitNotificationAge;
extern char g_FtTrackDirectoryPrefix[64];
extern uint8_t g_FtObservedAbsoluteData_00563C14[8];
extern int g_FtObservedAbsoluteData_00563D8C;
extern int g_FtHostRestartNotificationAge;
extern int g_FtSessionEntryFlags5C3240[237];
extern FtAddress32 g_FtWorldSpatialObjectPool;

#define FT_ARENA_ALLOCATED_BYTES g_FtArenaAllocatedByteCountByOffset494960
#define FT_LEVEL_SURFACE_FORMAT "LEVELS\\%s%s.SRF"
#define FT_CD_AUDIO_MEDIA_PRESENT (*(int *)&g_FtCdAudioStateStorage)
#define FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT \
    (*(int *)&g_FtCdAudioStateStorage)
#define FT_PENDING_MULTIPLAYER_EVENT_CODE g_FtPendingMultiplayerEventCode
#define FT_PENDING_MULTIPLAYER_PARTICIPANT_INDEX \
    g_FtPendingMultiplayerParticipantIndex
#define FT_RACE_CONTROL_TIME g_FtRaceControlTimeValueByOffset552E48
#define FT_SELECTED_CD_TRACK_NUMBER g_FtSelectedCdTrackNumberByOffset552E54
#define FT_RACE_MODE_STATE g_FtRaceModeByOffset552F10
#define FT_VOLATILE_RACE_MODE_STATE \
    (*(int *)&g_FtRaceModeByOffset552F10)
#define FT_SESSION_STAGE g_FtObservedAbsoluteData_00552F18
#define FT_VOLATILE_SESSION_STAGE \
    (*(int *)&g_FtObservedAbsoluteData_00552F18)
#define FT_TIMED_MESSAGE_SLOTS_ADDRESS g_FtTimedMessageSlotsAddress
#define FT_VOLATILE_TIMED_MESSAGE_SLOTS_ADDRESS \
    (*(FtAddress32 *)&g_FtTimedMessageSlotsAddress)
#define FT_TRACK_REGION_NAME g_FtTrackRegionName
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_RACE_PARTICIPANT_RECORDS g_FtObservedAbsoluteData_005531D0
#define FT_HOST_QUIT_NOTIFICATION_AGE g_FtHostQuitNotificationAge
#define FT_TRACK_DIRECTORY_PREFIX g_FtTrackDirectoryPrefix
#define FT_RACE_TRANSITION_STATE \
    (*(int *)(g_FtObservedAbsoluteData_00563C14 + 0x4))
#define FT_NETWORK_ROSTER_STATE g_FtObservedAbsoluteData_00563D8C
#define FT_HOST_RESTART_NOTIFICATION_AGE g_FtHostRestartNotificationAge
#define FT_SESSION_ENTRY_FLAGS g_FtSessionEntryFlags5C3240
#define FT_WORLD_SPATIAL_OBJECT_POOL g_FtWorldSpatialObjectPool

// FUNCTION: FUNWIN 0x00418C30
/*
 * Initializes the level surface, world records and per-race transient state.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void LoadLevelSurface(void)
{
    char surface_path[52];
    unsigned char *participant_record_cursor;
    int *session_entry_flag_cursor;
    int remaining_session_flags;
    int race_mode;
    int session_stage;
    int cd_audio_media_present;
    FtAddress32 timed_message_slots;

    BuildCyclicAnimationTranslationDeltas();
    LoadTrackTriangleData();
    UpdateLoadingProgress(75);

    participant_record_cursor = FT_RACE_PARTICIPANT_RECORDS;
    do {
        *(int *)participant_record_cursor = 0;
        participant_record_cursor += 16;
        *(int *)(participant_record_cursor - 12) = 0;
        *(int *)(participant_record_cursor - 8) = 0;
        *(int *)(participant_record_cursor - 4) = 0;
    } while (participant_record_cursor < FT_RACE_PARTICIPANT_RECORDS + 176);

    InitializeDynamicWorldObjectPool();
    UpdateLoadingProgress(78);
    InitializeRaceRendererResources();
    UpdateLoadingProgress(81);
    InitializeRaceSessionState();
    UpdateLoadingProgress(84);
    RebuildSpecialLevelMeshRecords();
    UpdateLoadingProgress(90);
    LoadGhostCarRecording();
    UpdateLoadingProgress(95);

    sprintf(
        surface_path,
        FT_LEVEL_SURFACE_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    LoadSrfLevelData(surface_path, FT_WORLD_SPATIAL_OBJECT_POOL);

    UpdateLoadingProgress(100);
    ConfigureRaceGraphicsMode();

    timed_message_slots = AllocateFromMemoryArena(
        FT_MAIN_MEMORY_ARENA,
        FT_TIMED_MESSAGE_SLOT_COUNT * FT_TIMED_MESSAGE_SLOT_BYTES);
    FT_TIMED_MESSAGE_SLOTS_ADDRESS = timed_message_slots;
    FT_ARENA_ALLOCATED_BYTE_COUNT += 600;
    if (timed_message_slots == 0) {
        FatalOutOfMemory();
    }

    race_mode = FT_VOLATILE_RACE_MODE_STATE;
    remaining_session_flags = race_mode;
    FT_RACE_TRANSITION_STATE = 0;
    FT_NETWORK_ROSTER_STATE = 0;
    if (remaining_session_flags != FT_RACE_MODE_SINGLE_PLAYER) {
        session_entry_flag_cursor = FT_SESSION_ENTRY_FLAGS;
        remaining_session_flags = FT_SESSION_ENTRY_FLAG_COUNT;
        FT_SESSION_STAGE = FT_SESSION_STATE_SELECTING;
        do {
            *session_entry_flag_cursor++ = 0;
            --remaining_session_flags;
        } while (remaining_session_flags != 0);
    } else {
        FT_SESSION_STAGE = FT_SESSION_STATE_RACING;
        FT_RACE_CONTROL_TIME = 0.0;
    }

    FT_PENDING_MULTIPLAYER_EVENT_CODE = 0;
    FT_PENDING_MULTIPLAYER_PARTICIPANT_INDEX = 0;
    FT_HOST_QUIT_NOTIFICATION_AGE = 0;
    FT_HOST_RESTART_NOTIFICATION_AGE = 0;
    session_stage = FT_VOLATILE_SESSION_STAGE;
    cd_audio_media_present = session_stage;
    if (cd_audio_media_present == FT_SESSION_STATE_RACING) {
        UpdateCdAudioStatus();
        cd_audio_media_present = FT_VOLATILE_CD_AUDIO_MEDIA_PRESENT;
        session_stage = cd_audio_media_present;
        if (session_stage == 1) {
            ReadCdAudioDiscTrackInformation();
            PlayCdAudioTrack(FT_SELECTED_CD_TRACK_NUMBER);
        }
    }

    ComputeFrameDelta();
    ResetRaceTimingState();
}


#define FT_PARTICIPANT(offset) \
    ((FtRaceParticipantRecord *)((unsigned char *)g_FtRaceParticipantBase + (offset)))
#define FT_TRACK_REGION_VALUE_80 g_FtGraphicsModeSelection
/* The configuration sources advance by four bytes independently of the record. */
#define FT_CONFIG_WORD(symbol, offset) \
    (*(long *)(void *)((unsigned char *)(symbol) + (offset)))

// FUNCTION: FUNWIN 0x00418DC0
/*
 * Loads level data files for the active race: COL, PAN, PIC, SHD, TAB and POS,
 * then dispatches placement, mesh, texture, font and panorama loaders.
 *
 * Parameters: none.
 * Returns zero when graphics initialization fails; callers ignore the result.
 * The original success path has no defined result assignment.
 */
int LoadLevelDataBundle(void)
{
    /* Original PIC buffer starts 60 bytes above the common path buffer. */
    char picture_path[52];
    char path[60];
    int file_handle;
    unsigned long file_size;

    sprintf(
        path,
        FT_LEVEL_COL_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        DebugLog(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_COLOR_FILE_BUFFER =
        AllocateNamedMemoryArenaBlock(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_LEVEL_COLOR_FILE_BUFFER == 0) {
        FatalOutOfMemory();
    }
    read(file_handle, (void *)FT_LEVEL_COLOR_FILE_BUFFER, file_size);
    close(file_handle);

    sprintf(
        path,
        FT_LEVEL_PAN_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        DebugLog(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_RENDERER_STATE = AllocateNamedMemoryArenaBlock(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_PANORAMA_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_PANORAMA_ALIGNMENT_BYTES;
    if (FT_RENDERER_STATE == 0) {
        FatalOutOfMemory();
    }
    FT_RENDERER_STATE =
        (FT_RENDERER_STATE + FT_PANORAMA_ALIGNMENT_BYTES - 1) & 0xffff0000u;
    read(file_handle, (void *)FT_RENDERER_STATE, file_size);
    close(file_handle);

    sprintf(
        picture_path,
        FT_LEVEL_PIC_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    FT_SESSION_TRACKED_ALLOCATION = LoadFileIntoTrackedAllocation(picture_path);
    if (FT_SESSION_TRACKED_ALLOCATION == 0) {
        DebugLog(FT_LEVEL_LOADING_ERROR_FORMAT, picture_path);
        exit(1);
    }

    ConfigureDefault320x200RenderTarget();
    FT_GRAPHICS_WIDTH = FT_GRAPHICS_WIDTH_320;
    FT_GRAPHICS_HEIGHT = FT_GRAPHICS_HEIGHT_200;
    FT_GRAPHICS_COLOR_DEPTH = FT_GRAPHICS_COLOR_DEPTH_8;
    FT_GRAPHICS_OPTION = 1;
    if (GraphicsBackendDispatch08() == 0) {
        sprintf(FT_GRAPHICS_ERROR_BUFFER, FT_CANNOT_USE_GRAPHICS_MODE_MESSAGE);
        FT_INITIALIZATION_STATUS = 1;
        return 0;
    }

    DrawTrackLoadingScreen();

    sprintf(
        path,
        FT_LEVEL_SHD_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        DebugLog(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_SHD_ALIGNED_ALLOCATION = AllocateNamedMemoryArenaBlock(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_PANORAMA_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_PANORAMA_ALIGNMENT_BYTES;
    if (FT_LEVEL_SHD_ALIGNED_ALLOCATION == 0) {
        FatalOutOfMemory();
    }
    FT_LEVEL_SHD_ALIGNED_ALLOCATION =
        (FT_LEVEL_SHD_ALIGNED_ALLOCATION + FT_PANORAMA_ALIGNMENT_BYTES - 1) &
        0xffff0000u;
    read(file_handle, (void *)FT_LEVEL_SHD_ALIGNED_ALLOCATION, file_size);
    close(file_handle);
    FT_RENDER_DATA = FT_LEVEL_SHD_ALIGNED_ALLOCATION;

    sprintf(
        path,
        FT_LEVEL_TAB_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        DebugLog(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_LEVEL_SHADOW_DATA = AllocateNamedMemoryArenaBlock(
        FT_MAIN_MEMORY_ARENA,
        file_size + FT_SHADOW_ALIGNMENT_BYTES);
    FT_ARENA_ALLOCATED_BYTE_COUNT =
        file_size + FT_ARENA_ALLOCATED_BYTE_COUNT +
        FT_SHADOW_ALIGNMENT_BYTES;
    if (FT_LEVEL_SHADOW_DATA == 0) {
        FatalOutOfMemory();
    }
    FT_LEVEL_SHADOW_DATA =
        (FT_LEVEL_SHADOW_DATA + FT_SHADOW_ALIGNMENT_BYTES - 1) & 0xffffff00u;
    read(file_handle, (void *)FT_LEVEL_SHADOW_DATA, file_size);
    close(file_handle);

    UpdateLoadingProgress(5);
    LoadPlacementData();
    UpdateLoadingProgress(12);
    LoadMeshData();
    UpdateLoadingProgress(18);
    LoadTextureData();
    UpdateLoadingProgress(25);

    sprintf(
        path,
        FT_LEVEL_POS_FORMAT,
        FT_TRACK_DIRECTORY_PREFIX,
        FT_TRACK_REGION_NAME);
    file_handle = open(path, FT_OPEN_BINARY_READ);
    if (file_handle < 0) {
        DebugLog(FT_FILE_READ_ERROR_FORMAT, path);
        exit(1);
    }
    file_size = filelength(file_handle);
    FT_ANIMATION_SEQUENCE_TABLE =
        AllocateNamedMemoryArenaBlock(FT_MAIN_MEMORY_ARENA, file_size);
    FT_ARENA_ALLOCATED_BYTE_COUNT += file_size;
    if (FT_ANIMATION_SEQUENCE_TABLE == 0) {
        FatalOutOfMemory();
    }
    read(file_handle, (void *)FT_ANIMATION_SEQUENCE_TABLE, file_size);
    close(file_handle);

    LoadFonts();
    LoadUiPictureAssets();
    UpdateLoadingProgress(30);
}


// FUNCTION: FUNWIN 0x00419250
/*
 * Reads the selected track settings, publishes race options, and fills the
 * participant records from the loaded configuration arrays.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void LoadSelectedTrackConfiguration(void)
{
    int non_computer_count;
    int file;
    long file_size;
    long value;
    long other_value;
    long third_value;
    long mode;
    unsigned char *display_code;
    long source_offset;
    unsigned char *name;
    long record_offset;
    int participant;
    int remaining_participants;
    long *control_type;

    file = open(g_FtObservedPointer_00494AB8, 32768);
    if (file < 0) {
        DebugLog("Error while trying to read %s\n", g_FtObservedPointer_00494AB8);
        _exit(1);
    }
    file_size = GetFileSizeByPath(g_FtObservedPointer_00494AB8);
    close(file);
    if (ReadExactFileSliceAtOffset(g_FtObservedPointer_00494AB8,
                                   g_FtFunWinBtzBuffer, file_size, 0) == 0) {
        DebugLog("LOAD ERROR\n");
        _exit(1);
    }

    switch ((unsigned long)(*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0x4))) {
    case 0: g_FtCdTrackSelectionByOffset527F6C = 0; break;
    case 1: g_FtCdTrackSelectionByOffset527F6C = 1; break;
    case 2: g_FtCdTrackSelectionByOffset527F6C = 2; break;
    case 3: g_FtCdTrackSelectionByOffset527F6C = 3; break;
    }

    value = g_FtCdTrackSelectionByOffset527F6C;
    if (value != 0) {
        g_FtSelectedTrackIndex = (*(long *)(g_FtFunWinBtzBuffer + 0xf3));
    } else {
        value = (*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0x8));
        other_value = value;
        value <<= 3;
        value -= other_value;
        other_value = (*(long *)(g_FtFunWinBtzBuffer + 0xf3));
        value += other_value;
        g_FtSelectedTrackIndex = g_FtObservedInitializedBlock_00498480[value];
    }

    SetSelectedTrackAssetNames();
    value = (*(long *)(g_FtFunWinBtzBuffer + 0x153));
    other_value = (*(long *)((g_FtFunWinBtzBuffer + 0x107) + 0x4));
    third_value = (*(long *)(g_FtFunWinBtzBuffer + 0x107));
    g_FtActiveCarCount = value;
    value = (*(long *)(g_FtFunWinBtzBuffer + 0x4));
    FT_TRACK_REGION_VALUE_80 = other_value;
    other_value = (*(long *)(g_FtFunWinBtzBuffer + 0x197));
    g_FtRaceRenderConfigurationGroup = third_value;
    (*(long *)(g_FtObservedAbsoluteData_00563C64 + 0x8)) = third_value;
    g_FtRaceModeByOffset55306C = value;
    third_value = (*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0xc));
    value = *(long *)(void *)(g_FtFunWinBtzBuffer + 347);
    g_FtRaceModeByOffset552F10 = other_value;
    g_FtObservedAbsoluteData_00553068 = third_value;
    other_value = (*(long *)((g_FtFunWinBtzBuffer + 0x107) + 0x8));
    third_value = (*(long *)((g_FtFunWinBtzBuffer + 0x107) + 0xc));
    g_FtPaletteMode = value;
    g_FtObservedAbsoluteData_00525E68 = other_value;
    value = (*(long *)((g_FtFunWinBtzBuffer + 0x107) + 0x10));
    other_value = (*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0x8));
    mode = (*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0xc));
    g_FtObservedAbsoluteData_00552E58 = third_value;
    third_value = (*(long *)((g_FtFunWinBtzBuffer + 0x4) + 0x10));
    (*(long *)(g_FtObservedAbsoluteData_00563BD0 + 0x10)) = value;
    g_FtOpponentConfigurationIndex = other_value;
    g_FtObservedAbsoluteData_00553084 = third_value;

    if (mode == 1 && g_FtCdTrackSelectionByOffset527F6C != 2) {
        g_FtObservedAbsoluteData_00553068 = 0;
    }
    if (g_FtCdTrackSelectionByOffset527F6C == 0) {
        g_FtObservedAbsoluteData_00553084 = 1;
    }

    if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == 0) {
        value = g_FtSelectedTrackIndex;
        third_value = (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124));
        g_FtSelectedCdTrackNumberByOffset552E54 =
            ((long *)((g_FtObservedAbsoluteData_00497CE8 + 108) + 0x144))[value];
        if (g_FtSelectedCdTrackNumberByOffset552E54 > third_value) {
            g_FtSelectedCdTrackNumberByOffset552E54 = third_value;
        }
    } else if ((*(long *)(g_FtFunWinBtzBuffer + 0xf7)) == -1) {
        g_FtSelectedCdTrackNumberByOffset552E54 =
            (long)(GenerateUnitRandomFloat() * (*(long *)((unsigned char *)&g_FtCdAudioStateStorage + 0x124)) +
                   1.0);
    } else {
        g_FtSelectedCdTrackNumberByOffset552E54 =
            (*(long *)(g_FtFunWinBtzBuffer + 0xf7));
    }

    value = (*(long *)((g_FtFunWinBtzBuffer + 0xfb) + 0x4));
    other_value = (*(long *)(g_FtFunWinBtzBuffer + 0xfb));
    g_FtObservedAbsoluteData_0054F958 = 6;
    g_FtObservedAbsoluteData_00527F20 = 100;
    value = (value + value * 4) * 2;
    (*(long *)(g_FtObservedAbsoluteData_0058A434 + 0x4)) = value;
    other_value = (other_value + other_value * 4) * 2;
    third_value = (*(long *)(g_FtObservedAbsoluteData_0058A434 + 0x4));
    g_FtObservedAbsoluteData_00527F30 = other_value;
    /* MSVC 4.2 hoists the zero arm between the first scale calculation and
     * its publication. Keep both arms to preserve the original scheduling. */
    if (third_value == 0) {
        g_FtObservedAbsoluteData_00563DBC = 0;
    } else {
        g_FtObservedAbsoluteData_00563DBC = 1;
    }

    participant = 0;
    if (g_FtActiveCarCount > 0) {
        source_offset = 0;
        display_code = (g_FtFunWinBtzBuffer + 347) + 36;
        name = (unsigned char *)(g_FtFunWinBtzBuffer + 0x1c) + 80;
        record_offset = 0;
        do {
            value = FT_CONFIG_WORD((g_FtFunWinBtzBuffer + 0x1c), source_offset);
            FT_PARTICIPANT(record_offset)->vehicle_id = value;
            other_value = FT_CONFIG_WORD(
                ((long *)((g_FtFunWinBtzBuffer + 0x1c) + 0x2c)),
                source_offset);
            FT_PARTICIPANT(record_offset)->value_0c = other_value;
            value = FT_CONFIG_WORD(
                ((long *)(g_FtFunWinBtzBuffer + 351)),
                source_offset);
            FT_PARTICIPANT(record_offset)->control_type = value;
            FT_PARTICIPANT(record_offset)->value_14 = 30;
            FT_PARTICIPANT(record_offset)->value_18 = 0;
            value = FT_CONFIG_WORD(
                ((long *)((g_FtFunWinBtzBuffer + 0x123) + 0x10)),
                source_offset);
            FT_CONFIG_WORD(g_FtObservedInitializedBlock_00497290,
                           source_offset) = value;
            sprintf(FT_PARTICIPANT(record_offset)->display_name,
                    "%s",
                    (char *)name);

            if (record_offset == 0 ||
                (record_offset == 76 && g_FtRaceModeByOffset55306C == 1)) {
                if (g_FtOpponentConfigurationIndex < 3) {
                    FT_PARTICIPANT(record_offset)->display_code[0] = display_code[0];
                    FT_PARTICIPANT(record_offset)->display_code[1] = display_code[1];
                } else {
                    FT_PARTICIPANT(record_offset)->display_code[0] = display_code[1];
                    FT_PARTICIPANT(record_offset)->display_code[1] = display_code[0];
                }
                FT_PARTICIPANT(record_offset)->display_code[2] = display_code[2];
                FT_PARTICIPANT(record_offset)->display_code[3] = display_code[3];
                FT_PARTICIPANT(record_offset)->display_code[4] = display_code[4];
                FT_PARTICIPANT(record_offset)->display_code[5] = display_code[5];
                FT_PARTICIPANT(record_offset)->display_code[6] = display_code[6];
                FT_PARTICIPANT(record_offset)->display_code[7] = display_code[7];
                FT_PARTICIPANT(record_offset)->value_08 =
                    FT_CONFIG_WORD((g_FtFunWinBtzBuffer + 0x123),
                                   source_offset);
                FT_PARTICIPANT(record_offset)->value_18 =
                    FT_CONFIG_WORD(
                        ((long *)((g_FtFunWinBtzBuffer + 0x123) + 0x8)),
                        source_offset);
            }
            source_offset += 4;
            display_code += 8;
            name += 15;
            record_offset += 76;
            ++participant;
        } while (participant < g_FtActiveCarCount);
    }

    non_computer_count = 0;
    remaining_participants = g_FtActiveCarCount;
    if (remaining_participants > 0) {
        control_type = (long *)(void *)((unsigned char *)g_FtRaceParticipantBase + 4);
        do {
            if (*control_type != 1) {
                ++non_computer_count;
            }
            control_type = (long *)((unsigned char *)control_type + 76);
            --remaining_participants;
        } while (remaining_participants != 0);
    }
    if (non_computer_count > 1) {
        g_FtObservedAbsoluteData_00553068 = 0;
    }
    (*(long *)(g_FtObservedAbsoluteData_0054F988 + 0x4)) =
        g_FtRaceModeByOffset55306C + 1;
    (*(int *)(g_FtFunWinBtzBuffer + 0x593)) = 5;
}


#define FT_VEHICLE_TUNING g_FtVehicleTuningTable
#define FT_VEHICLE_CODES g_FtVehicleCodeTable
#define FT_COMPUTER_ASSIGNMENTS g_FtComputerVehicleAssignmentTable
#define FT_SETUP_VALUES g_FtVehicleSetupValueTable
#define FT_SETUP_LOOKUP g_FtVehicleSetupLookupTable
#define FT_OPPONENT_CONFIGURATION g_FtOpponentConfigurationIndex
#define FT_PARTICIPANTS \
    ((FtVehicleParticipantPartial *)(uintptr_t)g_FtRaceParticipantBase)
#define FT_CARS ((FtVehicleSetupCarPartial *)(uintptr_t)g_FtCarStateBase)
#define FT_ACTIVE_CAR_COUNT g_FtActiveCarCount


// FUNCTION: FUNWIN 0x00419690
/* Assign unused vehicle IDs to computer participants, publish their labels,
 * then initialize their setup and tuning. Parameters: none. Returns: nothing. */
void ConfigureRaceParticipantVehicles(void)
{
    /* Keep the participant index separate from the scan counters: MSVC 4.2
     * can then load both loop counters before publishing either increment.
     * Five stack-displacement bytes still differ from the original. */
    struct {
        long participant_offset;
        long player_count;
    } scan;
    long participant_index;
    /* This declaration order preserves the original first-pass register use. */
    long player_vehicle_ids[FT_PARTICIPANT_COUNT_LIMIT];
    long *control_cursor;
    long remaining;
    long *destination;
    long candidate_is_unused;
    long initial_count;
    long computer_index, replacement_index;
    /* This order retains EDI for the flag and EBP for the search cursor. */
    long *search_cursor;
    long candidate_vehicle;
    long search_index;
    long car_offset, zero;
    const int32_t *assignment_cursor;
    FtVehicleParticipantPartial *participant;

    scan.player_count = 0;
    initial_count = FT_ACTIVE_CAR_COUNT;
    if (initial_count > 0) {
        control_cursor = (long *)(void *)FT_PARTICIPANTS+1;
        destination = player_vehicle_ids;
        remaining = initial_count;
        do {
            if (*control_cursor == 0 || *control_cursor == 2) {
                *destination++ = control_cursor[-1];
                ++scan.player_count;
            }
            control_cursor += 19;
            --remaining;
        } while (remaining != 0);
    }
    computer_index = 0;
    replacement_index = 5;
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1) {
                candidate_is_unused = 1;
                if (scan.player_count > 0) {
                    search_cursor = player_vehicle_ids;
                    candidate_vehicle = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+computer_index];
                    remaining = scan.player_count;
                    do {
                        if (*search_cursor == candidate_vehicle)
                            candidate_is_unused = 0;
                        ++search_cursor;
                        --remaining;
                    } while (remaining != 0);
                }
                if (candidate_is_unused == 0) {
                    search_index = 0;
                    if (scan.player_count > 0) {
                        assignment_cursor = &FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+replacement_index];
                        do {
                            candidate_vehicle = *assignment_cursor;
                            if (player_vehicle_ids[search_index] == candidate_vehicle) {
                                ++assignment_cursor;
                                ++replacement_index;
                                search_index = -1;
                            }
                            ++search_index;
                        } while (search_index < scan.player_count);
                    }
                    /* Use the old index before advancing it. MSVC schedules
                     * INC first and retains -1 in the address calculation. */
                    participant->vehicle_id_00 = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+replacement_index];
                    ++replacement_index;
                } else {
                    participant->vehicle_id_00 = FT_COMPUTER_ASSIGNMENTS[FT_OPPONENT_CONFIGURATION*10+computer_index];
                }
                ++computer_index;
            }
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1)
                sprintf(participant->display_code_3c,"%s",&FT_VEHICLE_CODES[participant->vehicle_id_00*4]);
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
    zero = 0;
    participant_index = 0;
    if (FT_ACTIVE_CAR_COUNT > participant_index) {
        car_offset = 0;
        scan.participant_offset = 0;
        do {
            participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
            if (participant->control_type_04 == 1) {
                *(long *)(void *)((unsigned char *)FT_CARS+car_offset+0x524) =
                    FT_SETUP_VALUES[FT_SETUP_LOOKUP[participant->vehicle_id_00]+FT_OPPONENT_CONFIGURATION*11];
                participant = (FtVehicleParticipantPartial *)(void *)((unsigned char *)FT_PARTICIPANTS+scan.participant_offset);
                FT_VEHICLE_TUNING[participant->vehicle_id_00*9+5] = FT_OPPONENT_CONFIGURATION*0.19+0.4;
            } else {
                *(long *)(void *)((unsigned char *)FT_CARS+car_offset+0x524) = zero;
            }
            car_offset += 18508;
            scan.participant_offset += 76;
            ++participant_index;
        } while (FT_ACTIVE_CAR_COUNT > participant_index);
    }
}


#define FT_SELECTED_TRACK_INDEX g_FtSelectedTrackIndex
#define FT_TRACK_REGION_NAME g_FtTrackRegionName
#define FT_TRACK_LEVEL_NAME g_FtTrackLevelName
#define FT_TRACK_DIRECTORY_PREFIX g_FtTrackDirectoryPrefix
#define FT_TRACK_DIRECTORY_ICELAND "ICELAND\\"
#define FT_TRACK_REGION_ICELAND "ICELAND"
#define FT_TRACK_NAME_CAPE_THOR "CAPETHOR"
#define FT_TRACK_DIRECTORY_CANADA "CANADA\\"
#define FT_TRACK_REGION_CANADA "CANADA"
#define FT_TRACK_NAME_MOOSE_JAW "MOOSEJAW"
#define FT_TRACK_DIRECTORY_USA "USA\\"
#define FT_TRACK_REGION_USA "USA"
#define FT_TRACK_NAME_GOLD_RUSH "GOLDRUSH"
#define FT_TRACK_DIRECTORY_CARIB "CARIB\\"
#define FT_TRACK_REGION_CARIB "CARIB"
#define FT_TRACK_NAME_SNAKE_ISL "SNAKEISL"
#define FT_TRACK_DIRECTORY_AUSTRIA "AUSTRIA\\"
#define FT_TRACK_REGION_AUSTRIA "AUSTRIA"
#define FT_TRACK_NAME_YODEL_PEA "YODELPEA"
#define FT_TRACK_DIRECTORY_JAPAN "JAPAN\\"
#define FT_TRACK_REGION_JAPAN "JAPAN"
#define FT_TRACK_NAME_TOKYO_BUL "TOKYOBUL"
#define FT_TRACK_DIRECTORY_BRAZIL "BRAZIL\\"
#define FT_TRACK_REGION_BRAZIL "BRAZIL"
#define FT_TRACK_NAME_LOST_RUIN "LOSTRUIN"

#define FT_SET_TRACK_NAMES(directory, region, level) \
    sprintf(FT_TRACK_DIRECTORY_PREFIX, directory); \
    sprintf(FT_TRACK_REGION_NAME, region); \
    sprintf(FT_TRACK_LEVEL_NAME, level)

// FUNCTION: FUNWIN 0x004198C0
void SetSelectedTrackAssetNames(void)
{
    if (FT_SELECTED_TRACK_INDEX == 5) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_ICELAND,
            FT_TRACK_REGION_ICELAND,
            FT_TRACK_NAME_CAPE_THOR);
    }
    if (FT_SELECTED_TRACK_INDEX == 0) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_CANADA,
            FT_TRACK_REGION_CANADA,
            FT_TRACK_NAME_MOOSE_JAW);
    }
    if (FT_SELECTED_TRACK_INDEX == 1) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_USA,
            FT_TRACK_REGION_USA,
            FT_TRACK_NAME_GOLD_RUSH);
    }
    if (FT_SELECTED_TRACK_INDEX == 2) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_CARIB,
            FT_TRACK_REGION_CARIB,
            FT_TRACK_NAME_SNAKE_ISL);
    }
    if (FT_SELECTED_TRACK_INDEX == 4) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_AUSTRIA,
            FT_TRACK_REGION_AUSTRIA,
            FT_TRACK_NAME_YODEL_PEA);
    }
    if (FT_SELECTED_TRACK_INDEX == 6) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_JAPAN,
            FT_TRACK_REGION_JAPAN,
            FT_TRACK_NAME_TOKYO_BUL);
    }
    if (FT_SELECTED_TRACK_INDEX == 3) {
        FT_SET_TRACK_NAMES(
            FT_TRACK_DIRECTORY_BRAZIL,
            FT_TRACK_REGION_BRAZIL,
            FT_TRACK_NAME_LOST_RUIN);
    }
}

/* Data of this object in original address order, moved from the
 * reconstruction scaffolding (original .data layout). */


/* Defined by game_lifecycle_graphics.c (0x00494AB8). */
extern char *g_FtObservedPointer_00494AB8;

/* Defined by game_lifecycle_graphics.c (0x00494AC0). */
extern char g_FtString00494AC0[632];

/* Defined by game_lifecycle_graphics.c (0x00495398). */
extern char g_FtString00495398[184];

/* Defined by game_lifecycle_graphics.c (0x00498480). */
extern long g_FtObservedInitializedBlock_00498480[38];

/* End of moved data. */
