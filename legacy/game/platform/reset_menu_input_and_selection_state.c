/*
 * Input mode switch handlers and menu input reset (0x004045C0-0x00404A3E).
 *
 * Original file proven by its constant pool, 0x00479180 (0.01), a value the
 * preceding file keeps in its own copy. 004045F0-004047E0 use no constant and
 * stay with 004045C0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */

#include "application/record_bank_storage.h"
#include "reconstruction/absolute_symbols.h"
#include "platform/reset_menu_input_and_selection_state.h"
#include <string.h>

/* Persistent input configuration fields (unaligned DWORDs in the bank). */
#define g_FtInputConfigPersistentField07 (*(long *)(g_FtObservedAbsoluteData_004BF580 + 1415))
#define g_FtInputConfigPersistentField0B (*(long *)(g_FtObservedAbsoluteData_004BF580 + 1419))
#define g_FtInputConfigPersistentField13 (*(long *)(g_FtObservedAbsoluteData_004BF580 + 1427))
#define FT_MENU_GRAPHICS_DISPATCH_ARGUMENT (*(FtAddress32 *)(void *)(g_FtObservedAbsoluteData_004BE5A8 + 8))
#define FT_DIRECTPLAY_MODE_SELECTION (*(long *)(void *)g_FtObservedAbsoluteData_004BE634)
#define FT_SESSION_SELECTION_STATE_ADDRESS ((FtAddress32)(uintptr_t)g_FtObservedAbsoluteData_004BE710)
#define FT_DIRECTPLAY_LIST_REFRESH_FLAG (*(long *)(void *)g_FtObservedAbsoluteData_004BE718)
/* Double view of input rate B (low dword symbol at 0x004BE8A0). */
#define FT_INPUT_RATE_B g_FtInputRateBField4BE8A0

// FUNCTION: FUNWIN 0x004045C0
void SetInputCounterAndRateBOnCode6(long unused, unsigned char code)
{
    (void)unused;
    if (code == 6u) {
        SetInputCounterByOffset4C4E5C(0x320);
        FT_INPUT_RATE_B = 0.01;
    }
}

// FUNCTION: FUNWIN 0x004045F0
/*
 * Reinitializes window, graphics, input, sound and DirectPlay state when code 6
 * asks for a runtime mode change.
 *
 * Parameters:
 *   unused: ignored first caller argument.
 *   code: command byte; only value 6 runs the reinitialization sequence.
 * Returns: nothing.
 */
void ReinitializeRuntimeSubsystemsForModeChange(
    long unused,
    unsigned char code)
{
    FtAddress32 main_window;

    (void)unused;
    ShutdownDirectPlaySession();
    if (code != 6) {
        return;
    }

    g_FtGraphicsModeSwitchInProgress = 1;
    SuspendSoundSystem();
    ShutdownDirectInput();
    ShutdownGraphicsBackend();
    main_window = g_FtMainWindow;
    DestroyWindow(main_window);
    g_FtFullscreenGraphicsModeEnabled = g_FtFullscreenGraphicsModeEnabled == 0;
    InitializeGraphicsBackend();
    ReinitializeDirectInput();
    ResumeSoundSystem();
    g_FtGraphicsModeSwitchInProgress = 0;

    InitializeDirectPlayStateAndOpenConfigurationDialog();

    g_FtGraphicsModeSwitchInProgress = 1;
    SuspendSoundSystem();
    ShutdownDirectInput();
    ShutdownGraphicsBackend();
    main_window = g_FtMainWindow;
    DestroyWindow(main_window);
    g_FtFullscreenGraphicsModeEnabled = g_FtFullscreenGraphicsModeEnabled == 0;
    InitializeGraphicsBackend();
    ReinitializeDirectInput();
    ResumeSoundSystem();
    g_FtGraphicsModeSwitchInProgress = 0;

    if (g_FtNetworkModeByOffset50F9E4 != 3 && g_FtNetworkModeByOffset50F9E4 != 4) {
        *(unsigned char *)(uintptr_t)(g_FtInputStateByteTableBase + 1) = 1;
    } else {
        RefreshDirectPlayPlayerList();
        FT_DIRECTPLAY_MODE_SELECTION = 1;
        if (g_FtNetworkModeByOffset50F9E4 != 3) {
            FT_DIRECTPLAY_MODE_SELECTION = 2;
        }
        FT_DIRECTPLAY_LIST_REFRESH_FLAG = 0;
    }

    g_FtSkipDisplayModePrepassOnce = 1;
    ConfigureCurrentDisplayMode();
    GraphicsBackendDispatch30(FT_MENU_GRAPHICS_DISPATCH_ARGUMENT);
    ResetSessionSelectionState(FT_SESSION_SELECTION_STATE_ADDRESS);
}

// FUNCTION: FUNWIN 0x00404720
void ResetInputDefaultsPreservingSelectedFieldsOnCode6(
    unsigned long unused,
    unsigned char code)
{
    long saved_field_0b;
    long saved_field_07;
    long saved_field_13;

    (void)unused;
    if (code == 6u) {
        saved_field_07 = g_FtInputConfigPersistentField07;
        saved_field_0b = g_FtInputConfigPersistentField0B;
        saved_field_13 = g_FtInputConfigPersistentField13;
        InitializeInputDefaults();
        g_FtInputConfigPersistentField07 = saved_field_07;
        g_FtInputConfigPersistentField0B = saved_field_0b;
        g_FtInputConfigPersistentField13 = saved_field_13;
        *(unsigned char *)(uintptr_t)(g_FtInputStateByteTableBase + 1u) = 1u;
    }
}

// FUNCTION: FUNWIN 0x00404770
void DeleteBundledGhostFilesOnCode6(
    unsigned long unused,
    unsigned char code)
{
    unsigned char *input_state;

    (void)unused;
    if (code == 6) {
        DeleteFileAndMapResult("GHOSTS\\CAPETHOR.GST");
        DeleteFileAndMapResult("GHOSTS\\MOOSEJAW.GST");
        DeleteFileAndMapResult("GHOSTS\\GOLDRUSH.GST");
        DeleteFileAndMapResult("GHOSTS\\SNAKEISL.GST");
        DeleteFileAndMapResult("GHOSTS\\YODELPEA.GST");
        DeleteFileAndMapResult("GHOSTS\\TOKYOBUL.GST");
        DeleteFileAndMapResult("GHOSTS\\LOSTRUIN.GST");
        input_state = (unsigned char *)(uintptr_t)g_FtInputStateByteTableBase;
        input_state[1] = 1;
    }
}

// FUNCTION: FUNWIN 0x004047E0
void ResetMenuInputAndSelectionState(void)
{
    int offset;
    int i;

    for (offset = 0; offset < 100; offset += 4) {
        *(int *)((char *)((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507)) + offset) =
            (*(FtOptionRecord **)((char *)((FtOptionRecord * *)g_FtObservedDataBlock_00404A40_004BE768) + offset))->value;
    }

    if (((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[0] == 1) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) = ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[2] ^ 1;
    } else {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) = 0;
    }

    if (((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[3] == 0) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) = 0;
    } else if (((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[3] == 1) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) = 1;
    } else if (((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[3] == 2) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) = 2;
    } else if (((int *)(g_FtObservedAbsoluteData_004BF580 + 0x507))[3] == 3) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) = 3;
    }

    ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x1c))[0] = g_FtCheatIndexOrderByOffset4BE6E0[(*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x40))];
    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) == 1) {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x1c))[1] = g_FtCheatIndexOrderByOffset4BE6E0[(*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x44))];
    } else {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x1c))[1] = 1;
    }

    for (i = 2; i < 8; ++i) {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x1c))[i] = i;
    }

    {
        char *label;
        int *selection;
        selection = &((int *)(g_FtObservedAbsoluteData_004BF580 + 0x1c))[1];
        label = ((char (*)[15])(g_FtObservedAbsoluteData_004BF580 + 0x7b))[0];
        do {
            strcpy(label, ((const char * *)g_FtObservedPointer_0047E558)[*selection]);
            ++selection;
            label += 15;
        } while (label < ((char *)(g_FtObservedAbsoluteData_004BF580 + 0xe4)));
    }

    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) == 1) {
        strcpy(((char (*)[15])(g_FtObservedAbsoluteData_004BF580 + 0x7b))[0], ((char *)(g_FtObservedAbsoluteData_004BF580 + 0xe4)));
    }

    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) == 1) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4c)) = (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x68));
    } else {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4c)) = 1;
    }

    for (i = 0; i < 6; ++i) {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x50))[i] = 1;
    }

    (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x15f)) = 0;
    if ((*(int *)g_FtObservedAbsoluteData_004BE710) != 2) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x15f)) = 2;
    }

    (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x163)) = 0;
    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) != 1) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x163)) = 1;
    }

    for (i = 0; i < 6; ++i) {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x167))[i] = 1;
    }

    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) == 0) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0xf3)) = 0;
    } else {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0xf3)) = (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x51f));
    }

    (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x107)) = 3 - (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x103));

    if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x8)) != 2) {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x153)) = 6;
    } else {
        (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x153)) = 2;
        if ((*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x4)) == 0) {
            (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x153)) = 1;
        }
    }

    for (i = 0; i < 8; ++i) {
        ((int *)(g_FtObservedAbsoluteData_004BF580 + 0x133))[i] = i;
    }

    (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x197)) = (*(int *)g_FtObservedAbsoluteData_004BE710);
    (*(int *)(g_FtObservedAbsoluteData_004BF580 + 0x58f)) = 0;
}
