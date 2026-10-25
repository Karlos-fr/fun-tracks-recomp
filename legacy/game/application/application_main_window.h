#ifndef FUNTRACKS_APPLICATION_MAIN_WINDOW_H
#define FUNTRACKS_APPLICATION_MAIN_WINDOW_H

#include <windows.h>
#include <mmsystem.h>
#include <string.h>

#include "reconstruction/absolute_symbols.h"
#include "base_types.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif

extern const GUID g_FtDirectPlayApplicationGuid;
extern const GUID *g_FtDirectPlayApplicationGuidPointer;
extern FtAddress32 g_FtApplicationInstanceHandle;
extern FtAddress32 g_FtMainWindowCursor;
extern long g_FtHighResolutionTimerAvailable;
extern long g_FtApplicationWindowActive;
extern char g_FtApplicationWindowClassName[];
extern LARGE_INTEGER g_FtPerformanceCounterFrequency;
extern LARGE_INTEGER g_FtPerformanceCounterOrigin;
extern LARGE_INTEGER g_FtPerformanceCounterSample;
extern unsigned long g_FtActiveApplicationMilliseconds;
extern unsigned long g_FtPreviousApplicationTimerSample;
extern long g_FtApplicationLifecyclePhase;
extern long g_FtApplicationClockMilliseconds;
extern long g_FtApplicationInitializationDispatched;
extern long g_FtApplicationShutdownCompleted;
extern long g_FtGraphicsModeSwitchInProgress;
extern long g_FtMainWindowClientRectangle[4];
extern long g_FtFullscreenGraphicsModeEnabled;

extern int ft_platform_prepare_application_subsystems(void);
extern int ft_app_initialize_game_lifecycle(void);
extern int ft_app_run_game_frame(void);
extern int ft_app_shutdown_game_lifecycle(void);
extern int ft_platform_shutdown_memory_subsystem(void);
extern int ft_render_configure_graphics_backend(int backend);
/* Recomp (étape 3) : ft_platform_initialize_direct_input (0x00455BF0) prend le délai et la cadence de répétition
 * des touches. Bizarrerie d'origine : le jeu l'appelle sans argument et la routine lit ce qui est
 * sur la pile ; mesuré sur l'original (harnais, 2026-10-25) : 0x004120BA et 0x0019FF74, soit plus
 * de 28 minutes : aucune répétition automatique. Ces valeurs sont passées explicitement. */
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS 0x004120BAu
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS 0x0019FF74u
extern long ft_platform_initialize_direct_input(unsigned long repeat_delay, unsigned long repeat_interval);
extern int ft_platform_release_direct_input(void);
extern int ft_render_initialize_graphics_backend(void);
extern int ft_render_shutdown_graphics_backend(void);

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command);
long ft_app_idle_frame_dispatch(void);
LRESULT CALLBACK ft_app_main_window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
long ft_app_read_application_clock_milliseconds(void);
int ft_app_initialize_application_subsystems(void);
void ft_app_request_main_window_close(void);
int ft_app_shutdown_graphics_and_input(void);

extern __declspec(dllimport) int FT_STDCALL QueryPerformanceFrequency(LARGE_INTEGER *frequency);
extern __declspec(dllimport) int FT_STDCALL QueryPerformanceCounter(LARGE_INTEGER *sample);
extern __declspec(dllimport) unsigned int FT_STDCALL timeBeginPeriod(unsigned int period_ms);
extern __declspec(dllimport) unsigned int FT_STDCALL timeEndPeriod(unsigned int period_ms);
extern __declspec(dllimport) unsigned long FT_STDCALL timeGetTime(void);
extern __declspec(dllimport) HCURSOR FT_STDCALL LoadCursorA(HINSTANCE instance, LPCSTR cursor_name);
extern __declspec(dllimport) HICON FT_STDCALL LoadIconA(HINSTANCE instance, LPCSTR icon_name);
extern __declspec(dllimport) HGDIOBJ FT_STDCALL GetStockObject(int object_id);
extern __declspec(dllimport) ATOM FT_STDCALL RegisterClassA(const WNDCLASSA *window_class);
typedef int (FT_STDCALL *FtRegisterClassAAsIntProc)(const WNDCLASSA *window_class);
extern __declspec(dllimport) BOOL FT_STDCALL PeekMessageA(LPMSG message, HWND window, UINT filter_min, UINT filter_max, UINT remove_message);
extern __declspec(dllimport) BOOL FT_STDCALL GetMessageA(LPMSG message, HWND window, UINT filter_min, UINT filter_max);
extern __declspec(dllimport) BOOL FT_STDCALL TranslateMessage(const MSG *message);
extern __declspec(dllimport) LRESULT FT_STDCALL DispatchMessageA(const MSG *message);
extern __declspec(dllimport) void FT_STDCALL PostQuitMessage(int exit_code);
extern __declspec(dllimport) BOOL FT_STDCALL SetRect(RECT *rect, int left, int top, int right, int bottom);
extern __declspec(dllimport) int FT_STDCALL GetSystemMetrics(int index);
extern __declspec(dllimport) BOOL FT_STDCALL GetClientRect(HWND window, RECT *rect);
extern __declspec(dllimport) BOOL FT_STDCALL ClientToScreen(HWND window, POINT *point);
extern __declspec(dllimport) HCURSOR FT_STDCALL SetCursor(HCURSOR cursor);
extern __declspec(dllimport) BOOL FT_STDCALL DestroyWindow(HWND window);
extern __declspec(dllimport) LRESULT FT_STDCALL DefWindowProcA(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
extern __declspec(dllimport) BOOL FT_STDCALL PostMessageA(HWND window, UINT message, WPARAM wparam, LPARAM lparam);

struct FtWinMainLocals {
    MSG message;
    WNDCLASSA window_class;
};


extern long g_FtApplicationSubsystemsInitialized;
#endif
