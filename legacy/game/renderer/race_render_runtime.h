#ifndef FUNTRACKS_RACE_RENDER_RUNTIME_H
#define FUNTRACKS_RACE_RENDER_RUNTIME_H
#include "base_types.h"
extern FtAddress32 g_FtFrameBuffer;
extern uint32_t g_FtFrameHeight;
extern FtAddress32 g_FtLevelColorFileBuffer;
extern uint32_t g_FtFrameWidth;

extern FtAddress32 g_FtWorldRecordPoolBase;
extern FtAddress32 g_FtRenderCommandWriteCursor;
extern FtAddress32 g_FtRenderWorldRecordPoolBase;
extern FtAddress32 g_FtRenderLevelShadowData;
extern FtAddress32 g_FtLevelShadowData;

#pragma pack(push,4)
typedef struct FtRenderAuxRecord {
    uint8_t unknown00[0x58];
    int32_t field58, field5c;
    double field60;
    uint8_t unknown68[0x60];
} FtRenderAuxRecord;
typedef struct FtModeSettings {
    int32_t width, height, bits, flags;
} FtModeSettings;
typedef struct FtLevelInfo { int32_t unknown00, palette_factor; } FtLevelInfo;
#pragma pack(pop)
typedef char AuxSize[(sizeof(FtRenderAuxRecord)==0xc8)?1:-1];
extern int32_t g_FtGraphicsWidth;
extern int32_t g_FtActiveCarCount;
extern FtAddress32 g_FtCarAuxiliaryStateBase;
extern int32_t g_FtInitializationStatusByOffset54F970;
extern char g_FtGraphicsErrorBufferAnchor[256];
extern int32_t g_FtRaceModeByOffset55306C;
extern int32_t g_FtParticipant0SpeedRangeFlag;
extern uint8_t g_FtObservedAbsoluteData_0054F988[8];
extern int32_t g_FtRaceSpeedRangeRuleMode;
extern uint8_t g_FtObservedAbsoluteData_00563C30[12];
extern int32_t __cdecl GraphicsBackendDispatch08(void);
extern int __cdecl sprintf(char *, const char *, ...);
extern void __cdecl UploadLevelPaletteAndSyncRenderState(void);
extern uint8_t *__cdecl BlendRgbPaletteTowardColor(const uint8_t *,int32_t,int32_t,int32_t,double,const int32_t *);
extern int32_t __cdecl GraphicsBackendDispatch30(const uint8_t *);
extern int32_t __cdecl ConfigureSoftwareRenderTarget(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t);
extern void __cdecl ConfigureRaceViewportsAndRasterizer(void);
extern double __cdecl ComputeFrameDelta(void);


#pragma pack(push,4)
typedef struct FtViewRecord {
    uint8_t unknown00[0x2c];
    int32_t left, top, right, bottom;
    uint8_t unknown3c[0x10];
} FtViewRecord;
#pragma pack(pop)
typedef char ViewSize[(sizeof(FtViewRecord)==0x4c)?1:-1];

extern int32_t g_FtRaceRenderConfigurationGroup;
extern double g_FtRaceViewScalePairs[8];
extern uint8_t g_FtObservedAbsoluteData_005285C4[16];
extern char g_FtTrackRegionName[128];
extern int32_t g_FtWorldRenderWidthScaleByOffset552D80;
extern FtAddress32 g_FtRaceParticipantBase;
extern int32_t g_FtSoftwareRenderViewportTop;
extern int32_t g_FtSoftwareRenderViewportBottom;
extern int32_t g_FtSoftwareRenderViewportLeft;
extern int32_t g_FtSoftwareRenderViewportRight;
extern FtAddress32 g_FtSoftwareRenderWorkspaceA;
extern FtAddress32 g_FtSoftwareRenderWorkspaceB;
extern uint8_t g_FtObservedAbsoluteData_00498458[8];
extern void __cdecl ConfigureWorldRendererDimensions(int32_t width, int32_t height);
extern int32_t __cdecl InitializeSoftwareRasterizerForFrame(uint32_t width, uint32_t height, uint32_t context);
extern void __cdecl DebugLog(const char *message);
extern void __cdecl exit(int32_t code);
extern void __cdecl SubmitEmptySoftwareRenderCommandStream(void);

/* Same storage as (*(int32_t *)&g_FtFrameWidth); declaration location is part of the tested context. */

extern void InitializeSoftwareRasterizerRegisterKernel(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);


extern int ProcessSoftwareRenderCommandStream(FtAddress32 *renderer_state);

extern int32_t GraphicsBackendDispatch30(uint32_t palette_data);

extern uint8_t g_FtRgbTripletWorkspace004CD8A8[768];

extern int32_t CreateNamedMemoryArena(const char *name);
extern FtAddress32 AllocateFromMemoryArena(
    FtAddress32 arena,
    uint32_t size);
extern int32_t WriteExactFileContents(
    const char *file_name,
    void *buffer,
    int32_t byte_count);
extern int32_t ReleaseNamedMemoryArena(int32_t arena_index);
extern int sprintf(char *destination, const char *format, ...);


extern int32_t g_FtScreenshotSequenceNumber;



extern long g_FtFramePresentationModeByOffset4949A4;
extern unsigned char g_FtGraphicsSurfaceStateByOffset50E688[1248];

long PresentFrame(void);
long PresentFrameImpl(void);
long GraphicsBackendDispatch18(unsigned long source,
    unsigned long source_pitch, unsigned long source_x, unsigned long source_y,
    unsigned long width, unsigned long height, unsigned long surface_state,
    unsigned long destination_x, unsigned long destination_y);
long GraphicsBackendDispatch20(unsigned long surface_state);



typedef struct FtByteOne { unsigned char v; } FtByteOne;

void __cdecl ClampRgbPaletteDifference(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, long threshold);
void __cdecl BlendRgbPaletteBytes(const unsigned char *source_a,
    const unsigned char *source_b, unsigned char *destination, long factor);


int32_t __cdecl ConfigureRaceGraphicsMode(void);

void __cdecl ConfigureRaceViewportsAndRasterizer(void);

int32_t InitializeSoftwareRasterizerForFrame(
    uint32_t width,
    uint32_t height,
    FtAddress32 context);

void SubmitEmptySoftwareRenderCommandStream(void);

void UploadLevelPaletteAndSyncRenderState(void);

void SubmitSoftwareRenderCommand11(
    int32_t x0,
    int32_t y0,
    int32_t x1,
    int32_t y1,
    uint32_t value);

void SubmitSoftwareRenderCommand1(
    int32_t x,
    int32_t y,
    uint32_t value);

uint8_t *BlendRgbPaletteTowardColor(
    const uint8_t *source_arg,
    int32_t red,
    int32_t green,
    int32_t blue,
    double amount,
    const int32_t *preserve_mask);

void SaveIndexedFramebufferScreenshot(void);

long PresentFrame(void);

long PresentFrameImpl(void);

void __cdecl ClampRgbPaletteDifference(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long threshold);

void __cdecl BlendRgbPaletteBytes(
    const unsigned char *source_a, const unsigned char *source_b,
    unsigned char *destination, long factor);

#endif
