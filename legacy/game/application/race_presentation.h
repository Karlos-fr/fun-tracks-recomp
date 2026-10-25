/* Isolated declaration order preserves the proven O2 code generation.
 * Both contexts use the single bodies in race_presentation.c. */
#ifndef FUNTRACKS_RACE_PRESENTATION_H
#define FUNTRACKS_RACE_PRESENTATION_H

#include "base_types.h"
#include "simulation/car.h"

/* Proven partial views; functional grouping does not prove an object boundary. */
#pragma pack(push, 4)


typedef struct FtCarSoundReferencePartial {
    float position_00, field_04, position_08, field_0c, field_10;
} FtCarSoundReferencePartial;

typedef struct FtRaceFrameParticipantPartial {
    unsigned char unknown_000[0x2c];
    long viewport_left_2c;
    long viewport_top_30;
    long viewport_right_34;
    long viewport_bottom_38;
    unsigned char unknown_03c[0x4c - 0x3c];
} FtRaceFrameParticipantPartial;

#pragma pack(pop)


typedef struct FtRaceParticipantRenderRegion {
    unsigned char unknown_00[0x2c];
    long left_2c;
    long top_30;
    long right_34;
    long bottom_38;
    unsigned char unknown_3c[0x10];
} FtRaceParticipantRenderRegion;


typedef struct FtHeightBox { int32_t value; } FtHeightBox;

enum {
    FT_PROMPT_PROMPT_RESTART = 2,
    FT_PROMPT_PROMPT_QUIT = 1,
    FT_PROMPT_PROMPT_TEXT_STRIDE = 30,
    FT_PROMPT_FONT_SLOT_STRIDE = 0x640,
    FT_PROMPT_OVERLAY_WIDTH = 320,
    FT_PROMPT_OVERLAY_HEIGHT = 100,
    FT_PROMPT_OVERLAY_BUFFER_OFFSET = 0x25800
};

#pragma pack(push,1)


typedef struct FtResultsLocals {
    long position_x;                 /* pair passed to renderer; do not address before local */
    long position_y;              /* physical frame slot immediately after position_x */
    unsigned char unknown04[8];
    long car_map[8];
    char swap_name[8];
    char message[52];
    long scores[8];
    char retry_text[40];
    char quit_text[40];
} FtResultsLocals;

#pragma pack(pop)


typedef signed long I32;

typedef unsigned long U32;

typedef unsigned char U8;

typedef struct Car { U8 prefix[0x3a0]; I32 rank; U8 tail[0x484c-0x3a4]; } Car;

typedef struct Font { I32 loaded; I32 alignment; U8 rest[0x640-8]; } Font;

#pragma pack(push, 4)


typedef struct FtDebugTelemetryCarState {
    /* Byte storage stays opaque; only double slots +0x118/+0x120/+0x128 are read.
     * This array view keeps the original MSVC register choice for the subtraction. */
    union {
        unsigned char bytes[0x130];
        double double_slots[0x130 / sizeof(double)];
    } telemetry_storage;
    unsigned char unknown_130[0x364 - 0x130];
    long race_value_364;             /* +0x0364 */
    unsigned char unknown_368[0x4DAC - 0x368];
    long old_road_number_4dac;       /* +0x4DAC */
} FtDebugTelemetryCarState;

#pragma pack(pop)


#pragma pack(push, 4)


typedef struct FtDebugTelemetryParticipant {
    unsigned char unknown_00[4];
    long field_04;                  /* +0x04 */
    unsigned char unknown_08[0x50 - 0x08];
    long field_50;                  /* +0x50 */
} FtDebugTelemetryParticipant;

#pragma pack(pop)


#pragma pack(push, 4)


typedef struct FtCarAuxiliaryState40960 {
    unsigned char pad_000[0x38];
    double field_38;              /* 0x38 */
} FtCarAuxiliaryState40960;

typedef struct FtRaceParticipant40960 {
    unsigned char pad_00[0x2c];
    long field_2c;                /* 0x2c */
    long field_30;                /* 0x30 */
    long field_34;                /* 0x34 */
    long field_38;                /* 0x38 */
} FtRaceParticipant40960;

typedef struct FtRaceRenderConfiguration40960 {
    unsigned char pad_00[0x14];
    long field_14;                /* 0x14 */
    long field_18;                /* 0x18 */
    long field_1c;                /* 0x1c */
    long field_20;                /* 0x20 */
    long field_24;                /* 0x24 */
    long field_28;                /* 0x28 */
    long field_2c;                /* 0x2c */
    long field_30;                /* 0x30 */
} FtRaceRenderConfiguration40960;

typedef struct FtCarState40960 {
    unsigned char pad_000[0x288];
    double field_288;             /* 0x288 */
    double field_290;             /* 0x290 */
} FtCarState40960;

typedef struct FtCarMotion40960 {
    unsigned char pad_000[0x98];
    double field_098;             /* 0x98 */
} FtCarMotion40960;

typedef struct FtSoftwareRenderState40960 {
    FtAddress32 field_00;         /* 0x00 */
    FtAddress32 field_04;         /* 0x04 */
    FtAddress32 field_08;         /* 0x08 */
    FtAddress32 field_0c;         /* 0x0c */
    FtAddress32 field_10;         /* 0x10 */
    FtAddress32 field_14;         /* 0x14 */
    FtAddress32 field_18;         /* 0x18 */
    FtAddress32 field_1c;         /* 0x1c */
} FtSoftwareRenderState40960;

typedef struct FtRenderCommandPayload40960 {
    long field_00;                /* 0x00 */
    long field_04;                /* 0x04 */
    long field_08;                /* 0x08 */
    long field_0c;                /* 0x0c */
    long field_10;                /* 0x10 */
    long field_14;                /* 0x14 */
    long field_18;                /* 0x18 */
    long field_1c;                /* 0x1c */
    long field_20;                /* 0x20 */
    long field_24;                /* 0x24 */
    long field_28;                /* 0x28 */
    long field_2c;                /* 0x2c */
} FtRenderCommandPayload40960;

#pragma pack(pop)


typedef struct FtTimedMessageSlot {
    long active;
    char text[100];
    long lifetime;
    long display_parameter;
    long age;
    long target_index;
} FtTimedMessageSlot;


enum {
    FT_MESSAGE_RENDER_TIMED_MESSAGE_COUNT = 5,
    FT_MESSAGE_RENDER_TIMED_MESSAGE_SLOT_SIZE = 0x78,
    FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE = 0x4C,
    FT_MESSAGE_RENDER_LFT_FONT_SLOT_SIZE = 0x640
};

typedef struct FtTimedMessageRenderSlot {
    int32_t active_00;
    char text_04[100];
    int32_t lifetime_68;
    int32_t blink_half_period_6c;
    int32_t age_70;
    int32_t target_participant_74;
} FtTimedMessageRenderSlot;


typedef struct FtTimedMessageParticipantView {
    uint8_t unknown_00[0x2C];
    int32_t left_2c;
    uint8_t unknown_30[0x34 - 0x30];
    int32_t right_34;
    int32_t top_38;
    uint8_t unknown_3c[FT_MESSAGE_RENDER_RACE_PARTICIPANT_SIZE - 0x3C];
} FtTimedMessageParticipantView;


extern int32_t g_FtGamePaused;
/* Existing declaration order preserves the observed-car CMPs in MSVC 4.2. */
extern long g_FtCdTrackSelectionByOffset527F6C;
extern unsigned char g_FtObservedAbsoluteData_00497CE8[752];
extern FtCarSoundReferencePartial g_FtCarSoundTrackReferences[21];
extern FtAddress32 g_FtRenderWorldRecordPoolBase;
extern FtAddress32 g_FtSoftwareRenderWorkspaceA;
extern FtAddress32 g_FtSoftwareRenderWorkspaceB;
extern FtAddress32 g_FtRenderLevelShadowData;
extern int32_t g_FtSoftwareRenderViewportLeft;
extern int32_t g_FtSoftwareRenderViewportTop;
extern int32_t g_FtSoftwareRenderViewportRight;
extern int32_t g_FtSoftwareRenderViewportBottom;
extern uint8_t g_FtObservedAbsoluteData_00525E18[40];
extern int32_t g_FtRaceRenderConfigurationGroup;
extern uint8_t g_FtObservedAbsoluteData_00527F40[44];
extern double g_FtGhostFrameTime;
extern int32_t g_FtKeyboardCheatToggleFlags[10];
extern uint32_t g_FtShutdownRendererHandles[4];
extern double g_FtDynamicWorldObjectDistanceGateValue;
extern uint8_t g_FtObservedAbsoluteData_0054F9D8[12];
extern FtAddress32 g_FtWorldObjectComponentTable;
extern double g_FtRaceControlTimeValueByOffset552E48;
extern int32_t g_FtSelectedTrackIndex;
extern FtAddress32 g_FtRaceParticipantBase;
extern unsigned long g_FtFrameWidth;
extern int32_t g_FtRaceModeByOffset55306C;
extern uint8_t g_FtObservedAbsoluteData_00553098[12];
extern int32_t g_FtRaceSetupStateByOffset5530A8;
extern double g_FtDynamicWorldReferencePosition0;
extern int32_t g_FtDynamicWorldObjectDistanceGateFlag;
extern double g_FtDynamicWorldReferencePosition1;
extern double g_FtDynamicWorldReferencePosition2;
extern uint8_t g_FtObservedAbsoluteData_00553780[12];
extern FtAddress32 g_FtLevelShadowData;
extern unsigned char g_FtObservedAbsoluteData_00563BEC[4];
extern unsigned long g_FtFrameHeight;
extern uint8_t g_FtObservedAbsoluteData_00563C14[8];
extern uint8_t g_FtObservedAbsoluteData_00563C40[8];
extern uint8_t g_FtObservedAbsoluteData_00563C48[8];
extern uint8_t g_FtObservedAbsoluteData_00563C50[8];
extern uint8_t g_FtObservedAbsoluteData_00563C58[8];
extern int32_t g_FtSimulationThresholdReached;
extern int32_t g_FtCarSoundReferenceVariant;
extern uint8_t g_FtObservedAbsoluteData_00563D8C[4];
extern FtAddress32 g_FtFrameBuffer;
extern FtAddress32 g_FtCarAuxiliaryStateBase;
extern FtAddress32 g_FtCarStateBase;
extern uint8_t g_FtObservedAbsoluteData_0058A434[8];
extern int32_t g_FtObservedCarIndex;
extern double g_FtCarPhysicsAccumulator0;
extern double g_FtCarPhysicsAccumulator2;
extern FtAddress32 g_FtWorldRecordPoolBase;
extern uint8_t g_FtObservedAbsoluteData_005C53A8[4];
extern FtAddress32 g_FtWorldRendererState;
extern char g_FtTrackRegionName[128];
extern long g_FtObservedCarSwitchDelay;
extern int32_t g_FtActiveCarCount;
extern FtAddress32 g_FtByteBandLookupBase;
extern double g_D2;
extern double g_DHalf;
extern double g_DThreeQuarters;
extern char g_FtLocalizedPauseMenuTexts[6][7][30];
extern unsigned long g_FtColorLookupTableByOffset525E64;
extern long g_FtSelectedCdTrackNumberByOffset552E54;
extern long g_FtRaceModeByOffset552F10;
extern long g_FtRaceParticipantCountByOffset552F28;
extern long g_FtSystemFontHandles[8];
extern long g_FtPauseMenuSelectionByOffset563C04;
extern unsigned long g_FtRaceLargeWorkBufferByOffset563D40;
extern long g_FtRaceStateFlagByOffset563DA8;
extern long g_FtRaceStateFlagByOffset563DB4;
extern unsigned long g_FtRendererStateByOffset568C34;
extern uint8_t g_FtFunWinBtzBuffer[1431];
extern unsigned long g_FtActiveColorLookupTableByOffset5C80A8;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern char g_FtQuitPromptTextByLanguage[180];
extern char g_FtRestartPromptTextByLanguage[180];
extern int32_t g_FtConfirmationPromptMode;
extern int32_t g_FtRaceParticipantProcessingCountByOffset553280;
extern uint8_t g_FtObservedAbsoluteData_00553070[12];
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern long g_FtMode7ConfirmEnabled;
extern uint8_t g_FtObservedAbsoluteData_005A20E0[4];
extern uint8_t g_FtObservedAbsoluteData_00563D00[32];
extern uint8_t g_FtObservedAbsoluteData_0055303C[40];
extern long g_PerCarRecordProcessed[];
extern uint8_t g_FtObservedAbsoluteData_00525E68[44];
extern uint8_t g_FtObservedInitializedBlock_004929F8[232];
extern long g_ChampionshipThresholdA[6];
extern long g_ChampionshipThresholdB[6];
extern uint8_t g_FtObservedAbsoluteData_00525E44[4];
extern uint8_t g_FtObservedAbsoluteData_0058A450[16];
extern char g_FtString00495450[184];
extern char g_FtString00495508[184];
extern char g_FtString004955C0[184];
extern char g_FtString00495F50[600];
extern char g_FtString004961A8[600];
extern char g_FtString00495788[184];
extern char g_FtString00495678[272];
extern char g_FtPressReturnToContinueText[6][50];
extern char g_FtString00496928[96];
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
extern char g_FtString00496400[6][2][50];
extern int32_t g_FtRaceRenderConfigurationIndexTable[25];
extern char g_FtString00496988[6][7][35];
extern char g_FtString00496658[6][4][30];
extern char g_FtGoldStatueRequirementLine1[6][2][35];
extern char g_FtTryLeagueMessageFormat[240];
extern uint8_t g_FtObservedAbsoluteData_0054F974[8];
extern uint8_t g_FtObservedAbsoluteData_0054F9D0[4];
extern uint8_t g_FtObservedAbsoluteData_00563E08[8];
extern double g_FtRaceElapsedSeconds;
extern long g_FtCurrentFrameRate;
extern uint8_t g_FtObservedAbsoluteData_00494990[12];
extern long g_FtRecordingOverlayEnabled;
extern FtAddress32 g_FtIgnitionBitmapFontData;
extern long g_FtOpponentConfigurationIndex;
extern long g_FtRemainingRaceParticipantCountByOffset527F24;
extern long g_FtRaceRenderConfigurationIndex;
extern long g_FtRaceParticipantCountByOffset5287F8;
extern FtAddress32 g_FtActiveRaceRenderConfiguration;
extern FtAddress32 g_FtRenderCommandWriteCursor;
extern double g_FtSimulationFrameDelta;
extern unsigned char g_FtObservedAbsoluteData_00553068[4];
extern unsigned char g_FtObservedAbsoluteData_00563D94[4];
extern unsigned char g_FtObservedAbsoluteData_005531C0[16];
extern unsigned char g_FtObservedAbsoluteData_00563C30[12];
extern unsigned char g_FtObservedAbsoluteData_00563D70[8];
extern unsigned char g_FtObservedAbsoluteData_005285E0[536];
extern unsigned char g_FtOpaqueZeroFillRegion_005A2070[80];
extern unsigned char g_FtOpaqueZeroFillRegion_00552D90[176];
extern FtAddress32 g_FtTimedMessageSlotsAddress;
extern int32_t g_FtRaceDisplayModeCode;
extern FtAddress32 g_FtTimedMessageSlotsAddress;
extern char g_FtRaceResultTimeTextBuffer[32];
extern char g_FtRaceTimeTextBuffer[32];
extern FtAddress32 g_FtCarMotionBase;
extern int32_t g_FtCarCoordinateDebugOverlayEnabled;

extern void RenderCurrentWorldScene(void);
int ProcessSoftwareRenderCommandStream(void *state);
extern long InsertWorldSpatialObject(void *object);
extern long RemoveWorldSpatialObject(void *object);
extern long SoftwareRendererDispatch1C(unsigned long resource, long *position, void *extra);
extern void SaveGhostCarRecording(void);
extern double asin(double value);
extern double cos(double value);
extern int sprintf(char *destination, const char *format, ...);
extern long ConfigureSoftwareRenderTarget(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
extern long MeasureLftTextWidth(const char *text, long font);
extern void AppendRegionNode(
    long x, long row, long width, long unknown, long selected);
extern void RenderRegionNodeChainToBuffer(FtAddress32 target, long stride);
extern void ResetRegionNodeChain(void);
extern long RenderLftText(const char *text, long font, long x, long y);
extern void CompositeIndexedRectWithLookup(FtAddress32 source, long source_x, long source_y, long width, long height, FtAddress32 destination, long destination_x, long destination_y, FtAddress32 lookup, long source_stride, long destination_stride);
extern long ConfigureRaceGraphicsMode(void);
extern long SoftwareRendererDispatch14(unsigned long left, unsigned long top, unsigned long right, unsigned long bottom);
extern long PlayCdAudioTrack(long track_number);
extern float GenerateUnitRandomFloat(void);
extern double sin(double);
extern void DrawBitmapFontTextTo8BitSurface(
    long x,
    long y,
    const char *text,
    unsigned char *surface,
    long stride,
    const void *font_data,
    int color_bias);
extern long StartPositionalSound(long,long,long,long,long,long,long,float,float);

void RenderRaceFrame(double delta);
long UpdateObservedCarSelection(void);
void MirrorRaceParticipantFramebufferRegion(long participant_index);
void ApplyFramebufferWarpBlend(int32_t amount);
void RenderPauseMenuOverlay(void);
void RenderConfirmationPromptOverlay(void);
long UpdateRaceResultsPresentation(void);
void __cdecl RenderRaceResultsScreen(void);
void RenderDebugTelemetry(void);
void DrawCarCoordinateDebugOverlay(void);
void RenderRaceHUDStatus(long car_index, void *effect_context);
char *FormatRaceTime(double elapsed_seconds);
void UpdateRaceHudAndCarViewportEffects(long car_index, void *unused_context);
long AddTimedMessage(
    const char *text,
    long lifetime,
    long display_parameter,
    long target_index);
void UpdateTimedMessageSlotLifetimes(void);
void RenderTimedMessages(void);

#endif

/* Championship threshold table at 0x005A2070, [tier][slot]; the two tiers
 * are also visible above as g_ChampionshipThresholdA/B.  Declared last on
 * purpose: moving this name earlier changes the register allocation of
 * FormatRaceTime (0x004408E0) and makes it non-exact. */

