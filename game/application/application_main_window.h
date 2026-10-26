#ifndef FUNTRACKS_APPLICATION_MAIN_WINDOW_H
#define FUNTRACKS_APPLICATION_MAIN_WINDOW_H

#include <windows.h>
#include <string.h>

#include "game/data/absolute_symbols.h"
#include "game/application/game_lifecycle_graphics.h"
#include "platform/engine/memory_resource_management.h"
#include "platform/engine/directinput_backend.h"
#include "render/software/graphics_dispatch.h"
#include "game/base_types.h"
#include "platform/ft_net.h"

#if defined(_MSC_VER)
#define FT_STDCALL __stdcall
#else
#define FT_STDCALL
#endif

/** GUID {1D29FDA4-955E-11D0-9833-00400523DFFD}, dans l'ordre de ses octets en mémoire. */
extern const FtNetApplicationId g_net_direct_play_application_guid;
extern int32_t g_application_window_active;
extern int32_t g_application_lifecycle_phase;
extern int32_t g_application_clock_milliseconds;
extern int32_t g_application_initialization_dispatched;
extern int32_t g_application_shutdown_completed;
extern int32_t g_graphics_mode_switch_in_progress;
extern int32_t g_app_main_window_client_rectangle[4];
extern int32_t g_app_fullscreen_graphics_mode_enabled;

/* Recomp (étape 3) : ft_platform_initialize_direct_input (0x00455BF0) prend le délai et la cadence de répétition
 * des touches. Bizarrerie d'origine : le jeu l'appelle sans argument et la routine lit ce qui est
 * sur la pile ; mesuré sur l'original (harnais, 2026-10-25) : 0x004120BA et 0x0019FF74, soit plus
 * de 28 minutes : aucune répétition automatique. Ces valeurs sont passées explicitement. */
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_DELAY_MS 0x004120BAu
#define FT_DIRECTINPUT_ORIGINAL_REPEAT_INTERVAL_MS 0x0019FF74u

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command);
int32_t ft_app_idle_frame_dispatch(void);
struct FtWindowEvent;
/**
 * Recomp (étape 5) : traite un événement de ft_window comme la procédure de fenêtre de 1997
 * traitait ses messages. Renvoie 0 quand le jeu doit s'arrêter (WM_DESTROY puis PostQuitMessage).
 */
int ft_app_handle_window_event(const struct FtWindowEvent *event);
int32_t ft_app_read_application_clock_milliseconds(void);
int ft_app_initialize_application_subsystems(void);
void ft_app_request_main_window_close(void);
int ft_app_shutdown_graphics_and_input(void);

extern int32_t g_application_subsystems_initialized;
extern char g_application_window_title[52];

#endif
