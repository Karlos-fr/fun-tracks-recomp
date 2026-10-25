/* Audit 2026-10-17: reconstructed bodies 0x00411FE0-0x00412499 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "application/application_main_window.h"
#include "tests/harness/ft_harness.h"

/* The WinMain file defines the DirectX GUIDs (INITGUID): the original keeps
 * them in this object's constants, 0x004793D8-0x00479567, right after those
 * of the preceding file (cubic_interpolation_segments, 0x004793C8), in
 * header order: ddraw.h, dinput.h, then the game's DirectPlay application
 * GUID, which WinMain uses. */
#include <initguid.h>
#include <ddraw.h>
#include "platform/directinput_guids.h"

// GLOBAL: FUNWIN 0x00479558
DEFINE_GUID(g_FtDirectPlayApplicationGuid,
    0x1D29FDA4, 0x955E, 0x11D0, 0x98, 0x33, 0x00, 0x40, 0x05, 0x23, 0xDF, 0xFD);

// FUNCTION: FUNWIN 0x00411FE0
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command)
{
    struct FtWinMainLocals locals;
    BOOL (FT_STDCALL *peek_proc)(LPMSG, HWND, UINT, UINT, UINT);
    BOOL (FT_STDCALL *get_proc)(LPMSG, HWND, UINT, UINT);
    LRESULT (FT_STDCALL *dispatch_proc)(const MSG *);
    BOOL (FT_STDCALL *translate_proc)(const MSG *);

    (void)previous;
    (void)command_line;
    (void)show_command;

    g_FtDirectPlayApplicationGuidPointer = &g_FtDirectPlayApplicationGuid;
    g_FtApplicationInstanceHandle = (FtAddress32)(uintptr_t)instance;
    g_FtMainWindowCursor = (FtAddress32)(uintptr_t)LoadCursorA(0, IDC_ARROW);

    locals.window_class.cbClsExtra = 0;
    locals.window_class.cbWndExtra = 0;
    locals.window_class.hInstance = (HINSTANCE)(uintptr_t)g_FtApplicationInstanceHandle;
    locals.window_class.style = CS_DBLCLKS;
    locals.window_class.lpfnWndProc = ft_app_main_window_proc;
    locals.window_class.hIcon = LoadIconA(0, IDI_APPLICATION);
    locals.window_class.hCursor = (HCURSOR)(uintptr_t)g_FtMainWindowCursor;
    locals.window_class.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    locals.window_class.lpszMenuName = 0;
    locals.window_class.lpszClassName = g_FtApplicationWindowClassName;

    if ((((FtRegisterClassAAsIntProc)RegisterClassA)(&locals.window_class) & 0xffff) == 0) {
        return 0;
    }

    g_FtHighResolutionTimerAvailable =
        (unsigned long)QueryPerformanceFrequency(&g_FtPerformanceCounterFrequency) >= 1;
    if (g_FtHighResolutionTimerAvailable == 1) {
        QueryPerformanceCounter(&g_FtPerformanceCounterOrigin);
    } else {
        timeBeginPeriod(1);
    }

    ft_platform_prepare_application_subsystems();
    if (!ft_app_initialize_application_subsystems()) {
        return 0;
    }

    peek_proc = PeekMessageA;
    get_proc = GetMessageA;
    dispatch_proc = DispatchMessageA;
    translate_proc = TranslateMessage;

    for (;;) {
        if (g_FtApplicationWindowActive != 0) {
            if (peek_proc(&locals.message, 0, 0, 0, PM_NOREMOVE)) {
                if (!get_proc(&locals.message, 0, 0, 0)) {
                    return (int)locals.message.wParam;
                }
                translate_proc(&locals.message);
                dispatch_proc(&locals.message);
                continue;
            }
            if (!ft_app_idle_frame_dispatch()) {
                ft_app_request_main_window_close();
            }
            continue;
        }
        if (!get_proc(&locals.message, 0, 0, 0)) {
            return (int)locals.message.wParam;
        }
        translate_proc(&locals.message);
        dispatch_proc(&locals.message);
    }
}

/* Origine : 0x00412170 IdleFrameDispatch. */
long ft_app_idle_frame_dispatch(void)
{
    long phase;
    long shutdown_completed;

    phase = g_FtApplicationLifecyclePhase;
    if (phase != 0) {
        goto dispatch_active_phase;
    }
    if (g_FtApplicationInitializationDispatched != 0) {
        goto dispatch_active_phase;
    }

    g_FtApplicationInitializationDispatched = 1;
    g_FtApplicationClockMilliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_initialize_game_lifecycle();
    g_FtApplicationLifecyclePhase = 1;

return_active:
    return 1;

dispatch_active_phase:
    shutdown_completed = g_FtApplicationShutdownCompleted;
    if (phase == 1 && shutdown_completed == 0) {
        g_FtApplicationClockMilliseconds = ft_app_read_application_clock_milliseconds();
        ft_app_run_game_frame();
        return 1;
    }

    if (phase != 2 || shutdown_completed != 0) {
        goto return_active;
    }

    g_FtApplicationClockMilliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_shutdown_game_lifecycle();
    ft_platform_shutdown_memory_subsystem();
    if (g_FtHighResolutionTimerAvailable == 0) {
        timeEndPeriod(1);
    }
    g_FtApplicationShutdownCompleted = 1;
    return 0;
}

/* Origine : 0x00412210 MainWindowProc. */
LRESULT CALLBACK ft_app_main_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_DESTROY:
        if (g_FtGraphicsModeSwitchInProgress == 0) {
            ft_app_shutdown_graphics_and_input();
            PostQuitMessage(0);
        }
        return 0;

    case WM_MOVE:
    case WM_SIZE:
        if (g_FtFullscreenGraphicsModeEnabled != 0) {
            SetRect((RECT *)g_FtMainWindowClientRectangle, 0, 0,
                    GetSystemMetrics(0), GetSystemMetrics(1));
        } else {
            GetClientRect(window, (RECT *)g_FtMainWindowClientRectangle);
            ClientToScreen(window, (POINT *)g_FtMainWindowClientRectangle);
            ClientToScreen(window, (POINT *)(g_FtMainWindowClientRectangle + 2));
        }
        break;

    case WM_ACTIVATEAPP:
        g_FtApplicationWindowActive = wparam;
        break;

    case WM_SETCURSOR:
        if (g_FtFullscreenGraphicsModeEnabled != 0) {
            SetCursor(NULL);
            return 1;
        }
        SetCursor((HCURSOR)(uintptr_t)g_FtMainWindowCursor);
        return 1;

    case WM_CREATE:
    case WM_KEYDOWN:
        return 0;

    case WM_SYSKEYUP:
        if (wparam == 13 && g_FtApplicationSubsystemsInitialized == 1) {
            g_FtGraphicsModeSwitchInProgress = 1;
            ft_platform_release_direct_input();
            ft_render_shutdown_graphics_backend();
            DestroyWindow((HWND)(uintptr_t)g_FtMainWindow);
            g_FtFullscreenGraphicsModeEnabled =
                g_FtFullscreenGraphicsModeEnabled == 0;
            ft_render_initialize_graphics_backend();
            ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                                  FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS);
            g_FtGraphicsModeSwitchInProgress = 0;
        }
        break;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}

/* Origine : 0x004123A0 ReadApplicationClockMilliseconds. */
long ft_app_read_application_clock_milliseconds(void)
{
    unsigned long sample;

    /* Harnais (étape 2) : horloge déterministe, un tick par appel. */
    if (ft_harness_is_active())
        return ft_harness_read_clock_ms();

    if (g_FtHighResolutionTimerAvailable == 1) {
        QueryPerformanceCounter(&g_FtPerformanceCounterSample);
        sample = (unsigned long)(((g_FtPerformanceCounterSample.QuadPart -
            g_FtPerformanceCounterOrigin.QuadPart) * 1000) /
            g_FtPerformanceCounterFrequency.QuadPart);
    } else {
        sample = timeGetTime();
    }

    if (g_FtPreviousApplicationTimerSample == 0) {
        g_FtPreviousApplicationTimerSample = sample;
    }
    if (g_FtApplicationWindowActive != 0) {
        g_FtActiveApplicationMilliseconds +=
            sample - g_FtPreviousApplicationTimerSample;
    }
    g_FtPreviousApplicationTimerSample = sample;
    return (long)g_FtActiveApplicationMilliseconds;
}

/* Origine : 0x00412440 InitializeApplicationSubsystems. */
int ft_app_initialize_application_subsystems(void)
{
    ft_render_configure_graphics_backend(0);

    if (!ft_render_initialize_graphics_backend()) {
        goto initialization_failed;
    }
    if (!ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                               FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS)) {
        goto initialization_failed;
    }

    g_FtApplicationSubsystemsInitialized = 1;
    return 1;

initialization_failed:
    return 0;
}

/* Origine : 0x00412470 RequestMainWindowClose. */
void ft_app_request_main_window_close(void)
{
    PostMessageA((HWND)(uintptr_t)g_FtMainWindow, WM_CLOSE, 0, 0);
}

/* Origine : 0x00412490 ShutdownGraphicsAndInput. */
int ft_app_shutdown_graphics_and_input(void)
{
    ft_render_shutdown_graphics_backend();
    return ft_platform_release_direct_input();
}


/* Owned storage retained from the integrated routine sources.
 * This functional ownership does not establish the original object boundary. */
/*
 * Initialized data of this file, 0x00493700-0x0049379F: the original keeps it
 * in .data (explicit initializers), in this order, between the data of the
 * previous and the next object. The window class name and title, the
 * fullscreen flag and the sound window handle lie inside this range, so they
 * belong to this file; their array sizes are the gaps to the next datum.
 * 0x00493704 and 0x00493710 are read by no routine.
 */
// GLOBAL: FUNWIN 0x00493700
long g_FtHighResolutionTimerAvailable = 0;
// GLOBAL: FUNWIN 0x00493704
long g_FtObservedAbsoluteData_00493704 = 1;
// GLOBAL: FUNWIN 0x00493708
int32_t g_FtFullscreenGraphicsModeEnabled = 1;
// GLOBAL: FUNWIN 0x0049370C
long g_FtGraphicsModeSwitchInProgress = 0;
// GLOBAL: FUNWIN 0x00493710
long g_FtObservedAbsoluteData_00493710 = 0;
// GLOBAL: FUNWIN 0x00493714
long g_FtApplicationLifecyclePhase = 0;
// GLOBAL: FUNWIN 0x00493718
FtAddress32 g_FtSoundWindow = 0;
// GLOBAL: FUNWIN 0x0049371C
long g_FtApplicationClockMilliseconds = 0;
// GLOBAL: FUNWIN 0x00493720
char g_FtApplicationWindowClassName[56] = "Fun Tracks";
// GLOBAL: FUNWIN 0x00493758
char g_FtApplicationWindowTitle[52] = "Fun Tracks";
// GLOBAL: FUNWIN 0x0049378C
unsigned long g_FtActiveApplicationMilliseconds = 0;
// GLOBAL: FUNWIN 0x00493790
long g_FtApplicationInitializationDispatched = 0;
// GLOBAL: FUNWIN 0x00493794
long g_FtApplicationShutdownCompleted = 0;
// GLOBAL: FUNWIN 0x00493798
unsigned long g_FtPreviousApplicationTimerSample = 0;

// GLOBAL: FUNWIN 0x004C5348
LARGE_INTEGER g_FtPerformanceCounterFrequency;

// GLOBAL: FUNWIN 0x004C5368
LARGE_INTEGER g_FtPerformanceCounterOrigin;

// GLOBAL: FUNWIN 0x004C5378
LARGE_INTEGER g_FtPerformanceCounterSample;

// GLOBAL: FUNWIN 0x004C5384
long g_FtApplicationWindowActive;

// GLOBAL: FUNWIN 0x004C5350
long g_FtMainWindowClientRectangle[4];

// GLOBAL: FUNWIN 0x004C5360
FtAddress32 g_FtMainWindowCursor;

// GLOBAL: FUNWIN 0x004C5390
long g_FtApplicationSubsystemsInitialized;
