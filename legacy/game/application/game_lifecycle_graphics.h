#ifndef FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#define FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H
#include "base_types.h"
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
enum {
    FT_MULTIPLAYER_EVENT_HOST_QUIT = 100,
    FT_MULTIPLAYER_EVENT_HOST_RESTART = 101,
    FT_MULTIPLAYER_EVENT_PARTICIPANT_QUIT = 102,
    FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE = 50,
    FT_MULTIPLAYER_NOTIFICATION_LIFETIME = 80,
    FT_MULTIPLAYER_NOTIFICATION_DISPLAY = 8,
    FT_MULTIPLAYER_PARTICIPANT_COUNT = 8
};
#pragma pack(push, 8)
typedef struct FtLocalizedMultiplayerNotificationText {
    char text[FT_MULTIPLAYER_NOTIFICATION_TEXT_SIZE];
    char next_language_padding[100];
} FtLocalizedMultiplayerNotificationText;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtMultiplayerParticipantPartial {
    uint8_t unknown_00[0x3C];
    char name[16];
} FtMultiplayerParticipantPartial;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtMultiplayerCarPartial {
    uint8_t unknown_000[0x374];
    int32_t field_374;
    uint8_t unknown_378[0x528 - 0x378];
    int32_t state_flag_528;
    uint8_t unknown_52c[0x484C - 0x52C];
} FtMultiplayerCarPartial;
#pragma pack(pop)
#pragma pack(push, 8)
typedef struct FtTextSlot {
    uint8_t pad_00[0x54];
    int32_t centered_54;
    uint8_t pad_58[0x640 - 0x58];
} FtTextSlot;
#pragma pack(pop)

int InitializeGameLifecycle(void);
int ShutdownGameLifecycle(void);
long RunGameFrame(void);
void ProcessPendingMultiplayerNotification(void);
int InitializeGameCore(void);
void LoadSystemGraphicsAndFonts(void);
void UpdateInsertCdLoadingScreen(void);
long FinalizeGameInitialization(void);
int32_t ApplySelectedGraphicsMode(void);
int32_t ConfigureDefault320x200RenderTarget(void);

extern long g_FtApplicationLifecyclePhase;
extern long g_FtApplicationClockMilliseconds;
extern long g_FtGamePaused;
extern long g_FtSelectedMenuRepeat;
extern long g_FtObservedAbsoluteData_00494980;
extern uint8_t g_FtObservedAbsoluteData_00494990[12];
extern long g_FtNetworkModeByOffset50F9E4;
extern long g_FtRaceClockBaselineMilliseconds;
extern long g_FtGameStateByOffset525E5C;
extern long g_FtCdTrackSelectionByOffset527F6C;
extern long g_FtMode7OutputFlag;
extern long g_FtActiveRaceParticipantIndex;
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern double g_FtGhostFrameTime;
extern long g_FtPendingMultiplayerEventCode;
extern unsigned char g_FtObservedAbsoluteData_0054F9A0[8];
extern long g_FtObservedAbsoluteData_0054F9C8;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceModeByOffset552F10;
extern unsigned char g_FtObservedAbsoluteData_00552F18[4];
extern long g_FtRaceParticipantCountByOffset552F28;
extern FtAddress32 g_FtRaceParticipantBase;
extern long g_FtFrameWidth;
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern long g_FtRaceModeByOffset55306C;
extern unsigned char g_FtObservedAbsoluteData_00553070[12];
extern double g_FtRaceElapsedSeconds;
extern long g_FtGhostRecordingBufferFull;
extern long g_FtRaceParticipantProcessingCountByOffset553280;
extern long g_FtGameStateByOffset553290;
extern long g_FtHostQuitNotificationAge;
extern long g_FtDynamicWorldObjectDistanceGateFlag;
extern long g_FtRaceTimingState;
extern unsigned char g_FtObservedAbsoluteData_00553780[12];
extern unsigned char g_FtObservedAbsoluteData_00563BD0[20];
extern long g_FtGameStateByOffset563BF4;
extern long g_FtFrameHeight;
extern long g_FtGameStateByOffset563C3C;
extern long g_FtHostRestartNotificationAge;
extern unsigned char g_FtObservedAbsoluteData_00563D44[16];
extern FtAddress32 g_FtCarMotionBase;
extern double g_FtSimulationFrameDelta;
extern unsigned char g_FtObservedAbsoluteData_00563D8C[4];
extern long g_FtGameStateByOffset563DA4;
extern long g_FtRaceStateFlagByOffset563DA8;
extern FtAddress32 g_FtFrameBuffer;
extern long g_FtRaceStateFlagByOffset563DB4;
extern unsigned char g_FtObservedAbsoluteData_00563DBC[4];
extern FtAddress32 g_FtCarStateBase;
extern long g_FtConfirmationPromptMode;
extern long g_FtActiveCarCount;
extern long g_FtGameLifecycleState;
extern uint8_t g_FtFunWinBtzBuffer[1431];
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern char g_FtParticipantQuitTextsByLanguage[900];
extern char g_FtInsertCdPromptTextByLanguage[6][2][50];
extern char g_FtFontAssetDirectoryName[32];
extern int32_t g_FtPendingMultiplayerParticipantIndex;
extern int32_t g_FtParticipantQuitHandled[FT_MULTIPLAYER_PARTICIPANT_COUNT];
extern char g_FtGraphicsErrorBufferAnchor[256];
extern double g_FtObservedAbsoluteData_00494958;
extern FtAddress32 g_FtMainMemoryArenaByOffset55307C;
extern FtAddress32 g_FtColorLookupTableByOffset525E64;
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtByteBandLookupArenaIndex;
extern int g_FtGraphicsOptionByOffset4BA6E4;
extern int g_FtGraphicsWidth;
extern int g_FtGraphicsHeight;
extern int g_FtGraphicsColorDepth;
extern int g_FtInitializationStatusByOffset54F970;
extern uint8_t g_FtGraphicsBackendConfigBlock[768];
extern volatile FtAddress32 g_FtObservedAbsoluteData_00563C58;
extern unsigned char g_FtObservedAbsoluteData_00497958[592];
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_FtDebugLogSwitches;
extern FtAddress32 g_FtSystemGraphicsData;
extern uint32_t g_FtShutdownRendererHandles[4];
extern int g_FtKeyboardCheatToggleFlags[10];
extern uint32_t g_FtAdditionalShutdownRendererHandle;
extern FtAddress32 g_FtSystemColorData;
extern unsigned char g_FtLookupAlignmentAnchor[131072];
extern int32_t g_FtSystemFontHandles[8];
extern FtAddress32 g_FtSystemGraphics2Data;
extern int32_t g_FtScreenWidth;
extern int32_t g_FtScreenHeight;
extern int32_t g_ClearWidth;
extern int32_t g_FtTextSlotIndex;
extern uint32_t g_FtRenderContext;
extern uint32_t g_FtAlternateRenderContext;
extern int32_t g_FtUiMode;
extern int32_t g_FtLoadingState;
extern int32_t g_FtLoadingAux;
extern const char g_MsgInsertCd[];
extern const char g_MsgPressEnter[];
extern const char g_MsgLoading[];
extern int32_t g_FtGameInitializationReady;
extern long g_FtGameStateByOffset4949C0;
extern char g_FtTrackRegionName[128];

/* Routines and data used by the lifecycle and graphics code. */
extern int32_t AddTimedMessage(const char *text, int32_t lifetime,
                                       int32_t display_parameter, int32_t target_index);
extern void ShutdownGameCore(void);
extern void ShutdownDirectPlaySession(void);
extern long InitializeMenuSceneResources(void);
extern long UpdateFrontendSequenceFrame(void);
extern long ShutdownGameRuntimeResources(void);
extern void LoadLevelSurface(void);
extern void InitializeWorldAssetsWithProgress(void);
extern void InitializeRaceSessionMemoryAndLoadLevel(void);
extern void RestoreGraphicsSurfaces(void);
extern double ComputeFrameDelta(void);
extern void PollDirectInputEvents(void);
extern void UpdateFrameAndRaceTimers(void);
extern void BroadcastMultiplayerSessionState(long *,unsigned char *,unsigned char *);
extern void UpdateMultiplayerSyncStateMachine(void *,void *,void *,long,long);
extern void UpdateCarPairAverages(long);
extern void UpdateRaceCars(double);
extern void UpdateCarMeshState(void);
extern void UpdateCarAndWheelObjects(long);
extern long RemoveWorldSpatialObject(void *);
extern void DebugLog(const char *,...);
extern void UpdateCarPhysicsState(void);
extern void ProcessActiveCarEffectsIfUnblocked(void);
extern void ProcessSoundQueue(void);
extern void UpdateParticipantSpeedRangeFlags(void);
extern void UpdateCarHeadingAlignmentCounter(long,double);
extern void UpdateGhostCarObjects(void);
extern void PresentFrame(void);
extern void UpdateWeatherSystem(void);
extern void ProcessRaceFrameInputAndState(void);
extern void UpdateActiveParticipantControls(void);
extern void UpdateActiveCarSoundAndParticleEffects(void);
extern void SpawnActiveCarDynamicEffects(void);
extern void UpdateDynamicWorldObjects(void);
extern void UpdateAnimatedObject(void);
extern void RenderRaceFrame(double);
extern void UpdateActiveCarInputAndAudio(void);
extern long IsCdAudioPlaying(void);
extern long PlayCdAudioTrack(long track_number);
extern long RenderLftText(const char *,long,long,long);
extern void ProcessMultiplayerSyncStage3(void *);
extern long UpdateCdAudioStatus(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern void ProcessMultiplayerSyncStage4(void *);
extern void ResetRaceTimingState(void);
extern void RenderPauseMenuOverlay(void);
extern void RenderConfirmationPromptOverlay(void);
extern void ReloadSessionResources(void);
extern FtAddress32 AllocateFromMemoryArena(FtAddress32 arena, unsigned long size);
extern int CreateNamedMemoryArena(const char *name);
extern int GraphicsBackendDispatch08(void);
extern int InitializeDebugLog(void);
extern void LoadMenuBackgroundData(void);
extern void Initialize800x405ByteBandLookup(void);
extern void InitializeJoystickInputDevices(void);
extern long InitializeCdAudioDevice(void);
extern long SetCdAudioOutputForLevel(long level);
extern int ConfigureSoftwareRenderTarget( FtAddress32 buffer, int pitch, int width, int height, int bits_per_pixel);
extern int SoftwareRendererDispatch20(void *command, int zero);
extern FtAddress32 LoadFileIntoTrackedAllocation( const char *file_name);
extern int32_t LoadLftFont(const char *file_name, int32_t option);
extern int32_t PresentFrameImpl(void);
extern int32_t GetKeyboardKeyState(int32_t key);
extern int32_t GraphicsBackendDispatch30(uint32_t palette_data);

#endif /* FUNTRACKS_GAME_LIFECYCLE_GRAPHICS_H */
