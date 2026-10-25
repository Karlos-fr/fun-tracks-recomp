#ifndef FUNTRACKS_RACE_SESSION_H
#define FUNTRACKS_RACE_SESSION_H

#include "base_types.h"
#include "simulation/car.h"

void SelectRaceRenderConfiguration(void);
void ApplyRaceRendererResourceSet(void);
void ResetRaceTimingState(void);
void InitializeGameAudioAssets(void);
void InitializeRaceSessionState(void);
void RebuildSpecialLevelMeshRecords(void);
void Initialize800x405ByteBandLookup(void);
void LoadGhostCarRecording(void);
void ReloadSessionResources(void);
void ReleaseRendererSessionResourcesByOffset420980(void);

typedef struct FtPlacementMeshRecord {
    uint32_t unknown_00;
    uint32_t mesh_index;
    int32_t type;
    uint32_t unknown_0c[2];
} FtPlacementMeshRecord;

typedef struct FtPlacementMeshRecordTable {
    int32_t count;
    FtPlacementMeshRecord records[1];
} FtPlacementMeshRecordTable;


extern long g_FtRaceRenderConfigurationPreset0[8];
extern long g_FtRaceRenderConfigurationPreset1[8];
extern long g_FtRaceRenderConfigurationPreset2[8];
extern long g_FtRaceRenderConfigurationGroup;
extern long g_FtRaceModeByOffset55306C;
extern long g_FtRaceDisplayModeCode;
extern long g_FtRaceRenderConfigurationIndexTable[];
extern FtAddress32 g_FtActiveRaceRenderConfiguration;
extern long g_FtRaceRenderConfigurationIndex;
extern void SelectRaceRenderConfiguration(void);
extern long SoftwareRendererDispatch20(void *descriptor, unsigned long current_handle);
extern FtAddress32 g_FtSPanGfxPicData;
extern FtAddress32 g_FtNPanGfxPicData;
extern FtAddress32 g_FtHPan1PicData;
extern FtAddress32 g_FtHPan2PicData;
extern FtAddress32 g_FtSSignsPicData;
extern FtAddress32 g_FtNSignsPicData;
extern FtAddress32 g_FtHSignsPicData;
extern long *g_FtObservedAbsoluteData_00563D94;
extern FtAddress32 g_FtObservedAbsoluteData_00553780;
extern long g_FtObservedAbsoluteData_00563BF8;
extern unsigned char g_FtObservedAbsoluteData_005285E0[536];
extern unsigned char g_FtObservedAbsoluteData_004974D8[];
extern unsigned char g_FtObservedAbsoluteData_00497718[];
extern unsigned char g_FtObservedAbsoluteData_00497958[];
extern unsigned char g_FtObservedAbsoluteData_00497C08[];
extern unsigned char g_FtObservedAbsoluteData_00497C78[];
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern FtAddress32 g_FtSystemGraphicsData;
extern FtAddress32 g_FtSystemGraphics2Data;
extern FtAddress32 g_FtPokalPicData;
extern long g_FtRaceClockBaselineMilliseconds;
extern double g_FtCurrentLapRecordTime;
/* Keep this order with g_FtActiveCarCount for the elimination loop CMP. */
extern long g_FtObservedCarIndex;
/* MSVC 4.2 uses this declaration order for the ghost-save comparison. */
extern unsigned char g_FtObservedAbsoluteData_005A20E0[4];
extern FtAddress32 g_FtCarStateBase;
extern long g_FtApplicationClockMilliseconds;
extern unsigned long g_FtArenaAllocatedByteCountByOffset494960;
extern long g_FtGamePaused;
extern long g_FtActiveCarCount;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern double g_FtGhostFrameTime;
extern long g_FtPendingMultiplayerEventCode;
extern char g_FtTrackRegionName[128];
extern FtAddress32 g_FtRaceParticipantBase;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern long g_FtRaceSetupStateByOffset5530A8;
extern long g_FtGhostRecordingBufferFull;
extern long g_FtRaceFrameCounter;
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern long g_FtRaceTimingState;
extern long g_FtPauseMenuSelectionByOffset563C04;
extern long g_FtSimulationThresholdReached;
extern FtAddress32 g_FtGhostFrameBuffer;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern long g_FtConfirmationPromptMode;
extern long g_FtParticipantQuitHandled[8];
extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_FtObservedAbsoluteData_00525E18[24];
extern unsigned char g_FtObservedAbsoluteData_00527F40[44];
extern unsigned char g_FtObservedAbsoluteData_005285C4[16];
extern unsigned char g_FtObservedAbsoluteData_0054F948[8];
extern unsigned char g_FtObservedAbsoluteData_0054F974[8];
extern unsigned char g_FtObservedAbsoluteData_0054F988[4];
extern unsigned char g_FtObservedAbsoluteData_0054F9A0[8];
extern unsigned char g_FtObservedAbsoluteData_0054F9D0[4];
extern unsigned char g_FtObservedAbsoluteData_00553070[12];
extern unsigned char g_FtObservedAbsoluteData_005531B8[4];
extern unsigned char g_FtObservedAbsoluteData_005531C0[16];
extern unsigned char g_FtObservedAbsoluteData_00563BD0[8];
extern unsigned char g_FtObservedAbsoluteData_00563C30[12];
extern unsigned char g_FtObservedAbsoluteData_00563C64[12];
extern unsigned char g_FtObservedAbsoluteData_00563D00[32];
extern unsigned char g_FtObservedAbsoluteData_00563D44[16];
extern unsigned char g_FtObservedAbsoluteData_00563E08[8];
extern long g_FtSelectedTrackIndex;
extern unsigned char g_FtOpaqueZeroFillRegion_005A2070[80];
extern FtAddress32 AllocateFromMemoryArena(FtAddress32 arena_index, unsigned long size);
extern void FatalOutOfMemory(void);
extern void ReleaseNestedAllocationRecordTable(void);
extern void BuildNestedAllocationRecordFromLevelMesh(
    unsigned int *mesh_record,
    int mode);
extern unsigned long *g_FtLevelMeshData;
extern FtAddress32 g_FtAnimatedObjectCountPointer;
extern int sprintf(char *destination, const char *format, ...);
extern void exit(int status);
extern int InitializeSoundSystem(void *configuration);
extern int LoadSoundResourceDirectorySlot(const char *path, int bank, int slot);
extern FtAddress32 LoadFileIntoTrackedAllocation(const char *path);
extern int InitializeDefaultSoundRequest(void *request);
extern int SetSoundOutputLevel(long level);
extern long StartPositionalSound(
    long kind,
    long index,
    long flag,
    long unknown_negative,
    long level,
    long range,
    long zero,
    float x,
    float y);
extern long ReleaseTrackedAllocation(unsigned long mode, FtAddress32 block);
extern char g_FtCarAssetDirectoryName[32];
extern char g_FtString00494A50[11][9];
extern char *g_FtString00494AB4;
extern char g_FtString00497270[32];
extern unsigned char g_FtObservedAbsoluteData_00527F20[4];
extern unsigned char g_FtObservedAbsoluteData_0054F958[8];
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern unsigned char g_FtObservedAbsoluteData_005530D0[10];
extern unsigned char g_FtObservedAbsoluteData_005532D0[28];
extern long g_PerCarRecordProcessed[8]; /* 0x00553010 */
extern unsigned char g_FtObservedAbsoluteData_0058A434[8];
extern unsigned char g_FtObservedAbsoluteData_0058C8A8[4];
extern char g_FtTrackDirectoryPrefix[64];
extern int sprintf(char *buffer, const char *format, ...);
extern int DebugLog(const char *format, ...);
extern FtAddress32 CreateNamedMemoryArena(const char *name);
extern int ReadExactFileSliceAtOffset(
    const char *file_name,
    void *destination,
    unsigned long byte_count,
    long offset);
extern long ReleaseNamedMemoryArena(long arena_index);
extern long AllocateWorldSpatialObject(
    void *owner_transform,
    void *mesh_bounds,
    long user,
    long field_1e,
    long field_20,
    long radius,
    long field_24);
extern unsigned char g_FtObservedAbsoluteData_00525E44[4];
extern char g_FtTrackLevelName[12];
extern unsigned char g_FtObservedAbsoluteData_0058A450[16];
extern long g_FtGhostPlaybackCarIndex;
extern FtAddress32 g_FtGhostObjectTransforms;
extern FtAddress32 g_FtCarMeshAssetTableAnchor;
extern FtAddress32 g_FtGhostWheelMeshTableAnchor[44];
extern unsigned char g_FtObservedAbsoluteData_00553300[176];
extern unsigned char g_FtObservedAbsoluteData_005533B0[176];
extern uint8_t g_FtObservedAbsoluteData_00525E68[44];
extern unsigned char g_FtOpaqueZeroFillRegion_00525E98[8328];
extern long g_FtGhostBodyMeshVertexCount[2000];
extern FtAddress32 g_FtByteBandLookupBase;
extern FtAddress32 g_FtByteBandLookupArenaIndex;
extern long GraphicsBackendDispatch30(unsigned long state_address);
extern long PresentFrame(void);
extern long StopCdAudioPlayback(void);
extern void ReleaseLoadedSrfBuffer(void);
extern void ReleaseRendererSessionResourcesByOffset420980(void);
extern long ReleaseFiveGlobalWorkAllocations(void);
extern void ShutdownWorldMemoryPools(void);
extern long ShutdownSoundSystem(void);
extern void SaveFunWinBtzState(void);
extern long ReleaseTrackedAllocation(
    unsigned long arena_index,
    FtAddress32 allocation);
extern long ReleaseLftFont(long font_index);
extern long WriteExactFileContents(
    const char *file_name,
    void *destination,
    long byte_count);
extern float GenerateUnitRandomFloat(void);
extern unsigned char g_FtGraphicsBackendConfigBlock[768];
extern FtAddress32 g_FtSessionTrackedAllocationByOffset525E94;
extern unsigned char g_FtFunWinBtzBuffer[1431];
extern long g_FtRaceModeByOffset552F10;
extern FtAddress32 g_FtFrameBuffer;


/* Session control, persistence and simulation views. */
enum {
    FT_TRACK_RECORD_STRIDE = 0x78,
    FT_CAR_TRACK_RECORD_OFFSET = 0x3A4,
    FT_CAR_LAP_RECORD_OFFSET = 0x3B4,
    FT_CAR_LAP_ONE_OFFSET = 0x3BC,
    FT_CAR_LAP_TWO_OFFSET = 0x3C4,
    FT_CAR_LAP_THREE_OFFSET = 0x3CC
};

extern long CloseCdAudioDevice(void);

extern int32_t ShutdownJoystickInput(void);

extern int32_t ShutdownDebugLog(void);

extern int32_t g_FtFrameRateSampleTotal;

extern int32_t g_FtFrameRateSampleCount;

extern uint32_t g_FtShutdownRendererHandles[4];

extern uint32_t g_FtAdditionalShutdownRendererHandle;

extern int32_t g_FtCurrentFrameRate;

extern double g_FtRaceElapsedSeconds;

extern double g_FtPreviousScaledFrameClock;

#pragma pack(push, 4)
typedef struct FtRaceTimingCarPartial {
    uint8_t unknown_0000[0x528];
    int32_t timing_gate_0528;
    uint8_t unknown_052c[0x4844 - 0x052c];
    int32_t countdown_4844;
    uint8_t unknown_4848[0x484C - 0x4848];
} FtRaceTimingCarPartial;
#pragma pack(pop)


extern double ComputeFrameDelta(void);

extern void ResetRaceTimingState(void);

extern void UpdateEligibleCarRaceTimes(void);

extern long ConfigureRaceGraphicsMode(void);

extern double g_FtRaceControlTimeValueByOffset552E48;

extern double g_FtSimulationFrameDelta;

#pragma pack(push, 4)
typedef struct FtRaceParticipantControlPartial {
    uint8_t unknown_00[0x08];
    int32_t control_mode_08;
    uint8_t unknown_0c[0x4C - 0x0C];
} FtRaceParticipantControlPartial;
#pragma pack(pop)


extern int32_t g_FtActiveRaceParticipantIndex;

#pragma pack(push, 4)
typedef struct FtRaceCarState20EA0 {
    unsigned char pad_0000[0x39c];
    long field_039c;              /* 0x039c */
    long field_03a0;              /* 0x03a0 */
    unsigned char pad_03a4[0x184];
    long field_0528;              /* 0x0528 */
} FtRaceCarState20EA0;
#pragma pack(pop)



extern double g_FtDynamicWorldObjectDistanceGateValue;


extern long g_FtMode7OutputFlag;


extern long g_FtPendingMultiplayerParticipantIndex;

extern long g_FtSelectedCdTrackNumberByOffset552E54;

extern long g_FtObservedAbsoluteData_00552F18;

extern long g_FtRaceParticipantCountByOffset552F28;

extern long g_FtFrameWidth;

extern long g_FtHostQuitNotificationAge;

extern uint8_t g_FtObservedAbsoluteData_00563C14[8];

extern long g_FtFrameHeight;


extern long g_FtHostRestartNotificationAge;

extern long g_FtMode7ConfirmEnabled;

extern long g_FtObservedAbsoluteData_00563D8C;

extern long g_FtObservedAbsoluteData_00563DBC;

extern long g_FtCarSoundReferenceVariant;


extern long GetKeyboardKeyState(long key_code);

extern void ApplyRaceRendererResourceSet(void);

extern void ConfigureRaceViewportsAndRasterizer(void);

extern void UpdateRaceParticipantRankings(void);

extern void SaveIndexedFramebufferScreenshot(void);

extern void ClearDirectSoundOutputBufferForwarder(void);

extern long UpdateCdAudioStatus(void);

extern long ReadCdAudioDiscTrackInformation(void);

extern long PlayCdAudioTrack(long track_number);

#pragma pack(push, 4)
typedef struct FtActiveParticipantControl21BC0 {
    unsigned char pad_00[0x08];
    long control_mode_08;         /* 0x08 */
    long field_0c;                /* 0x0c */
    unsigned char pad_10[0x08];
    long field_18;                /* 0x18 */
    unsigned char key_1c;          /* 0x1c */
    unsigned char key_1d;          /* 0x1d */
    unsigned char key_1e;          /* 0x1e */
    unsigned char key_1f;          /* 0x1f */
    unsigned char key_20;          /* 0x20 */
    unsigned char key_21;          /* 0x21 */
    unsigned char key_22;          /* 0x22 */
    unsigned char key_23;          /* 0x23 */
    long last_key_24;             /* 0x24 */
    long last_key_28;             /* 0x28 */
    unsigned char pad_2c[0x20];
} FtActiveParticipantControl21BC0;

typedef struct FtActiveCarControl21BC0 {
    unsigned char pad_000[0x27c];
    long field_27c;               /* 0x27c */
    unsigned char pad_280[0x0c4];
    long field_344;               /* 0x344 */
    unsigned char pad_348[0x00c];
    long field_354;               /* 0x354 */
    long field_358;               /* 0x358 */
    long field_35c;               /* 0x35c */
    unsigned char pad_360[0x004];
    long field_364;               /* 0x364 */
    unsigned char pad_368[0x03c];
    double field_3a4;             /* 0x3a4 */
    unsigned char pad_3ac[0x180];
    long field_52c;               /* 0x52c */
    long field_530;               /* 0x530 */
    unsigned char pad_534[0x008];
    long field_53c;               /* 0x53c */
    unsigned char pad_540[0x018];
    long field_558;               /* 0x558 */
    unsigned char pad_55c[0x048];
    long field_5a4;               /* 0x5a4 */
    unsigned char pad_5a8[0x3fc];
    long field_9a4;               /* 0x9a4 */
    double field_9a8;             /* 0x9a8 */
} FtActiveCarControl21BC0;
#pragma pack(pop)


extern void UpdateActiveCarSimulation(long a, long b, long c, long d);

extern void UpdateCarDirectionState(long participant_index);

enum {
    FT_GHOST_FRAME_COUNT = 0x5460,
    FT_GHOST_FRAME_SIZE = 0x0E,
    FT_CAR_STATE_STRIDE = 0x484C
};

#pragma pack(push, 2)
typedef struct FtGhostCarFrame {
    int16_t position_00;
    int16_t position_02;
    int16_t position_04;
    int16_t angle_06;
    int16_t angle_08;
    int16_t angle_0a;
    int16_t state_0c;
} FtGhostCarFrame;
#pragma pack(pop)

#pragma pack(push, 4)
typedef struct FtGhostRecordingCarPartial {
    double position_00;
    double position_08;
    double position_10;
    uint8_t unknown_018[0xF8 - 0x18];
    double angle_f8;
    double angle_100;
    double angle_108;
    double angle_110;
    uint8_t unknown_118[0x354 - 0x118];
    int32_t state_flag_354;
    uint8_t unknown_358[0x364 - 0x358];
    int32_t state_364;
    uint8_t unknown_368[0x374 - 0x368];
    int32_t state_374;
    int32_t state_flag_378;
    uint8_t unknown_37c[FT_CAR_STATE_STRIDE - 0x37C];
} FtGhostRecordingCarPartial;
#pragma pack(pop)


extern int32_t g_FtRaceParticipantCountByOffset5287F8;

extern double WrapAngleRadians(double angle);

extern int _ftol(void);



extern unsigned char g_FtObservedInitializedBlock_004929F8[232];

extern FtAddress32 g_FtWorldObjectComponentTable;

extern FtAddress32 g_FtCarMotionBase;

extern FtAddress32 g_FtCarAuxiliaryStateBase;

extern long g_FtObservedAbsoluteData_005C53A8;

extern unsigned char *g_FtWorldRendererState;

extern void ChangeCarMeshForState(long car_index, long value);

extern void UpdateCarRaceState(long car_index);

extern void IntegrateCarPlanarPosition(long car_index);

extern void UpdateCarVerticalTransition(long car_index);

extern void UpdateCarPlanarMotion(void *body, long field_270, double scale);

extern void EmitCarRecoverySoundAndParticles(long car_index);

extern void UpdateCarPlanarResponse(long car_index);

extern void TransformCarPlanarPoints(void *body, double value);

extern void HandleRaceElimination(void);

extern void RebuildCarMesh(long car_index);

extern long UpdateScriptPlayerObjectTransforms(void *body_a, void *body_b);

extern void EmitCarImpactSoundAndParticles(long car_index, long other_index);

extern void CollectNearbyWorldSpatialObjects(void);

extern long CollectNearbyTrackCollisionGeometry(long, long, long, long, long);

extern void UpdateScriptPlayerAnimation(void *body, void *car_field, long value);

extern double WrapValueToPeriod(double value, double period);

extern void UpdateActiveCarSimulation(long control_a, long control_b,
    long control_c, long control_d);

extern void UpdateCarTrackInteraction(char car_index);

extern void RecordActiveCarGhostFrame(void);

#pragma pack(push, 4)
typedef struct FtRaceEliminationCar23620 {
    unsigned char pad_000[0x354];
    long field_354;               /* 0x354 */
    unsigned char pad_358[0x1c];
    long field_374;               /* 0x374 */
    unsigned char pad_378[0x024];
    long field_39c;               /* 0x39c */
    long field_3a0;               /* 0x3a0 */
    unsigned char pad_3a4[0x184];
    long field_528;               /* 0x528 */
    unsigned char pad_52c[0x0e0];
    double field_60c;             /* 0x60c */
} FtRaceEliminationCar23620;

typedef struct FtRaceEliminationParticipant23620 {
    unsigned char pad_00[0x04];
    long field_04;                /* 0x04 */
    unsigned char pad_08[0x34];
    char text_3c[16];             /* 0x3c */
} FtRaceEliminationParticipant23620;
#pragma pack(pop)


extern long g_FtObservedCarSwitchDelay;

extern long g_FtDynamicEffectCommand[25];




extern long InsertDynamicWorldObject(void *payload);

extern long AddTimedMessage(const char *text, long lifetime, long display_parameter, long target_index);

void SelectRaceRenderConfiguration(void);
void ApplyRaceRendererResourceSet(void);
void ResetRaceTimingState(void);
void InitializeGameAudioAssets(void);
void InitializeRaceSessionState(void);
void RebuildSpecialLevelMeshRecords(void);
void Initialize800x405ByteBandLookup(void);
void LoadGhostCarRecording(void);
void ReloadSessionResources(void);
void ReleaseRendererSessionResourcesByOffset420980(void);
void ShutdownGameCore(void);
double ComputeFrameDelta(void);
void UpdateFrameAndRaceTimers(void);
void UpdateActiveParticipantControls(void);
void ProcessRaceFrameInputAndState(void);
void ProcessActiveCarKeyboardControls(void);
void SaveGhostCarRecording(void);
void SaveFunWinBtzState(void);
void UpdateRaceCars(double delta);
void HandleRaceElimination(void);
void EmitCarRecoverySoundAndParticles(long car_index);

extern long g_FtApplicationClockMilliseconds;
extern long g_FtInitializationStatusByOffset54F970;
#endif

/* Deferred in the canonical C to preserve the existing compiler context. */
#if !defined(FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS) && !defined(FUNTRACKS_RACE_SESSION_TRACKING_H)
#define FUNTRACKS_RACE_SESSION_TRACKING_H
#pragma pack(push, 4)
typedef struct FtRaceRankingCarStatePartial {
    unsigned char pad_0000[0x364];
    long signed_progress_offset_364;      /* 0x364 */
    unsigned char pad_0368[0x374 - 0x368];
    long progress_scale_374;              /* 0x374 */
    long inactive_skip_flag_378;          /* 0x378 */
    unsigned char pad_037C[0x39C - 0x37C];
    long first_rank_39c;                  /* 0x39C */
    long second_rank_or_group_3a0;        /* 0x3A0 */
    double group_sort_value_3a4;          /* 0x3A4 */
    unsigned char pad_03AC[0x528 - 0x3AC];
    long active_flag_528;                 /* 0x528 */
    unsigned char pad_052C[0x608 - 0x52C];
    long key_base_608;                    /* 0x608 */
} FtRaceRankingCarStatePartial;
#pragma pack(pop)

/* Raw words preserve the original MOV copies, including NaN payloads. */
typedef union FtRaceRankingDoubleWords {
    double value;
    struct { unsigned long low; unsigned long high; } words;
} FtRaceRankingDoubleWords;

typedef struct FtRaceRankingLocalFramePartial {
    long key_stack[8];        /* final esp +0x24 */
    long index_stack[8];      /* final esp +0x44 */
    FtRaceRankingDoubleWords group_value_stack[8];    /* final esp +0x64 */
} FtRaceRankingLocalFramePartial;


/* Phase 4: participant speed rules, ranking and ghost recording. */
void UpdateParticipantSpeedRangeFlags(void);
void UpdateRaceParticipantRankings(void);
void UpdateEligibleCarRaceTimes(void);
void RecordActiveCarGhostFrame(void);
extern int32_t g_FtParticipant0SpeedRangeFlag;
extern int32_t g_FtParticipant1SpeedRangeFlag;
extern int32_t g_FtRaceSpeedRangeRuleMode;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern unsigned char g_FtObservedAbsoluteData_0058C3B0[4];
extern unsigned char g_FtObservedInitializedBlock_00497290[32];
extern double WrapAngleRadians(double angle);

#endif
