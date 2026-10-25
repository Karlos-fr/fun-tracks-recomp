#ifndef FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#define FUNTRACKS_DISPLAY_MENU_RUNTIME_H
#include "base_types.h"
#include "renderer/software_render_parameters.h"
#include "audio/audio.h"
#include "application/record_bank_initialization.h"
typedef struct FtDisplayMenuRuntimeDimensions {
    long width;
    long height;
} FtDisplayMenuRuntimeDimensions;

typedef struct FtDisplayMenuRenderStatePartial {
    unsigned char unknown_00[0x30];
    double projection_scale_30;
    unsigned char unknown_38[0x64];
    long viewport_center_x_9c;
    long viewport_center_y_a0;
    unsigned long unknown_a4;
} FtDisplayMenuRenderStatePartial;


typedef struct FtLongPairPartial {
    long low;
    long high;
} FtLongPairPartial;

#define FT_MENU_FRAMEBUFFER_BYTE_COUNT 64000u
#define FT_ENTER_KEY_CODE 0x1cu
#define FT_LFT_FONT_SLOT_STRIDE 0x640u

/*
 * Shared declarations of the five original files of the display/menu runtime
 * (0x00402970-0x00404587): update_frontend_sequence_frame.c,
 * configure_current_display_mode.c, initialize_menu_resources_and_state.c,
 * store_timed_text_message.c and apply_animated_menu_framebuffer_ripple.c.
 */

/* Interior fields of the front-end state blocks (evidence aliases). The code
 * addresses them through the block offsets of their owner blocks below. */

/* Front-end sequence state and dependencies. */
extern double g_FtInputRateBField4BE8A0;
extern unsigned char g_FtObservedAbsoluteData_004BE578[20];
extern FtAddress32 g_FtRendererSavedCurrentObject4C5320;
extern unsigned char g_FtObservedAbsoluteData_004BA9E8[264];
extern unsigned char g_FtObservedAbsoluteData_0047DC40[4];
extern unsigned char g_FtObservedAbsoluteData_0047DC60[4];
extern unsigned char g_FtObservedAbsoluteData_004BE560[16];
extern long g_FtCheatStateDirtyFlagByOffset4BE58C;
extern unsigned char g_FtObservedAbsoluteData_004BE594[16];
extern unsigned char g_FtObservedAbsoluteData_004BE5A8[12];
extern long g_FtMenuSoundOutputLevel;
extern unsigned char g_FtObservedAbsoluteData_004BE5B8[36];
extern unsigned char g_FtObservedAbsoluteData_004BE5E0[16];
extern long g_FtMenuSoundAvailable;
extern unsigned char g_FtObservedAbsoluteData_004BE5F4[28];
extern unsigned char g_FtObservedAbsoluteData_004BE62C[4];
extern unsigned char g_FtObservedAbsoluteData_004BE634[4];
extern unsigned char g_FtObservedAbsoluteData_004BE710[4];
extern unsigned char g_FtObservedAbsoluteData_004BE718[4];
extern unsigned char g_FtObservedAbsoluteData_004BE720[8];
extern long g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern unsigned char g_FtObservedAbsoluteData_004BE72C[4];
extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern unsigned char g_FtObservedAbsoluteData_004BE820[12];
extern unsigned char g_FtObservedAbsoluteData_004BE830[16];
extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern unsigned char g_FtObservedAbsoluteData_004BE844[20];
extern long g_FtSoundQueueEnabledByOffset4BE874;
extern unsigned char g_FtObservedAbsoluteData_004BE878[32];
extern unsigned char g_FtObservedAbsoluteData_004BE8B0[16];
extern double g_FtInputRateAField4BE8C0;
extern FtAddress32 g_FtActivePaletteBufferAddress;
extern double g_FtFrameDeltaTime;
extern unsigned char g_FtObservedAbsoluteData_004BF550[24];
extern unsigned char g_FtObservedAbsoluteData_004BF580[1431];
extern FtAddress32 g_FtInputStateByteTableBase;
extern int RestoreGraphicsSurfaces(void);
extern double UpdateAndReadClampedApplicationTimeDelta(void);
extern void PollJoystickInputState(void);
extern void PollDirectInputEvents(void);
extern void NoOpAfterDirectInputPoll(void);
extern void ApplyAnimatedMenuFramebufferRipple(double position);
extern void ResetMenuInputAndSelectionState(void);
extern void InitializeMenuCanadaSceneResources(void);
extern void ProcessMultiplayerSyncStage2(void *state, void *file_buffer);
extern long ProcessSoundQueueIfFlag4BE874Set(void);
extern int DecodeNextCdpFrame(void *decoder);
extern int InitializeCdpDecoderFromFileData(void *decoder);
extern void UploadCdpPalette(void *decoder);
extern void SetInputCounterByOffset4C4E5C(long value);
extern long GraphicsBackendDispatch30(unsigned long palette_data);
extern FtAddress32 ResolveSoundVoiceHandle(FtAddress32 handle);
extern void ClearDirectSoundOutputBufferForwarder(void);
extern void ReleaseSoundResourceAllocationByIndex(long group, long index, long type);
extern void WriteExactFileContents(const char *name, const void *bytes, unsigned long length);
extern void BlendRgbPaletteBytes(FtAddress32 source_a, FtAddress32 source_b, FtAddress32 destination, long blend);
extern long SetCdAudioOutputForLevel(long level);
extern long IsCdAudioPlaying(void);
extern long UpdateCdAudioStatus(void);
extern long ReadCdAudioDiscTrackInformation(void);
extern long PlayCdAudioTrack(long track_number);
extern long SetSoundOutputLevel(long level);
extern long StartNonPositionalSound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
extern long AdvanceScriptPlayerFrame(void);
extern void SetInputCounterAndRateAOnCode6(long unused, unsigned char code);
extern void DrawTimedTextMessages(void);
extern long PresentSoftwareFramebuffer(void);

#include "reconstruction/absolute_symbols.h"

/* Menu scene, display, sound and shutdown state. */
extern FtDisplayMenuRuntimeDimensions g_FtDisplayDimensions[3];
extern long g_FtSkipDisplayModePrepassOnce;
extern FtAddress32 g_FtMainRenderStateAddress;
extern FtAddress32 g_FtActivePaletteBufferAddress;
extern unsigned long g_FtDisplayModeIndexByOffset4BE730;
extern unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];
extern FtAddress32 g_FtSoftwareFramebufferByOffset4BE840;
extern FtAddress32 g_FtActiveLevelShadowData;
extern long g_FtSoundCardWarningAcknowledged;
extern long g_FtMenuSoundOutputLevel;
extern long g_FtMenuSoundAvailable;
extern long g_FtMenuSoundInitializationField04;
extern short g_FtMenuSoundInitializationField08;
extern int32_t g_FtLftFontSlotLoadedByOffset5C80B0[13093];
extern FtAddress32 g_FtByteBandLookupBase;
extern FtSoundRequestPartial g_FtNonPositionalSoundRequest;
extern double g_FtPreviousScaledApplicationClock;
extern double g_FtTimedTextSlotCountdowns[10];
extern char g_FtTimedTextSlotBuffers[2560];
extern double g_FtFrameDeltaTime;
extern char g_FtMenuTablePath[23];
extern long g_FtSystemFontHandles[8];

extern unsigned char g_FtObservedAbsoluteData_004BE594[16];
extern unsigned char g_FtObservedAbsoluteData_004BE5A8[12];
extern unsigned char g_FtObservedAbsoluteData_004BE5F4[28];
extern unsigned char g_FtObservedAbsoluteData_004BE634[4];
extern unsigned char g_FtObservedAbsoluteData_004BE72C[4];
extern unsigned char g_FtObservedAbsoluteData_004BE820[12];
extern unsigned char g_FtObservedAbsoluteData_004BE578[20];
extern unsigned char g_FtObservedAbsoluteData_004BE720[8];
extern unsigned char g_FtObservedAbsoluteData_004BE8B0[16];
extern unsigned char g_FtObservedAbsoluteData_004BF550[24];
extern unsigned char g_FtObservedAbsoluteData_004BE844[20];
extern unsigned char g_FtObservedAbsoluteData_004BE560[16];
extern unsigned char g_FtObservedAbsoluteData_004BE62C[4];
extern unsigned char g_FtObservedAbsoluteData_004BE5E0[16];
extern unsigned char g_FtObservedAbsoluteData_004BE6D8[4];
extern unsigned char g_FtObservedAbsoluteData_004BE800[4];
extern unsigned char g_FtObservedAbsoluteData_004BE830[16];
extern unsigned char g_FtObservedAbsoluteData_004BE878[32];
extern unsigned char g_FtOpaqueZeroFillRegion_004BE7D0[48];
extern unsigned char g_FtObservedAbsoluteData_004BE614[24];
extern long g_FtCheatSelectionRefreshFlagByOffset4BE728;
extern FtAddress32 g_FtSoftwareRenderSharedWorkspace;
extern char g_FtString0047E938[23];
extern FtAddress32 g_FtSystemGraphicsData;
extern unsigned char g_FtObservedAbsoluteData_004BEB48[4];
extern unsigned char g_FtObservedAbsoluteData_004BE8A8[4];

extern long GraphicsBackendDispatch08(void);
extern long GraphicsBackendDispatch18(
    unsigned long source,
    unsigned long source_pitch,
    unsigned long source_x,
    unsigned long source_y,
    unsigned long width,
    unsigned long height,
    unsigned long surface_state,
    unsigned long destination_x,
    unsigned long destination_y);
extern long GraphicsBackendDispatch1C(unsigned long surface_state);
extern long GraphicsBackendDispatch20(unsigned long surface_state);
extern long GraphicsBackendDispatch30(unsigned long palette_data);
extern long InitializeSoundSystem(
    const FtSoundInitializationConfigPartial *config);
extern long RenderLftText(
    const char *text,
    long font_slot,
    long x,
    long y);
extern void PollDirectInputEvents(void);
extern unsigned long GetKeyboardKeyState(unsigned char key_code);
extern long LoadSoundResourceBankDirectory(
    const char *base_path,
    long bank_index);
extern long SetSoundOutputLevel(long level);
extern long StartSoundVoice(const FtSoundRequestPartial *request);
extern int sprintf(char *destination, const char *format, ...);
extern int ReadExactFileSliceAtOffset(
    const char *path,
    void *buffer,
    unsigned long size,
    long offset);
extern int RestoreGraphicsSurfaces(void);
extern int SoftwareRendererDispatch20(unsigned long command, unsigned long zero);
extern double ComputeFrameDelta(void);
extern double asin(double value);
extern double cos(double value);

void ConfigureCurrentDisplayMode(void);
void InitializeMenuSoundAndWarnIfUnavailable(void);
long StartNonPositionalSound(
    unsigned long block_index,
    unsigned long resource_index,
    unsigned long attenuated_value,
    unsigned long field_14);
long PresentSoftwareFramebuffer(void);
double UpdateAndReadClampedApplicationTimeDelta(void);
long ProcessSoundQueueIfFlag4BE874Set(void);
long ProcessSoundQueue(void);
long InitializeMenuResourcesAndState(void);
void StoreTimedTextMessage(const char *text, double countdown);
void DrawTimedTextMessages(void);
void ApplyAnimatedMenuFramebufferRipple(double radius);

/* Front-end dependencies re-declared with their parameter names, as the
 * proven build declares them. */
extern void ApplyAnimatedMenuFramebufferRipple(double position);
extern void ProcessMultiplayerSyncStage2(void *state, void *file_buffer);
extern int DecodeNextCdpFrame(void *decoder);
extern int InitializeCdpDecoderFromFileData(void *decoder);
extern void UploadCdpPalette(void *decoder);
extern void SetInputCounterByOffset4C4E5C(long value);
extern FtAddress32 ResolveSoundVoiceHandle(FtAddress32 handle);
extern void ReleaseSoundResourceAllocationByIndex(long group, long index, long type);
extern void WriteExactFileContents(const char *name, const void *bytes, unsigned long length);
extern void BlendRgbPaletteBytes(FtAddress32 source_a, FtAddress32 source_b, FtAddress32 destination, long blend);
extern long SetCdAudioOutputForLevel(long level);
extern long PlayCdAudioTrack(long track_number);
extern void SetInputCounterAndRateAOnCode6(long unused, unsigned char code);

/* Shutdown and scene initialization dependencies. */
extern long StopCdAudioPlayback(void);
extern void ReleaseRendererResourcePairTable(void);
extern void ShutdownSoundSystem(void);
extern void ReleaseScriptPlayerMemoryArena(void);
extern void ShutdownWorldMemoryPools(void);
extern unsigned long g_FtRenderSequenceRecordTable;
extern unsigned long g_FtCanadaTextureLoadBuffer;
extern unsigned long g_FtCanadaShadowWorkspaceAllocation;
extern unsigned char g_FtObservedAbsoluteData_004BE658[4];
extern unsigned char g_FtObservedAbsoluteData_004BE86C[8];
extern unsigned char g_FtGraphicsBackendConfigBlock[768];
extern FtAddress32 InitializeWorldMemoryPools(void);
extern int ConfigureSoftwareRenderTarget(
    FtAddress32 target,
    unsigned long width,
    unsigned long height,
    unsigned long parameter4,
    unsigned long parameter5);
extern int InitializeSoftwareRasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context);
extern int MeasureLftTextWidth(
    const char *text,
    long font_slot);
extern void InitializeWorldSpatialIndex(
    long bucket_count,
    long record_count,
    long record_stride);
extern FtAddress32 g_FtActiveColorLookupTableByOffset5C80A8;
extern FtAddress32 g_FtObservedAbsoluteData_005C80A8;
extern FtAddress32 g_FtMenuWorldObjectRecords;
extern void InitializeSoftwareRasterizerRegisterKernel(unsigned long width, unsigned long height, FtAddress32 context);
void InitializeMenuSceneResources(void);
int InitializeSoftwareRasterizer(unsigned long width, unsigned long height, FtAddress32 context);
long UpdateFrontendSequenceFrame(void);
int ShutdownGameRuntimeResources(void);
extern int abs(int value);


/* Interior fields of the menu state blocks (evidence aliases). */
extern uint8_t g_FtMenuResourceDescriptor[32]; /* 0x004BE738, FtMenuResourceDescriptor in global_data_links.c; byte view, a struct tag here would add a name */

#endif /* FUNTRACKS_DISPLAY_MENU_RUNTIME_H */
