#ifndef FUNTRACKS_INPUT_MODE_SWITCH_H
#define FUNTRACKS_INPUT_MODE_SWITCH_H

#include "application/record_bank_storage.h"
#include "reconstruction/absolute_symbols.h"

/* Shared declarations of set_input_counter_and_rate_a_on_code6.c and
 * reset_menu_input_and_selection_state.c (0x00404590-0x00404A3E): ABI
 * declarations and external storage; no globals are defined here. */
#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#elif defined(__i386__)
#define FT_STDCALL __attribute__((stdcall))
#else
#define FT_STDCALL
#endif

typedef long (FT_STDCALL *FtDestroyWindowProc)(FtAddress32 window);

extern __declspec(dllimport) long FT_STDCALL DestroyWindow(FtAddress32 window);

extern long ConfigureCurrentDisplayMode(void);
extern long ResetSessionSelectionState(FtAddress32 state);
extern long ShutdownDirectInput(void);
extern long ReinitializeDirectInput(void);
extern long InitializeGraphicsBackend(void);
extern long ShutdownGraphicsBackend(void);
extern long GraphicsBackendDispatch30(FtAddress32 palette_data);
extern long SuspendSoundSystem(void);
extern long ResumeSoundSystem(void);
extern long InitializeDirectPlayStateAndOpenConfigurationDialog(void);
extern long ShutdownDirectPlaySession(void);
extern long RefreshDirectPlayPlayerList(void);
extern long SetInputCounterByOffset4C4E5C(long value);
extern void InitializeInputDefaults(void);
extern long DeleteFileAndMapResult(const char *file_name);

extern long g_FtFullscreenGraphicsModeEnabled;
extern long g_FtGraphicsModeSwitchInProgress;
extern unsigned char g_FtObservedAbsoluteData_004BE5A8[12];
extern unsigned char g_FtObservedAbsoluteData_004BE634[4];
extern long g_FtSkipDisplayModePrepassOnce;
extern unsigned char g_FtObservedAbsoluteData_004BE710[4];
extern unsigned char g_FtObservedAbsoluteData_004BE718[4];
extern FtAddress32 g_FtMainWindow;
extern long g_FtNetworkModeByOffset50F9E4;
extern double g_FtInputRateAField4BE8C0;
extern double g_FtInputRateBField4BE8A0;
extern FtAddress32 g_FtInputStateByteTableBase;

typedef struct FtOptionRecord {
    unsigned char reserved[0x14];
    int value;
} FtOptionRecord;

extern unsigned char g_FtObservedDataBlock_00404A40_004BE768[100];
extern unsigned char g_FtObservedAbsoluteData_004BF580[1431];
extern int32_t g_FtCheatIndexOrderByOffset4BE6E0[11];
extern FtAddress32 g_FtObservedPointer_0047E558[12];

/* Command handlers; the first argument is ignored by the byte-code handlers. */
void SetInputCounterAndRateAOnCode6(long unused, unsigned char code);
void SetInputCounterAndRateBOnCode6(long unused, unsigned char code);
void ReinitializeRuntimeSubsystemsForModeChange(
    long unused, unsigned char code);
void ResetInputDefaultsPreservingSelectedFieldsOnCode6(
    unsigned long unused, unsigned char code);
void DeleteBundledGhostFilesOnCode6(unsigned long unused, unsigned char code);
void ResetMenuInputAndSelectionState(void);

#endif
