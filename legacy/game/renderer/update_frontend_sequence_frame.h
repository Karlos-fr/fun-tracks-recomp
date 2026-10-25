#ifndef FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H
#define FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H

#include "renderer/display_menu_runtime.h"

extern uint8_t g_FtObservedAbsoluteData_0047DC40[4];
extern char g_FtMenuTablePath[23];
extern char g_FtString0047E938[23];
extern FtAddress32 g_FtMenuWorldObjectRecords;
extern long g_FtMenuSoundOutputLevel;
extern uint8_t g_FtObservedAbsoluteData_004BE594[16];
extern uint8_t g_FtObservedAbsoluteData_004BE5A8[12];
extern uint8_t g_FtObservedAbsoluteData_004BE5B8[36];
extern uint8_t g_FtObservedAbsoluteData_004BE5E0[16];
extern long g_FtMenuSoundAvailable;
extern uint8_t g_FtObservedAbsoluteData_004BE5F4[28];
extern uint8_t g_FtObservedAbsoluteData_004BE62C[4];
extern uint8_t g_FtObservedAbsoluteData_004BE634[4];
extern uint8_t g_FtObservedAbsoluteData_004BE658[4];
extern long g_FtSkipDisplayModePrepassOnce;
extern uint8_t g_FtObservedAbsoluteData_004BE72C[4];
extern FtAddress32 g_FtMainRenderStateAddress;
extern uint8_t g_FtObservedAbsoluteData_004BE820[12];
extern uint8_t g_FtObservedAbsoluteData_004BE830[16];
extern uint8_t g_FtObservedAbsoluteData_004BE86C[8];
extern int32_t g_FtSoundQueueEnabledByOffset4BE874;
extern uint8_t g_FtObservedAbsoluteData_004BE878[32];
extern double g_FtInputRateBField4BE8A0;
extern uint8_t g_FtObservedAbsoluteData_004BE8A8[4];
extern FtAddress32 g_FtActivePaletteBufferAddress;
extern double g_FtFrameDeltaTime;
extern uint8_t g_FtObservedAbsoluteData_004BEB48[4];
extern uint8_t g_FtObservedAbsoluteData_004BF550[24];

void InitializeMenuSceneResources(void);
int InitializeSoftwareRasterizer(
    unsigned long width,
    unsigned long height,
    FtAddress32 context);
long UpdateFrontendSequenceFrame(void);
int ShutdownGameRuntimeResources(void);
void NoOpAfterDirectInputPoll(void);

#endif /* FUNTRACKS_RENDERER_UPDATE_FRONTEND_SEQUENCE_FRAME_H */
