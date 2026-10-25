#ifndef FUNTRACKS_APPLICATION_MAIN_WINDOW_H
#define FUNTRACKS_APPLICATION_MAIN_WINDOW_H

#include <windows.h>
#include <string.h>

#include "reconstruction/absolute_symbols.h"
#include "base_types.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif

extern const GUID g_net_direct_play_application_guid;
extern const GUID *g_direct_play_application_guid_pointer;
extern FtAddress32 g_application_instance_handle;
extern long g_application_window_active;
extern char g_application_window_class_name[];
extern long g_application_lifecycle_phase;
extern int32_t g_application_clock_milliseconds;
extern long g_application_initialization_dispatched;
extern long g_application_shutdown_completed;
extern long g_graphics_mode_switch_in_progress;
extern long g_app_main_window_client_rectangle[4];
extern int32_t g_app_fullscreen_graphics_mode_enabled;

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
struct FtWindowEvent;
int ft_app_handle_window_event(const struct FtWindowEvent *event);
long ft_app_read_application_clock_milliseconds(void);
int ft_app_initialize_application_subsystems(void);
void ft_app_request_main_window_close(void);
int ft_app_shutdown_graphics_and_input(void);

extern long g_application_subsystems_initialized;
#endif
