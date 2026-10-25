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

/* Origine : 0x00479558 g_net_direct_play_application_guid. */
DEFINE_GUID(g_net_direct_play_application_guid,
    0x1D29FDA4, 0x955E, 0x11D0, 0x98, 0x33, 0x00, 0x40, 0x05, 0x23, 0xDF, 0xFD);

/* Origine : 0x00411FE0 WinMain. */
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

    g_direct_play_application_guid_pointer = &g_net_direct_play_application_guid;
    g_application_instance_handle = (FtAddress32)(uintptr_t)instance;
    g_app_main_window_cursor = (FtAddress32)(uintptr_t)LoadCursorA(0, IDC_ARROW);

    locals.window_class.cbClsExtra = 0;
    locals.window_class.cbWndExtra = 0;
    locals.window_class.hInstance = (HINSTANCE)(uintptr_t)g_application_instance_handle;
    locals.window_class.style = CS_DBLCLKS;
    locals.window_class.lpfnWndProc = ft_app_main_window_proc;
    locals.window_class.hIcon = LoadIconA(0, IDI_APPLICATION);
    locals.window_class.hCursor = (HCURSOR)(uintptr_t)g_app_main_window_cursor;
    locals.window_class.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    locals.window_class.lpszMenuName = 0;
    locals.window_class.lpszClassName = g_application_window_class_name;

    if ((((FtRegisterClassAAsIntProc)RegisterClassA)(&locals.window_class) & 0xffff) == 0) {
        return 0;
    }

    g_app_high_resolution_timer_available =
        (unsigned long)QueryPerformanceFrequency(&g_app_performance_counter_frequency) >= 1;
    if (g_app_high_resolution_timer_available == 1) {
        QueryPerformanceCounter(&g_app_performance_counter_origin);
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
        if (g_application_window_active != 0) {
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

    phase = g_application_lifecycle_phase;
    if (phase != 0) {
        goto dispatch_active_phase;
    }
    if (g_application_initialization_dispatched != 0) {
        goto dispatch_active_phase;
    }

    g_application_initialization_dispatched = 1;
    g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_initialize_game_lifecycle();
    g_application_lifecycle_phase = 1;

return_active:
    return 1;

dispatch_active_phase:
    shutdown_completed = g_application_shutdown_completed;
    if (phase == 1 && shutdown_completed == 0) {
        g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
        ft_app_run_game_frame();
        return 1;
    }

    if (phase != 2 || shutdown_completed != 0) {
        goto return_active;
    }

    g_application_clock_milliseconds = ft_app_read_application_clock_milliseconds();
    ft_app_shutdown_game_lifecycle();
    ft_platform_shutdown_memory_subsystem();
    if (g_app_high_resolution_timer_available == 0) {
        timeEndPeriod(1);
    }
    g_application_shutdown_completed = 1;
    return 0;
}

/* Origine : 0x00412210 MainWindowProc. */
LRESULT CALLBACK ft_app_main_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_DESTROY:
        if (g_graphics_mode_switch_in_progress == 0) {
            ft_app_shutdown_graphics_and_input();
            PostQuitMessage(0);
        }
        return 0;

    case WM_MOVE:
    case WM_SIZE:
        if (g_app_fullscreen_graphics_mode_enabled != 0) {
            SetRect((RECT *)g_app_main_window_client_rectangle, 0, 0,
                    GetSystemMetrics(0), GetSystemMetrics(1));
        } else {
            GetClientRect(window, (RECT *)g_app_main_window_client_rectangle);
            ClientToScreen(window, (POINT *)g_app_main_window_client_rectangle);
            ClientToScreen(window, (POINT *)(g_app_main_window_client_rectangle + 2));
        }
        break;

    case WM_ACTIVATEAPP:
        g_application_window_active = wparam;
        break;

    case WM_SETCURSOR:
        if (g_app_fullscreen_graphics_mode_enabled != 0) {
            SetCursor(NULL);
            return 1;
        }
        SetCursor((HCURSOR)(uintptr_t)g_app_main_window_cursor);
        return 1;

    case WM_CREATE:
    case WM_KEYDOWN:
        return 0;

    case WM_SYSKEYUP:
        if (wparam == 13 && g_application_subsystems_initialized == 1) {
            g_graphics_mode_switch_in_progress = 1;
            ft_platform_release_direct_input();
            ft_render_shutdown_graphics_backend();
            DestroyWindow((HWND)(uintptr_t)g_game_main_window);
            g_app_fullscreen_graphics_mode_enabled =
                g_app_fullscreen_graphics_mode_enabled == 0;
            ft_render_initialize_graphics_backend();
            ft_platform_initialize_direct_input(FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS,
                                  FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS);
            g_graphics_mode_switch_in_progress = 0;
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

    if (g_app_high_resolution_timer_available == 1) {
        QueryPerformanceCounter(&g_app_performance_counter_sample);
        sample = (unsigned long)(((g_app_performance_counter_sample.QuadPart -
            g_app_performance_counter_origin.QuadPart) * 1000) /
            g_app_performance_counter_frequency.QuadPart);
    } else {
        sample = timeGetTime();
    }

    if (g_app_previous_application_timer_sample == 0) {
        g_app_previous_application_timer_sample = sample;
    }
    if (g_application_window_active != 0) {
        g_app_active_application_milliseconds +=
            sample - g_app_previous_application_timer_sample;
    }
    g_app_previous_application_timer_sample = sample;
    return (long)g_app_active_application_milliseconds;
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

    g_application_subsystems_initialized = 1;
    return 1;

initialization_failed:
    return 0;
}

/* Origine : 0x00412470 RequestMainWindowClose. */
void ft_app_request_main_window_close(void)
{
    PostMessageA((HWND)(uintptr_t)g_game_main_window, WM_CLOSE, 0, 0);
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
/* Origine : 0x00493700 g_FtHighResolutionTimerAvailable. */
long g_app_high_resolution_timer_available = 0;
/* Origine : 0x00493704 g_FtObservedAbsoluteData_00493704. */
/** Mot (1) lu par aucun code, après g_app_high_resolution_timer_available. */
long g_app_unused_after_timer_flag = 1;
/* Origine : 0x00493708 g_FtFullscreenGraphicsModeEnabled. */
int32_t g_app_fullscreen_graphics_mode_enabled = 1;
/* Origine : 0x0049370C g_FtGraphicsModeSwitchInProgress. */
long g_graphics_mode_switch_in_progress = 0;
/* Origine : 0x00493710 g_FtObservedAbsoluteData_00493710. */
/** Mot lu par aucun code, après g_graphics_mode_switch_in_progress. */
long g_app_unused_after_mode_switch_flag = 0;
/* Origine : 0x00493714 g_FtApplicationLifecyclePhase. */
long g_application_lifecycle_phase = 0;
/* Origine : 0x00493718 g_FtSoundWindow. */
FtAddress32 g_sound_window = 0;
/* Origine : 0x0049371C g_FtApplicationClockMilliseconds. */
long g_application_clock_milliseconds = 0;
/* Origine : 0x00493720 g_FtApplicationWindowClassName. */
char g_application_window_class_name[56] = "Fun Tracks";
/* Origine : 0x00493758 g_FtApplicationWindowTitle. */
char g_application_window_title[52] = "Fun Tracks";
/* Origine : 0x0049378C g_FtActiveApplicationMilliseconds. */
unsigned long g_app_active_application_milliseconds = 0;
/* Origine : 0x00493790 g_FtApplicationInitializationDispatched. */
long g_application_initialization_dispatched = 0;
/* Origine : 0x00493794 g_FtApplicationShutdownCompleted. */
long g_application_shutdown_completed = 0;
/* Origine : 0x00493798 g_FtPreviousApplicationTimerSample. */
unsigned long g_app_previous_application_timer_sample = 0;

/* Origine : 0x004C5348 g_FtPerformanceCounterFrequency. */
LARGE_INTEGER g_app_performance_counter_frequency;

/* Origine : 0x004C5368 g_FtPerformanceCounterOrigin. */
LARGE_INTEGER g_app_performance_counter_origin;

/* Origine : 0x004C5378 g_FtPerformanceCounterSample. */
LARGE_INTEGER g_app_performance_counter_sample;

/* Origine : 0x004C5384 g_FtApplicationWindowActive. */
long g_application_window_active;

/* Origine : 0x004C5350 g_FtMainWindowClientRectangle. */
long g_app_main_window_client_rectangle[4];

/* Origine : 0x004C5360 g_FtMainWindowCursor. */
FtAddress32 g_app_main_window_cursor;

/* Origine : 0x004C5390 g_FtApplicationSubsystemsInitialized. */
long g_application_subsystems_initialized;
